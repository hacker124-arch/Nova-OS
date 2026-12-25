#include <windows.h>
#include <commdlg.h>
static HBITMAP preview=nullptr;
static HWND canvas=nullptr, pathText=nullptr;
static void choose(HWND w){
    wchar_t file[MAX_PATH]=L"";
    OPENFILENAMEW ofn{};ofn.lStructSize=sizeof(ofn);ofn.hwndOwner=w;ofn.lpstrFilter=L"Icon files (*.ico)\0*.ico\0All files (*.*)\0*.*\0";ofn.lpstrFile=file;ofn.nMaxFile=MAX_PATH;ofn.Flags=OFN_FILEMUSTEXIST|OFN_PATHMUSTEXIST;
    if(GetOpenFileNameW(&ofn)){
        HICON icon=(HICON)LoadImageW(nullptr,file,IMAGE_ICON,96,96,LR_LOADFROMFILE);
        if(!icon){MessageBoxW(w,L"Windows could not load this icon file.",L"Nova Boot Icon Changer",MB_ICONWARNING);return;}
        SetWindowTextW(pathText,file); SendMessageW(canvas,STM_SETICON,(WPARAM)icon,0);
    }
}
static LRESULT CALLBACK Proc(HWND w,UINT m,WPARAM wp,LPARAM lp){
    switch(m){
    case WM_CREATE:
        CreateWindowW(L"STATIC",L"NOVA BOOT ICON CHANGER",WS_CHILD|WS_VISIBLE,20,16,430,30,w,0,0,0);
        CreateWindowW(L"STATIC",L"Choose an .ico file to preview:",WS_CHILD|WS_VISIBLE,20,55,300,22,w,0,0,0);
        pathText=CreateWindowW(L"EDIT",L"",WS_CHILD|WS_VISIBLE|WS_BORDER|ES_AUTOHSCROLL,20,82,430,26,w,0,0,0);
        CreateWindowW(L"BUTTON",L"Browse...",WS_CHILD|WS_VISIBLE,462,80,100,30,w,(HMENU)1,0,0);
        canvas=CreateWindowW(L"STATIC",L"No icon selected",WS_CHILD|WS_VISIBLE|SS_ICON|SS_CENTERIMAGE|WS_BORDER,205,135,120,120,w,0,0,0);
        CreateWindowW(L"STATIC",L"Preview only: bootloader integration and Apply/Restore are not implemented yet.",WS_CHILD|WS_VISIBLE,20,285,550,42,w,0,0,0);
        return 0;
    case WM_COMMAND:if(LOWORD(wp)==1){choose(w);return 0;}break;
    case WM_DESTROY:PostQuitMessage(0);return 0;
    }return DefWindowProcW(w,m,wp,lp);
}
int WINAPI wWinMain(HINSTANCE h,HINSTANCE,PWSTR,int show){
    WNDCLASSW c{};c.lpfnWndProc=Proc;c.hInstance=h;c.lpszClassName=L"NovaBootIconChanger";c.hCursor=LoadCursor(0,IDC_ARROW);c.hbrBackground=(HBRUSH)(COLOR_WINDOW+1);RegisterClassW(&c);
    HWND w=CreateWindowW(L"NovaBootIconChanger",L"Nova Boot Icon Changer",WS_OVERLAPPEDWINDOW,CW_USEDEFAULT,CW_USEDEFAULT,600,390,0,0,h,0);
    if(!w)return 1;ShowWindow(w,show);MSG msg{};while(GetMessageW(&msg,0,0,0)>0){TranslateMessage(&msg);DispatchMessageW(&msg);}return (int)msg.wParam;
}