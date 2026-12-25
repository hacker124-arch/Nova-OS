#define UNICODE
#define _UNICODE
#include <windows.h>
#include <string>
#include <vector>
static HWND outputBox,inputBox;static HBRUSH background=nullptr;static HFONT uiFont=nullptr;
static void append(const std::wstring& s){int n=GetWindowTextLengthW(outputBox);SendMessageW(outputBox,EM_SETSEL,n,n);SendMessageW(outputBox,EM_REPLACESEL,FALSE,(LPARAM)s.c_str());}
static void roundWindow(HWND w,int radius=18){RECT r{};GetWindowRect(w,&r);SetWindowRgn(w,CreateRoundRectRgn(0,0,r.right-r.left+1,r.bottom-r.top+1,radius*2,radius*2),TRUE);}
static void runCommand(HWND w){int n=GetWindowTextLengthW(inputBox);if(!n)return;std::wstring command(n+1,L'\0');GetWindowTextW(inputBox,command.data(),n+1);command.resize(n);SetWindowTextW(inputBox,L"");append(L"nova> "+command+L"\r\n");
 if(command==L"help"){append(L"Built-ins: help, ver, clear, exit\r\nOther commands open in a separate command window.\r\n");return;}
 if(command==L"ver"){append(L"Nova OS userland preview 0.1 (AMD64 target)\r\n");return;}
 if(command==L"clear"){SetWindowTextW(outputBox,L"");return;}
 if(command==L"exit"){PostMessageW(w,WM_CLOSE,0,0);return;}
 if(!command.empty()){std::wstring line=L"cmd.exe /k "+command;STARTUPINFOW si{};si.cb=sizeof(si);PROCESS_INFORMATION pi{};if(CreateProcessW(nullptr,line.data(),nullptr,nullptr,FALSE,CREATE_NEW_CONSOLE,nullptr,nullptr,&si,&pi)){CloseHandle(pi.hThread);CloseHandle(pi.hProcess);}else append(L"Could not start command.\r\n");}
}
static LRESULT CALLBACK Proc(HWND w,UINT m,WPARAM wp,LPARAM lp){switch(m){
case WM_SIZE:roundWindow(w);return 0;
case WM_CREATE:{
 background=CreateSolidBrush(RGB(39,41,45));uiFont=CreateFontW(16,0,0,0,FW_NORMAL,FALSE,FALSE,FALSE,DEFAULT_CHARSET,OUT_DEFAULT_PRECIS,CLIP_DEFAULT_PRECIS,CLEARTYPE_QUALITY,FIXED_PITCH,L"Consolas");
 outputBox=CreateWindowExW(0,L"EDIT",L"Nova Terminal 0.2\r\nNova OS command interface\r\nType help to see available commands.\r\n\r\n",WS_CHILD|WS_VISIBLE|WS_VSCROLL|ES_MULTILINE|ES_READONLY|ES_AUTOVSCROLL,20,58,700,390,w,(HMENU)10,0,0);
 inputBox=CreateWindowExW(0,L"EDIT",L"",WS_CHILD|WS_VISIBLE|WS_BORDER|ES_AUTOHSCROLL,20,465,600,38,w,(HMENU)11,0,0);
 HWND send=CreateWindowW(L"BUTTON",L"Run",WS_CHILD|WS_VISIBLE|BS_PUSHBUTTON,635,465,85,38,w,(HMENU)12,0,0);SetWindowRgn(send,CreateRoundRectRgn(0,0,86,39,18,18),TRUE);
 SetWindowRgn(outputBox,CreateRoundRectRgn(0,0,701,391,18,18),TRUE);SetWindowRgn(inputBox,CreateRoundRectRgn(0,0,601,39,16,16),TRUE);SendMessageW(outputBox,WM_SETFONT,(WPARAM)uiFont,TRUE);SendMessageW(inputBox,WM_SETFONT,(WPARAM)uiFont,TRUE);SendMessageW(inputBox,EM_SETLIMITTEXT,8192,0);SetFocus(inputBox);return 0;}
case WM_ERASEBKGND:return 1;
case WM_PAINT:{PAINTSTRUCT ps;HDC dc=BeginPaint(w,&ps);RECT r;GetClientRect(w,&r);FillRect(dc,&r,background);SetBkMode(dc,TRANSPARENT);SetTextColor(dc,RGB(239,240,242));HFONT f=CreateFontW(18,0,0,0,FW_BOLD,FALSE,FALSE,FALSE,DEFAULT_CHARSET,OUT_DEFAULT_PRECIS,CLIP_DEFAULT_PRECIS,CLEARTYPE_QUALITY,DEFAULT_PITCH,L"Segoe UI");auto old=SelectObject(dc,f);TextOutW(dc,22,20,L"NOVA TERMINAL",13);SelectObject(dc,old);DeleteObject(f);EndPaint(w,&ps);return 0;}
case WM_CTLCOLOREDIT:{HDC dc=(HDC)wp;SetTextColor(dc,RGB(235,237,239));SetBkColor(dc,RGB(51,54,59));static HBRUSH b=CreateSolidBrush(RGB(51,54,59));return (LRESULT)b;}
case WM_COMMAND:if(LOWORD(wp)==12||(LOWORD(wp)==11&&HIWORD(wp)==EN_KILLFOCUS)){if(LOWORD(wp)==12){runCommand(w);return 0;}}if(LOWORD(wp)==11&&HIWORD(wp)==EN_MAXTEXT)return 0;break;
case WM_DESTROY:if(uiFont)DeleteObject(uiFont);if(background)DeleteObject(background);PostQuitMessage(0);return 0;
}return DefWindowProcW(w,m,wp,lp);}
int WINAPI wWinMain(HINSTANCE h,HINSTANCE,PWSTR,int show){WNDCLASSW c{};c.lpfnWndProc=Proc;c.hInstance=h;c.lpszClassName=L"NovaTerminalWindow";c.hCursor=LoadCursor(0,IDC_IBEAM);c.hbrBackground=(HBRUSH)(COLOR_WINDOW+1);RegisterClassW(&c);HWND w=CreateWindowW(L"NovaTerminalWindow",L"Nova Terminal",WS_OVERLAPPEDWINDOW,CW_USEDEFAULT,CW_USEDEFAULT,770,560,0,0,h,0);if(!w)return 1;roundWindow(w);ShowWindow(w,show);MSG msg{};while(GetMessageW(&msg,0,0,0)>0){TranslateMessage(&msg);DispatchMessageW(&msg);}return (int)msg.wParam;}
