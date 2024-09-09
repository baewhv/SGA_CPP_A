#pragma once
class Program
{
private:
	Scene* scene;
	// <- Scene이 어떤 자료형인지 자체를 인지하지 못해서 발생하는 에러
	// 만약 미리 컴파일된 헤더 쪽에서 include하는 순서가 잘못된다면 발생

	MatrixBuffer* view;
	MatrixBuffer* projection;

	void CreateProjection();

	ID3D11SamplerState* samplerState;
	ID3D11BlendState* blendState;
	ID3D11RasterizerState* rasterizerState;

	void CreateSamplerState();
	void CreateBlendState();
	void CreateRasterizerState();

	ImGuiIO* io;
	float f = 0.0f;
	int counter = 0;

	bool show_demo_window = true;
	bool show_another_window = false;
	ImVec4 clear_color = ImVec4(0.45f, 0.55f, 0.60f, 1.00f);

public:
	Program();
	~Program();

	void Update();
	void Render();

	void Create();
	void Delete();
};