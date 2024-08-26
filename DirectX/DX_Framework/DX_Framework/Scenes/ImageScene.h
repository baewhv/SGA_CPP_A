#pragma once

class ImageScene : public Scene
{
private:
	NewUV* image;
	ID3D11ShaderResourceView* srv;
	NewTriangle* basicTriangle;

public:
	ImageScene();
	~ImageScene();

	void Update() override;
	void Render() override;

};