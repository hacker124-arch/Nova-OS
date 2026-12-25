#define UNICODE
#define _UNICODE
#include <windows.h>
#include <shellapi.h>
#include <windowsx.h>
#include <cwchar>
#include <string>
static bool g_startOpen=false;
static const COLORREF BG=RGB(38,40,44), PANEL=RGB(51,54,59), HOVER=RGB(65,68,74), FG=RGB(242,243,245), MUTED=RGB(177,181,188);
static void roundBox(HDC d,RECT r,int rad,COLORREF c){HBRUSH b=CreateSolidBrush(c);HPEN p=CreatePen(PS_NULL,0,c);auto ob=SelectObject(d,b);auto op=SelectObject(d,p);RoundRect(d,r.left,r.top,r.right,r.bottom,rad,rad);SelectObject(d,ob);SelectObject(d,op);DeleteObject(b);DeleteObject(p);}
static void label(HDC d,int x,int y,const wchar_t*s,int z,COLORREF c,bool bold=false){HFONT f=CreateFontW(-z,0,0,0,bold?FW_SEMIBOLD:FW_NORMAL,FALSE,FALSE,FALSE,DEFAULT_CHARSET,OUT_DEFAULT_PRECIS,CLIP_DEFAULT_PRECIS,CLEARTYPE_QUALITY,DEFAULT_PITCH|FF_SWISS,L"Segoe UI");auto old=SelectObject(d,f);SetBkMode(d,TRANSPARENT);SetTextColor(d,c);TextOutW(d,x,y,s,(int)wcslen(s));SelectObject(d,old);DeleteObject(f);}
static RECT menuRect(RECT c){return RECT{18,c.bottom-48-340,360,c.bottom-60};}
static void paint(HWND w,HDC d){RECT c;GetClientRect(w,&c);HBRUSH b=CreateSolidBrush(BG);FillRect(d,&c,b);DeleteObject(b);
 label(d,42,34,L"NOVA",34,FG,true);label(d,44,78,L"A calmer desktop.",16,MUTED);label(d,44,124,L"Welcome to Nova OS",23,FG,true);label(d,44,160,L"Your workspace is ready.",15,MUTED);
 RECT bar{0,c.bottom-48,c.right,c.bottom};b=CreateSolidBrush(RGB(29,31,35));FillRect(d,&bar,b);DeleteObject(b);
 RECT start{12,c.bottom-42,112,c.bottom-6};roundBox(d,start,12,g_startOpen?HOVER:PANEL);label(d,32,c.bottom-34,L"Nova",16,FG,true);label(d,c.right-110,c.bottom-33,L"Nova OS",14,MUTED);
 if(g_startOpen){RECT m=menuRect(c);roundBox(d,m,18,PANEL);label(d,40,m.top+22,L"Start",23,FG,true);label(d,40,m.top+58,L"PINNED",11,MUTED,true);
 RECT a{34,m.top+82,344,m.top+138};roundBox(d,a,12,HOVER);label(d,54,m.top+99,L"File Explorer",16,FG,true);
 RECT q{34,m.top+146,344,m.top+202};roundBox(d,q,12,HOVER);label(d,54,m.top+163,L"Disk Management",16,FG,true);
 RECT z{34,m.top+210,344,m.top+266};roundBox(d,z,12,HOVER);label(d,54,m.top+227,L"Boot Icon Changer",16,FG,true);
 label(d,40,m.bottom-30,L"Power",14,MUTED);}
}
static void launch(const wchar_t*s){ShellExecuteW(nullptr,L"open",s,nullptr,nullptr,SW_SHOWNORMAL);}
static LRESULT CALLBACK proc(HWND w,UINT m,WPARAM wp,LPARAM lp){switch(m){
case WM_ERASEBKGND:return 1;
case WM_PAINT:{PAINTSTRUCT p;HDC d=BeginPaint(w,&p);paint(w,d);EndPaint(w,&p);return 0;}
case WM_LBUTTONUP:{int x=GET_X_LPARAM(lp),y=GET_Y_LPARAM(lp);RECT c;GetClientRect(w,&c);if(y>=c.bottom-52&&x<125){g_startOpen=!g_startOpen;InvalidateRect(w,nullptr,TRUE);return 0;}if(g_startOpen){RECT r=menuRect(c);if(y>=r.top+82&&y<r.top+138)launch(L"explorer.exe");else if(y>=r.top+146&&y<r.top+202)launch(L"nova-disk-management.exe");else if(y>=r.top+210&&y<r.top+266)launch(L"nova-boot-icon-changer.exe");g_startOpen=false;InvalidateRect(w,nullptr,TRUE);return 0;}return 0;}
case WM_KEYDOWN:if((wp==VK_ESCAPE||wp==VK_LWIN||wp==VK_RWIN)&&g_startOpen){g_startOpen=false;InvalidateRect(w,nullptr,TRUE);return 0;}if(wp==VK_LWIN||wp==VK_RWIN){g_startOpen=true;InvalidateRect(w,nullptr,TRUE);return 0;}break;
case WM_SIZE:InvalidateRect(w,nullptr,TRUE);return 0;
case WM_DESTROY:PostQuitMessage(0);return 0;}return DefWindowProcW(w,m,wp,lp);}
int WINAPI wWinMain(HINSTANCE h,HINSTANCE,PWSTR,int){WNDCLASSW c{};c.lpfnWndProc=proc;c.hInstance=h;c.lpszClassName=L"NovaDesktopShell";c.hCursor=LoadCursorW(nullptr,IDC_ARROW);c.hbrBackground=(HBRUSH)(COLOR_WINDOW+1);if(!RegisterClassW(&c))return 1;HWND w=CreateWindowExW(0,c.lpszClassName,L"Nova OS",WS_POPUP,0,0,GetSystemMetrics(SM_CXSCREEN),GetSystemMetrics(SM_CYSCREEN),nullptr,nullptr,h,nullptr);if(!w)return 2;ShowWindow(w,SW_SHOW);UpdateWindow(w);MSG msg;while(GetMessageW(&msg,nullptr,0,0)>0){TranslateMessage(&msg);DispatchMessageW(&msg);}return (int)msg.wParam;}