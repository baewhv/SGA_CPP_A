// Homework.cpp : 애플리케이션에 대한 진입점을 정의합니다.
//

#include "framework.h"
#include "Homework.h"

#define MAX_LOADSTRING 100

#define WIN_WIDTH 1280
#define WIN_HEIGHT 720

#define CURRENTWINDOWTYPE WS_OVERLAPPEDWINDOW

#define MOVE_SPEED 1

#define K_LEFT      1
#define K_RIGHT     2
#define K_UP        4
#define K_DOWN      8
#define K_F1        16
#define K_F2        32
#define K_F3        64
#define K_LSHIFT    128



// 전역 변수:
HINSTANCE hInst;                                // 현재 인스턴스입니다.
WCHAR szTitle[MAX_LOADSTRING];                  // 제목 표시줄 텍스트입니다.
WCHAR szWindowClass[MAX_LOADSTRING];            // 기본 창 클래스 이름입니다.

POINT mouse_pos = { WIN_WIDTH / 2, WIN_HEIGHT / 2 }; //마우스의 위치
bool is_LClick = false;
bool is_RClick = false;
HWND hWnd;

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
int objType = 0;

POINT obj_pos = { WIN_WIDTH / 2, WIN_HEIGHT / 2 };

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
	LoadStringW(hInstance, IDC_HOMEWORK, szWindowClass, MAX_LOADSTRING);
	MyRegisterClass(hInstance);

	if (!InitInstance(hInstance, nCmdShow))
	{
		return FALSE;
	}

	HACCEL hAccelTable = LoadAccelerators(hInstance, MAKEINTRESOURCE(IDC_HOMEWORK));

	MSG msg;

	while (GetMessage(&msg, nullptr, 0, 0))
	{
		if (!TranslateAccelerator(msg.hwnd, hAccelTable, &msg))
		{
			TranslateMessage(&msg);
			DispatchMessage(&msg);
		}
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
			InvalidateRect(hWnd, NULL, false);
		}
	}

	return (int)msg.wParam;
}

ATOM MyRegisterClass(HINSTANCE hInstance)
{
	WNDCLASSEXW wcex;

	wcex.cbSize = sizeof(WNDCLASSEX);

	wcex.style = CS_HREDRAW | CS_VREDRAW;
	wcex.lpfnWndProc = WndProc;
	wcex.cbClsExtra = 0;
	wcex.cbWndExtra = 0;
	wcex.hInstance = hInstance;
	wcex.hIcon = LoadIcon(hInstance, MAKEINTRESOURCE(IDI_HOMEWORK));
	wcex.hCursor = LoadCursor(nullptr, IDC_ARROW);
	wcex.hbrBackground = (HBRUSH)(COLOR_WINDOW + 1);
	wcex.lpszMenuName = MAKEINTRESOURCEW(IDC_HOMEWORK);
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
		

		switch (objType)
		{
		case 1:
			Rectangle(hdc, mouse_pos.x - 50, mouse_pos.y - 50,
				mouse_pos.x + 50, mouse_pos.y + 50);
			ObjName = L"F2 = 사각형";
			
			break;
		case 2:
			BeginPath(hdc); //별그리기
			//MoveToEx(hdc, mouse_pos.x - 30, mouse_pos.y - 60, NULL);	//1
			//LineTo(hdc, mouse_pos.x, mouse_pos.y - 30);			//2
			//LineTo(hdc, mouse_pos.x + 30, mouse_pos.y - 60);
			//LineTo(hdc, mouse_pos.x + 30, mouse_pos.y - 30);
			//LineTo(hdc, mouse_pos.x + 60, mouse_pos.y - 30);
			//LineTo(hdc, mouse_pos.x + 30, mouse_pos.y);
			//LineTo(hdc, mouse_pos.x + 60, mouse_pos.y + 30);
			//LineTo(hdc, mouse_pos.x + 30, mouse_pos.y + 30);
			//LineTo(hdc, mouse_pos.x + 30, mouse_pos.y + 60);	//1
			//LineTo(hdc, mouse_pos.x, mouse_pos.y + 30);			//2
			//LineTo(hdc, mouse_pos.x - 30, mouse_pos.y + 60);
			//LineTo(hdc, mouse_pos.x - 30, mouse_pos.y + 30);
			//LineTo(hdc, mouse_pos.x - 60, mouse_pos.y + 30);
			//LineTo(hdc, mouse_pos.x - 30, mouse_pos.y);
			//LineTo(hdc, mouse_pos.x - 60, mouse_pos.y - 30);
			//LineTo(hdc, mouse_pos.x - 30, mouse_pos.y - 30);
			MoveToEx(hdc, mouse_pos.x, mouse_pos.y - 17, NULL);	//1
			LineTo(hdc, mouse_pos.x + 17, mouse_pos.y - 4);			//2
			LineTo(hdc, mouse_pos.x + 10, mouse_pos.y + 17);
			LineTo(hdc, mouse_pos.x - 10, mouse_pos.y + 17);
			LineTo(hdc, mouse_pos.x - 17, mouse_pos.y - 4);
			LineTo(hdc, mouse_pos.x, mouse_pos.y - 17);
			//LineTo(hdc, mouse_pos.x + 17, mouse_pos.y - 30);
			LineTo(hdc, mouse_pos.x + 26, mouse_pos.y - 37);
			LineTo(hdc, mouse_pos.x, mouse_pos.y + 47);
			LineTo(hdc, mouse_pos.x - 26, mouse_pos.y - 37);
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

		if (is_RClick)
		{
			myBrush = (HBRUSH)SelectObject(hdc, oldBrush);
			myPen = (HPEN)SelectObject(hdc, oldPen);
			DeleteObject(myBrush);
			DeleteObject(myPen);
		}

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
