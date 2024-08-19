#pragma once

class SRTScene : public Scene
{
private:
	MatrixBuffer* view;
	MatrixBuffer* projection;

	NewTriangle* basicTriangle;
	NewTriangle* rotateTriangle;
	NewTriangle* scaleTriangle;
	NewTriangle* moveTriangle;
	NewTriangle* spinTriangle;
	NewTriangle* bumpTriangle;
	NewTriangle* twinkleTriangle;
public:
	SRTScene();
	~SRTScene();

	void Update() override;
	void Render() override;
};