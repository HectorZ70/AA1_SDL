#pragma once
#include "Scene.h"
#include "Test.h"
#include "ColorReflex.h"

class Gameplay : public Scene
{
public:
	Gameplay() = default;

	void OnEnter() override
	{
		_objects.push_back(new ColorReflex());
		//_objects.push_back(new Test());
	}

	void OnExit() override { Scene::OnExit(); }
	
	void Update() override { Scene::Update(); }

	void Render() override { Scene::Render(); }
};