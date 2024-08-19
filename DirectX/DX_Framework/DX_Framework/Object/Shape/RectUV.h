#pragma once
class RectUV : public Shape
{
private:
	D3D11_PRIMITIVE_TOPOLOGY type;

public:
	RectUV(Vector2 size, Vector2 StartUV = Vector2(0, 0), Vector2 EndUV = Vector2(0, 0),
		D3D11_PRIMITIVE_TOPOLOGY type = D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST);
	~RectUV();


	D3D11_PRIMITIVE_TOPOLOGY GetType() { return type; }
	void Render();

};