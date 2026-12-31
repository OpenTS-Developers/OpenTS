/*******************************************************************************
 *                                O P E N  T S
 *******************************************************************************
 * SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright 2026 OpenTS contributors
 *
 * See LICENSE.md for applicable additional terms and warranty disclaimers.
 ******************************************************************************/

#pragma once

#include <cassert>
#include <cstddef>
#include <utility>
#include <vector>

class TechnoClass;


// The groups that the player assigns with the number keys. They differ between the players, so the
// simulation must not use them.
class ControlGroupsClass
{
	public:
		static constexpr int COUNT = 10;

		int Group_Of(TechnoClass const * object) const
		{
			std::size_t index = Index_Of(object);
			return(index < Members.size() ? Members[index].second : -1);
		}

		void Assign(TechnoClass * object, int group)
		{
			assert(object != nullptr && group >= 0 && group < COUNT);
			std::size_t index = Index_Of(object);
			if (index < Members.size()) {
				Members[index].second = group;
			} else {
				Members.emplace_back(object, group);
			}
		}

		void Remove(TechnoClass const * object)
		{
			std::size_t index = Index_Of(object);
			if (index < Members.size()) {
				Members.erase(Members.begin() + index);
			}
		}

		// For objects that turn into another one, such as a vehicle that deploys.
		void Transfer(TechnoClass const * from, TechnoClass * to)
		{
			int group = Group_Of(from);
			Remove(from);
			if (group >= 0) {
				Assign(to, group);
			} else {
				Remove(to);
			}
		}

		void Clear(void) {Members.clear();}

		template<typename S>
		void Serialize(S & stream)
		{
			stream.Serialize(Members);
		}

	private:
		std::size_t Index_Of(TechnoClass const * object) const
		{
			std::size_t index = 0;
			while (index < Members.size() && Members[index].first != object) {
				index++;
			}
			return(index);
		}

		std::vector<std::pair<TechnoClass *, int>> Members;
};

extern ControlGroupsClass ControlGroups;
