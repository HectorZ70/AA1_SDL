#pragma once
#include "AnimatedImageObject.h"

class TestAnimObject : public AnimatedImageObject
{
public:
	TestAnimObject()
		: AnimatedImageObject("resources/link_w1020_h107_f10.png", Vector2(0.f, 0.f), Vector2(1020.f, 107.f),
			10, 10, 102.f, 107.f, true)
	{
		//Posició random en tota la finestra
		Vector2 randomPosition = Vector2(rand() % RM->WINDOW_WIDTH, rand() % RM->WINDOW_HEIGHT);

		_transform->position = randomPosition;
		_transform->scale = Vector2(1.5f, 1.5f);
		_transform->rotation = 0.f;

		_physics->Init(_transform, b2_dynamicBody);
	}

	void Update() override
	{
		Object::Update();
	}
};