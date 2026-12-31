#pragma once
#include "Gameplay.h"
#include "ColorReflex.h"

class ColorReflexGame : public Gameplay {
public:
	void OnEnter() override {
		_objects.push_back(new ColorReflex());
	}
};