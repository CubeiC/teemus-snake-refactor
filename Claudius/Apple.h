#pragma once

#include "KeyCode.h"
#include "Rectangle.h"
#include "Color.h"
#include "Transform.h"
#include "Vector2.h"

struct RenderManager;

struct Apple
{
	Apple();
	void Render(RenderManager& renderManager);
	void Initialize();

	Vector2 pos{};

	bool new_apple = false;

private:
	const Color COLOR = { static_cast<unsigned char>(255.f),
		static_cast<unsigned char>(0.f),
		static_cast<unsigned char>(0.f),
		static_cast<unsigned char>(0.f) };
	const Vector2 START_POS = { 100.f, 100.f };

public:
	Color GetColor() { return COLOR; }
	Vector2 GetStartPos() { return START_POS; }
};