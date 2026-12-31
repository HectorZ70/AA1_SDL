#pragma once
#include "Object.h"
#include "InputManager.h"
#include "RenderManager.h"
#include <SDL3_ttf/SDL_ttf.h>
#include <string>

class ColorReflex : public Object {
private:
	float timeLeft = 20000.f;		//20 segons (en ms)
	float waitTime = 0.f;			//temps que falta per canviar de color
	float reactionTime = 0.f;
	bool colorChanged = false;
	int score = 0;
	Uint64 lastTicks = 0;
	SDL_Color color = { 58, 134, 250, 255 };
	TTF_Font* font = nullptr;

public:
	ColorReflex() {
		TTF_Init();
		font = TTF_OpenFont("resources/fonts/hyperspace.ttf", 64.f);
		if (font == nullptr)
			SDL_Log("No s'ha pogut carregar la font: %s", SDL_GetError());

		NewWait();
		lastTicks = SDL_GetTicks();
	}

	~ColorReflex() {
		TTF_CloseFont(font);
		TTF_Quit();
	}

	void Update() override
	{
		Uint64 now = SDL_GetTicks();
		float dt = static_cast<float>(now - lastTicks);
		lastTicks = now;

		if (timeLeft <= 0.f)	//Joc acabat
			return;

		Timer(dt);
		HandleInput();
		ChangeColor(dt);
	}

	//El temporitzador només corre quan el color ha canviat
	void Timer(float dt) {
		if (!colorChanged)
			return;

		reactionTime += dt;
		timeLeft -= dt;

		if (timeLeft < 0.f)
			timeLeft = 0.f;
	}

	void HandleInput() {
		if (timeLeft <= 0.f || !IM->GetEvent(SDLK_SPACE, DOWN))
			return;

		if (!colorChanged) {
			score -= 1;				//S'ha avançat
			return;
		}

		if (reactionTime <= 1000.f)
			score += 3;
		else if (reactionTime <= 2000.f)
			score += 2;
		else
			score += 1;

		colorChanged = false;		//Pausa el temporitzador
		NewWait();
	}

	void ChangeColor(float dt) {
		if (colorChanged || timeLeft <= 0.f)
			return;

		waitTime -= dt;

		if (waitTime <= 0.f) {
			color = RandomColor();
			colorChanged = true;
			reactionTime = 0.f;
		}
	}

	void NewWait() {
		waitTime = 1000.f + SDL_rand(4001);		//Entre 1 i 5 segons
	}

	//Ni massa clar (el text és blanc), ni massa fosc, ni igual a l'anterior
	SDL_Color RandomColor() {
		SDL_Color c;
		int brightness, difference;

		do {
			c = { (Uint8)SDL_rand(256), (Uint8)SDL_rand(256), (Uint8)SDL_rand(256), 255 };
			brightness = (c.r + c.g + c.b) / 3;
			difference = SDL_abs(c.r - color.r) + SDL_abs(c.g - color.g) + SDL_abs(c.b - color.b);
		} while (brightness < 40 || brightness > 160 || difference < 150);

		return c;
	}

	void Render() override
	{
		SDL_SetRenderDrawColor(RM->GetRenderer(), color.r, color.g, color.b, 255);
		SDL_RenderClear(RM->GetRenderer());

		float height = static_cast<float>(RM->WINDOW_HEIGHT);
		std::string message = colorChanged ? "Touch" : "Wait..";

		if (timeLeft <= 0.f)
			message = "Fin";

		DrawText(std::to_string(score), height * 0.15f);
		DrawText(message, height * 0.5f);
		DrawText(std::to_string((int)SDL_ceilf(timeLeft / 1000.f)) + " s", height * 0.85f);
	}

	//Dibuixa text blanc centrat horitzontalment
	void DrawText(const std::string& text, float y) {
		if (font == nullptr)
			return;

		SDL_Surface* surface = TTF_RenderText_Blended(font, text.c_str(), 0, SDL_Color{ 255, 255, 255, 255 });
		if (surface == nullptr)
			return;

		SDL_Texture* texture = SDL_CreateTextureFromSurface(RM->GetRenderer(), surface);
		SDL_FRect rect = { (RM->WINDOW_WIDTH - surface->w) / 2.f, y - surface->h / 2.f,
			(float)surface->w, (float)surface->h };
		SDL_RenderTexture(RM->GetRenderer(), texture, nullptr, &rect);

		SDL_DestroyTexture(texture);
		SDL_DestroySurface(surface);
	}
};