/*******************************************************************************
 *                                O P E N  T S
 *******************************************************************************
 * SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright 2026 OpenTS contributors
 *
 * See LICENSE.md for applicable additional terms and warranty disclaimers.
 ******************************************************************************/

#pragma once

#include "prodqueue.h"
#include "vector.h"

#include <array>
#include <vector>

class AbstractClass;
class BuildingClass;
class BuildingTypeClass;
class CRCEngine;
class FactoryClass;
class HouseClass;
class SaveStreamClass;
class TechnoClass;
class TechnoTypeClass;


// A house's productions in progress, its count of factory buildings per queue type, and its
// computer build choices.
class HouseProductionClass
{
	public:
		explicit HouseProductionClass(HouseClass & house);

		// Productions in progress.
		bool Is_Shared(ProductionQueueType queue) const;
		FactoryClass * Shared_Factory(ProductionQueueType queue) const;
		FactoryClass * Own_Factory(BuildingClass const & structure, ProductionQueueType queue = ProductionQueueType()) const;
		FactoryClass * Factory_For(BuildingClass const & structure, ProductionQueueType queue) const;
		std::vector<TechnoClass *> Products(BuildingClass const & structure) const;
		ProductionQueue * Find(BuildingClass const * structure, ProductionQueueType queue);
		void Set_Factory(ProductionQueueType queue, FactoryClass * factory, BuildingClass * structure = NULL);
		void Detach(AbstractClass const * target);

		// Factory buildings.
		void Factory_Added(BuildingTypeClass const & type);
		void Factory_Removed(BuildingTypeClass const & type);
		int Factory_Count(ProductionQueueType queue) const;
		int Ground_Factory_Count(void) const;
		bool Has_Multiple_Factories(BuildingTypeClass const & type) const;

		// Computer build choices.
		TechnoTypeClass const * Choice(ProductionQueueType queue) const;
		void Choose(TechnoTypeClass const & type);
		void Clear_Choice(ProductionQueueType queue);
		void Clear_Choices(void);

		// Reports whether any type in the list is the current choice in its own queue.
		template <typename T>
		bool Is_Chosen_Any(DynamicVectorClass<T const *> const & types) const
		{
			for (int index = 0; index < types.Count(); index++) {
				if (types[index] != NULL && Choice(types[index]->Production_Queue()) == types[index]) {
					return(true);
				}
			}
			return(false);
		}

		// Reports whether a choice of the kind, in any production category, satisfies the test,
		// which takes a TechnoTypeClass const &.
		template <typename Test>
		bool Any_Choice(RTTIType kind, Test test) const
		{
			for (ProductionQueueType queue : Categories().Queues_Of(kind)) {
				TechnoTypeClass const * choice = Choice(queue);
				if (choice != NULL && test(*choice)) {
					return(true);
				}
			}
			return(false);
		}

		void Serialize(SaveStreamClass & stream);
		void Compute_CRC(CRCEngine & crc) const;

	private:
		int Find_Queue(BuildingClass const * structure, ProductionQueueType queue) const;
		void Count_Factory(BuildingTypeClass const & type, int change);
		static ProductionCategoryList const & Categories(void);

		HouseClass * House;

		// One queue per production in progress, in the order each started.
		std::vector<ProductionQueue> Queues;

		// The number of active factory buildings per queue type, which sets production speed.
		int FactoryCounts[ProductionQueueType::COUNT] = {};

		// One type heap ID per production queue in ProductionQueueType::Index() order, or -1.
		std::array<int, ProductionQueueType::COUNT> Choices;
};
