#pragma once
#include "Object.h"
#include <vector>

class Scene
{
protected:
	std::vector<Object*> _ui;
	std::vector<Object*> _objects;

public:
	Scene() = default;
	virtual void OnEnter() = 0;

	virtual void OnExit()
	{
		//...

		//Destruir TOTS els objectes (de joc i UI)
		for (Object* o : _objects)
			delete o;

		_objects.clear();

		for (Object* o : _ui)
			delete o;

		_ui.clear();
	}

	virtual void Update()
	{
		//1) Destruir
		for (int i = _objects.size() - 1; i >= 0; i--)
		{
			if (_objects[i]->IsPendingDestroy())
			{
				delete _objects[i];
				_objects.erase(_objects.begin() + i);
			}
		}

		for (int i = _ui.size() - 1; i >= 0; i--)
		{
			if (_ui[i]->IsPendingDestroy())
			{
				delete _ui[i];
				_ui.erase(_ui.begin() + i);
			}
		}

		//2) Actualitzar
		for (Object* o : _objects)
			o->Update();

		for (Object* u : _ui)
			u->Update();

		//3) Comprovar col·lisions
			//3.1) Objectes de joc
			//3.2) UI
	}

	virtual void Render()
	{
		for (Object* o : _objects)
			o->Render();

		for (Object* u : _ui)
			u->Render();
	}
};