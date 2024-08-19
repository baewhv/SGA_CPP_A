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
	RectUV* image;
public:
	SRTScene();
	~SRTScene();

	void Update() override;
	void Render() override;
};