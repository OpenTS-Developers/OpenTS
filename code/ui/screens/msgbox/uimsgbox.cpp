/*******************************************************************************
 *                                O P E N  T S
 *******************************************************************************
 * SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright 2026 OpenTS contributors
 *
 * See LICENSE.md for applicable additional terms and warranty disclaimers.
 ******************************************************************************/

#include "ui/screens/msgbox/uimsgbox.h"

#include "ui/rml/rmlview.h"

#include <RmlUi/Core/Element.h>
#include <RmlUi/Core/ElementDocument.h>
#include <utility>


UIMessageBoxPresenterClass::UIMessageBoxPresenterClass(std::string text, std::vector<std::string> captions, int defaultresponse) :
	Text(std::move(text)),
	Default(defaultresponse)
{
	// The Slot of each button if there are one, two or three buttons.
	static int const _slots[3][3] = {
		{ 1, 0, 0 },
		{ 0, 2, 0 },
		{ 0, 2, 1 },
	};

	std::vector<UIMessageButton> present;
	for (int index = 0; index < (int)captions.size() && index < 3; index++) {
		if (!captions[index].empty()) {
			UIMessageButton button;
			button.Caption = captions[index];
			button.Index = index;
			present.push_back(button);
		}
	}

	int count = (int)present.size();
	for (UIMessageButton & button : present) {
		button.Slot = _slots[count - 1][button.Index];
	}

	for (int slot = 0; slot < 3; slot++) {
		for (UIMessageButton const & button : present) {
			if (button.Slot == slot) {
				Buttons.push_back(button);
			}
		}
	}
}


void UIMessageBoxPresenterClass::Execute(UIIntent const & intent)
{
	if (intent.Name == "button") {
		Choice = intent.Value;
		Result = UI_RESULT_ACCEPTED;
	} else if (intent.Name == "ok") {
		Choice = Default;
		Result = UI_RESULT_ACCEPTED;
	} else if (intent.Name == "cancel") {
		Choice = 1;
		Result = UI_RESULT_CANCELLED;
	}
}


void UIMessageBoxPresenterClass::Refresh(void)
{
}


namespace
{
class UIMessageBoxViewClass : public UIRmlViewClass
{
	public:
		explicit UIMessageBoxViewClass(UIMessageBoxPresenterClass & presenter) :
			UIRmlViewClass(presenter, "message.rml", "message"),
			Data(presenter)
		{
		}

		virtual void Sync(void) override
		{
		}

	protected:
		virtual bool Bind(Rml::DataModelConstructor & model) override
		{
			Rml::StructHandle<UIMessageButton> button = model.RegisterStruct<UIMessageButton>();
			if (!button) {
				return(false);
			}
			button.RegisterMember("caption", &UIMessageButton::Caption);
			button.RegisterMember("index", &UIMessageButton::Index);
			button.RegisterMember("slot", &UIMessageButton::Slot);

			return(model.RegisterArray<std::vector<UIMessageButton>>() && model.Bind("text", &Data.Text) && model.Bind("buttons", &Data.Buttons));
		}

		virtual void Loaded(void) override
		{
			Rml::Element * buttons = Document()->GetElementById("buttons");
			if (buttons != nullptr) {
				buttons->SetClass("alone", Data.Buttons.size() == 1);
			}
			Document()->SetClass("net", Data.Network);
		}

	private:
		UIMessageBoxPresenterClass & Data;
};

}


std::unique_ptr<UIViewClass> UI_Message_Box_View(UIMessageBoxPresenterClass & presenter)
{
	return(std::make_unique<UIMessageBoxViewClass>(presenter));
}
