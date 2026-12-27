#pragma once
#include "ImageObject.h"
#include "RenderManager.h"
#include "InputManager.h"

class TestPlayer : public ImageObject
{
public:
	TestPlayer()
		: ImageObject("resources/xd.png", Vector2(0.0f, 0.0f), Vector2(269.f, 270.f))
	{
		Vector2 randomPosition = Vector2(rand() % RM->WINDOW_WIDTH, rand() % RM->WINDOW_HEIGHT);
		_transform->position = randomPosition;
		_transform->rotation = 0.f;
		_transform->scale = Vector2(1.f, 1.f);
		_physics->Init(_transform, b2_dynamicBody);
	}

	void Update() override
	{
		//Per parar el moviment quan volguem
		if (IM->GetEvent(SDLK_W, UP) || IM->GetEvent(SDLK_A, UP) || IM->GetEvent(SDLK_S, UP) || IM->GetEvent(SDLK_D, UP))
			_physics->SetVelocity(b2Vec2());

		else if (IM->GetEvent(SDLK_W, DOWN))
			_physics->ApplyLinearImpulse(b2Vec2(0.f, -60000.f));
		else if (IM->GetEvent(SDLK_A, DOWN))
			_physics->ApplyLinearImpulse(b2Vec2(-60000.f, 0.f));
		else if (IM->GetEvent(SDLK_S, DOWN))
			_physics->ApplyLinearImpulse(b2Vec2(0.f, 60000.f));
		else if (IM->GetEvent(SDLK_D, DOWN))
			_physics->ApplyLinearImpulse(b2Vec2(60000.f, 0.f));

		else if (IM->GetEvent(SDLK_R, UP) || IM->GetEvent(SDLK_T, UP))
			_physics->SetAngularVelocity(0.0f);
		else if (IM->GetEvent(SDLK_R, DOWN))
			_physics->ApplyAngularImpulse(600000.f);
		else if (IM->GetEvent(SDLK_T, DOWN))
			_physics->ApplyAngularImpulse(-600000.f);

		Object::Update();
	}
};