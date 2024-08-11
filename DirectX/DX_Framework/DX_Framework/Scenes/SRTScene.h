#pragma once

class SRTScene : public Scene
{
private:
	MatrixBuffer* view;
	MatrixBuffer* projection;

	NewTriangle* triangle;
public:
	SRTScene();
	~SRTScene();

	void Update();
	void Render();
};