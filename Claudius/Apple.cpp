#pragma once

#include <iostream>
#include "Apple.h"
#include "RenderManager.h"

//Constructor.
Apple::Apple()
{

}

void Apple::Initialize()
{
	pos = GetStartPos();
}

void Apple::Render(RenderManager& renderManager)
{
	renderManager.Render(pos, GetColor());
}


