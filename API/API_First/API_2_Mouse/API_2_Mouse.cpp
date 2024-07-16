// API_Mouse.cpp : 애플리케이션에 대한 진입점을 정의합니다.
//

#include "framework.h"
#include "API_2_Mouse.h"

#define MAX_LOADSTRING 100

//윈도우의 가로 세로 크기
#define WIN_WIDTH 1280
#define WIN_HEIGHT 800

#define MOVE_SPEED 0.005f

// 전역 변수:
HINSTANCE hInst;                                // 현재 인스턴스입니다.
WCHAR szTitle[MAX_LOADSTRING];                  // 제목 표시줄 텍스트입니다.
WCHAR szWindowClass[MAX_LOADSTRING];            // 기본 창 클래스 이름입니다.
//POINT mouse_pos = { 0, 0 };
POINT mouse_pos = { WIN_WIDTH / 2, WIN_HEIGHT / 2 }; //마우스의 위치
//POINT = 좌표관리용 LONG형 2개를 저장하는 구조

bool is_lClick = false;

HWND hWnd;


//UCHAR = unsigned char를 쓰기 쉽게 typedef로 제작한 자료형.
//UINT = unsigned int를 쓰기 쉽게 typedef로 제작한 자료형.
//키보드의 각 버튼들이 눌려있는지 체크하기 위한 비트 플래그 묶음.
/*
값   대응하는 비트    키
1		   1		LEFT
2		   2		RIGHT
4		   3		UP
8		   4		DOWN
16		   5		F1
32		   6		F2
64		   7		F3
128		   8		LSHIFT
*/
UINT key_map = 0;

struct FPOINT
{
	float x;
	float y;
} obj_pos = { WIN_WIDTH / 2, WIN_HEIGHT / 2 }; //초기 도형 위치
//정수형 속도는 너무빨라 소수형 속도로 제어를 하였다.

UINT loop_count = 0;

// 이 코드 모듈에 포함된 함수의 선언을 전달합니다:
ATOM                MyRegisterClass(HINSTANCE hInstance);
BOOL                InitInstance(HINSTANCE, int);
LRESULT CALLBACK    WndProc(HWND, UINT, WPARAM, LPARAM);
INT_PTR CALLBACK    About(HWND, UINT, WPARAM, LPARAM);

int APIENTRY wWinMain(_In_ HINSTANCE hInstance,
	_In_opt_ HINSTANCE hPrevInstance,
	_In_ LPWSTR    lpCmdLine,
	_In_ int       nCmdShow)
{
	UNREFERENCED_PARAMETER(hPrevInstance);
	UNREFERENCED_PARAMETER(lpCmdLine);

	// TODO: 여기에 코드를 입력합니다.

	// 전역 문자열을 초기화합니다.
	LoadStringW(hInstance, IDS_APP_TITLE, szTitle, MAX_LOADSTRING);
	LoadStringW(hInstance, IDC_API2MOUSE, szWindowClass, MAX_LOADSTRING);
	MyRegisterClass(hInstance);

	// 애플리케이션 초기화를 수행합니다:
	if (!InitInstance(hInstance, nCmdShow))
	{
		return FALSE;
	}

	HACCEL hAccelTable = LoadAccelerators(hInstance, MAKEINTRESOURCE(IDC_API2MOUSE));

	MSG msg;

	// 기본 메시지 루프입니다:
	while (GetMessage(&msg, nullptr, 0, 0))
	{
		// 루프는 초당 수천 ~ 수만 이상의 호출이 진행된다.
		// 기기마다 사양이 다르고 같은 기기라 할 지라도 타 프로그램에 의해 할당될 메모리 등등 차이가 있을 수 있다.
		// 메인루프는 메세지가 발생할 때만 작동을 한다.
		if (!TranslateAccelerator(msg.hwnd, hAccelTable, &msg))
		{
			TranslateMessage(&msg);
			DispatchMessage(&msg);
		}
		if (key_map != 0)
		{
			if ((key_map & 1) != 0)
			{
				obj_pos.x -= MOVE_SPEED;
			}
			if ((key_map & 2) != 0)
			{
				obj_pos.x += MOVE_SPEED;
			}
			if ((key_map & 4) != 0)
			{
				obj_pos.y -= MOVE_SPEED;
			}
			if ((key_map & 8) != 0)
			{
				obj_pos.y += MOVE_SPEED;
			}
			InvalidateRect(hWnd, NULL, false);
		}
		loop_count++;
	}

	return (int)msg.wParam;
}



//
//  함수: MyRegisterClass()
//
//  용도: 창 클래스를 등록합니다.
//
ATOM MyRegisterClass(HINSTANCE hInstance)
{
	WNDCLASSEXW wcex;

	wcex.cbSize = sizeof(WNDCLASSEX);

	wcex.style = CS_HREDRAW | CS_VREDRAW;
	wcex.lpfnWndProc = WndProc;
	wcex.cbClsExtra = 0;
	wcex.cbWndExtra = 0;
	wcex.hInstance = hInstance;
	wcex.hIcon = LoadIcon(hInstance, MAKEINTRESOURCE(IDI_API2MOUSE));
	wcex.hCursor = LoadCursor(nullptr, IDC_ARROW);
	wcex.hbrBackground = (HBRUSH)(COLOR_WINDOW + 1);
	wcex.lpszMenuName = MAKEINTRESOURCEW(IDC_API2MOUSE);
	wcex.lpszClassName = szWindowClass;
	wcex.hIconSm = LoadIcon(wcex.hInstance, MAKEINTRESOURCE(IDI_SMALL));

	return RegisterClassExW(&wcex);
}

//
//   함수: InitInstance(HINSTANCE, int)
//
//   용도: 인스턴스 핸들을 저장하고 주 창을 만듭니다.
//
//   주석:
//
//        이 함수를 통해 인스턴스 핸들을 전역 변수에 저장하고
//        주 프로그램 창을 만든 다음 표시합니다.
//
BOOL InitInstance(HINSTANCE hInstance, int nCmdShow)
{
	hInst = hInstance; // 인스턴스 핸들을 전역 변수에 저장합니다.

	RECT rect = { 0, 0, WIN_WIDTH, WIN_HEIGHT };
	//RECT : 사각형 좌표를 쉽게 저장하기 위해 만든 LONG형 4개를 가지고 있는 구조체.

	//rect를 이용해 우리가 만든 창 중 그리는 화면 외 부산물들의 길이를 측정하려함.
	AdjustWindowRect(
		&rect, //보정작업을 위한 사각형이 저장될 구조체 주소.
		WS_OVERLAPPEDWINDOW, //제작된 창의 부산물. (창의 스타일)
		true //메뉴 표시줄을 보여줄것인지
	);



	hWnd =
		CreateWindowW(
			szWindowClass, //해당 인스턴스의 이름을 결정하는 값. 외부로 표기되진 않음.
			szTitle,  //외부에 표기되는 타이틀명칭.
			WS_OVERLAPPEDWINDOW, //만들어지는 윈도우 창에서 각 설정이 어떤지 비트형태로 관리.
			800,  //윈도우창이 만들어질 때 초기 위치.
			100,
			rect.right - rect.left, //윈도우 창의 크기. 초기위치 기준으로 값에 따른 창이 생성된다.
			rect.bottom - rect.top,
			//WIN_WIDTH,
			//WIN_HEIGHT,
			nullptr, nullptr, hInstance, nullptr);

	if (!hWnd)
	{
		return FALSE;
	}

	ShowWindow(hWnd, nCmdShow);
	UpdateWindow(hWnd);

	return TRUE;
}

//
//  함수: WndProc(HWND, UINT, WPARAM, LPARAM)
//
//  용도: 주 창의 메시지를 처리합니다.
//
//  WM_COMMAND  - 애플리케이션 메뉴를 처리합니다.
//  WM_PAINT    - 주 창을 그립니다.
//  WM_DESTROY  - 종료 메시지를 게시하고 반환합니다.
//
//윈도우에서 메세지가 발생하면 여기에서 그 내용을 처리하는 것.
//위 메세지 외에도 수많은 메세지가 존재.
LRESULT CALLBACK WndProc(
	HWND hWnd,			//이 함수가 호출된 윈도우 창.
	UINT message,		//호출될때 이 프로시저 함수로 들어온 메세지.
	WPARAM wParam,		//메세지와 함께 들어온 값들.
	LPARAM lParam
	//W(word)PARAM : 핸들을 받거나 정수값 등을 전달하는 역할. 변수 하나만 전달한다면 이 값을 통해 제공.
	//L(Long)PARAM : 정수 하나로 해결이 안된다면 long long이나 포인터 등의 형태를 전달하는 역할.
)
{
	switch (message)
	{
	case WM_COMMAND:
	{
		int wmId = LOWORD(wParam);
		// 메뉴 선택을 구문 분석합니다:
		switch (wmId)
		{
		case IDM_ABOUT:
			DialogBox(hInst, MAKEINTRESOURCE(IDD_ABOUTBOX), hWnd, About);
			break;
		case IDM_EXIT:
			DestroyWindow(hWnd);
			break;
		default:
			return DefWindowProc(hWnd, message, wParam, lParam);
		}
	}
	break;
	case WM_PAINT:
	{
		PAINTSTRUCT ps;
		HDC hdc = BeginPaint(hWnd, &ps);

		Ellipse(hdc, mouse_pos.x - 50, mouse_pos.y - 50,
			mouse_pos.x + 50, mouse_pos.y + 50);
		Ellipse(hdc, obj_pos.x - 10, obj_pos.y - 10,
			obj_pos.x + 10, obj_pos.y + 10);

		std::wstring count = std::to_wstring(loop_count);
		TextOut(hdc, 10, 10, count.c_str(), count.size());

		// TODO: 여기에 hdc를 사용하는 그리기 코드를 추가합니다...
		EndPaint(hWnd, &ps);
	}
	break;
	case WM_DESTROY:
		PostQuitMessage(0);
		break;
	case WM_MOUSEMOVE: //창 위에서 마우스가 움직일 때 발생하는 메세지.
	{
		//이 메세지가 발동할 때는 마우스가 움직인 것.
			// 마우스가 움직인 뒤 해당 좌표를 등록해야하는데 어떻게 할까
			// lparam으로 값이 들어오긴 하는데 어떤식으로 읽어야하는지는 모르는 상황.
			//이를 해결하기 위해 라이브러리를 추가
			//windowsx.h

		if (is_lClick)
		{
			mouse_pos.x = GET_X_LPARAM(lParam);
			mouse_pos.y = GET_Y_LPARAM(lParam);

			//0x0000000012345678
			//0x5678 : LOWORD 뒤에 2바이트 사용
			//0x1234 : HIWORD 중간 2바이트 사용
			//네트워크 프로토콜과 유사해보인다.

			InvalidateRect(hWnd, NULL, false);
			//api상 wm_paint 메세지를 발동시키기 위한 함수.
			//원래는 화면에 RECT값을 통해 어느 부분을 초기화할것인가 지정하는 변수. null이면 전체,.
			//마지막 bool값은 기존에 그렸던 화면을 지울것인지 체크하는것.
		}

	}
	break;
	case WM_LBUTTONDOWN: //왼쪽 마우스 버튼이 눌려진 순간 1회 발생.
	{
		mouse_pos.x = GET_X_LPARAM(lParam);
		mouse_pos.y = GET_Y_LPARAM(lParam);

		is_lClick = true;
		//InvalidateRect(hWnd, NULL, true);
	}
	break;
	case WM_LBUTTONUP:  //왼쪽 마우스 버튼이 떼진 순간.
		is_lClick = false;
		//InvalidateRect(hWnd, NULL, true);
		break;
	case WM_KEYDOWN: //키 입력을 받는 것.
	{
		switch (wParam)
			//어떤 키인지는 wParam값을 통해 전달받음.
			//ASKII코드형태로 받는다.
			//한 번에 하나의 키만 처리 가능(중간에 다른 키가 입력되면 하단 코드는 멈춤.)
		{
		case VK_LEFT:
		{
			//obj_pos.x -= 3;
			//InvalidateRect(hWnd, NULL, true);
			key_map |= 1; //bit or 연산
		}
		break;
		case VK_RIGHT:
		{
			//obj_pos.x += 3;
			//InvalidateRect(hWnd, NULL, true);
			key_map |= 2;
		}
		break;
		case VK_UP:
		{
			//obj_pos.y -= 3;
			//InvalidateRect(hWnd, NULL, true);
			key_map |= 4;
		}
		break;
		case VK_DOWN:
		{
			//obj_pos.y += 3;
			//InvalidateRect(hWnd, NULL, true);
			key_map |= 0x00000008;
		}
		break;
		default:
			break;
		}
		InvalidateRect(hWnd, NULL, true);
	}
	lParam;
	break;
	case WM_KEYUP:
	{
		switch (wParam)
			//어떤 키인지는 wParam값을 통해 전달받음.
			//ASKII코드형태로 받는다.
			//한 번에 하나의 키만 처리 가능(중간에 다른 키가 입력되면 하단 코드는 멈춤.)
		{
		case VK_LEFT:
		{
			//obj_pos.x -= 3;
			//InvalidateRect(hWnd, NULL, true);
			key_map &= ~1; //원하는 비트값을 반전하고 AND연산을 통해 
		}
		break;
		case VK_RIGHT:
		{
			//obj_pos.x += 3;
			//InvalidateRect(hWnd, NULL, true);
			key_map &= ~2;
		}
		break;
		case VK_UP:
		{
			//obj_pos.y -= 3;
			//InvalidateRect(hWnd, NULL, true);
			key_map &= ~4;
		}
		break;
		case VK_DOWN:
		{
			//obj_pos.y += 3;
			//InvalidateRect(hWnd, NULL, true);
			key_map &= ~0x00000008;
		}
		break;
		default:
			break;
		}
	}
	break;
	default:
		return DefWindowProc(hWnd, message, wParam, lParam);
	}
	return 0;
}

// 정보 대화 상자의 메시지 처리기입니다.
INT_PTR CALLBACK About(HWND hDlg, UINT message, WPARAM wParam, LPARAM lParam)
{
	UNREFERENCED_PARAMETER(lParam);
	switch (message)
	{
	case WM_INITDIALOG:
		return (INT_PTR)TRUE;

	case WM_COMMAND:
		if (LOWORD(wParam) == IDOK || LOWORD(wParam) == IDCANCEL)
		{
			EndDialog(hDlg, LOWORD(wParam));
			return (INT_PTR)TRUE;
		}
		break;
	}
	return (INT_PTR)FALSE;
}
