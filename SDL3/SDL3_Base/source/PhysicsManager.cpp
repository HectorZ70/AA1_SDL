#include "PhysicsManager.h"

void PhysicsManager::Init()
{
	b2WorldDef worldDef = b2DefaultWorldDef();
	//worldDef.gravity = b2Vec2{ 0.0f, 0.5f };		//A partir de <= 0.1, la gravetat NO funciona
	worldDef.gravity = b2Vec2{ 0.0f, 0.0f };		//A partir de <= 0.1, la gravetat NO funciona
	_worldId = b2CreateWorld(&worldDef);
}

void PhysicsManager::UpdateStep()
{
	b2World_Step(_worldId, _timeStep, _subStepCount);
}

void PhysicsManager::Release()
{
	b2DestroyWorld(_worldId);
}
