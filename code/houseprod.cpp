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

#include "always.h"

#include "houseprod.h"

#include "_rules.h"
#include "building.h"
#include "builtype.h"
#include "conquer.h"
#include "crc.h"
#include "factory.h"
#include "house.h"
#include "rules.h"
#include "savestream.h"
#include "techtype.h"

#include <algorithm>


HouseProductionClass::HouseProductionClass(HouseClass & house) :
	House(&house)
{
	Clear_Choices();
}


ProductionCategoryList const & HouseProductionClass::Categories(void)
{
	return(Rule->ProductionCategories);
}


/// <summary>
/// Returns true if the house has one queue of this type for all its factories. A human house
/// always does. A computer house does only for the types AISharedQueues= lists; for other types
/// each factory structure has its own queue.
/// </summary>
bool HouseProductionClass::Is_Shared(ProductionQueueType queue) const
{
	int const index = queue.Index();
	return(index >= 0 && (House->Is_Human_Player() || Rule->AISharedQueues[index]));
}


/// <summary>
/// Returns the factory of the house's shared queue of the type, or NULL if that queue has no
/// production.
/// </summary>
FactoryClass * HouseProductionClass::Shared_Factory(ProductionQueueType queue) const
{
	int const position = Find_Queue(NULL, queue);
	return((position >= 0) ? Queues[position].Factory : NULL);
}


/// <summary>
/// Returns the factory producing for the structure's own queue of the given type, or for any of
/// its own queues when queue is left out. Returns NULL when there is no such production.
/// </summary>
FactoryClass * HouseProductionClass::Own_Factory(BuildingClass const & structure, ProductionQueueType queue) const
{
	int const position = Find_Queue(&structure, queue);
	return((position >= 0) ? Queues[position].Factory : NULL);
}


/// <summary>
/// Returns the factory of the queue the structure uses for the type: the house's shared queue
/// when the type is shared, otherwise the structure's own queue. Returns NULL when that queue has
/// no production.
/// </summary>
FactoryClass * HouseProductionClass::Factory_For(BuildingClass const & structure, ProductionQueueType queue) const
{
	return(Is_Shared(queue) ? Shared_Factory(queue) : Own_Factory(structure, queue));
}


/// <summary>
/// Returns the objects in production for the queue types the structure serves, in category order.
/// A shared queue's object is listed for every structure that serves its type.
/// </summary>
std::vector<TechnoClass *> HouseProductionClass::Products(BuildingClass const & structure) const
{
	std::vector<TechnoClass *> products;
	for (ProductionQueueType queue : structure.Class->Served_Queues()) {
		FactoryClass * factory = Factory_For(structure, queue);
		if (factory != NULL && factory->Get_Object() != NULL) {
			products.push_back(factory->Get_Object());
		}
	}
	return(products);
}


/// <summary>
/// Returns the structure's own queue of the type, or the house's shared queue of the type when
/// structure is NULL, or NULL if there is none. The pointer is valid until a queue is added or
/// removed.
/// </summary>
ProductionQueue * HouseProductionClass::Find(BuildingClass const * structure, ProductionQueueType queue)
{
	int const position = Find_Queue(structure, queue);
	return((position >= 0) ? &Queues[position] : NULL);
}


/// <summary>
/// Records the factory as the production of the structure's own queue of the type, or of the
/// house's shared queue when structure is NULL. A NULL factory removes that queue.
/// </summary>
void HouseProductionClass::Set_Factory(ProductionQueueType queue, FactoryClass * factory, BuildingClass * structure)
{
	assert(queue.Kind != RTTI_NONE);

	int const index = queue.Index();
	if (index < 0) {
		return;
	}

	int const position = Find_Queue(structure, queue);
	if (factory == NULL) {
		if (position >= 0) {
			Queues.erase(Queues.begin() + position);
		}
	} else if (position >= 0) {
		assert(structure == NULL);
		Queues[position].Factory = factory;
	} else {
		// Shared queues always store the kind as a type RTTI, such as RTTI_UNITTYPE.
		Queues.push_back(ProductionQueue{(structure != NULL) ? queue : ProductionQueueType::At_Index(index), structure, factory});
	}
}


/// <summary>
/// Removes every queue whose production is the target.
/// </summary>
void HouseProductionClass::Detach(AbstractClass const * target)
{
	std::erase_if(Queues, [target](ProductionQueue const & entry) {return(entry.Factory == target);});
}


/// <summary>
/// Returns the index in Queues of the structure's own queue of the type, or of the house's
/// shared queue of the type when structure is NULL. With a structure, a default-constructed
/// queue type matches any of its own queues. Returns -1 if there is none.
/// </summary>
int HouseProductionClass::Find_Queue(BuildingClass const * structure, ProductionQueueType queue) const
{
	int const index = queue.Index();
	for (int position = 0; position < (int)Queues.size(); position++) {
		ProductionQueue const & entry = Queues[position];
		bool const same_type = entry.Type.Index() == index;
		if ((structure != NULL) ? (entry.Structure == structure && (index < 0 || same_type)) : (entry.Structure == NULL && same_type)) {
			return(position);
		}
	}
	return(-1);
}


void HouseProductionClass::Factory_Added(BuildingTypeClass const & type)
{
	Count_Factory(type, 1);
}


void HouseProductionClass::Factory_Removed(BuildingTypeClass const & type)
{
	Count_Factory(type, -1);
}


void HouseProductionClass::Count_Factory(BuildingTypeClass const & type, int change)
{
	for (ProductionQueueType queue : type.Served_Queues()) {
		int const index = queue.Index();
		if (index >= 0) {
			FactoryCounts[index] += change;
		}
	}
}


/// <summary>
/// Returns the number of the house's active factory buildings that serve the queue type.
/// </summary>
int HouseProductionClass::Factory_Count(ProductionQueueType queue) const
{
	int const index = queue.Index();
	return((index >= 0) ? FactoryCounts[index] : 0);
}


/// <summary>
/// Returns the number of the house's active factory buildings, counted once per queue type they
/// serve, for every queue type except aircraft.
/// </summary>
int HouseProductionClass::Ground_Factory_Count(void) const
{
	int count = 0;
	for (ProductionQueueType queue : Rule->ProductionCategories.Queues()) {
		if (queue.Kind != RTTI_AIRCRAFTTYPE) {
			count += Factory_Count(queue);
		}
	}
	return(count);
}


/// <summary>
/// Reports whether the house owns more than one factory for any queue the building type serves.
/// </summary>
bool HouseProductionClass::Has_Multiple_Factories(BuildingTypeClass const & type) const
{
	for (ProductionQueueType queue : type.Served_Queues()) {
		if (Factory_Count(queue) > 1) {
			return(true);
		}
	}
	return(false);
}


/// <summary>
/// Returns the computer house's next build in the queue, or NULL if it has made no choice there.
/// </summary>
TechnoTypeClass const * HouseProductionClass::Choice(ProductionQueueType queue) const
{
	int const index = queue.Index();
	if (index < 0) {
		return(NULL);
	}

	TechnoTypeClass const * techno = Fetch_Techno_Type(queue.Kind, Choices[index]);
	if (techno == NULL || techno->Production_Queue().Index() != index) {
		return(NULL);
	}
	return(techno);
}


/// <summary>
/// Records the type as the computer house's next build in the type's production queue.
/// </summary>
void HouseProductionClass::Choose(TechnoTypeClass const & type)
{
	int const index = type.Production_Queue().Index();
	if (index >= 0) {
		Choices[index] = type.Fetch_Heap_ID();
	}
}


void HouseProductionClass::Clear_Choice(ProductionQueueType queue)
{
	int const index = queue.Index();
	if (index >= 0) {
		Choices[index] = -1;
	}
}


void HouseProductionClass::Clear_Choices(void)
{
	Choices.fill(-1);
}


void HouseProductionClass::Serialize(SaveStreamClass & stream)
{
	stream.Serialize(FactoryCounts);
	stream.Serialize(Queues);
	stream.Serialize(Choices);
}


void HouseProductionClass::Compute_CRC(CRCEngine & crc) const
{
	for (int count : FactoryCounts) {
		crc(count);
	}
	crc((int)Queues.size());
	for (ProductionQueue const & entry : Queues) {
		crc((int)entry.Type.Kind);
		crc((int)entry.Type.Category);
		if (entry.Structure != NULL) crc(entry.Structure->Fetch_ID());
		if (entry.Factory != NULL) crc(entry.Factory->Fetch_ID());
		crc((int)entry.PlacementDelay);
	}
	for (int id : Choices) {
		crc(id);
	}
}
