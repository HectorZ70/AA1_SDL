#include "RigidBody.h"

void RigidBody::CreateBodyAndShape(b2BodyType bodyType)
{
	//1. Crear una definició
	b2BodyDef bodyDef = b2DefaultBodyDef();
	bodyDef.type = bodyType;
	bodyDef.position = b2Pos{ _transform->position.x, _transform->position.y };
	bodyDef.rotation = b2MakeRot(PM->ToRadians(_transform->rotation));

	//2. Crear l'id
	_bodyId = b2CreateBody(PM->GetWorld(), &bodyDef);

	//3. Crear AABB de Box2D
	b2Polygon bodyBox = b2MakeBox(_transform->size.x / 2, _transform->size.y / 2);

	b2ShapeDef bodyShapeDef = b2DefaultShapeDef();
	bodyShapeDef.density = 1.0f;

	_shapeId = b2CreatePolygonShape(_bodyId, &bodyShapeDef, &bodyBox);
}

void RigidBody::InitVelocity()
{
	b2Body_SetLinearVelocity(_bodyId, b2Vec2());
	b2Body_SetAngularVelocity(_bodyId, 0.0f);
}

void RigidBody::UpdateCollider()
{
	Vector2 offset = (Vector2(-_transform->size.x, -_transform->size.y) / 2.0f) * _transform->scale;
	_collider->SetTopLeft(_transform->position + offset);
	_collider->SetSize(_transform->size * _transform->scale);
}

RigidBody::~RigidBody()
{
	delete _collider;
	_collider = nullptr;
	b2DestroyBody(_bodyId);
}

void RigidBody::Init(Transform* transform, b2BodyType bodyType)
{
	_transform = transform;
	CreateBodyAndShape(bodyType);
	InitVelocity();
	_collider = new AABB();
	UpdateCollider();
}

void RigidBody::Update()
{
	_transform->position.x = b2Body_GetTransform(_bodyId).p.x;
	_transform->position.y = b2Body_GetTransform(_bodyId).p.y;
	_transform->rotation = PM->ToDegrees(b2Rot_GetAngle(b2Body_GetTransform(_bodyId).q));
	UpdateCollider();
}

void RigidBody::AddForce(b2Vec2 force)
{
	b2Body_ApplyForceToCenter(_bodyId, force, true);
}

void RigidBody::AddForceToLocalPoint(b2Vec2 force, b2Vec2 localPoint)
{
	b2Body_ApplyForce(_bodyId, force, localPoint, true);
}

void RigidBody::ApplyLinearImpulse(b2Vec2 impulse)
{
	b2Body_ApplyLinearImpulseToCenter(_bodyId, impulse, true);
}

void RigidBody::ApplyLinearImpulseToLocalPoint(b2Vec2 impulse, b2Vec2 localPoint)
{
	b2Body_ApplyLinearImpulse(_bodyId, impulse, localPoint, true);
}

void RigidBody::SetVelocity(b2Vec2 velocity)
{
	b2Body_SetLinearVelocity(_bodyId, velocity);
}

b2Vec2 const RigidBody::GetVelocity()
{
	return b2Body_GetLinearVelocity(_bodyId);
}

void RigidBody::AlignToAngle(float angleDegrees)
{
	b2Body_SetTransform(
		_bodyId,
		b2Vec2(_transform->position.x, _transform->position.y),
		b2MakeRot(PM->ToRadians(angleDegrees))
	);

	b2Body_SetAngularVelocity(_bodyId, 0.0f);
}

void RigidBody::IncrementAngle(float incrementDegrees)
{
	float newAngleDegrees = PM->ToDegrees(b2Rot_GetAngle(b2Body_GetRotation(_bodyId))) + incrementDegrees;

	AlignToAngle(newAngleDegrees);
}

void RigidBody::ApplyTorque(float torque)
{
	b2Body_ApplyTorque(_bodyId, torque, true);
}

void RigidBody::ApplyAngularImpulse(float impulse)
{
	b2Body_ApplyAngularImpulse(_bodyId, impulse, true);
}

void RigidBody::SetAngularVelocity(float velocity)
{
	b2Body_SetAngularVelocity(_bodyId, velocity);
}

bool RigidBody::CheckCollisionWithObject(const RigidBody* other)
{
	return _collider->CheckOverlappingAABB(other->_collider);
}

bool RigidBody::CheckCollisionWithPoint(b2Pos point)
{
	return b2Shape_TestPoint(_shapeId, point);
}
