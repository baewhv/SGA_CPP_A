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

#define GAMEBOARD_SIZE_X 10
#define GAMEBOARD_SIZE_Y 10

#define CURRENTWINDOWTYPE WS_OVERLAPPEDWINDOW

#define STONE_COUNT (int)(sizeof(objData)/sizeof(objData[0]))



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

void				ResetGame();
bool				CheckMove(int x, int y, int direction);
int Stones[10][10];

//키 입력 변수
#define K_LEFT      1
#define K_RIGHT     2
#define K_UP        4
#define K_DOWN      8
#define K_SPACE     16
#define K_R		    32
#define K_ESCAPE    64
UINT key_map = 0;

#define M_LEFT      0
#define M_RIGHT     1
#define M_UP        2
#define M_DOWN      3

struct FPOINT
{
	int x;
	int y;
} char_pos = { WIN_WIDTH / 2, WIN_HEIGHT / 2 };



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

	ResetGame();

	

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
		//TODO : 키입력 테스트 부분
		{
			HFONT hFont = CreateFont(15, 0, 0, 0, FW_NORMAL, false, false, false, DEFAULT_CHARSET,           // CharSet
				OUT_DEFAULT_PRECIS,
				CLIP_DEFAULT_PRECIS,
				DEFAULT_QUALITY,
				DEFAULT_PITCH | FF_SWISS,
				L"JetBrains Mono");
			HFONT hOldFont = (HFONT)SelectObject(hdc, hFont);
			const TCHAR* bit_stringLabel = L"    r _ ↓ ↑ → ←";
			wchar_t bit_string[17];
			for (int i = 7; i >= 0; i--) {
				bit_string[17 - (i * 2 + 3)] = (key_map & (1 << i)) ? L'1' : L'0';
				bit_string[17 - (i * 2 + 3) + 1] = L' ';
			}
			bit_string[16] = L'\0'; // null 문자 추가
			// 문자열을 텍스트로 출력

			TextOutW(hdc, 10, 0, bit_stringLabel, (int)wcslen(bit_stringLabel));
			TextOutW(hdc, 10, 15, bit_string, (int)wcslen(bit_string));
			wchar_t buffer[50];
			swprintf(buffer, 50, L"%d", char_pos.x);
			TextOutW(hdc, 10, 30, L"X :", (int)wcslen(L"X :"));
			TextOutW(hdc, 30, 30, buffer, (int)wcslen(buffer));
			swprintf(buffer, 50, L"%d", char_pos.y);
			TextOutW(hdc, 10, 45, L"Y :", (int)wcslen(L"Y :"));
			TextOutW(hdc, 30, 45, buffer, (int)wcslen(buffer));


			SelectObject(hdc, hOldFont);
			DeleteObject(hFont);
		}


		int game_tile_x = WIN_CENTER_X / (GAMEBOARD_SIZE_X + 2);
		int game_tile_y = WIN_HEIGHT / (GAMEBOARD_SIZE_Y + 2);

		HBRUSH RoadBrush = CreateSolidBrush(RGB(255, 255, 255));
		HBRUSH CharBrush = CreateSolidBrush(RGB(0, 0, 255));
		HBRUSH WallBrush = CreateSolidBrush(RGB(127, 127, 127));
		HBRUSH HomeBrush = CreateSolidBrush(RGB(0, 180, 180));
		HBRUSH StoneBrush = CreateSolidBrush(RGB(160, 52, 200));
		HBRUSH HStoneBrush = CreateSolidBrush(RGB(120, 20, 100));
		HBRUSH oldBrush = (HBRUSH)SelectObject(buffer_hdc, RoadBrush);

		//맵 그리기
		for (int i = 0; i < GAMEBOARD_SIZE_Y; i++)
		{
			for (int j = 0; j < GAMEBOARD_SIZE_X; j++)
			{
				int left = WIN_CENTER_X + ((j - GAMEBOARD_SIZE_X / 2) * game_tile_x);
				int top = WIN_CENTER_Y + ((i - GAMEBOARD_SIZE_Y / 2) * game_tile_y);
				int right = WIN_CENTER_X + ((j - GAMEBOARD_SIZE_X / 2 + 1) * game_tile_x) + 1;
				int bottom = WIN_CENTER_Y + ((i - GAMEBOARD_SIZE_Y / 2 + 1) * game_tile_y) + 1;
				switch (tileData[i][j])
				{

				case road:
					SelectObject(buffer_hdc, RoadBrush);
					Rectangle(buffer_hdc, left, top, right, bottom);
					break;
				case wall:
					SelectObject(buffer_hdc, WallBrush);
					Rectangle(buffer_hdc, left, top, right, bottom);
					Rectangle(buffer_hdc, left + 3, top + 3, right - 3, bottom - 3);
					break;
				case home:
					SelectObject(buffer_hdc, HomeBrush);
					Rectangle(buffer_hdc, left, top, right, bottom);

					BeginPath(buffer_hdc);
					MoveToEx(buffer_hdc, left + game_tile_x / 2 + 3, top + 5, NULL);
					LineTo(buffer_hdc, left + 3, top + game_tile_y * 0.4f);
					LineTo(buffer_hdc, right - 2, top + game_tile_y * 0.4f);
					EndPath(buffer_hdc);
					StrokeAndFillPath(buffer_hdc);

					if (Stones[i][j] != 1)
					{
					
					BeginPath(buffer_hdc);
					MoveToEx(buffer_hdc, left + game_tile_y * 0.2f, top + game_tile_y * 0.4f, NULL);
					LineTo(buffer_hdc, left + game_tile_y * 0.2f, bottom - 5);
					LineTo(buffer_hdc, right - game_tile_y * 0.2f -1, bottom - 5);
					LineTo(buffer_hdc, right - game_tile_y * 0.2f -1, top + game_tile_y * 0.4f);
					EndPath(buffer_hdc);
					}

					StrokeAndFillPath(buffer_hdc);
					break;
				}

			}
		}

		//char_pos
		{
			int posX = WIN_CENTER_X + ((char_pos.x - GAMEBOARD_SIZE_X / 2) * game_tile_x) + game_tile_x / 2;
			int posY = WIN_CENTER_Y + ((char_pos.y - GAMEBOARD_SIZE_Y / 2) * game_tile_y) + game_tile_y / 2;

			SelectObject(buffer_hdc, CharBrush);
			BeginPath(buffer_hdc);
			MoveToEx(buffer_hdc, posX, posY - 8, NULL);
			LineTo(buffer_hdc, posX + 8, posY - 2);
			LineTo(buffer_hdc, posX + 5, posY + 8);
			LineTo(buffer_hdc, posX - 5, posY + 8);
			LineTo(buffer_hdc, posX - 8, posY - 2);
			LineTo(buffer_hdc, posX, posY - 8);
			LineTo(buffer_hdc, posX + 13, posY - 19);
			LineTo(buffer_hdc, posX, posY + 24);
			LineTo(buffer_hdc, posX - 13, posY - 19);
			LineTo(buffer_hdc, posX + 21, posY + 8);
			LineTo(buffer_hdc, posX - 21, posY + 8);
			EndPath(buffer_hdc);

			StrokeAndFillPath(buffer_hdc);
		}

		for (int i = 0; i < GAMEBOARD_SIZE_Y; i++)
		{
			for (int j = 0; j < GAMEBOARD_SIZE_X; j++)
			{
				if (Stones[i][j] == 1)
				{
					if (tileData[i][j] == home)
					{

						SelectObject(buffer_hdc, HStoneBrush);
					}
					else
					{
						SelectObject(buffer_hdc, StoneBrush);
					}
					Ellipse(buffer_hdc,
						WIN_CENTER_X + ((j - GAMEBOARD_SIZE_X / 2) * game_tile_x) + 3,
						WIN_CENTER_Y + ((i - GAMEBOARD_SIZE_Y / 2) * game_tile_y) + 3,
						WIN_CENTER_X + ((j - GAMEBOARD_SIZE_X / 2 + 1) * game_tile_x) -2,
						WIN_CENTER_Y + ((i - GAMEBOARD_SIZE_Y / 2 + 1) * game_tile_y) -2
					);
				}
			}
		}

		SelectObject(buffer_hdc, oldBrush);
		DeleteObject(CharBrush);
		DeleteObject(WallBrush);
		DeleteObject(RoadBrush);
		DeleteObject(HomeBrush);
		DeleteObject(StoneBrush);
		DeleteObject(HStoneBrush);


		RECT rect;
		GetClientRect(hWnd, &rect);

		BitBlt(hdc, 0, 0, rect.right, rect.bottom, buffer_hdc, 0, 0, SRCCOPY);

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
		case 'R':
		case 'r':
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
			if (CheckMove(char_pos.x - 1, char_pos.y, M_LEFT))
				char_pos.x -= 1;
		}
		break;
		case VK_RIGHT:
		{
			key_map &= ~K_RIGHT;
			if (CheckMove(char_pos.x + 1, char_pos.y, M_RIGHT))
				char_pos.x += 1;
		}
		break;
		case VK_UP:
		{
			key_map &= ~K_UP;
			if (CheckMove(char_pos.x, char_pos.y - 1, M_UP))
				char_pos.y -= 1;

		}
		break;
		case VK_DOWN:
		{
			key_map &= ~K_DOWN;
			if (CheckMove(char_pos.x, char_pos.y + 1, M_DOWN))
				char_pos.y += 1;
		}
		break;
		case VK_SPACE:
		{
			key_map &= ~K_SPACE;
		}
		break;
		case 'R':
		case 'r':
		{
			key_map &= ~K_R;
			ResetGame();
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

void ResetGame()
{
	for (int i = 0; i < GAMEBOARD_SIZE_Y; i++)
	{
		for (int j = 0; j < GAMEBOARD_SIZE_X; j++)
		{
			Stones[i][j] = 0;
		}
	}
	for (int i = 0; i < STONE_COUNT; i++)
	{
		Stones[objData[i][0]][objData[i][1]] = 1;
	}
	for (int i = 0; i < GAMEBOARD_SIZE_Y; i++)
	{
		for (int j = 0; j < GAMEBOARD_SIZE_X; j++)
		{
			if (tileData[i][j] == none)
			{
				char_pos.x = j;
				char_pos.y = i;
			}
		}
	}

}

bool CheckMove(int x, int y, int direction)
{
	if (x < 0 || x > GAMEBOARD_SIZE_X - 1 ||	//맵 최대 범위 체크
		y < 0 || y > GAMEBOARD_SIZE_Y - 1 || tileData[y][x] == wall)
		return false;

	if (Stones[y][x] == 1)
	{
		switch (direction)
		{
		case M_LEFT:
			if (tileData[y][x - 1] == wall ||
				x - 1 < 0 || x - 1 > GAMEBOARD_SIZE_X - 1 ||
				Stones[y][x - 1] == 1)
				return false;
			Stones[y][x] = 0;
			Stones[y][x - 1] = 1;

			break;
		case M_RIGHT:
			if (tileData[y][x + 1] == wall ||
				x + 1 < 0 || x + 1 > GAMEBOARD_SIZE_X - 1 ||
				Stones[y][x + 1] == 1)
				return false;
			Stones[y][x] = 0;
			Stones[y][x + 1] = 1;
			break;
		case M_UP:
			if (tileData[y - 1][x] == wall ||
				y - 1 < 0 || y - 1 > GAMEBOARD_SIZE_Y - 1 ||
				Stones[y - 1][x] == 1)
				return false;
			Stones[y][x] = 0;
			Stones[y - 1][x] = 1;
			break;
		case M_DOWN:
			if (tileData[y + 1][x] == wall ||
				y + 1 < 0 || y + 1 > GAMEBOARD_SIZE_Y - 1 ||
				Stones[y + 1][x] == 1)
				return false;
			Stones[y][x] = 0;
			Stones[y + 1][x] = 1;
			break;
		}
	}

	return true;
}