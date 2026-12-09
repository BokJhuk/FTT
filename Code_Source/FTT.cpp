
#include <windows.h>
#include <atomic>
#include <thread>
#include <fstream>
#include <string>
#include <filesystem>
#include <charconv>
#include <cctype>

static HHOOK hook{};
static std::atomic<int> state{0};
static int vk{};
static DWORD mainThreadId{};

static void sendKey(bool down) {
    INPUT i{};
    i.type = INPUT_KEYBOARD;
    i.ki.wVk = static_cast<WORD>(vk);
    i.ki.dwFlags = down ? 0 : KEYEVENTF_KEYUP;
    SendInput(1, &i, sizeof(i));
}

static void sendMouse(bool down) {
    INPUT i{};
    i.type = INPUT_MOUSE;
    i.mi.dwFlags = down ? MOUSEEVENTF_LEFTDOWN : MOUSEEVENTF_LEFTUP;
    SendInput(1, &i, sizeof(i));
}

static LRESULT CALLBACK keyboard(int c, WPARAM w, LPARAM l) {
    if (c == HC_ACTION) {
        auto* k = reinterpret_cast<KBDLLHOOKSTRUCT*>(l);

        if (!(k->flags & LLKHF_INJECTED) && k->vkCode == static_cast<DWORD>(vk)) {
            if (w == WM_KEYDOWN || w == WM_SYSKEYDOWN) {
                if (state.exchange(1) != 1)
                    state.notify_one();
                return 1;
            }

            if (w == WM_KEYUP || w == WM_SYSKEYUP) {
                if (state.exchange(0) != 0)
                    state.notify_one();
                return 1;
            }
        }
    }

    return CallNextHookEx(hook, c, w, l);
}

static void worker() {
    bool keyDown = false;
    bool mouseDown = false;

    for (;;) {
        int s = state.load();

        while (s == 0) {
            state.wait(0);
            s = state.load();
        }

        if (s == 2) break;

        sendKey(true);
        keyDown = true;

        Sleep(2);

        if (state.load() == 1) {
            sendMouse(true);
            mouseDown = true;

            while ((s = state.load()) == 1)
                state.wait(1);

            sendMouse(false);
            mouseDown = false;
        }

        sendKey(false);
        keyDown = false;
    }

    if (mouseDown) sendMouse(false);
    if (keyDown) sendKey(false);
}

static BOOL WINAPI consoleHandler(DWORD type) {
    if (type == CTRL_C_EVENT || type == CTRL_BREAK_EVENT ||
        type == CTRL_CLOSE_EVENT) {
        PostThreadMessageW(mainThreadId, WM_QUIT, 0, 0);
        return TRUE;
    }
    return FALSE;
}

int main() {
    wchar_t path[MAX_PATH];

    DWORD len = GetModuleFileNameW(nullptr, path, MAX_PATH);
    if (!len || len >= MAX_PATH) return 1;

    std::ifstream f(std::filesystem::path(path).parent_path() / L"config.json");
    if (!f) return 1;

    std::string json((std::istreambuf_iterator<char>(f)), {});

    auto p = json.find("\"key\"");
    if (p == std::string::npos) return 1;

    p = json.find(':', p);
    if (p == std::string::npos) return 1;

    p = json.find_first_not_of(" \t\r\n", p + 1);
    if (p == std::string::npos) return 1;

    auto [end, ec] = std::from_chars(json.data() + p,
                                     json.data() + json.size(), vk);

    if (ec != std::errc{} || vk < 1 || vk > 255) return 1;

    hook = SetWindowsHookExW(
        WH_KEYBOARD_LL, keyboard, GetModuleHandleW(nullptr), 0
    );

    if (!hook) return 1;

    mainThreadId = GetCurrentThreadId();

    MSG msg;
    PeekMessageW(&msg, nullptr, WM_USER, WM_USER, PM_NOREMOVE);

    SetConsoleCtrlHandler(consoleHandler, TRUE);

    std::thread t(worker);

    BOOL result;
    while ((result = GetMessageW(&msg, nullptr, 0, 0)) > 0) {
        TranslateMessage(&msg);
        DispatchMessageW(&msg);
    }

    UnhookWindowsHookEx(hook);

    state.store(2);
    state.notify_all();

    t.join();

    SetConsoleCtrlHandler(consoleHandler, FALSE);

    return result == -1 ? 1 : 0;
}
