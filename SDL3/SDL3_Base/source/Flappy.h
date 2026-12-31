#pragma once 
#include "InputManager.h"
#include "ImageObject.h"
#include "RenderManager.h"
#include <iostream>

class Flappy : public ImageObject {
private:
	float grav = 0.125f;
	float mass = 1.f;
	float force = 25.f;
public:
	Flappy() :
		ImageObject("resources/xd.png", Vector2(0.f, 0.f), Vector2(306.f, 562.f)) {
		Vector2 pos = Vector2(RM->WINDOW_WIDTH / 2.0f, RM->WINDOW_HEIGHT / 2.0f);
		_transform->position = pos;
		_transform->scale = Vector2(0.5f, 0.5f);
		_transform->rotation = 0.f;

		std::cout << pos.x << " " << pos.y;
	}

	void Update() override 
	{
		Gravity();
		HandleInput();
		Object::Update();
	}

	void Gravity() {
		_transform->position.y += mass * grav;
	}

	void HandleInput() {
		if (IM->GetEvent(SDLK_SPACE, DOWN)) {
			_transform->position.x += mass * force;
			_transform->position.y -= mass * force;
		}
	}
};