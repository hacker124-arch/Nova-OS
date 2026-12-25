#include <windows.h>
#include <iostream>
#include <string>
#include <cstdlib>
int main(){
 SetConsoleTitleW(L"Nova Terminal");
 HWND console=GetConsoleWindow();if(console){RECT r{};GetWindowRect(console,&r);SetWindowRgn(console,CreateRoundRectRgn(0,0,r.right-r.left+1,r.bottom-r.top+1,24,24),TRUE);}
 HANDLE out=GetStdHandle(STD_OUTPUT_HANDLE);
 SetConsoleTextAttribute(out,FOREGROUND_RED|FOREGROUND_GREEN|FOREGROUND_BLUE|FOREGROUND_INTENSITY|BACKGROUND_RED|BACKGROUND_GREEN|BACKGROUND_BLUE);
 std::wcout<<L"Nova Terminal 0.1\nNova OS command interface\nType 'help' for built-in commands.\n\n";
 std::wstring line;
 for(;;){
  std::wcout<<L"nova> ";if(!std::getline(std::wcin,line))break;
  if(line==L"exit")break;
  if(line==L"help")std::wcout<<L"Built-ins: help, ver, clear, exit\nOther commands are passed to cmd.exe.\n";
  else if(line==L"ver")std::wcout<<L"Nova OS userland preview 0.1 (AMD64 target)\n";
  else if(line==L"clear"){system("cls");SetConsoleTextAttribute(out,FOREGROUND_RED|FOREGROUND_GREEN|FOREGROUND_BLUE|FOREGROUND_INTENSITY|BACKGROUND_RED|BACKGROUND_GREEN|BACKGROUND_BLUE);}
  else if(!line.empty()){std::wstring command=L"cmd.exe /c "+line;STARTUPINFOW si{};si.cb=sizeof(si);PROCESS_INFORMATION pi{};if(CreateProcessW(nullptr,command.data(),nullptr,nullptr,FALSE,CREATE_NEW_CONSOLE,nullptr,nullptr,&si,&pi)){CloseHandle(pi.hThread);CloseHandle(pi.hProcess);}else std::wcerr<<L"Could not start command (error "<<GetLastError()<<L").\n";}
 }
 return 0;
}