// API_3_FPS.cpp : 애플리케이션에 대한 진입점을 정의합니다.
//

#include "framework.h"
#include "API_3_FPS.h"

#define MAX_LOADSTRING 100

#define WIN_WIDTH 1280
#define WIN_HEIGHT 720

#define CURRENTWINDOWTYPE WS_OVERLAPPEDWINDOW

#define MOVE_SPEED 3.0f

#define K_LEFT      1
#define K_RIGHT     2
#define K_UP        4
#define K_DOWN      8
#define K_F1        16
#define K_F2        32
#define K_F3        64
#define K_LSHIFT    128



// 전역 변수:
HINSTANCE hInst;
WCHAR szTitle[MAX_LOADSTRING];
WCHAR szWindowClass[MAX_LOADSTRING];

POINT mouse_pos = { WIN_WIDTH / 2, WIN_HEIGHT / 2 };
bool is_LClick = false;
bool is_RClick = false;
HWND hWnd;

UINT key_map = 0;
int objType = 0;

UINT loop_count = 0;

struct FPOINT
{
	float x;
	float y;
} obj_pos = { WIN_WIDTH / 2, WIN_HEIGHT / 2 };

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
	LoadStringW(hInstance, IDC_API3FPS, szWindowClass, MAX_LOADSTRING);
	MyRegisterClass(hInstance);

	// 애플리케이션 초기화를 수행합니다:
	if (!InitInstance(hInstance, nCmdShow))
	{
		return FALSE;
	}

	HACCEL hAccelTable = LoadAccelerators(hInstance, MAKEINTRESOURCE(IDC_API3FPS));

	MSG msg = {};

	// FPS = 초당 프레임 개념을 사용할 예정.
	// 이는 기본적으로 "시간"이라는 개념을 사용해야함.

	// 시간 단위(프레임 / 델타 타임)을 측정.
	// 프레임 : 작업을 진행할 최소 시간 단위가 경과되었다면 다음 움직임을 처리하는 방식으로 속도를 제어.
	// 델타 타임 : 움직임이 얼마나 오랜시간 지속되었는지 체크를 한 후 해당 동작에 이 지속된 시간을 곱해 최종적인 작업량을 구하는 방식.
	// = 시간에 대한 적분.

	// API 에서는 프레임, DirectX는 델타타임을 사용할 예정.

	DWORD time_stamp = timeGetTime();
	//DWORD : 컴퓨터에서 시간을 기록할 때 사용하는 자료형. 이라고 해도 unsigned int형이긴 함.
	// timeGetTime() : 현재 컴퓨터가 가동된 후 지금까지 총 몇 ms(1/1000s)가 지났는지 반환하는 함수.
	// -> 메인 루프가 시작하기 전, 이 프로그램이 언제 시작되었는지 미리 기록해두고
	// 앞으로 시간이 얼마나 지났나 비교하기 위해 사용할 변수.
	DWORD delta_time = 0;





	//while (GetMessage(&msg, nullptr, 0, 0))
	// 위 식은 윈도우 메세지가 발생해야만 메인 루프에 진입함.
	// 반대로 메세지가 발생하지 않으면 루프가 돌아가지 않음.

	//보통의 게임은 키 입력(메세지 발생)이 따로 없어도 각종 요소가 진행되어야 한다.
	while (msg.message != WM_QUIT)
		//루프 들어가는 조건식으로 윈도우 메세지 중 프로그램이 종료되었다는 메세지를 제외한 나머지일때 루프에 무조건 진입.
		// 이 작업 수행을 위해선 msg.message라는 msg의 멤버변수를 이용해야 해서 초기화를 해야함.
	{
		if (PeekMessage(&msg, nullptr, 0, 0, PM_REMOVE))
			// msg가 현재 윈도우 메세지를 가지고 있는지 체크.
			// 메세지가 있으면 하위 사항을 처리.
			// getmessage는 cin과 같이 특정 입력이 들어오기전까지 대기상태.
		{
			if (!TranslateAccelerator(msg.hwnd, hAccelTable, &msg))
			{
				TranslateMessage(&msg);
				DispatchMessage(&msg);
			}
		}
		DWORD current_time = timeGetTime();
		//현재 루프가 실행중인 타이밍을 기록.

		delta_time += current_time - time_stamp;
		//지금 측정한 시각과 마지막으로 측정한 시각을 비교하여
		//얼마만큼의 시간이 경과되었는지를 저장.
		// 이를 통해 저 변수에는 지금까지 경과된 시간이 ms단위로 누적됨.

		if (delta_time >= 17) //누적된 시각이 17ms, = 1/60초 이상 진행되었는지 검사.
		{
			delta_time = 0; //누적 시간 초기화.
			if (key_map != 0)
			{
				if ((key_map & K_LEFT) != 0)
				{
					obj_pos.x -= MOVE_SPEED;
				}
				if ((key_map & K_RIGHT) != 0)
				{
					obj_pos.x += MOVE_SPEED;
				}
				if ((key_map & K_UP) != 0)
				{
					obj_pos.y -= MOVE_SPEED;
				}
				if ((key_map & K_DOWN) != 0)
				{
					obj_pos.y += MOVE_SPEED;
				}
				if ((key_map & K_F1) != 0)
				{
					objType = 0;
				}
				if ((key_map & K_F2) != 0)
				{
					objType = 1;
				}
				if ((key_map & K_F3) != 0)
				{
					objType = 2;
				}
				if ((key_map & K_LSHIFT) != 0)
				{
				}
				
			}

			//FPS도입으로 움직임 제어는 성공했으나 여전히 깜빡임.

			//더 많은 도형 출력 시 나중에 그린 도형에 의해 가려져야 할 도형이 잠깐씩 보임.
			//화면을 저누 지웠다가 다시 그리는 과정이 중간에 노출됨.
			//InvalidateRect이를 이용하는게 발생할 수 밖에 없다.

			//모니터에 노출하고 있는 화면 외에 다른 화면을 하나 만들어둔다.
			//그 다른화면에서 지우고 그리기를 반복하고
			//그리기가 완성되면 기존 화면으로 교체해 지웠다가 새로 그리는 과정을 노출시키지 않음.

			//이 과정을 "더블 버퍼링" 이라고 함.


			InvalidateRect(hWnd, NULL, false);
		}
		//매 루프마다 화면을 새로 고치는데, 생각보다 많이 무거운 작업.
		//-> 항상 화면을 새로 고치기보다 조건에 맞을 때만 다시 그리게 하는것이 최종적인 퍼포먼스는 훨신 좋다.
		loop_count++;
		time_stamp = timeGetTime();
		//루프가 종료될 때 언제 끝났는지 기록.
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
	wcex.hIcon = LoadIcon(hInstance, MAKEINTRESOURCE(IDI_API3FPS));
	wcex.hCursor = LoadCursor(nullptr, IDC_ARROW);
	wcex.hbrBackground = (HBRUSH)(COLOR_WINDOW + 1);
	wcex.lpszMenuName = MAKEINTRESOURCEW(IDC_API3FPS);
	wcex.lpszClassName = szWindowClass;
	wcex.hIconSm = LoadIcon(wcex.hInstance, MAKEINTRESOURCE(IDI_SMALL));

	return RegisterClassExW(&wcex);
}

BOOL InitInstance(HINSTANCE hInstance, int nCmdShow)
{
	hInst = hInstance; // 인스턴스 핸들을 전역 변수에 저장합니다.

	RECT rect = { 0, 0, WIN_WIDTH, WIN_HEIGHT };

	AdjustWindowRect(&rect, CURRENTWINDOWTYPE, true);

	hWnd = CreateWindowW(szWindowClass,
		szTitle,
		CURRENTWINDOWTYPE,
		800,
		100,
		rect.right - rect.left,
		rect.bottom - rect.top,
		nullptr, nullptr, hInstance, nullptr);

	if (!hWnd)
	{
		return FALSE;
	}

	ShowWindow(hWnd, nCmdShow);
	UpdateWindow(hWnd);

	return TRUE;
}

LRESULT CALLBACK WndProc(HWND hWnd, UINT message, WPARAM wParam, LPARAM lParam)
{
	switch (message)
	{
	case WM_COMMAND:
	{
		int wmId = LOWORD(wParam);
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
		// TODO: 여기에 hdc를 사용하는 그리기 코드를 추가합니다...
		COLORREF foreColor;
		COLORREF backColor;
		const TCHAR* isRClicktext;
		if (!is_RClick)
		{
			foreColor = RGB(0, 0, 0);
			backColor = RGB(255, 255, 255);
			isRClicktext = L"우클릭 : 아니오";
		}
		else
		{
			foreColor = RGB(100, 0, 0);
			backColor = RGB(200, 25, 25);
			isRClicktext = L"우클릭 : 예        ";
		}

		HBRUSH myBrush = CreateSolidBrush(backColor);
		HBRUSH oldBrush = (HBRUSH)SelectObject(hdc, myBrush);
		HPEN myPen = CreatePen(PS_SOLID, 2, foreColor);
		HPEN oldPen = (HPEN)SelectObject(hdc, myPen);

		const TCHAR* ObjName;
		//TCHAR(WCHAR) = 문자 하나에 2byte를 투자하는 자료형. (유니코드)
		BeginPath(hdc);
		MoveToEx(hdc, obj_pos.x, obj_pos.y - 17, NULL);	//1
		LineTo(hdc, obj_pos.x + 17, obj_pos.y - 4);		//2
		LineTo(hdc, obj_pos.x + 10, obj_pos.y + 17);	//3
		LineTo(hdc, obj_pos.x - 10, obj_pos.y + 17);	//4
		LineTo(hdc, obj_pos.x - 17, obj_pos.y - 4);		//5
		LineTo(hdc, obj_pos.x, obj_pos.y - 17);
		LineTo(hdc, obj_pos.x + 26, obj_pos.y - 37);
		LineTo(hdc, obj_pos.x, obj_pos.y + 47);
		LineTo(hdc, obj_pos.x - 26, obj_pos.y - 37);
		LineTo(hdc, obj_pos.x + 10, obj_pos.y + 17);
		EndPath(hdc);

		StrokeAndFillPath(hdc);

		std::wstring count = std::to_wstring(loop_count);
		TextOut(hdc, 10, 10, count.c_str(), count.size());

		switch (objType)
		{
		case 1:
			Rectangle(hdc, mouse_pos.x - 50, mouse_pos.y - 50,
				mouse_pos.x + 50, mouse_pos.y + 50);
			ObjName = L"F2 = 사각형";

			break;
		case 2:
			BeginPath(hdc); //별그리기
			MoveToEx(hdc, mouse_pos.x - 30, mouse_pos.y - 60, NULL);	//1
			LineTo(hdc, mouse_pos.x, mouse_pos.y - 30);			//2
			LineTo(hdc, mouse_pos.x + 30, mouse_pos.y - 60);
			LineTo(hdc, mouse_pos.x + 30, mouse_pos.y - 30);
			LineTo(hdc, mouse_pos.x + 60, mouse_pos.y - 30);
			LineTo(hdc, mouse_pos.x + 30, mouse_pos.y);
			LineTo(hdc, mouse_pos.x + 60, mouse_pos.y + 30);
			LineTo(hdc, mouse_pos.x + 30, mouse_pos.y + 30);
			LineTo(hdc, mouse_pos.x + 30, mouse_pos.y + 60);	//1
			LineTo(hdc, mouse_pos.x, mouse_pos.y + 30);			//2
			LineTo(hdc, mouse_pos.x - 30, mouse_pos.y + 60);
			LineTo(hdc, mouse_pos.x - 30, mouse_pos.y + 30);
			LineTo(hdc, mouse_pos.x - 60, mouse_pos.y + 30);
			LineTo(hdc, mouse_pos.x - 30, mouse_pos.y);
			LineTo(hdc, mouse_pos.x - 60, mouse_pos.y - 30);
			LineTo(hdc, mouse_pos.x - 30, mouse_pos.y - 30);

			EndPath(hdc);

			StrokeAndFillPath(hdc);

			ObjName = L"F3 = 자유도형";
			break;
		default:
			Ellipse(hdc, mouse_pos.x - 50, mouse_pos.y - 50,
				mouse_pos.x + 50, mouse_pos.y + 50);
			ObjName = L"F1 = 원형";
			break;
		}
		TextOutW(hdc, 50, 70, isRClicktext, (int)wcslen(isRClicktext));
		TextOutW(hdc, 50, 50, ObjName, (int)wcslen(ObjName));

		myBrush = (HBRUSH)SelectObject(hdc, oldBrush);
		myPen = (HPEN)SelectObject(hdc, oldPen);
		DeleteObject(myBrush);
		DeleteObject(myPen);

		EndPaint(hWnd, &ps);
	}
	break;
	case WM_DESTROY:
		PostQuitMessage(0);
		break;

	case WM_MOUSEMOVE:
	{
		if (is_LClick)
		{
			mouse_pos.x = GET_X_LPARAM(lParam);
			mouse_pos.y = GET_Y_LPARAM(lParam);

			InvalidateRect(hWnd, NULL, false);
		}

	}
	break;
	case WM_LBUTTONDOWN: //왼쪽 마우스 버튼이 눌려진 순간 1회 발생.
	{
		mouse_pos.x = GET_X_LPARAM(lParam);
		mouse_pos.y = GET_Y_LPARAM(lParam);

		is_LClick = true;
	}
	break;
	case WM_LBUTTONUP:  //왼쪽 마우스 버튼이 떼진 순간.
		is_LClick = false;
		break;
	case WM_RBUTTONDOWN: //왼쪽 마우스 버튼이 눌려진 순간 1회 발생.
		is_RClick = true;
		break;
	case WM_RBUTTONUP:  //왼쪽 마우스 버튼이 떼진 순간.
		is_RClick = false;
		break;
	case WM_KEYDOWN: //키 입력을 받는 것.
	{
		switch (wParam)
		{
		case VK_LEFT:
		{
			key_map |= K_LEFT;
		}
		break;
		case VK_RIGHT:
		{
			key_map |= K_RIGHT;
		}
		break;
		case VK_UP:
		{
			key_map |= K_UP;
		}
		break;
		case VK_DOWN:
		{
			key_map |= K_DOWN;
		}
		break;
		case VK_F1:
		{
			key_map |= K_F1;
		}
		break;
		case VK_F2:
		{
			key_map |= K_F2;
		}
		break;
		case VK_F3:
		{
			key_map |= K_F3;
		}
		break;
		case VK_LSHIFT:
		{
			key_map |= K_LSHIFT;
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
		{
		case VK_LEFT:
		{
			key_map &= ~K_LEFT;
		}
		break;
		case VK_RIGHT:
		{
			key_map &= ~K_RIGHT;
		}
		break;
		case VK_UP:
		{
			key_map &= ~K_UP;
		}
		break;
		case VK_DOWN:
		{
			key_map &= ~K_DOWN;
		}
		break;
		case VK_F1:
		{
			key_map &= ~K_F1;
		}
		break;
		case VK_F2:
		{
			key_map &= ~K_F2;
		}
		break;
		case VK_F3:
		{
			key_map &= ~K_F3;
		}
		break;
		case VK_LSHIFT:
		{
			key_map &= ~K_LSHIFT;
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
