#include "Game.h"
#include "RenderManager.h"
#include "InputManager.h"
#include "SceneManager.h"
#include "Gameplay.h"
#include "Test.h"
#include <cassert>

void Game::Init()
{
	RM->Init();

	//Aquí la càrrega de tots els recursos del joc
	RM->LoadTexture("resources/xd.png");

	//Aquí la càrrega de totes les escenes
	assert(SM.AddScene("Gameplay", new Gameplay()));

	assert(SM.InitFirstScene("Gameplay"));

	_isRunning = true;

}

void Game::HandleEvents()
{
	_isRunning = !IM->Listen();
}

void Game::Update()
{
	SM.Update();
}

void Game::Render()
{
	//Renderitzar
	RM->ClearScreen();

	SM.GetCurrentScene()->Render();
	
	RM->RenderScreen();
}

void Game::Release()
{
	//Tancar correctament el joc
	RM->Release();
	SDL_Quit();
}

