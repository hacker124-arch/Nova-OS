#define UNICODE
#define _UNICODE
#include <windows.h>
#include <shlobj.h>
#include <string>
#include <filesystem>

namespace fs = std::filesystem;

static std::wstring ExeDir() {
    wchar_t path[MAX_PATH]{};
    GetModuleFileNameW(nullptr, path, MAX_PATH);
    return fs::path(path).parent_path().wstring();
}

int WINAPI wWinMain(HINSTANCE, HINSTANCE, PWSTR, int) {
    const fs::path dir = ExeDir();
    const fs::path driver = dir / L"vmx_svga.sys";
    const fs::path inf = dir / L"vmx_svga.inf";

    if (!IsUserAnAdmin()) {
        MessageBoxW(nullptr,
            L"Run Nova Driver Installer as Administrator.\n\nNo system files have been changed.",
            L"Nova Driver Installer", MB_ICONWARNING | MB_OK);
        return 1;
    }

    if (!fs::exists(driver)) {
        MessageBoxW(nullptr,
            L"vmx_svga.sys was not found beside the installer.\n\nNo system files have been changed.",
            L"Nova Driver Installer", MB_ICONERROR | MB_OK);
        return 2;
    }

    if (!fs::exists(inf)) {
        MessageBoxW(nullptr,
            L"Installation blocked safely.\n\n"
            L"The current Nova VMware SVGA build has no compatible INF package and has not passed runtime testing.\n"
            L"Copying a SYS file into System32\\drivers does not install a Plug and Play driver.\n\n"
            L"No driver was removed, copied, registered, or loaded.\n"
            L"An INF and a verified LiberNT-compatible driver are required before installation can be enabled.",
            L"Nova Driver Installer", MB_ICONWARNING | MB_OK);
        return 3;
    }

    MessageBoxW(nullptr,
        L"An INF file was found, but this experimental installer intentionally does not remove or replace driver packages.\n\n"
        L"Use a verified, signed package and the Windows Plug and Play driver installation process.",
        L"Nova Driver Installer", MB_ICONWARNING | MB_OK);
    return 4;
}
