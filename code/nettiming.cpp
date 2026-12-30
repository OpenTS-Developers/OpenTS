/*******************************************************************************
 *                                O P E N  T S
 *******************************************************************************
 * SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright 2026 OpenTS contributors
 *
 * See LICENSE.md for applicable additional terms and warranty disclaimers.
 ******************************************************************************/


#include "nettiming.h"

#include <algorithm>
#include <limits>
#include <numeric>


namespace NetTiming
{
	namespace
	{
		constexpr std::uint64_t Divide_Round_Up(std::uint64_t numerator, std::uint64_t denominator)
		{
			return((numerator + denominator - 1) / denominator);
		}


		constexpr Milliseconds Clamp_Rto(std::uint64_t value)
		{
			return(static_cast<Milliseconds>(std::clamp<std::uint64_t>(value, MINIMUM_RTO, MAXIMUM_RTO)));
		}


		TimingSettings Desired_Settings(TimingCensus const & census, unsigned int target_fps, bool require_headroom)
		{
			if (census.RequiresConservativeTiming) {
				return(TimingSettings{MAXIMUM_TIMING_RUNG, MAXIMUM_MAX_AHEAD});
			}
			if (census.ActivePlayers == 0) {
				return(Settings_For_Rung(INITIAL_TIMING_RUNG));
			}
			return(Select_Timing_Settings(census.WorstRoundTrip, target_fps, require_headroom));
		}


		bool Timing_Is_Worse(TimingSettings candidate, TimingSettings current)
		{
			return(candidate.FrameSendRate > current.FrameSendRate
				|| (candidate.FrameSendRate == current.FrameSendRate && candidate.MaxAhead > current.MaxAhead));
		}


		bool Timing_Is_Better(TimingSettings candidate, TimingSettings current)
		{
			return(candidate.FrameSendRate < current.FrameSendRate
				|| (candidate.FrameSendRate == current.FrameSendRate && candidate.MaxAhead < current.MaxAhead));
		}
	}


	void RttEstimator::Reset(void)
	{
		Initialized = false;
		SmoothedRtt = 0;
		RttVariation = 0;
		RetransmitTimeout = MINIMUM_RTO;
		Provisional = false;
	}


	bool RttEstimator::Add_Sample(Milliseconds round_trip, bool retransmitted)
	{
		// We can't tell which of the transmissions was acknowledged.
		if (retransmitted) {
			return(false);
		}

		if (!Initialized) {
			Initialized = true;
			SmoothedRtt = round_trip;
			RttVariation = (round_trip + 1) / 2;
		} else {
			Milliseconds const error = SmoothedRtt > round_trip ? SmoothedRtt - round_trip : round_trip - SmoothedRtt;
			RttVariation = static_cast<Milliseconds>((3ull * RttVariation + error + 2) / 4);
			SmoothedRtt = static_cast<Milliseconds>((7ull * SmoothedRtt + round_trip + 4) / 8);
		}

		std::uint64_t const variation = std::max<std::uint64_t>(1, 4ull * RttVariation);
		RetransmitTimeout = Clamp_Rto(static_cast<std::uint64_t>(SmoothedRtt) + variation);
		return(true);
	}


	bool RttEstimator::Acknowledge(Milliseconds sent_at, unsigned int transmission_count, MillisecondClock const & clock)
	{
		if (transmission_count == 0) {
			return(false);
		}

		Milliseconds const elapsed = Elapsed_Milliseconds(sent_at, clock.Now());
		// Only use a packet that was sent more than once until there is a clean sample.
		if (transmission_count != 1) {
			if (Initialized) {
				return(false);
			}
			Provisional = Add_Sample(elapsed);
			return(Provisional);
		}

		if (Provisional) {
			Initialized = false;
			Provisional = false;
		}
		return(Add_Sample(elapsed));
	}


	void RttEstimator::Note_Retransmit(Milliseconds captured_rto)
	{
		if (!Initialized) {
			return;
		}

		// Only double once per timeout, not for every packet that was sent with the old one.
		if (captured_rto >= RetransmitTimeout) {
			RetransmitTimeout = Clamp_Rto(2ull * RetransmitTimeout);
		}
	}


	Milliseconds Connection_Timeout(Milliseconds smoothed_rtt, Milliseconds retransmit_timeout)
	{
		std::uint64_t const timeout = std::max(8ull * smoothed_rtt + 250, 4ull * retransmit_timeout);
		return(static_cast<Milliseconds>(std::clamp<std::uint64_t>(timeout, MINIMUM_CONNECTION_TIMEOUT, MAXIMUM_CONNECTION_TIMEOUT)));
	}


	Milliseconds Initial_Retry_Timeout(Milliseconds retransmit_timeout, Milliseconds connection_timeout)
	{
		// Leave time for several tries before the connection times out.
		return(std::max(MINIMUM_RTO, std::min(retransmit_timeout, connection_timeout / 4)));
	}


	Milliseconds Retransmit_Delay(Milliseconds base_rto, unsigned int prior_retransmissions, Milliseconds maximum_delay)
	{
		maximum_delay = std::max(maximum_delay, MINIMUM_RTO);
		std::uint64_t delay = std::clamp(base_rto, MINIMUM_RTO, maximum_delay);
		while (prior_retransmissions-- > 0 && delay < maximum_delay) {
			delay = std::min<std::uint64_t>(delay * 2, maximum_delay);
		}
		return(static_cast<Milliseconds>(delay));
	}


	bool Retransmit_Is_Due(Milliseconds last_send, Milliseconds now, Milliseconds base_rto, unsigned int prior_retransmissions, Milliseconds maximum_delay)
	{
		return(Milliseconds_Have_Elapsed(last_send, now, Retransmit_Delay(base_rto, prior_retransmissions, maximum_delay)));
	}


	RetryDecision Evaluate_Retry(RetransmitState const & state, Milliseconds now, Milliseconds current_rto, Milliseconds connection_timeout,
		bool timeout_enabled, bool adaptive)
	{
		if (state.TransmissionCount == 0) {
			return(RetryDecision{true, false});
		}

		RetryDecision decision;
		decision.TimedOut = timeout_enabled && Milliseconds_Have_Elapsed(state.FirstSend, now, connection_timeout);
		decision.Send = adaptive
			? Retransmit_Is_Due(state.LastSend, now, state.CapturedRto, state.TransmissionCount - 1, connection_timeout)
			: Milliseconds_Have_Elapsed(state.LastSend, now, current_rto);
		return(decision);
	}


	TimingSettings Settings_For_Rung(unsigned int rung)
	{
		rung = std::clamp(rung, MINIMUM_TIMING_RUNG, MAXIMUM_TIMING_RUNG);
		return(TimingSettings{rung, rung == 1 ? 4u : 3u * rung});
	}


	ConnectionQuality Connection_Quality_For_Settings(TimingSettings settings)
	{
		if (!Timing_Settings_Are_Valid(settings) || settings.MaxAhead > Settings_For_Rung(settings.FrameSendRate).MaxAhead) {
			return(ConnectionQuality::Bad);
		}
		if (settings.FrameSendRate <= 2) {
			return(ConnectionQuality::Fast);
		}
		if (settings.FrameSendRate <= 5) {
			return(ConnectionQuality::Normal);
		}
		if (settings.FrameSendRate <= 8) {
			return(ConnectionQuality::Poor);
		}
		return(ConnectionQuality::Bad);
	}


	bool Timing_Settings_Are_Valid(TimingSettings settings)
	{
		TimingSettings const minimum = Settings_For_Rung(settings.FrameSendRate);
		return(settings.FrameSendRate >= MINIMUM_TIMING_RUNG && settings.FrameSendRate <= MAXIMUM_TIMING_RUNG
			&& settings.MaxAhead >= minimum.MaxAhead && settings.MaxAhead <= MAXIMUM_MAX_AHEAD && settings.MaxAhead % settings.FrameSendRate == 0);
	}


	// While the settings change, MaxAhead may be lower than for settings that we select.
	bool Timing_Transition_Source_Is_Valid(TimingSettings settings)
	{
		return(settings.FrameSendRate >= MINIMUM_TIMING_RUNG && settings.FrameSendRate <= MAXIMUM_TIMING_RUNG
			&& settings.MaxAhead >= 2 * settings.FrameSendRate && settings.MaxAhead <= MAXIMUM_MAX_AHEAD
			&& settings.MaxAhead % settings.FrameSendRate == 0);
	}


	std::optional<unsigned int> Align_Max_Ahead(unsigned int required, unsigned int frame_send_rate)
	{
		if (frame_send_rate == 0) {
			return(std::nullopt);
		}

		std::uint64_t const aligned = Divide_Round_Up(required, frame_send_rate) * frame_send_rate;
		if (aligned > MAXIMUM_MAX_AHEAD) {
			return(std::nullopt);
		}
		return(static_cast<unsigned int>(aligned));
	}


	/// <summary>
	/// Returns the fastest settings that work with this round trip.
	/// </summary>
	/// <param name="require_headroom">Adds 25% to the round trip.</param>
	TimingSettings Select_Timing_Settings(Milliseconds worst_round_trip, unsigned int target_fps, bool require_headroom)
	{
		target_fps = std::clamp(target_fps, 1u, 60u);

		std::uint64_t adjusted = worst_round_trip;
		if (require_headroom) {
			adjusted = Divide_Round_Up(adjusted * 5, 4);
		}

		// Half of the round trip, from milliseconds to frames.
		std::uint64_t const one_way_frames = Divide_Round_Up(adjusted * target_fps, 2000);
		for (unsigned int rung = MINIMUM_TIMING_RUNG; rung < MAXIMUM_TIMING_RUNG; rung++) {
			TimingSettings const settings = Settings_For_Rung(rung);
			std::uint64_t const floor = 3ull * settings.FrameSendRate;
			std::uint64_t const needed = std::max(floor, one_way_frames + settings.FrameSendRate);
			if (needed > std::numeric_limits<unsigned int>::max()) {
				continue;
			}

			std::optional<unsigned int> const aligned = Align_Max_Ahead(static_cast<unsigned int>(needed), settings.FrameSendRate);
			if (aligned && *aligned <= settings.MaxAhead) {
				return(settings);
			}
		}

		TimingSettings settings = Settings_For_Rung(MAXIMUM_TIMING_RUNG);
		std::uint64_t const needed = std::max<std::uint64_t>(settings.MaxAhead, one_way_frames + settings.FrameSendRate);
		if (needed >= MAXIMUM_MAX_AHEAD) {
			settings.MaxAhead = MAXIMUM_MAX_AHEAD - (MAXIMUM_MAX_AHEAD % settings.FrameSendRate);
		} else {
			settings.MaxAhead = *Align_Max_Ahead(static_cast<unsigned int>(needed), settings.FrameSendRate);
		}
		return(settings);
	}


	bool Report_Is_Due(std::uint32_t elapsed_frames)
	{
		return(elapsed_frames > 0 && ((elapsed_frames <= BOOTSTRAP_FIRST_EVALUATION && elapsed_frames % BOOTSTRAP_REPORT_INTERVAL == 0)
			|| elapsed_frames % REPORT_INTERVAL == 0));
	}


	bool Evaluation_Is_Due(std::uint32_t elapsed_frames)
	{
		return(elapsed_frames == BOOTSTRAP_FIRST_EVALUATION || elapsed_frames == BOOTSTRAP_FINAL_EVALUATION
			|| (elapsed_frames > 0 && elapsed_frames % EVALUATION_INTERVAL == 0));
	}


	void TimingReportCensus::Reset(void)
	{
		Reports = {};
	}


	bool TimingReportCensus::Set_Player_Active(unsigned int player, bool active, std::uint32_t frame)
	{
		if (player >= Reports.size()) {
			return(false);
		}

		PlayerReport & report = Reports[player];
		if (report.Active != active) {
			report = {};
			report.Active = active;
			report.ActiveSinceFrame = frame;
		}
		return(true);
	}


	bool TimingReportCensus::Is_Player_Active(unsigned int player) const
	{
		return(player < Reports.size() && Reports[player].Active);
	}


	/// <summary>
	/// Pass no round trip if the player couldn't measure one. Returns false if the report is
	/// ignored.
	/// </summary>
	bool TimingReportCensus::Record_Report(unsigned int player, Milliseconds process_milliseconds, std::optional<Milliseconds> round_trip, std::uint32_t frame,
		Milliseconds stall_milliseconds)
	{
		if (player >= Reports.size() || !Reports[player].Active || process_milliseconds > MAXIMUM_PROCESS_MILLISECONDS
			|| (round_trip && *round_trip > MAXIMUM_REPORTED_RTT)) {
			return(false);
		}

		PlayerReport & report = Reports[player];
		report.HasReport = true;
		report.HasRoundTrip = round_trip.has_value();
		report.EverHadRoundTrip |= round_trip.has_value();
		report.ProcessMilliseconds = process_milliseconds;
		report.RoundTrip = round_trip.value_or(0);
		report.StallMilliseconds = stall_milliseconds;
		report.ReportFrame = frame;
		return(true);
	}


	TimingCensus TimingReportCensus::Inspect(std::uint32_t frame) const
	{
		TimingCensus result;
		for (PlayerReport const & report : Reports) {
			if (!report.Active) {
				continue;
			}

			result.ActivePlayers++;
			bool const fresh = report.HasReport && frame - report.ReportFrame < REPORT_EXPIRY;
			if (fresh) {
				result.FreshProcessReports++;
				result.WorstProcessMilliseconds = std::max(result.WorstProcessMilliseconds, report.ProcessMilliseconds);
				result.WorstStallMilliseconds = std::max(result.WorstStallMilliseconds, report.StallMilliseconds);
			} else {
				result.ProcessComplete = false;
			}

			if (fresh && report.HasRoundTrip) {
				result.FreshRoundTripReports++;
				result.WorstRoundTrip = std::max(result.WorstRoundTrip, report.RoundTrip);
			} else {
				result.RoundTripComplete = false;
				// This player never measured a round trip, so assume a bad connection.
				if (!report.EverHadRoundTrip && frame - report.ActiveSinceFrame >= REPORT_EXPIRY) {
					result.RequiresConservativeTiming = true;
				}
			}
		}
		return(result);
	}


	void WaitLedger::Reset(void)
	{
		Buckets = {};
	}


	void WaitLedger::Add(unsigned int player, Milliseconds waited, Milliseconds now)
	{
		if (player >= Buckets.size() || waited == 0) {
			return;
		}

		Milliseconds const second = now / 1000;
		Bucket & bucket = Buckets[player][second % WAIT_WINDOW_SECONDS];
		if (!bucket.Used || bucket.Second != second) {
			bucket = {};
			bucket.Used = true;
			bucket.Second = second;
		}
		bucket.Waited += waited;
	}


	/// <summary>
	/// Returns how long the game waited for this player in about the last 30 seconds.
	/// </summary>
	Milliseconds WaitLedger::Recent(unsigned int player, Milliseconds now) const
	{
		if (player >= Buckets.size()) {
			return(0);
		}

		Milliseconds const second = now / 1000;
		Milliseconds total = 0;
		for (Bucket const & bucket : Buckets[player]) {
			if (bucket.Used && second - bucket.Second < WAIT_WINDOW_SECONDS) {
				total += bucket.Waited;
			}
		}
		return(total);
	}


	/// <summary>
	/// For multiplayer. 0 is the fastest game speed.
	/// </summary>
	unsigned int Game_Speed_Frame_Rate(int game_speed)
	{
		switch (game_speed) {
			case 0: return(60);
			case 1: return(45);
			case 2: return(30);
			case 3: return(20);
			case 4: return(15);
			case 5: return(12);
			case 6: return(10);
			default: return(60);
		}
	}


	/// <summary>
	/// For the campaign and skirmish games. Returns 0 if there is no limit.
	/// </summary>
	unsigned int Solo_Game_Speed_Frame_Rate(int game_speed)
	{
		switch (game_speed) {
			case 1: return(60);
			case 2: return(45);
			case 3: return(30);
			case 4: return(20);
			case 5: return(15);
			case 6: return(10);
			default: return(0);
		}
	}


	/// <summary>
	/// Returns 0 if there is no limit. The waits differ by 1 ms so that their average matches the
	/// rate.
	/// </summary>
	Milliseconds FramePacer::Next_Wait(unsigned int rate)
	{
		if (rate != Rate) {
			Rate = rate;
			Leftover = 0;
		}
		if (rate == 0) {
			return(0);
		}

		Milliseconds wait = 1000 / rate;
		Leftover += 1000 % rate;
		if (Leftover >= rate) {
			Leftover -= rate;
			wait++;
		}
		return(wait);
	}


	unsigned int Select_Desired_Frame_Rate(TimingCensus const & census, unsigned int synchronized_fps, unsigned int game_speed_fps)
	{
		synchronized_fps = std::clamp(synchronized_fps, 1u, 60u);
		game_speed_fps = std::clamp(game_speed_fps, 1u, 60u);
		if (!census.ProcessComplete) {
			return(synchronized_fps);
		}

		unsigned int const process_fps = census.WorstProcessMilliseconds == 0 ? 60u
			: static_cast<unsigned int>(std::max<Milliseconds>(1, 1000 / census.WorstProcessMilliseconds));
		return(std::min(process_fps, game_speed_fps));
	}


	void BalancedTimingPolicy::Reset(std::uint32_t frame)
	{
		CurrentRung = INITIAL_TIMING_RUNG;
		CurrentSettings = Settings_For_Rung(INITIAL_TIMING_RUNG);
		GoodEvaluations = 0;
		BootstrapStartFrame = frame;
		LastEvaluationFrame = frame;
		LastChangeFrame = 0;
		HasEvaluated = false;
		HasChanged = false;
		Bootstrapping = true;
		ImprovementStreak = false;
	}


	void BalancedTimingPolicy::Reset_From(TimingSettings settings, std::uint32_t frame)
	{
		CurrentRung = std::clamp(settings.FrameSendRate, MINIMUM_TIMING_RUNG, MAXIMUM_TIMING_RUNG);
		CurrentSettings = settings;
		GoodEvaluations = 0;
		LastEvaluationFrame = frame;
		LastChangeFrame = frame;
		HasEvaluated = true;
		HasChanged = true;
		Bootstrapping = false;
		ImprovementStreak = false;
	}


	void BalancedTimingPolicy::Change_To(TimingSettings settings, std::uint32_t frame)
	{
		ImprovementStreak = Timing_Is_Better(settings, CurrentSettings);
		CurrentRung = std::clamp(settings.FrameSendRate, MINIMUM_TIMING_RUNG, MAXIMUM_TIMING_RUNG);
		CurrentSettings = settings;
		GoodEvaluations = 0;
		LastChangeFrame = frame;
		HasChanged = true;
	}


	void BalancedTimingPolicy::Finish_Bootstrap(void)
	{
		Bootstrapping = false;
		GoodEvaluations = 0;
		ImprovementStreak = false;
		LastEvaluationFrame = BootstrapStartFrame;
		HasEvaluated = true;
	}


	TimingEvaluation BalancedTimingPolicy::Evaluate(TimingCensus const & census, unsigned int target_fps, std::uint32_t frame)
	{
		TimingEvaluation result{Current_Settings(), CurrentRung, false, false};
		// At the start of a match, choose settings as soon as all players have reported.
		if (Bootstrapping) {
			std::uint32_t const elapsed_frames = frame - BootstrapStartFrame;
			if (elapsed_frames < BOOTSTRAP_FIRST_EVALUATION || (HasEvaluated && elapsed_frames < BOOTSTRAP_FINAL_EVALUATION)) {
				return(result);
			}

			HasEvaluated = true;
			LastEvaluationFrame = frame;
			result.Evaluated = true;
			bool const complete = census.ProcessComplete && census.RoundTripComplete;
			if (census.RequiresConservativeTiming || complete || elapsed_frames >= BOOTSTRAP_FINAL_EVALUATION) {
				TimingSettings const selected = census.RequiresConservativeTiming ? Desired_Settings(census, target_fps, false)
					: complete ? Desired_Settings(census, target_fps, true) : Settings_For_Rung(BOOTSTRAP_FALLBACK_RUNG);
				if (selected != CurrentSettings) {
					Change_To(selected, frame);
					result.Changed = true;
				}
				Finish_Bootstrap();
				result.Settings = Current_Settings();
				result.Rung = CurrentRung;
			}
			return(result);
		}

		if (HasEvaluated && frame - LastEvaluationFrame < EVALUATION_INTERVAL) {
			return(result);
		}

		HasEvaluated = true;
		LastEvaluationFrame = frame;
		result.Evaluated = true;
		// Without a report from every player, only change to slower settings.
		if (!census.RequiresConservativeTiming && census.ActivePlayers > 0 && !census.RoundTripComplete) {
			GoodEvaluations = 0;
			ImprovementStreak = false;
			if (census.FreshRoundTripReports > 0) {
				TimingSettings const desired_settings = Desired_Settings(census, target_fps, false);
				if (Timing_Is_Worse(desired_settings, CurrentSettings)) {
					Change_To(desired_settings, frame);
					result.Changed = true;
					result.Settings = Current_Settings();
					result.Rung = CurrentRung;
				}
			}
			return(result);
		}

		// Change to slower settings at once, but to faster ones step by step after several good
		// results.
		TimingSettings const desired_settings = Desired_Settings(census, target_fps, false);
		if (Timing_Is_Worse(desired_settings, CurrentSettings)) {
			Change_To(desired_settings, frame);
			result.Changed = true;
		} else if (Timing_Is_Better(desired_settings, CurrentSettings) && census.WorstStallMilliseconds < STALL_IMPROVE_MILLISECONDS
			&& (!HasChanged || ImprovementStreak || frame - LastChangeFrame >= CHANGE_COOLDOWN)) {
			TimingSettings const headroom = Desired_Settings(census, target_fps, true);
			if (Timing_Is_Better(headroom, CurrentSettings)) {
				GoodEvaluations++;
				if (GoodEvaluations >= (ImprovementStreak ? DESCENT_EVALUATIONS_REQUIRED : GOOD_EVALUATIONS_REQUIRED)) {
					TimingSettings const next = desired_settings.FrameSendRate < CurrentRung
						? Settings_For_Rung(CurrentRung - 1) : desired_settings;
					Change_To(next, frame);
					result.Changed = true;
				}
			} else {
				GoodEvaluations = 0;
				ImprovementStreak = false;
			}
		} else {
			GoodEvaluations = 0;
			ImprovementStreak = false;
		}

		result.Settings = Current_Settings();
		result.Rung = CurrentRung;
		return(result);
	}


	std::optional<StagedTimingUpdate> Stage_Timing_Update(TimingSettings current, TimingSettings requested, std::uint32_t event_frame)
	{
		if (!Timing_Transition_Source_Is_Valid(current) || !Timing_Settings_Are_Valid(requested)) {
			return(std::nullopt);
		}

		// Send less often at once, and lower MaxAhead later.
		if (requested.FrameSendRate > current.FrameSendRate && requested.MaxAhead < current.MaxAhead) {
			std::optional<unsigned int> const immediate_horizon = Align_Max_Ahead(current.MaxAhead, requested.FrameSendRate);
			if (immediate_horizon) {
				return(StagedTimingUpdate{requested, *immediate_horizon, event_frame, true});
			}
		}

		bool const decrease = requested.FrameSendRate < current.FrameSendRate || requested.MaxAhead < current.MaxAhead;
		if (!decrease) {
			return(StagedTimingUpdate{requested, requested.MaxAhead, event_frame, false});
		}

		// Wait until the commands that were scheduled with the old MaxAhead have been executed.
		std::uint64_t const period = std::lcm(current.FrameSendRate, requested.FrameSendRate);
		std::uint64_t const old_horizon = static_cast<std::uint64_t>(event_frame) + current.MaxAhead;
		std::uint64_t const activation = Divide_Round_Up(old_horizon, period) * period;
		if (activation > std::numeric_limits<std::uint32_t>::max()) {
			return(std::nullopt);
		}

		unsigned int const minimum_horizon = std::max(requested.MaxAhead, current.MaxAhead - current.FrameSendRate);
		std::optional<unsigned int> const initial_max_ahead = Align_Max_Ahead(minimum_horizon, requested.FrameSendRate);
		if (!initial_max_ahead) {
			return(std::nullopt);
		}

		return(StagedTimingUpdate{requested, *initial_max_ahead, static_cast<std::uint32_t>(activation), true});
	}


	std::optional<std::uint32_t> Next_Send_Boundary(std::uint32_t frame, unsigned int frame_send_rate)
	{
		if (frame_send_rate == 0) {
			return(std::nullopt);
		}

		std::uint64_t const boundary = (static_cast<std::uint64_t>(frame) / frame_send_rate + 1) * frame_send_rate;
		if (boundary > std::numeric_limits<std::uint32_t>::max()) {
			return(std::nullopt);
		}
		return(static_cast<std::uint32_t>(boundary));
	}


	/// <summary>
	/// Returns MaxAhead for the next step. It only goes down by one FrameSendRate at a time.
	/// </summary>
	std::optional<unsigned int> Next_Transition_Max_Ahead(TimingSettings current, TimingSettings requested)
	{
		if (!Timing_Settings_Are_Valid(current) || !Timing_Settings_Are_Valid(requested) || current.FrameSendRate != requested.FrameSendRate) {
			return(std::nullopt);
		}

		if (current.MaxAhead <= requested.MaxAhead) {
			return(requested.MaxAhead);
		}
		return(std::max(requested.MaxAhead, current.MaxAhead - requested.FrameSendRate));
	}


	std::optional<TimingTransitionAdvance> Advance_Timing_Transition(TimingTransitionState & transition, TimingSettings current, std::uint32_t frame)
	{
		bool const current_is_valid = transition.Activated ? Timing_Settings_Are_Valid(current) : Timing_Transition_Source_Is_Valid(current);
		if (!transition.Plan.Deferred || !current_is_valid || !Timing_Settings_Are_Valid(transition.Plan.Settings)
			|| !Timing_Settings_Are_Valid({transition.Plan.Settings.FrameSendRate, transition.Plan.InitialMaxAhead})) {
			return(std::nullopt);
		}

		TimingTransitionAdvance result{current};
		if (!transition.Activated) {
			if (!Timing_Update_Is_Due(frame, transition.Plan.ActivationFrame)) {
				return(result);
			}
			result.Settings = {transition.Plan.Settings.FrameSendRate, transition.Plan.InitialMaxAhead};
			result.Changed = result.Settings != current;
			transition.LastStepFrame = frame;
			transition.Activated = true;
		} else if (current.MaxAhead > transition.Plan.Settings.MaxAhead && frame > transition.LastStepFrame
			&& frame % transition.Plan.Settings.FrameSendRate == 0) {
			std::optional<unsigned int> const next = Next_Transition_Max_Ahead(current, transition.Plan.Settings);
			if (!next) {
				return(std::nullopt);
			}
			result.Settings.MaxAhead = *next;
			result.Changed = result.Settings != current;
			transition.LastStepFrame = frame;
		}

		result.Complete = transition.Activated && result.Settings == transition.Plan.Settings;
		return(result);
	}


	// This works even if the frame number wraps around.
	bool Timing_Update_Is_Due(std::uint32_t frame, std::uint32_t activation_frame)
	{
		return(static_cast<std::int32_t>(frame - activation_frame) >= 0);
	}


	bool Event_Is_Due(int event_frame, bool is_executed, int frame)
	{
		return(!is_executed && event_frame <= frame);
	}


	bool Timing_Authority_Is_Valid(int sender, int master)
	{
		return(master >= 0 && sender == master);
	}


	bool Response_Time_Is_Valid(unsigned int delay, unsigned int minimum_delay, unsigned int frame_send_rate, bool compressed)
	{
		if (delay < minimum_delay) {
			return(false);
		}
		if (!compressed) {
			return(true);
		}
		return(frame_send_rate >= 1 && frame_send_rate <= 10 && delay >= 2 * frame_send_rate
			&& delay <= MAXIMUM_MAX_AHEAD && delay % frame_send_rate == 0);
	}


	bool Timing_Values_Are_Valid(unsigned int desired_frame_rate, unsigned int max_ahead, unsigned int frame_send_rate)
	{
		if (desired_frame_rate == 0 || desired_frame_rate > 60 || frame_send_rate == 0 || frame_send_rate > 10) {
			return(false);
		}

		unsigned int const minimum_max_ahead = frame_send_rate == 1 ? 4 : 3 * frame_send_rate;
		return(max_ahead >= minimum_max_ahead && max_ahead <= MAXIMUM_MAX_AHEAD && max_ahead % frame_send_rate == 0);
	}
}
