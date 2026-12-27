#pragma once
#include "Object.h"
#include "TextRenderer.h"

class TextObject : public Object
{
public:
	TextObject(std::string text) : Object()
	{
		//PROVA - ELIMINAR DESPRÉS
		_transform->position = { 100.f, 100.f };
		_transform->scale = { 2.f, 2.f };

		_renderer = new TextRenderer(_transform, text);
		_renderer->SetColor({ 0, 0, 0, 0xFF });
		_physics->Init(_transform, b2_staticBody);
	}

	void SetText(std::string text)
	{
		dynamic_cast<TextRenderer*>(_renderer)->SetText(text);
	}
};