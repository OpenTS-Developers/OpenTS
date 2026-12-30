/*******************************************************************************
 *                                O P E N  T S
 *******************************************************************************
 * SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright 2026 OpenTS contributors
 *
 * See LICENSE.md for applicable additional terms and warranty disclaimers.
 ******************************************************************************/

#include "ui/screens/replaybar/uireplaybar.h"

#include "ui/rml/rmlview.h"

#include <RmlUi/Core/ElementDocument.h>
#include <RmlUi/Core/Event.h>
#include <cmath>


UIReplayBarPresenterClass::UIReplayBarPresenterClass(UIReplayBarServiceClass & service) :
	Service(service)
{
}


void UIReplayBarPresenterClass::Execute(UIIntent const & intent)
{
	if (intent.Name == "slower") {
		if (State.CanSlow) {
			Service.Change_Speed(-1);
		}
	} else if (intent.Name == "faster") {
		if (State.CanSpeed) {
			Service.Change_Speed(1);
		}
	} else if (intent.Name == "speed") {
		Service.Reset_Speed();
	} else if (intent.Name == "pause") {
		if (!State.Over) {
			Service.Toggle_Pause();
		}
	} else if (intent.Name == "hide") {
		Service.Hide();
	}
}


void UIReplayBarPresenterClass::Refresh(void)
{
}


namespace
{
class UIReplayBarViewClass : public UIRmlViewClass
{
	public:
		explicit UIReplayBarViewClass(UIReplayBarPresenterClass & presenter) :
			UIRmlViewClass(presenter, "replaybar.rml", "replaybar"),
			Data(presenter)
		{
		}

		virtual void Sync(void) override
		{
			Model.DirtyAllVariables();
		}

		virtual void Placed(void) override
		{
			UIRmlViewClass::Placed();

			Rml::Element * bar = (Document() != nullptr) ? Document()->GetElementById("reveal") : nullptr;
			if (bar != nullptr) {
				// Use whole pixels, or the text gets blurry.
				Rml::Vector2f const size = bar->GetBox().GetSize(Rml::BoxArea::Border);
				bar->SetProperty(Rml::PropertyId::Left, Rml::Property(std::floor(float(Data.State.Center) - size.x * 0.5f), Rml::Unit::PX));
				bar->SetProperty(Rml::PropertyId::Top, Rml::Property(std::floor(float(Data.State.Bottom) - size.y), Rml::Unit::PX));
			}
		}

	protected:
		virtual bool Bind(Rml::DataModelConstructor & model) override
		{
			UIReplayBarState & state = Data.State;
			return(model.Bind("time", &state.Time)
				&& model.Bind("length", &state.Length)
				&& model.Bind("progress", &state.Progress)
				&& model.Bind("speed", &state.Speed)
				&& model.Bind("canslow", &state.CanSlow)
				&& model.Bind("canspeed", &state.CanSpeed)
				&& model.Bind("paused", &state.Paused)
				&& model.Bind("over", &state.Over));
		}

		virtual void ProcessEvent(Rml::Event & event) override
		{
			// Other screens close with Escape or Enter. Here, the game gets these keys.
			if (event.GetId() != Rml::EventId::Keydown) {
				UIRmlViewClass::ProcessEvent(event);
			}
		}

	private:
		UIReplayBarPresenterClass & Data;
};

}


std::unique_ptr<UIViewClass> UI_Replay_Bar_View(UIReplayBarPresenterClass & presenter)
{
	return(std::make_unique<UIReplayBarViewClass>(presenter));
}
