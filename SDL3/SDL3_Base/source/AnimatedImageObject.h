#pragma once
#include "Object.h"
#include "AnimatedImageRenderer.h"

class AnimatedImageObject : public Object
{
public:
	AnimatedImageObject(std::string sourcePath, Vector2 sourceOffset, Vector2 sourceSize,
		int numFrames, int numColumns, float frameWidth, float frameHeight, bool looping)
		: Object()
	{
		_renderer = new AnimatedImageRenderer(_transform, sourcePath, sourceOffset, sourceSize,
			numFrames, numColumns, frameWidth, frameHeight, looping);
	}

	virtual void Update() override { }
};