#include "framework.h"

//Device* Device::instance = nullptr;

MouseManager* MouseManager::instance = nullptr;

MouseManager::MouseManager()
{
	mouse_pos = Float2(0.0f, 0.0f);
}

MouseManager::~MouseManager()
{
}

void MouseManager::SetMousePos(Float2 pos)
{
	mouse_pos = pos;
}

void MouseManager::SetMousePos(float x, float y)
{
	mouse_pos = Float2(x, y);
}

Float2 MouseManager::GetMousePos()
{
	return mouse_pos;
}
