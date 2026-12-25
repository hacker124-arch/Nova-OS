#include <windows.h>
#include <commctrl.h>
static HWND listBox; static HBRUSH themeBrush;
static void addPackage(const wchar_t* name,const wchar_t* detail){int i=(int)SendMessageW(listBox,LB_ADDSTRING,0,(LPARAM)name);SendMessageW(listBox,LB_SETITEMDATA,i,(LPARAM)detail);}
static LRESULT CALLBACK Proc(HWND w,UINT m,WPARAM wp,LPARAM lp){
 switch(m){
 case WM_CREATE:
  themeBrush=CreateSolidBrush(RGB(48,50,54));
  CreateWindowW(L"STATIC",L"NOVA STORE",WS_CHILD|WS_VISIBLE,20,16,400,34,w,0,0,0);
  CreateWindowW(L"STATIC",L"Application catalog preview",WS_CHILD|WS_VISIBLE,22,48,400,22,w,0,0,0);
  listBox=CreateWindowW(L"LISTBOX",L"",WS_CHILD|WS_VISIBLE|WS_BORDER|LBS_NOTIFY|WS_VSCROLL,22,82,430,220,w,(HMENU)10,0,0);
  addPackage(L"Nova Terminal",L"Command-line interface");addPackage(L"Nova Disk Management",L"View mounted volumes and free space");addPackage(L"Nova Boot Icon Changer",L"Preview boot artwork");
  CreateWindowW(L"BUTTON",L"Package information",WS_CHILD|WS_VISIBLE,22,315,170,32,w,(HMENU)11,0,0);
  CreateWindowW(L"STATIC",L"Install service is not connected in this preview.",WS_CHILD|WS_VISIBLE,205,320,360,24,w,(HMENU)12,0,0);return 0;
 case WM_CTLCOLORSTATIC:case WM_CTLCOLORBTN:case WM_CTLCOLOREDIT:case WM_CTLCOLORLISTBOX:{HDC dc=(HDC)wp;SetTextColor(dc,RGB(232,233,235));SetBkColor(dc,RGB(48,50,54));if(m==WM_CTLCOLORSTATIC)SetBkMode(dc,TRANSPARENT);return (LRESULT)themeBrush;}
 case WM_COMMAND:if(LOWORD(wp)==11){int i=(int)SendMessageW(listBox,LB_GETCURSEL,0,0);if(i!=LB_ERR){wchar_t name[256]{};SendMessageW(listBox,LB_GETTEXT,i,(LPARAM)name);MessageBoxW(w,name,L"Package selected",MB_OK|MB_ICONINFORMATION);}else MessageBoxW(w,L"Select a package first.",L"Nova Store",MB_OK);}return 0;
 case WM_DESTROY:if(themeBrush)DeleteObject(themeBrush);PostQuitMessage(0);return 0;
 }return DefWindowProcW(w,m,wp,lp);
}
int WINAPI wWinMain(HINSTANCE h,HINSTANCE,PWSTR,int show){INITCOMMONCONTROLSEX ic{sizeof(ic),ICC_STANDARD_CLASSES};InitCommonControlsEx(&ic);WNDCLASSW c{};c.lpfnWndProc=Proc;c.hInstance=h;c.lpszClassName=L"NovaStore";c.hCursor=LoadCursor(0,IDC_ARROW);c.hbrBackground=CreateSolidBrush(RGB(42,44,48));RegisterClassW(&c);HWND w=CreateWindowW(L"NovaStore",L"Nova Store",WS_OVERLAPPEDWINDOW,CW_USEDEFAULT,CW_USEDEFAULT,590,410,0,0,h,0);if(!w)return 1;ShowWindow(w,show);MSG msg{};while(GetMessageW(&msg,0,0,0)>0){TranslateMessage(&msg);DispatchMessageW(&msg);}return (int)msg.wParam;}