#pragma once
#include <box2d/box2d.h>

#define PM PhysicsManager::GetInstance()

class PhysicsManager
{
public:
	static PhysicsManager* GetInstance()
	{
		static PhysicsManager instance;
		return &instance;
	}

	void Init();
	void UpdateStep();
	void Release();

	b2WorldId GetWorld() { return _worldId; }
	void SetGravity(b2Vec2 gravity) { b2World_SetGravity(_worldId, gravity); }

	float ToRadians(float degrees) { return degrees * (B2_PI / 180.f); }
	float ToDegrees(float radians) { return radians * (180.f / B2_PI); }

private:
	PhysicsManager() = default;
	PhysicsManager(PhysicsManager&) = delete;
	PhysicsManager& operator=(const PhysicsManager&) = delete;
	~PhysicsManager() { }

	b2WorldId _worldId;
	float _timeStep = 1.0f / 60.0f;	//60 FPS
	int _subStepCount = 4;
};