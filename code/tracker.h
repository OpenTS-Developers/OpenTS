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

class AbstractClass;
template<class T> class DynamicVectorClass;

void Detach_This_From_All(AbstractClass const * target, bool all = true);
void Process_Deferred_Deletion(void);

extern DynamicVectorClass<AbstractClass *> ObjectPtrTracker;
extern DynamicVectorClass<AbstractClass *> AbstractTypePtrTracker;
extern DynamicVectorClass<AbstractClass *> TagPtrTracker;
extern DynamicVectorClass<AbstractClass *> TriggerPtrTracker;
extern DynamicVectorClass<AbstractClass *> AnimPtrTracker;
extern DynamicVectorClass<AbstractClass *> FactoryPtrTracker;
extern DynamicVectorClass<AbstractClass *> EventActionPtrTracker;
extern DynamicVectorClass<AbstractClass *> WaypointPathPtrTracker;
extern DynamicVectorClass<AbstractClass *> TeamPtrTracker;
extern DynamicVectorClass<AbstractClass *> HousePtrTracker;

extern DynamicVectorClass<AbstractClass *> ObjectsToDelete;
