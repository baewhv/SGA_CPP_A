#pragma once
class NewUV : public Transform
{
private:
	RectUV* rectUV;
	ID3D11ShaderResourceView* srv;

public:
	NewUV(wstring file_loc, Vector2 p, Vector2 s, float a, Float2 size, Float2 uvStart, Float2 uvEnd,
		D3D11_PRIMITIVE_TOPOLOGY type = D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST);
	NewUV(wstring file_loc, Vector2 p, Vector2 s, float a, RectUV* uv,
		D3D11_PRIMITIVE_TOPOLOGY type = D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST);
	~NewUV();

	//image = new RectUV(Vector2(300, 300), Vector2(-1.0f, -1.0f), Vector2(0.7f, 0.7f));

	void Update(Matrix* parent = NULL);
	void Render();

	void SetColor(Float4 colour)
	{
		rectUV->SetColor(colour);
	}
};