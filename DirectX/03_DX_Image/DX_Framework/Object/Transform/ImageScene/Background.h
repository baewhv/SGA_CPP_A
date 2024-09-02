#pragma once

class Background : public Transform
{
private:
	NewUV* BG[2];

public:
	Background(wstring file_loc, 
		Vector2 pos = Vector2(0,0), Vector2 size = Vector2(1,1),
		Vector2 Scale = Vector2(1,1), float angle = 0.0f);
	~Background();

	void Update();
	void Render();
};