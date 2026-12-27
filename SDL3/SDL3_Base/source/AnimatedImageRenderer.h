#pragma once
#include "ImageRenderer.h"
//#include "TimeManager.h"		//TODO 

#define FRAME_TIME 0.02f		//50FPS

class AnimatedImageRenderer : public ImageRenderer
{
private:
	int _numFrames;
	int _numColumns;
	int _currentFrame;
	float _frameWidth, _frameHeight;

	bool _looping;
	float _currentFrameTime;

public:
	AnimatedImageRenderer(Transform* transform, std::string resourcePath, Vector2 sourceOffset, Vector2 sourceSize,
		int numFrames, int numColumns, float frameWidth, float frameHeight, bool looping)
		: ImageRenderer(transform, resourcePath, sourceOffset, sourceSize),
		_numFrames(numFrames), _numColumns(numColumns), _frameWidth(frameWidth), _frameHeight(frameHeight),
		_looping(looping), _currentFrameTime(0.0f), _currentFrame(0)
	{
		//Mida d'un únic frame
		_sourceRect = SDL_FRect
		{
			sourceOffset.x,
			sourceOffset.y,
			frameWidth,
			frameHeight
		};
	}

	virtual void Update(float dt) override
	{
		//1) Actualitzar destination rect -> on de la finestra vull pintar
		_destinationRect.x = _transform->position.x;
		_destinationRect.y = _transform->position.y;

		_destinationRect.w = _sourceRect.w * _transform->scale.x;
		_destinationRect.h = _sourceRect.h * _transform->scale.y;

		//2) Incrementar el temps transcorregut des de l'inici del frame
		_currentFrameTime += dt;

		//3) Si escau, passar al següent frame
		if (_currentFrameTime >= FRAME_TIME)
		{
			//3.1) Passem al següent frame amb normalitat
			_currentFrame++;
			_currentFrameTime = 0;

			//3.2) L'anterior era l'últim frame
			if (_currentFrame >= _numFrames)
			{
				//a) Looping -> Reiniciar el cicle
				if (_looping)
				{
					_currentFrame = 0;
				}
				//b) !Looping -> Quedar-se quiet a l'últim frame
				else
				{
					_currentFrame = _numFrames - 1;
				}
			}
		}
	
		//4) Calcular la "cel·la" en la spritesheet del frame actual
		int currentColumn = _currentFrame % _numColumns;
		int currentRow = _currentFrame / _numColumns;

		//5) Actualitzar source rect -> quina part de la imatge font vull agafar
		_sourceRect.x = currentColumn * _frameWidth;
		_sourceRect.y = currentRow * _frameHeight;
	}

	virtual void Render() override
	{
		SDL_RenderTextureRotated
		(
			RM->GetRenderer(),
			RM->GetTexture(_resourcePath),
			&_sourceRect,
			&_destinationRect,
			_transform->rotation,
			NULL,
			SDL_FLIP_NONE
		);
	}
};