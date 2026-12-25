#include <windows.h>
#include <string>
static HWND output;
static void refresh() {
    SetWindowTextW(output,L"");
    DWORD mask=GetLogicalDrives();
    for(wchar_t d=L'A';d<=L'Z';++d) if(mask & (1u<<(d-L'A'))) {
        wchar_t root[]={d,L':',L'\\',0};
        UINT type=GetDriveTypeW(root);
        const wchar_t* kind=type==DRIVE_FIXED?L"Fixed":type==DRIVE_REMOVABLE?L"Removable":type==DRIVE_REMOTE?L"Network":type==DRIVE_CDROM?L"Optical":L"Other";
        ULARGE_INTEGER freeBytes{}, totalBytes{};
        std::wstring row=root; row+=L"  |  "; row+=kind;
        if(GetDiskFreeSpaceExW(root,&freeBytes,&totalBytes,nullptr)) {
            row+=L"  |  Total: "; row+=std::to_wstring(totalBytes.QuadPart/(1024ull*1024*1024)); row+=L" GB  |  Free: ";
            row+=std::to_wstring(freeBytes.QuadPart/(1024ull*1024*1024)); row+=L" GB";
        }
        row+=L"\r\n";
        int n=GetWindowTextLengthW(output); SendMessageW(output,EM_SETSEL,n,n); SendMessageW(output,EM_REPLACESEL,FALSE,(LPARAM)row.c_str());
    }
}
static LRESULT CALLBACK Proc(HWND w,UINT m,WPARAM wp,LPARAM lp){
    switch(m){
    case WM_CREATE:
        CreateWindowW(L"STATIC",L"NOVA DISK MANAGEMENT",WS_CHILD|WS_VISIBLE,18,16,420,28,w,0,0,0);
        output=CreateWindowW(L"EDIT",L"",WS_CHILD|WS_VISIBLE|WS_BORDER|ES_MULTILINE|ES_READONLY|WS_VSCROLL,18,55,540,250,w,(HMENU)10,0,0);
        CreateWindowW(L"BUTTON",L"Refresh",WS_CHILD|WS_VISIBLE,18,320,100,32,w,(HMENU)11,0,0);
        CreateWindowW(L"STATIC",L"Read-only preview. No partition or format operations are performed.",WS_CHILD|WS_VISIBLE,132,326,430,22,w,0,0,0);
        refresh(); return 0;
    case WM_COMMAND: if(LOWORD(wp)==11){refresh();return 0;} break;
    case WM_DESTROY:PostQuitMessage(0);return 0;
    }return DefWindowProcW(w,m,wp,lp);
}
int WINAPI wWinMain(HINSTANCE h,HINSTANCE,PWSTR,int show){
    WNDCLASSW c{};c.lpfnWndProc=Proc;c.hInstance=h;c.lpszClassName=L"NovaDiskManagement";c.hCursor=LoadCursor(0,IDC_ARROW);c.hbrBackground=(HBRUSH)(COLOR_WINDOW+1);RegisterClassW(&c);
    HWND w=CreateWindowW(L"NovaDiskManagement",L"Nova Disk Management",WS_OVERLAPPEDWINDOW,CW_USEDEFAULT,CW_USEDEFAULT,600,420,0,0,h,0);
    if(!w)return 1;ShowWindow(w,show);MSG msg{};while(GetMessageW(&msg,0,0,0)>0){TranslateMessage(&msg);DispatchMessageW(&msg);}return (int)msg.wParam;
}