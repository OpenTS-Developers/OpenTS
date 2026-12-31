/*******************************************************************************
 *                                O P E N  T S
 *******************************************************************************
 * SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright 2025 Electronic Arts Inc.
 * Copyright 2026 OpenTS contributors
 *
 * Contains material derived from Electronic Arts source code.
 * Modified by OpenTS contributors, 2026.
 * EA's GPLv3 Section 7 additional terms and supplemental warranty
 * disclaimers apply; see LICENSE.md.
 ******************************************************************************/

#pragma once

#include "crc.h"
#include "stage.h"

#include <algorithm>
#include <climits>


struct AnimSequence
{
	// Number of frames. Start, LoopStart and LoopEnd are frames of the picture.
	int Stages = 0;
	int Start = 0;
	int LoopStart = 0;
	int LoopEnd = 0;
	bool IsPingPong = false;
	bool IsReverse = false;
	// In game frames per frame.
	int Delay = 0;
	int RandomRateMin = 0;
	int RandomRateMax = 0;
	bool IsNormalized = false;
	// Game frames to wait before the next loop.
	int RandomLoopDelayMin = 0;
	int RandomLoopDelayMax = 0;
	// 255 loops forever.
	int Loops = 0;
};


enum class AnimStageResult
{
	PLAYING,
	TURNED,	// The direction of a ping-pong animation has changed.
	LOOPED,
	ENDED,
};


struct AnimStageClass
{
	StageClass Playback;

	/*
	**	Is this animation in a temporary suspended state?  If so, then it won't
	**	be rendered until this value is zero. The flag will be set to false
	**	after the first countdown timer reaches 0.
	*/
	int Delay = 0;

	/*
	**	This counter tells how many more times the animation should loop before it
	**	terminates.
	*/
	unsigned char Loops = 1;

	/*
	**	If the animation has just been created, then don't do any animation
	**	processing until it has been through the render loop at least once.
	*/
	bool IsBrandNew = true;

	void Begin(AnimSequence const & seq, int rate, int loops, int delay);
	bool Skip_First_Pass(void);
	bool Wait(void);
	bool Advance(void);
	AnimStageResult Check_End(AnimSequence const & seq);
	void Chain(AnimSequence const & next, int rate, int loops);

	void Compute_CRC(CRCEngine & crc) const;

	template<typename S>
	void Serialize(S & stream)
	{
		stream.Serialize(Playback);
		stream.Serialize(Delay);
		stream.Serialize(Loops);
		stream.Serialize(IsBrandNew);
	}
};


inline void AnimStageClass::Begin(AnimSequence const & seq, int rate, int loops, int delay)
{
	Playback.Set_Rate(rate);
	Playback.Set_Stage(seq.IsReverse ? seq.LoopEnd : 0);
	Playback.Set_Step(seq.IsReverse ? -1 : 1);
	Loops = std::max<unsigned char>((unsigned char)loops, 1);
	Delay = delay;
}


inline bool AnimStageClass::Skip_First_Pass(void)
{
	if (IsBrandNew) {
		IsBrandNew = false;
		return(true);
	}
	return(false);
}


// Returns true in the frame in which the delay ends.
inline bool AnimStageClass::Wait(void)
{
	if (Delay == 0) {
		return(false);
	}
	Delay--;
	return(Delay == 0);
}


// Returns true if the frame of the animation has changed. Call Check_End then.
inline bool AnimStageClass::Advance(void)
{
	return(Playback.Graphic_Logic());
}


inline AnimStageResult AnimStageClass::Check_End(AnimSequence const & seq)
{
	int const stage = Playback.Fetch_Stage();

	if (seq.IsPingPong) {
		if ((Loops <= 1 && (stage >= seq.Stages || stage == 0)) || (Loops > 1 && (stage >= seq.LoopEnd - seq.Start || stage == 0))) {
			Playback.Set_Step(-Playback.Fetch_Step());
			return(AnimStageResult::TURNED);
		}
	}

	/*
	**	Check to see if the last frame has been displayed. If so, then the
	**	animation either ends or loops.
	*/
	if ((Loops <= 1 && stage >= seq.Stages) || (Loops > 1 && stage >= seq.LoopEnd - seq.Start) || (seq.IsReverse && stage <= seq.Start)) {

		/*
		**	Determine if this animation should loop another time. If so, then start the loop
		**	but if not, then proceed into the animation termination handler.
		*/
		if (Loops != 0 && Loops != UCHAR_MAX) {
			Loops--;
		}
		if (Loops != 0) {
			Playback.Set_Stage(seq.IsReverse ? seq.LoopEnd : seq.LoopStart - seq.Start);
			return(AnimStageResult::LOOPED);
		}
		return(AnimStageResult::ENDED);
	}

	return(AnimStageResult::PLAYING);
}


inline void AnimStageClass::Chain(AnimSequence const & next, int rate, int loops)
{
	Loops = (unsigned char)loops;
	Playback.Set_Rate(rate);
	Playback.Set_Stage(next.IsReverse ? next.LoopEnd : 0);
	Playback.Set_Step(next.IsReverse ? -1 : 1);
}


inline void AnimStageClass::Compute_CRC(CRCEngine & crc) const
{
	crc(Playback.Fetch_Stage());
	crc(Playback.Fetch_Rate());
	crc(Playback.Fetch_Step());
	crc(Delay);
	crc(Loops);
	crc(IsBrandNew);
}
