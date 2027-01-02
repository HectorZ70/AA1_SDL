#pragma once
#include "Object.h"
#include "InputManager.h"
#include "RenderManager.h"
//#include <SDL3_ttf/SDL_ttf.h>		//TEXT
#include <iostream>
#include <string>
#include <vector>

class KnifeThrow : public Object {
private:
	static constexpr int KNIVES_PER_ROUND = 8;
	static constexpr int MAX_ROUNDS = 0;
	static constexpr int APPLE_BONUS = 2;

	static constexpr float BASE_SPEED = 1.5f;
	static constexpr float SPEED_STEP = 0.3f;
	static constexpr float ACCELERATION = 3.f;

	static constexpr float TRUNK_RADIUS = 130.f;
	static constexpr float KNIFE_W = 24.f;
	static constexpr float KNIFE_H = 110.f;
	static constexpr float KNIFE_DEPTH = 25.f;
	static constexpr float KNIFE_ANGLE = 12.f;
	static constexpr float APPLE_ANGLE = 14.f;
	static constexpr float APPLE_SIZE = 36.f;
	static constexpr float THROW_SPEED = 2000.f;

	enum class State { Ready, Flying, Bouncing, RoundEnd, GameOver };
	State state = State::Ready;

	std::vector<float> knives;
	bool hasApple = false;
	float appleAngle = 0.f;

	int round = 0;
	int knivesLeft = 0;
	int score = 0;

	float trunkAngle = 0.f;
	float speed = 0.f;
	float direction = 1.f;
	float changeTimer = 0.f;
	float roundEndTimer = 0.f;

	float knifeX = 0.f, knifeY = 0.f;
	float knifeRotation = 0.f;

	bool previousClick = false;
	Uint64 lastTicks = 0;
	//TTF_Font* font = nullptr;		//TEXT

public:
	KnifeThrow() {
		LoadIfExists("resources/tronco.jpg");
		LoadIfExists("resources/cuchillo.jpg");
		LoadIfExists("resources/manzana.jpg");

		/* TEXT
		TTF_Init();
		font = TTF_OpenFont("resources/fonts/hyperspace.ttf", 48.f);
		*/

		previousClick = IM->GetLeftClick();
		NewRound();
		lastTicks = SDL_GetTicksNS();
	}

	/* TEXT
	~KnifeThrow() {
		TTF_CloseFont(font);
		TTF_Quit();
	}
	*/

	void Update() override
	{
		Uint64 now = SDL_GetTicksNS();
		float dt = SDL_min((now - lastTicks) / 1000000000.f, 0.05f);
		lastTicks = now;

		bool click = IM->GetLeftClick();
		bool newClick = click && !previousClick;
		previousClick = click;

		if (state != State::GameOver)
			RotateTrunk(dt);

		if (state == State::Ready && newClick)
			ThrowKnife();
		else if (state == State::Flying)
			MoveKnife(dt);
		else if (state == State::Bouncing)
			Bounce(dt);
		else if (state == State::RoundEnd) {
			roundEndTimer -= dt;
			if (roundEndTimer <= 0.f)
				NewRound();
		}
	}

	void NewRound() {
		round++;
		knivesLeft = KNIVES_PER_ROUND;
		knives.clear();

		int initialKnives = 4;
		if (round <= 2) initialKnives = 1;
		else if (round <= 5) initialKnives = 2;
		else if (round <= 8) initialKnives = 3;

		while ((int)knives.size() < initialKnives) {
			float angle = SDL_randf() * 360.f;
			if (IsFree(angle, KNIFE_ANGLE * 2.f))
				knives.push_back(angle);
		}

		hasApple = SDL_rand(2) == 0;
		if (hasApple) {
			do {
				appleAngle = SDL_randf() * 360.f;
			} while (!IsFree(appleAngle, KNIFE_ANGLE + APPLE_ANGLE));
		}

		direction = 1.f;
		speed = RoundSpeed();
		changeTimer = RandomChangeTime();
		ResetKnife();
		state = State::Ready;
		PrintStatus("Nova ronda");
	}

	void RotateTrunk(float dt) {
		if (round >= 6) {
			changeTimer -= dt;
			if (changeTimer <= 0.f) {
				direction = -direction;
				changeTimer = RandomChangeTime();
			}
		}

		float target = direction * RoundSpeed();
		if (speed < target)
			speed = SDL_min(speed + ACCELERATION * dt, target);
		else
			speed = SDL_max(speed - ACCELERATION * dt, target);

		trunkAngle = Normalize(trunkAngle + speed * (180.f / SDL_PI_F) * dt);
	}

	void ThrowKnife() {
		knivesLeft--;
		state = State::Flying;
	}

	void MoveKnife(float dt) {
		knifeY -= THROW_SPEED * dt;

		float hitY = TrunkY() + TRUNK_RADIUS - KNIFE_DEPTH + KNIFE_H / 2.f;
		if (knifeY <= hitY) {
			knifeY = hitY;
			Impact();
		}
	}

	void Impact() {
		float angle = Normalize(90.f - trunkAngle);

		if (!IsFree(angle, KNIFE_ANGLE)) {
			state = State::Bouncing;
			PrintStatus("Has tocat un ganivet");
			return;
		}

		knives.push_back(angle);
		score += 1;

		if (hasApple && Distance(angle, appleAngle) < APPLE_ANGLE) {
			score += APPLE_BONUS;
			hasApple = false;
			PrintStatus("Poma!");
		}
		else
			PrintStatus("Clavat");

		if (knivesLeft > 0) {
			ResetKnife();
			state = State::Ready;
		}
		else if (MAX_ROUNDS > 0 && round >= MAX_ROUNDS) {
			state = State::GameOver;
			PrintStatus("Has guanyat!");
		}
		else {
			state = State::RoundEnd;
			roundEndTimer = 1.f;
		}
	}

	void Bounce(float dt) {
		knifeY += 900.f * dt;
		knifeX += 350.f * dt;
		knifeRotation += 900.f * dt;

		if (knifeY > RM->WINDOW_HEIGHT + KNIFE_H) {
			state = State::GameOver;
			PrintStatus("Fi de la partida");
		}
	}

	void ResetKnife() {
		knifeX = RM->WINDOW_WIDTH / 2.f;
		knifeY = RM->WINDOW_HEIGHT * 0.8f;
		knifeRotation = 0.f;
	}

	void Render() override
	{
		SDL_Renderer* renderer = RM->GetRenderer();
		SDL_SetRenderDrawColor(renderer, 30, 60, 40, 255);
		SDL_RenderClear(renderer);

		for (float local : knives) {
			float world = local + trunkAngle;
			float distance = TRUNK_RADIUS - KNIFE_DEPTH + KNIFE_H / 2.f;
			DrawKnife(TrunkX() + Cos(world) * distance, TrunkY() + Sin(world) * distance, world - 90.f);
		}

		DrawTrunk();

		if (hasApple) {
			float world = appleAngle + trunkAngle;
			float distance = TRUNK_RADIUS + APPLE_SIZE / 2.f;
			DrawApple(TrunkX() + Cos(world) * distance, TrunkY() + Sin(world) * distance, world + 90.f);
		}

		if (state == State::Ready || state == State::Flying || state == State::Bouncing)
			DrawKnife(knifeX, knifeY, knifeRotation);

		for (int i = 0; i < knivesLeft; i++)
			DrawKnife(30.f, RM->WINDOW_HEIGHT - 70.f - i * 40.f, 90.f);

		/* TEXT
		DrawText(std::to_string(score), 80.f);
		DrawText("Ronda " + std::to_string(round), RM->WINDOW_HEIGHT - 40.f);
		if (state == State::GameOver)
			DrawText("Fi", RM->WINDOW_HEIGHT * 0.6f);
		*/
	}

	/* TEXT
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
	*/

private:
	//PROVISIONAL: text per consola
	void PrintStatus(const std::string& message) {
		std::cout << message << " | Ronda: " << round << " | Puntuacio: " << score
			<< " | Ganivets: " << knivesLeft << std::endl;
	}

	void LoadIfExists(const char* path) {
		if (SDL_GetPathInfo(path, nullptr))
			RM->LoadTexture(path);
		else
			std::cout << "No trobo: " << path << std::endl;	//PROVISIONAL
	}

	float TrunkX() const { return RM->WINDOW_WIDTH / 2.f; }
	float TrunkY() const { return RM->WINDOW_HEIGHT * 0.35f; }
	float RoundSpeed() const { return BASE_SPEED + SPEED_STEP * (round - 1); }
	static float RandomChangeTime() { return 2.f + SDL_randf() * 2.f; }

	static float Cos(float degrees) { return SDL_cosf(degrees * SDL_PI_F / 180.f); }
	static float Sin(float degrees) { return SDL_sinf(degrees * SDL_PI_F / 180.f); }

	static float Normalize(float degrees) {
		float result = SDL_fmodf(degrees, 360.f);
		return result < 0.f ? result + 360.f : result;
	}

	static float Distance(float a, float b) {
		float difference = Normalize(a - b);
		return SDL_min(difference, 360.f - difference);
	}

	bool IsFree(float angle, float margin) const {
		for (float knife : knives)
			if (Distance(angle, knife) < margin)
				return false;
		return true;
	}

	void DrawTexture(const char* path, float x, float y, float w, float h, float rotation) {
		SDL_Texture* texture = RM->GetTexture(path);
		if (texture == nullptr)
			return;

		SDL_FRect rect = { x - w / 2.f, y - h / 2.f, w, h };
		SDL_RenderTextureRotated(RM->GetRenderer(), texture, nullptr, &rect, rotation, nullptr, SDL_FLIP_NONE);
	}

	void DrawKnife(float x, float y, float rotation) {
		DrawTexture("resources/cuchillo.jpg", x, y, KNIFE_W, KNIFE_H, rotation);
	}

	void DrawTrunk() {
		DrawTexture("resources/tronco.jpg", TrunkX(), TrunkY(), TRUNK_RADIUS * 2.f, TRUNK_RADIUS * 2.f, trunkAngle);
	}

	void DrawApple(float x, float y, float rotation) {
		DrawTexture("resources/manzana.jpg", x, y, APPLE_SIZE, APPLE_SIZE, rotation);
	}
};