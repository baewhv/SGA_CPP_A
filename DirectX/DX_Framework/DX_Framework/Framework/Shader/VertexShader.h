#pragma once

class VertexShader
	// 말 그대로 정점 셰이더를 담당할 클래스
{
private:
	ID3D11VertexShader* VS;
	ID3D11InputLayout* input_layout;

	static unordered_map<wstring, VertexShader*> shader_data;

public:
	VertexShader(LPCWSTR file_loc, UINT type = 0, DWORD flags = D3DCOMPILE_ENABLE_STRICTNESS | D3DCOMPILE_DEBUG);
	
	~VertexShader();

	static VertexShader* GetInstance(wstring file_loc, UINT type);
	static void Delete();

	void Release();
	ID3D11InputLayout* GetInputLayout() { return input_layout; }
	ID3D11VertexShader* GetVertexShader() { return VS; }
	void Set();
};