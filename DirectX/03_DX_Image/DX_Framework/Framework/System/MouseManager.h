#pragma once

class MouseManager
{
private:
	static MouseManager* instance;
	Float2 mouse_pos;
	MouseManager();
	~MouseManager();

public:
	static MouseManager* Get()
	{
		if (instance == nullptr)
			instance = new MouseManager();

		return instance;
	}
	static void Delete() { delete instance; }

	void SetMousePos(Float2 pos);
	void SetMousePos(float x, float y);

	Float2 GetMousePos();

};