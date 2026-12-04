#pragma once

#include <vector>
#include "Vector2.h"
#include "Color.h"

struct Transform;
struct Rectangle;
struct Color;

struct RenderManager
{
	struct RectEntry
	{
		Vector2 pos{};
		Color col{};
	};

	std::vector<RectEntry> rectEntries;

	void Render(const Vector2& pos, const Color& color)
	{
		rectEntries.push_back({ pos, color });
	}

	void Clear()
	{
		rectEntries.clear();
	}
};
