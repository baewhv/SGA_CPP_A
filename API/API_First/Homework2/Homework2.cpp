// Homework2.cpp : 애플리케이션에 대한 진입점을 정의합니다.
//

#include "framework.h"
#include "Homework2.h"
#include "Data.h"

#define MAX_LOADSTRING 100

#define WIN_WIDTH 1280
#define WIN_HEIGHT 720
#define WIN_CENTER_X (WIN_WIDTH / 2)
#define WIN_CENTER_Y (WIN_HEIGHT / 2)


#define CURRENTWINDOWTYPE WS_OVERLAPPEDWINDOW

// 전역 변수:
HINSTANCE hInst;                                // 현재 인스턴스입니다.
WCHAR szTitle[MAX_LOADSTRING];                  // 제목 표시줄 텍스트입니다.
WCHAR szWindowClass[MAX_LOADSTRING];            // 기본 창 클래스 이름입니다.

// 이 코드 모듈에 포함된 함수의 선언을 전달합니다:
ATOM                MyRegisterClass(HINSTANCE hInstance);
BOOL                InitInstance(HINSTANCE, int);
LRESULT CALLBACK    WndProc(HWND, UINT, WPARAM, LPARAM);
INT_PTR CALLBACK    About(HWND, UINT, WPARAM, LPARAM);

HWND hWnd;
//더블 버퍼링 변수
HDC buffer_hdc;
HBITMAP buffer_bitmap;
void				CreateBackPage(HWND, HINSTANCE, HDC*, HBITMAP*);

//키 입력 변수
#define K_LEFT      1
#define K_RIGHT     2
#define K_UP        4
#define K_DOWN      8
#define K_SPACE     16
#define K_R		    32
UINT key_map = 0;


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
	LoadStringW(hInstance, IDC_HOMEWORK2, szWindowClass, MAX_LOADSTRING);
	MyRegisterClass(hInstance);

	// 애플리케이션 초기화를 수행합니다:
	if (!InitInstance(hInstance, nCmdShow))
	{
		return FALSE;
	}

	HACCEL hAccelTable = LoadAccelerators(hInstance, MAKEINTRESOURCE(IDC_HOMEWORK2));

	MSG msg = {};

	DWORD time_stamp = timeGetTime();
	DWORD delta_time = 0;


	// 기본 메시지 루프입니다:
	while (msg.message != WM_QUIT)
	{
		if (PeekMessage(&msg, nullptr, 0, 0, PM_REMOVE))
		{
			if (!TranslateAccelerator(msg.hwnd, hAccelTable, &msg))
			{
				TranslateMessage(&msg);
				DispatchMessage(&msg);
			}
		}
		DWORD current_time = timeGetTime();

		delta_time += current_time - time_stamp;
		if (delta_time >= 17)
		{
			delta_time = 0;
			//key map
			if (key_map != 0)
			{
				if ((key_map & K_LEFT) != 0)
				{
				}
				if ((key_map & K_RIGHT) != 0)
				{
				}
				if ((key_map & K_UP) != 0)
				{
				}
				if ((key_map & K_DOWN) != 0)
				{
				}
				if ((key_map & K_SPACE) != 0)
				{
				}
				if ((key_map & K_R) != 0)
				{
				}
			}

			InvalidateRect(hWnd, NULL, false);

			RECT rect;
			GetClientRect(hWnd, &rect);
			FillRect(buffer_hdc, &rect, (HBRUSH)GetStockObject(WHITE_BRUSH));
		}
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
	wcex.hIcon = LoadIcon(hInstance, MAKEINTRESOURCE(IDI_HOMEWORK2));
	wcex.hCursor = LoadCursor(nullptr, IDC_ARROW);
	wcex.hbrBackground = (HBRUSH)(COLOR_WINDOW + 1);
	wcex.lpszMenuName = MAKEINTRESOURCEW(IDC_HOMEWORK2);
	wcex.lpszClassName = szWindowClass;
	wcex.hIconSm = LoadIcon(wcex.hInstance, MAKEINTRESOURCE(IDI_SMALL));

	return RegisterClassExW(&wcex);
}

BOOL InitInstance(HINSTANCE hInstance, int nCmdShow)
{
	hInst = hInstance;
	RECT rect = { 0, 0, WIN_WIDTH, WIN_HEIGHT };

	AdjustWindowRect(&rect, CURRENTWINDOWTYPE, true);

	hWnd = CreateWindowW(szWindowClass, szTitle, CURRENTWINDOWTYPE,
		100,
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
	case WM_CREATE:
	{
		CreateBackPage(hWnd, hInst, &buffer_hdc, &buffer_bitmap);
	}
	break;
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
		EndPaint(hWnd, &ps);
	}
	break;
	case WM_KEYDOWN:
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
		case VK_SPACE:
		{
			key_map |= K_SPACE;
		}
		break;
		case 'R' || 'r':
		{
			key_map |= K_R;
		}
		break;
		}

	}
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
		case VK_SPACE:
		{
			key_map &= ~K_SPACE;
		}
		break;
		case 'R' || 'r':
		{
			key_map &= ~K_R;
		}
		break;
		}

	}
	break;

	case WM_DESTROY:
		PostQuitMessage(0);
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

void CreateBackPage(HWND hWnd, HINSTANCE hInst, HDC* memDC, HBITMAP* memBitmap)
{
	HDC hdc = GetDC(hWnd);
	*memDC = CreateCompatibleDC(hdc);
	RECT rect;
	GetClientRect(hWnd, &rect);

	*memBitmap = CreateCompatibleBitmap(hdc, rect.right, rect.bottom);
	(HBITMAP)SelectObject(*memDC, *memBitmap);

	FillRect(*memDC, &rect, (HBRUSH)GetStockObject(WHITE_BRUSH));
	ReleaseDC(hWnd, hdc);
}