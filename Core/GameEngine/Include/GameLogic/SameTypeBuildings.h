/*
**	This program is free software: you can redistribute it and/or modify
**	it under the terms of the GNU General Public License as published by
**	the Free Software Foundation, either version 3 of the License, or
**	(at your option) any later version.
*/

// Helpers for commands that apply to every production building of one type.
#pragma once

#include "Common/Player.h"
#include "Common/ThingTemplate.h"
#include "GameLogic/Object.h"

#include <vector>

inline Bool isFinishedProductionBuilding( Object *obj )
{
	return obj != nullptr
		&& obj->isKindOf( KINDOF_STRUCTURE )
		&& obj->getProductionUpdateInterface() != nullptr
		&& !obj->isEffectivelyDead()
		&& !obj->testStatus( OBJECT_STATUS_UNDER_CONSTRUCTION )
		&& !obj->testStatus( OBJECT_STATUS_SOLD );
}

struct SameTypeBuildingSearch
{
	const ThingTemplate *type;
	std::vector<Object *> found;
};

inline void addIfSameTypeBuilding( Object *obj, void *userData )
{
	SameTypeBuildingSearch *search = static_cast<SameTypeBuildingSearch *>( userData );
	if( isFinishedProductionBuilding( obj ) && obj->getTemplate()->isEquivalentTo( search->type ) )
		search->found.push_back( obj );
}

// All finished buildings of the same type as 'building', owned by the same player (itself included).
inline std::vector<Object *> findSameTypeBuildings( Object *building )
{
	SameTypeBuildingSearch search;
	search.type = building->getTemplate();
	building->getControllingPlayer()->iterateObjects( addIfSameTypeBuilding, &search );
	return search.found;
}
