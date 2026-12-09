
#define UNICODE
#define _UNICODE

#include <windows.h>
#include <shlobj.h>
#include <string>

#pragma comment(lib, "shell32.lib")

#define ID_INSTALL 101
#define ID_FOLDER  102

HWND hFolder;

std::wstring GetFolder()
{
    wchar_t path[MAX_PATH];
    GetWindowTextW(hFolder, path, MAX_PATH);
    return path;
}

bool ExtractResource(
    int resourceID,
    const wchar_t* outputPath
)
{
    HRSRC res = FindResourceW(
        GetModuleHandleW(NULL),
        MAKEINTRESOURCEW(resourceID),
        L"FILES"
    );

    if (!res) return false;

    HGLOBAL loaded = LoadResource(
        GetModuleHandleW(NULL), res
    );

    if (!loaded) return false;

    DWORD size = SizeofResource(
        GetModuleHandleW(NULL), res
    );

    void* data = LockResource(loaded);

    HANDLE file = CreateFileW(
        outputPath,
        GENERIC_WRITE,
        0,
        NULL,
        CREATE_ALWAYS,
        FILE_ATTRIBUTE_NORMAL,
        NULL
    );

    if (file == INVALID_HANDLE_VALUE)
        return false;

    DWORD written = 0;

    bool success = WriteFile(
        file, data, size, &written, NULL
    );

    CloseHandle(file);

    return success && written == size;
}


void Install()
{
    std::wstring folder = GetFolder();

    if (folder.empty())
    {
        MessageBoxW(NULL, L"Choisis un dossier.",
            L"FTT Setup", MB_ICONWARNING);
        return;
    }

    std::wstring ftt = folder + L"\\FTT";

    if (!CreateDirectoryW(ftt.c_str(), NULL) &&
        GetLastError() != ERROR_ALREADY_EXISTS)
    {
        MessageBoxW(NULL, L"Impossible de créer FTT.",
            L"Erreur", MB_ICONERROR);
        return;
    }
    
    bool a = ExtractResource(
        101, (ftt + L"\\FTT.exe").c_str()
    );

    bool b = ExtractResource(
        102, (ftt + L"\\KDetector.exe").c_str()
    );

    bool c = ExtractResource(
        103, (ftt + L"\\Config.json").c_str()
    );

    if (a && b && c)
    {
        MessageBoxW(NULL,
            L"Installation de FTT terminee !",
            L"FTT Setup",
            MB_ICONINFORMATION);

        PostMessageW(
            GetActiveWindow(),
            WM_CLOSE, 0, 0
        );
    }
    else
    {
        MessageBoxW(NULL,
            L"Erreur pendant l'installation.",
            L"FTT Setup",
            MB_ICONERROR);
    }
}


LRESULT CALLBACK WindowProc(
    HWND hwnd,
    UINT msg,
    WPARAM wp,
    LPARAM lp
)
{
    switch (msg)
    {
    case WM_CREATE:
    {
        CreateWindowW(
            L"STATIC",
            L"Dossier d'installation :",
            WS_VISIBLE | WS_CHILD,
            20, 20, 250, 25,
            hwnd, NULL, NULL, NULL
        );

        hFolder = CreateWindowW(
            L"EDIT",
            L"C:\\FTT",
            WS_VISIBLE | WS_CHILD | WS_BORDER,
            20, 50, 340, 25,
            hwnd, (HMENU)ID_FOLDER,
            NULL, NULL
        );

        CreateWindowW(
            L"BUTTON",
            L"Choisir",
            WS_VISIBLE | WS_CHILD,
            370, 50, 90, 25,
            hwnd, (HMENU)102,
            NULL, NULL
        );

        CreateWindowW(
            L"BUTTON",
            L"Installer",
            WS_VISIBLE | WS_CHILD,
            170, 110, 140, 35,
            hwnd, (HMENU)ID_INSTALL,
            NULL, NULL
        );

        break;
    }

    case WM_COMMAND:
        if (LOWORD(wp) == ID_INSTALL)
            Install();

        if (LOWORD(wp) == 102 &&
            HIWORD(wp) == BN_CLICKED)
        {
            BROWSEINFOW bi = {};
            wchar_t path[MAX_PATH] = {};

            bi.hwndOwner = hwnd;
            bi.lpszTitle = L"Choisir le dossier";
            bi.ulFlags = BIF_RETURNONLYFSDIRS |
                         BIF_NEWDIALOGSTYLE;

            LPITEMIDLIST pid = SHBrowseForFolderW(&bi);

            if (pid)
            {
                SHGetPathFromIDListW(pid, path);
                SetWindowTextW(hFolder, path);
                CoTaskMemFree(pid);
            }
        }
        break;

    case WM_DESTROY:
        PostQuitMessage(0);
        break;
    }

    return DefWindowProcW(hwnd, msg, wp, lp);
}

int WINAPI WinMain(
    HINSTANCE instance,
    HINSTANCE,
    LPSTR,
    int show
)
{
    WNDCLASSW wc = {};
    wc.lpfnWndProc = WindowProc;
    wc.hInstance = instance;
    wc.lpszClassName = L"MySetup";
    wc.hCursor = LoadCursor(NULL, IDC_ARROW);

    RegisterClassW(&wc);

    HWND hwnd = CreateWindowW(
        L"MySetup",
        L"Installation",
        WS_OVERLAPPED | WS_CAPTION |
        WS_SYSMENU | WS_MINIMIZEBOX,
        CW_USEDEFAULT, CW_USEDEFAULT,
        490, 210,
        NULL, NULL, instance, NULL
    );

    ShowWindow(hwnd, show);
    UpdateWindow(hwnd);

    MSG msg;

    while (GetMessageW(&msg, NULL, 0, 0))
    {
        TranslateMessage(&msg);
        DispatchMessageW(&msg);
    }

    return 0;
}
