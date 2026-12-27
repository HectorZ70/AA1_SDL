#pragma once
#include <box2d/box2d.h>
#include "Transform.h"
#include "PhysicsManager.h"
#include "AABB.h"

class RigidBody
{
private:
	Transform* _transform;

	b2BodyId _bodyId;
	b2ShapeId _shapeId;

	AABB* _collider;
	
	//Variables de col·lions

	void CreateBodyAndShape(b2BodyType bodyType);
	void InitVelocity();
	void UpdateCollider();

public:
	RigidBody() = default;
	~RigidBody();

	void Init(Transform* transform, b2BodyType bodyType);
	void Update();

	b2BodyId GetBodyId() { return _bodyId; }

	//Desplaçament - lineal
	void AddForce(b2Vec2 force);												//Moviment gradual
	void AddForceToLocalPoint(b2Vec2 force, b2Vec2 localPoint);

	void ApplyLinearImpulse(b2Vec2 impulse);									//Moviment immediat
	void ApplyLinearImpulseToLocalPoint(b2Vec2 impulse, b2Vec2 localPoint);

	void SetVelocity(b2Vec2 velocity);
	b2Vec2 const GetVelocity();

	//Rotació - angular
	void AlignToAngle(float angleDegrees);										//Alinear rotació instantàniament a un angle
	void IncrementAngle(float incrementDegrees);								//Incrementar rotació

	void ApplyTorque(float torque);												//Rotació gradual
	void ApplyAngularImpulse(float impulse);									//Rotació immediata

	void SetAngularVelocity(float velocity);


	//Comprovars col·lisions
	bool CheckCollisionWithObject(const RigidBody* other);
	bool CheckCollisionWithPoint(b2Pos point);

};