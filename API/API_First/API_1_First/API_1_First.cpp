// API_First.cpp : 애플리케이션에 대한 진입점을 정의합니다.
//

#include "framework.h"
#include "API_1_First.h"

#define MAX_LOADSTRING 100

// 전역 변수:
HINSTANCE hInst;                                // 현재 인스턴스입니다.
WCHAR szTitle[MAX_LOADSTRING];                  // 제목 표시줄 텍스트입니다.
WCHAR szWindowClass[MAX_LOADSTRING];            // 기본 창 클래스 이름입니다.

// 이 코드 모듈에 포함된 함수의 선언을 전달합니다:
ATOM                MyRegisterClass(HINSTANCE hInstance);
BOOL                InitInstance(HINSTANCE, int);
LRESULT CALLBACK    WndProc(HWND, UINT, WPARAM, LPARAM);  //window Procedure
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
    LoadStringW(hInstance, IDS_APP_TITLE, szTitle, MAX_LOADSTRING);         //타이틀 주소.
    LoadStringW(hInstance, IDC_API1FIRST, szWindowClass, MAX_LOADSTRING);    //
    MyRegisterClass(hInstance);
    //Resource.h에 기록된 값을 주소로 하여 각 항목 주소에 접근.
    

    // 애플리케이션 초기화를 수행합니다:
    if (!InitInstance (hInstance, nCmdShow))
    {
        return FALSE;
    }

    HACCEL hAccelTable = LoadAccelerators(hInstance, MAKEINTRESOURCE(IDC_API1FIRST));

    MSG msg;

    // 기본 메시지 루프입니다:
    while (GetMessage(&msg, nullptr, 0, 0))
    {
        if (!TranslateAccelerator(msg.hwnd, hAccelTable, &msg))
        {
            TranslateMessage(&msg);
            DispatchMessage(&msg);
        }
    }

    return (int) msg.wParam;
}



//
//  함수: MyRegisterClass()
//
//  용도: 창 클래스를 등록합니다.
//  창을 만들 때 필요한 항목들을 미리 설정하여 이를 관리하는 클래스에 저장.
//  완료된 후 InitInstance() 함수를 통해 실제 윈도우 창을 만듦.
ATOM MyRegisterClass(HINSTANCE hInstance)
{
    WNDCLASSEXW wcex;  //설정을 저장할 인스턴스 객체.

    //창을 만들 때 필요한 항목들. 스타일, 아이톰 등.
    wcex.cbSize = sizeof(WNDCLASSEX);

    wcex.style          = CS_HREDRAW | CS_VREDRAW;
    wcex.lpfnWndProc    = WndProc;
    wcex.cbClsExtra     = 0;
    wcex.cbWndExtra     = 0;
    wcex.hInstance      = hInstance;
    wcex.hIcon          = LoadIcon(hInstance, MAKEINTRESOURCE(IDI_API1FIRST));
    wcex.hCursor        = LoadCursor(nullptr, IDC_ARROW);
    wcex.hbrBackground  = (HBRUSH)(COLOR_WINDOW+1);
    wcex.lpszMenuName   = MAKEINTRESOURCEW(IDC_API1FIRST);
    wcex.lpszClassName  = szWindowClass;
    wcex.hIconSm        = LoadIcon(wcex.hInstance, MAKEINTRESOURCE(IDI_SMALL));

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

   HWND hWnd = CreateWindowW(szWindowClass, szTitle, WS_OVERLAPPEDWINDOW,
      CW_USEDEFAULT, 0, CW_USEDEFAULT, 0, nullptr, nullptr, hInstance, nullptr);
   //실제로 만들어지는 애플리케이션.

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
//
LRESULT CALLBACK WndProc(HWND hWnd, UINT message, WPARAM wParam, LPARAM lParam)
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
            //칠해질 영역.

            HDC hdc = BeginPaint(hWnd, &ps);
            // TODO: 여기에 hdc를 사용하는 그리기 코드를 추가합니다...

            Rectangle(hdc, 100, 100, 300, 300);
            Rectangle(hdc, 310, 110, 110, 310);
            Ellipse(hdc, 300, 300, 400, 500);
            Ellipse(hdc, 300, 400, 400, 500);
            

            MoveToEx(hdc, 500, 500, NULL);  //선이 시작할 포인터를 이동.
            LineTo(hdc, 600, 500);          //포인터를 기준으로 좌표값만큼 드로잉.
            LineTo(hdc, 520, 580);
            LineTo(hdc, 550, 450);
            LineTo(hdc, 580, 580);
            LineTo(hdc, 500, 500);
            //왼쪽과 위쪽을 0 좌표를 기준으로 하여 얼마나 떨어져있는지 계산.

            HBRUSH myBrush = CreateSolidBrush(RGB(0, 255, 255)); //전경색과 배경색 중 배경색.

            HBRUSH oldBrush = (HBRUSH)SelectObject(hdc, myBrush);  //탬플릿인가보다? 나온것은 HGDIOBJ형으로, 변환해야 한다.
            //myBrush를 제작하여 selectObject함수를 통해 hdc에 등록.
            //hdc가 본래 가지고 있던 브리시를 void* 자료형으로 반환받아서 새로만든 oldbrush에 저장.

            //void* : C 계열에서 존재하는 자료형.
            //이 변수가 가지고 있는 값이 "무엇"의 주소인지는 모르나 주소인것은 확실함.
            //보이드 포인터를 통해 주소로서 값을 이용하는것은 가능하나 데이터 접근은 불가능.
            //데이터에 접근하려면 명시적 형변환이 필요.

            Rectangle(hdc, 500, 100, 600, 200);
            Ellipse(hdc, 500, 200, 600, 300);
            //브러시를 다시 바꾸기 전까지 계속 적용.

            HPEN myPen = CreatePen(PS_DOT, 2, RGB(128, 0, 255));
            //HBrush = 면적을 색칠
            //HPen = 선(테두리)를 칠함.
            //iStyle = 선의 형태. solid - 직선, dash - 끊어진 실선, dot - 점선, null - 선 없음

            //cWidth = 선을 그릴 땐 점들을 좌표에 이어 찍는 구조로 설정한 너비만큼 두껍게 칠함. 이 값이 2 이상이면 정상적으로 작동하지 않을 수 있다.

            HPEN oldPen = (HPEN)SelectObject(hdc, myPen);

            BeginPath(hdc);
            //지금부터 선을 통해 그리는 범위를 영역으로 지정함.

            MoveToEx(hdc, 100, 400, NULL);
            LineTo(hdc, 150, 450);
            LineTo(hdc, 100, 500);
            LineTo(hdc, 50, 450);
            //LineTo(hdc, 100, 400);
            //선으로 도형을 만들었지만 속은 채워지지 않음.

            EndPath(hdc);
            //영역 설정 종료.
            StrokeAndFillPath(hdc);


            BeginPath(hdc); //별그리기
            MoveToEx(hdc, 700, 500, NULL);  
            LineTo(hdc, 800, 500);          
            LineTo(hdc, 720, 580);
            LineTo(hdc, 750, 450);
            LineTo(hdc, 780, 580);
            LineTo(hdc, 700, 500);
            EndPath(hdc);
            //영역 설정 종료.
            StrokeAndFillPath(hdc);
            //FillPath(hdc);

            //사용이 끝난, 브러시/펜은 기존 브러시/펜을 사용하도록 selectObject를 하고
            //새로 만들었던 브러시/펜은 DeleteObject로 할당 해제해야한다.

            myBrush = (HBRUSH)SelectObject(hdc, oldBrush);
            myPen = (HPEN)SelectObject(hdc, oldPen);
            DeleteObject(myBrush);
            DeleteObject(myPen);

            
            TextOut(hdc, 50, 50, L"Hello, API World!", wcslen(L"Hello, API World!"));
            //텍스트는 도형과 무관. HBrush, HPen로 색상 변경 불가.
            SetTextColor(hdc, RGB(0xff, 0, 0));
            //0x = 16진수. ff = 255

            const TCHAR* new_string = L"다시 한번 우려먹는 Hello, API World";
            //TCHAR(WCHAR) = 문자 하나에 2byte를 투자하는 자료형. (유니코드)
            TextOutW(hdc, 50, 70, new_string, wcslen(new_string));
            
           

            EndPaint(hWnd, &ps);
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
