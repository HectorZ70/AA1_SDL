#include "InputManager.h"

bool InputManager::Listen()
{
	//1) Actualitzar les tecles del frame anterior -> de forma determinista segons estats
	for (std::unordered_map<Sint32, KeyState>::iterator it = _keyReference.begin();
		it != _keyReference.end();
		it++)
	{
		//a) Si en el frame anterior just s'ha apretat la tecla...
		if (it->second == DOWN)
		{
			//...ara estarà sent aguantada
			it->second = HOLD;
		}
		//b) Si en el frame anterior just s'ha deixat de prémer la tecla...
		else if(it->second == UP)
		{
			//...ara estarà lliure
			it->second = RELEASED;
		}
	}

	//2) Obtenir la posició del ratolí
	SDL_GetMouseState(&_mouseX, &_mouseY);

	//3) Escoltar events -> hi ha nou input?
	SDL_Event event;

	while (SDL_PollEvent(&event))
	{
		//a) Tancar el programa amb la creueta
		if (event.type == SDL_EVENT_QUIT)
		{
			return true;
		}

		//b) Fer clic al ratolí
		else if (event.type == SDL_EVENT_MOUSE_BUTTON_DOWN)
		{
			if (event.button.button == SDL_BUTTON_LEFT)
			{
				_leftClick = true;
			}
		}

		//c) Deixar de fer clic al ratolí
		else if (event.type == SDL_EVENT_MOUSE_BUTTON_UP)
		{
			if (event.button.button == SDL_BUTTON_LEFT)
			{
				_leftClick = false;
			}
		}

		//d) Prémer una tecla -> Si s'ha *començat a prémer* una tecla...
		else if (event.type == SDL_EVENT_KEY_DOWN)
		{
			//...i no s'està aguantant ja la tecla
			if (_keyReference[event.key.key] != HOLD)
				_keyReference[event.key.key] = DOWN;
		}
		
		//e) Si s'ha deixat de prémer una tecla
		else if (event.type == SDL_EVENT_KEY_UP)
		{
			_keyReference[event.key.key] = UP;
		}
	}

	//Retornar false per seguir amb l'execució del programa
	return false;
}

bool InputManager::GetEvent(Sint32 input, KeyState inputValue)
{
	return _keyReference[input] == inputValue;
}
