#define UNICODE
#define _UNICODE
#include <windows.h>
#include <shellapi.h>
static const wchar_t* CLASS_NAME=L"NovaShellWindow";
static HBRUSH bgBrush=nullptr;
static void roundControl(HWND h,int radius=12){RECT r{};GetWindowRect(h,&r);int w=r.right-r.left,hh=r.bottom-r.top;HRGN region=CreateRoundRectRgn(0,0,w+1,hh+1,radius*2,radius*2);SetWindowRgn(h,region,TRUE);}
static void applyWindowCorners(HWND w,int radius=18){RECT r{};GetWindowRect(w,&r);int width=r.right-r.left,height=r.bottom-r.top;HRGN region=CreateRoundRectRgn(0,0,width+1,height+1,radius*2,radius*2);SetWindowRgn(w,region,TRUE);}
static void launch(const wchar_t* app){ShellExecuteW(nullptr,L"open",app,nullptr,nullptr,SW_SHOWNORMAL);}
static LRESULT CALLBACK WindowProc(HWND w,UINT m,WPARAM wp,LPARAM lp){
 switch(m){
 case WM_SIZE:applyWindowCorners(w,18);return 0;
 case WM_CREATE:{
  CreateWindowW(L"STATIC",L"NOVA OS",WS_CHILD|WS_VISIBLE,36,28,260,48,w,0,0,0);
  CreateWindowW(L"STATIC",L"Your desktop. Your space.",WS_CHILD|WS_VISIBLE,38,72,300,28,w,0,0,0);
  HWND b;
  b=CreateWindowW(L"BUTTON",L"Terminal",WS_CHILD|WS_VISIBLE|BS_PUSHBUTTON,40,130,150,42,w,(HMENU)101,0,0);roundControl(b,12);
  b=CreateWindowW(L"BUTTON",L"Store",WS_CHILD|WS_VISIBLE|BS_PUSHBUTTON,205,130,150,42,w,(HMENU)102,0,0);roundControl(b,12);
  b=CreateWindowW(L"BUTTON",L"Disk Management",WS_CHILD|WS_VISIBLE|BS_PUSHBUTTON,40,185,150,42,w,(HMENU)103,0,0);roundControl(b,12);
  b=CreateWindowW(L"BUTTON",L"Boot Icon Changer",WS_CHILD|WS_VISIBLE|BS_PUSHBUTTON,205,185,150,42,w,(HMENU)104,0,0);roundControl(b,12);
  CreateWindowW(L"STATIC",L"Nova Shell preview  |  Applications launch from the same folder or PATH.",WS_CHILD|WS_VISIBLE,40,255,560,24,w,0,0,0);
  b=CreateWindowW(L"BUTTON",L"Start",WS_CHILD|WS_VISIBLE,12,12,72,30,w,(HMENU)105,0,0);roundControl(b,10);
  return 0;}
 case WM_CTLCOLORSTATIC:case WM_CTLCOLORBTN:{HDC dc=(HDC)wp;SetTextColor(dc,RGB(238,239,241));SetBkColor(dc,RGB(57,60,65));if(m==WM_CTLCOLORSTATIC)SetBkMode(dc,TRANSPARENT);static HBRUSH b=nullptr;if(!b)b=CreateSolidBrush(RGB(57,60,65));return (LRESULT)b;}
 case WM_COMMAND:switch(LOWORD(wp)){case 101:launch(L"nova-terminal.exe");return 0;case 102:launch(L"nova-store.exe");return 0;case 103:launch(L"nova-disk-management.exe");return 0;case 104:launch(L"nova-boot-icon-changer.exe");return 0;case 105:{HMENU menu=CreatePopupMenu();AppendMenuW(menu,MF_STRING,101,L"Terminal");AppendMenuW(menu,MF_STRING,102,L"Store");AppendMenuW(menu,MF_STRING,103,L"Disk Management");AppendMenuW(menu,MF_STRING,104,L"Boot Icon Changer");POINT p{12,42};ClientToScreen(w,&p);TrackPopupMenu(menu,TPM_LEFTALIGN|TPM_TOPALIGN,p.x,p.y,0,w,0);DestroyMenu(menu);return 0;}}break;
 case WM_DESTROY:PostQuitMessage(0);return 0;
 }return DefWindowProcW(w,m,wp,lp);
}
int WINAPI wWinMain(HINSTANCE h,HINSTANCE,PWSTR,int show){WNDCLASSW wc{};wc.lpfnWndProc=WindowProc;wc.hInstance=h;wc.lpszClassName=CLASS_NAME;wc.hCursor=LoadCursor(0,IDC_ARROW);wc.hbrBackground=CreateSolidBrush(RGB(42,44,48));RegisterClassW(&wc);HWND w=CreateWindowExW(0,CLASS_NAME,L"Nova OS | Desktop",WS_OVERLAPPEDWINDOW,CW_USEDEFAULT,CW_USEDEFAULT,660,390,0,0,h,0);if(!w)return 1;applyWindowCorners(w,18);ShowWindow(w,show);MSG msg{};while(GetMessageW(&msg,0,0,0)>0){TranslateMessage(&msg);DispatchMessageW(&msg);}return (int)msg.wParam;}