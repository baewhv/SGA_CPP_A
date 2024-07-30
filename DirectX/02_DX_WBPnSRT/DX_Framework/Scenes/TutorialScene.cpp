#include "framework.h"
ID3D11Buffer* vertex_buffer;

TutorialScene::TutorialScene()
{
	DWORD flags = D3DCOMPILE_ENABLE_STRICTNESS | D3DCOMPILE_DEBUG;
	// 셰이더 생성에 필요한 플래그를 미리 설정

	VS = new VertexShader(L"Shader/VertexShader.hlsl", flags);
	PS = new PixelShader(L"Shader/VertexShader.hlsl", flags);
	// 정점 셰이더와 픽셀 셰이더를 셰이더 주소가 있는 파일에 생성

	// 이제 도형을 그리는 데 사용할 정점 생성
	// DX는 기본적으로 선, 삼각형만 출력 가능
	// 그 삼각형을 출력하기 위해선 해당 삼각형을 구성하는 정점들이 필요

	// 그래서 그 정점 = 꼭지점을 아래와 같이 미리 선언해두는 것
	Vertex vertices[] =
	{
		Vertex(-0.1f, +0.1f, 0.8f, 0.8f, 0.17f),
		Vertex(-0.8f, +0.1f, 0.0f, 0.8f, 0.17f),
		Vertex(-0.8f, +0.8f, 0.8f, 0.8f, 0.17f),

		
		Vertex(-0.1f, +0.1f, 0.8f, 0.8f, 0.17f),
		Vertex(-0.8f, +0.8f, 0.8f, 0.0f, 0.17f),
		Vertex(-0.1f, +0.8f, 0.0f, 0.8f, 0.17f),


		
		Vertex(+0.1f, +0.8f, 1.0f, 0.8f, 1.0f),
		Vertex(+0.8f, +0.8f, 1.0f, 0.5f, 1.0f),
		Vertex(+0.1f, +0.1f, 1.0f, 0.0f, 1.0f),
		
		//위와같이 순서를 바꿨는데 출력이 되지 않는 이유는?
		//폴리곤은 기본적으로 3D를 표기하기 위해 만들어진 개념.
		//폴리곤의 앞면만 화면에 보이도록 해야 우리 눈에 비치는 상만 보이는 것을 재현한다.

		//이를 위해서 우리가 보고 있는 시점을 기준으로 앞면인지 뒷면인지 실시간으로 체크해야한다.
		//지금은 6개의 점을 사용하지만 실제 모델링에 사용될 폴리곤은 수천개가 될 것. 우리는 이것의 앞 뒤를 일일이 관리할 수 없다.
		// 그래서 그래픽 엔진 자체에서 점들을 생성할 때 시점 기준 시계방향으로 존재하는가 시계 반대방향으로 존재하는가로 앞 뒤를 구분한다.
		
		Vertex(+0.8f, +0.1f, 1.0f, 0.8f, 1.0f),
		Vertex(+0.45f, -0.0f, 0.0f, 0.0f, 0.0f),


		Vertex(+0.45f, -0.3f, 1.0f, 1.0f, 1.0f),

		Vertex(+0.6f, -0.3f, 1.0f, 1.0f, 1.0f),
		Vertex(+0.3f, -0.3f, 1.0f, 1.0f, 1.0f),
		Vertex(+0.45f, -0.6f, 1.0f, 1.0f, 1.0f),
		Vertex(+0.6f, -0.3f, 1.0f, 1.0f, 1.0f),
		

		//Vertex(+0.9f, +0.45f, 1.0f, 0.8f, 1.0f),
		
	};

	// 그렇게 정점을 선언했다 하더라도,
	// 위의 형식대로는 다음 단계에서 처리를 못 하기 때문에
	// 다음 단계에서 처리가 가능한 형태,
	// 즉 ID3D11Buffer의 형태로 데이터를 정리할 필요가 있음
	// 그래서 해당 형식대로 버퍼를 만드는 것
	D3D11_BUFFER_DESC bd = {};
	bd.Usage = D3D11_USAGE_DEFAULT;
	bd.ByteWidth = sizeof(vertices); // 위에서 구성한 정점들의 총 개수
	bd.BindFlags = D3D11_BIND_VERTEX_BUFFER;

	D3D11_SUBRESOURCE_DATA initData = {};
	initData.pSysMem = vertices;

	Device::Get()->GetDevice()
		->CreateBuffer(&bd, &initData, &vertex_buffer);
}

TutorialScene::~TutorialScene()
{

	VS->Release();
	PS->Release();
}

void TutorialScene::Update()
// 메인 프로그램의 매 루프마다 씬의 현재 상황을 업데이트하는 함수
// 시간 경과 등에 따라 씬의 내용이 변해야 한다면 이 함수를 통해 변동사항을 관리

// ...하지만 오늘은 이 함수를 사용할 일이 없으니 빈 함수로 놔둠
{


}

void TutorialScene::Render()
// 실제 출력을 담당하는 부분
// 이 씬이 사용중일 떄, 메인 루프가 돌아갈 때마다 이 함수를 통해 화면에 출력
{
	Device::Get()->Clear();
	// 화면을 초기화시키는 함수를 Device에서 불러 사용

	UINT stride = sizeof(Vertex);
	UINT offset = 0;


	Device::Get()->GetDeviceContext()->VSSetShader(VS->GetVertexShader(), nullptr, 0);
	Device::Get()->GetDeviceContext()->PSSetShader(PS->GetPixelShader(), nullptr, 0);
	// 디바이스에 정점 셰이더와 픽셀 셰이더를 설정

	Device::Get()->GetDeviceContext()
		->IASetInputLayout(VS->GetInputLayout());
	// VS 내부의 input_layout을 가져와 device_context에 세팅

	// 여기까지는 그리기 전에 Scene을 그릴 환경을 세팅하는 부분
	// 여기부터는 본격적으로 도형을 그리는 부분

	Device::Get()->GetDeviceContext()->IASetVertexBuffers
	(0, 1, &vertex_buffer, &stride, &offset);
	// 삼각형이 보유하고 있는 정점이 저장된 버퍼를 디바이스에 세팅
	Device::Get()->GetDeviceContext()->IASetPrimitiveTopology
	(D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST);

	Device::Get()->GetDeviceContext()->Draw(6, 0);
	Device::Get()->GetDeviceContext()->IASetPrimitiveTopology
	(D3D11_PRIMITIVE_TOPOLOGY_TRIANGLESTRIP);
	Device::Get()->GetDeviceContext()->Draw(5, 6);

	//Device::Get()->GetDeviceContext()->IASetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY_LINELIST);

	//Device::Get()->GetDeviceContext()->Draw(4, 10);
	Device::Get()->GetDeviceContext()->IASetPrimitiveTopology
	(D3D11_PRIMITIVE_TOPOLOGY_LINESTRIP);
	Device::Get()->GetDeviceContext()->Draw(4, 11);
	

	//Device::Get()->GetDeviceContext()->Draw(3, 6);
}
