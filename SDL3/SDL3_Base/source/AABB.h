#pragma once
#include "Vector2.h"

class AABB
{
private:
	Vector2 _topLeft;
	Vector2 _size;

public:
	AABB() = default;
	AABB(Vector2 topLeft, Vector2 size) : _topLeft(topLeft), _size(size) {}

	Vector2 const GetTopLeft() { return _topLeft; }
	Vector2 const GetSize() { return _size; }
	void SetTopLeft(Vector2 topLeft) { _topLeft = topLeft; }
	void SetSize(Vector2 size) { _size = size; }

	bool CheckOverlappingAABB(const AABB* other);
};