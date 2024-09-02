#include "framework.h"

bool frameCheck = false;
int frames = 0;

SRTScene::SRTScene()
{
	//view = new MatrixBuffer();
	//projection = new MatrixBuffer();

	//Matrix orthographic = XMMatrixOrthographicOffCenterLH(
	//	0.0f, WIN_WIDTH, WIN_HEIGHT, 0.0f, -1.0f, 1.0f);

	//projection->Set(orthographic);

	//view->SetVS(1);
	//projection->SetVS(2);
	
	{
		basicTriangle = new NewTriangle(
			Vector2(WIN_CENTER_X, WIN_CENTER_Y - 100),	//position
			Vector2(1, 1),							//scale
			0.0f,
			Vector2(100, 100));
		//basicTriangle->SetColor(Float4(1.0f, 0.0f, 0.0f, 1.0f));
		rotateTriangle = new NewTriangle(
			Vector2(WIN_CENTER_X - 200, WIN_CENTER_Y - 100),	//position
			Vector2(1, 1),								//scale
			20.0f,										//rotation
			Vector2(100, 100));
		rotateTriangle->SetColor(Float4(0.0f, 1.0f, 0.0f, 1.0f));
		scaleTriangle = new NewTriangle(
			Vector2(WIN_CENTER_X + 200, WIN_CENTER_Y - 100),	//position
			Vector2(1, 1),								//scale
			0.0f,										//rotation
			Vector2(200, 100));
		scaleTriangle->SetColor(Float4(0.0f, 0.0f, 1.0f, 1.0f));
		moveTriangle = new NewTriangle(
			Vector2(WIN_CENTER_X - 300, WIN_CENTER_Y + 100),	//position
			Vector2(1, 1),							//scale
			0.0f,
			Vector2(100, 100));
		moveTriangle->SetColor(Float4(1.0f, 1.0f, 0.0f, 1.0f));
		spinTriangle = new NewTriangle(
			Vector2(WIN_CENTER_X - 100, WIN_CENTER_Y + 100),	//position
			Vector2(1, 1),								//scale
			0.0f,										//rotation
			Vector2(100, 100));
		spinTriangle->SetColor(Float4(0.0f, 1.0f, 1.0f, 1.0f));
		bumpTriangle = new NewTriangle(
			Vector2(WIN_CENTER_X + 100, WIN_CENTER_Y + 100),	//position
			Vector2(1, 1),								//scale
			0.0f,										//rotation
			Vector2(100, 100));
		bumpTriangle->SetColor(Float4(1.0f, 0.0f, 1.0f, 1.0f));
		twinkleTriangle = new NewTriangle(
			Vector2(WIN_CENTER_X + 300, WIN_CENTER_Y + 100),	//position
			Vector2(1, 1),								//scale
			0.0f,										//rotation
			Vector2(100, 100));
	}



	image = new RectUV(Vector2(300, 300), Vector2(-1.0f,-1.0f), Vector2(0.7f,0.7f));
	//이미지의 기존 가로 세로를 0~1의 범위로 설정하여 해당 길이의 데이터를 가져옴.
	//0~1 범위 내에서 정해지는 것이 기본이나 
	ScratchImage img;
	//이미지를 다루기 위한 객체
	LoadFromWICFile(L"Texture/Image/PvZ2.png", WIC_FLAGS_NONE, nullptr, img);
	//이 함수를 통해 실제 파일을 읽어들어오하 DirectXTex에서 사용할 수 있는 형태로 저장.
	CreateShaderResourceView(DEVICE, img.GetImages(), img.GetImageCount(), img.GetMetadata(), &srv);
	//불러온 이미지를 셰이더에서 쓸 수 있는 객체인 Shader Resource View로 변환하는 함수.
	//입력된 값은 이미지의 데이터 그 자체, img에 등록되어있는 데이터의 개수, 이미지의 메타데이터(그림이 가진 성질)를 저장해둠.


}

SRTScene::~SRTScene()
{
	delete view;
	delete projection;
	delete basicTriangle;
	delete rotateTriangle;
	delete moveTriangle;
	delete scaleTriangle;
	delete spinTriangle;
	delete bumpTriangle;
	delete twinkleTriangle;
}

void SRTScene::Update()
{
	frames++;
	if ((frames / 30) % 2 != 0)
	{
		frameCheck = false;
	}
	else
	{
		frameCheck = true;
	}

	moveTriangle->pos.x += 1.0f * (frameCheck ? 1.0f : -1.0f);
	moveTriangle->pos.y += 1.0f * (frameCheck ? 1.0f : -1.0f);
	spinTriangle->rot.z += 0.2f * (frameCheck ? 1.0f : -1.0f);

	bumpTriangle->scale.x += 0.01f * (frameCheck ? 1.0f : -1.0f);
	bumpTriangle->scale.y += 0.01f * (frameCheck ? 1.0f : -1.0f);

	twinkleTriangle->SetColor(Float4(
		0.5f + (0.1f * (frameCheck ? 1.0f : -1.0f)), 
		0.2f + (0.1f * (frameCheck ? 1.0f : -1.0f)), 
		0.0f, 
		1.0f));


	basicTriangle->Update();
	rotateTriangle->Update();
	scaleTriangle->Update();
	moveTriangle->Update();
	spinTriangle->Update();
	bumpTriangle->Update();
	twinkleTriangle->Update();

}

void SRTScene::Render()
{
	basicTriangle->Render();
	rotateTriangle->Render();
	scaleTriangle->Render();
	moveTriangle->Render();
	spinTriangle->Render();
	bumpTriangle->Render();
	twinkleTriangle->Render();

	
	DVC->PSSetShaderResources(0, 1, &srv);
	//위에서 만든 셰이더 리소스 뷰를 픽셀 셰이더에서 쓸 수 있도록 세팅.
	image->Render();
	//셰이더에 세팅이 되었다면 UV값을 이용한 꼭지점을 출력해서 이미지를 보여준다.

}
