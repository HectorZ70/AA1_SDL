#pragma once
#include "ImageObject.h"
#include "RenderManager.h"
#include "InputManager.h"

class Test : public ImageObject
{
public:
	Test()
		: ImageObject("resources/xd.png", Vector2(0.f, 0.f), Vector2(306.f, 562.f))
	{
		//Posició random en tota la finestra
		Vector2 randomPosition = Vector2(rand() % RM->WINDOW_WIDTH, rand() % RM->WINDOW_HEIGHT);
		_transform->position = randomPosition;
		_transform->scale = Vector2(0.5f, 0.5f);
		_transform->rotation = 30.f;
	}

	void Update() override
	{
		if (IM->GetEvent(SDLK_K, HOLD))
			_transform->position.y += 0.05f;

		Object::Update();
	}
};