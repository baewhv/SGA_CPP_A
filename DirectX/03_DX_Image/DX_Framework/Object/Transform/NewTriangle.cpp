#include "framework.h"

NewTriangle::NewTriangle(Vector2 p, Vector2 s, float a, 
	Float2 size, D3D11_PRIMITIVE_TOPOLOGY type)
	: Transform(p,s,a)
{
	triangle = new SRTTriangle(size, type);
}

NewTriangle::~NewTriangle()
{
	delete triangle;
}

void NewTriangle::Update(Matrix* parent)
{
	WorldUpdate(); // 월드를 업데이트하여 이 오브젝트의 변동 여부를 월드 행렬에 반영
}

void NewTriangle::Render()
{
	// WB->Set(World); 이 트랜스폼이 셰이더에 넘길 데이터를 월드버퍼에 세팅하는 코드
	// 이는 이미 WorldUpdate가 끝날 즈음에 실행됐으니 할 필요가 없음
	WB->SetVS(0);
	// 대신, 셰이더에 데이터를 넘기는 타이밍은 이 오브젝트가 출력되기 시작할 타이밍이므로
	// 지금 셰이더의 0번 슬롯에 월드 버퍼의 데이터를 넘김

	triangle->Render();
	// 월드버퍼 세팅이 끝났으면 triangle을 출력
}
