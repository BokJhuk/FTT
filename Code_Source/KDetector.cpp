
#include <windows.h>
#include <cstdio>

static HHOOK keyboardHook{}, mouseHook{};
static bool keys[256]{};

static void print(const char* name, unsigned code) {
    std::printf("%-14s | %u\n", name, code);
    std::fflush(stdout);
}

static const char* keyName(DWORD v) {
    static char out[16];

    if ((v >= 'A' && v <= 'Z') || (v >= '0' && v <= '9')) {
        out[0] = static_cast<char>(v);
        out[1] = 0;
        return out;
    }

    if (v >= VK_F1 && v <= VK_F24) {
        std::snprintf(out, sizeof(out), "F%u",
                      static_cast<unsigned>(v - VK_F1 + 1));
        return out;
    }

    switch (v) {
        case VK_SPACE: return "SPACE";
        case VK_RETURN: return "ENTER";
        case VK_TAB: return "TAB";
        case VK_ESCAPE: return "ESC";
        case VK_LEFT: return "LEFT";
        case VK_RIGHT: return "RIGHT";
        case VK_UP: return "UP";
        case VK_DOWN: return "DOWN";
        case VK_LCONTROL: return "LEFT_CTRL";
        case VK_RCONTROL: return "RIGHT_CTRL";
        case VK_LSHIFT: return "LEFT_SHIFT";
        case VK_RSHIFT: return "RIGHT_SHIFT";
        case VK_LMENU: return "LEFT_ALT";
        case VK_RMENU: return "RIGHT_ALT";
        case VK_BACK: return "BACKSPACE";
        case VK_DELETE: return "DELETE";
        case VK_INSERT: return "INSERT";
        case VK_HOME: return "HOME";
        case VK_END: return "END";
        case VK_PRIOR: return "PAGEUP";
        case VK_NEXT: return "PAGEDOWN";
    }

    std::snprintf(out, sizeof(out), "VK_%02X",
                  static_cast<unsigned>(v));
    return out;
}

static LRESULT CALLBACK keyboard(int c, WPARAM w, LPARAM l) {
    if (c == HC_ACTION) {
        auto* k = reinterpret_cast<KBDLLHOOKSTRUCT*>(l);

        if (!(k->flags & LLKHF_INJECTED)) {
            DWORD v = k->vkCode & 255;

            if (w == WM_KEYDOWN || w == WM_SYSKEYDOWN) {
                if (!keys[v]) {
                    keys[v] = true;
                    print(keyName(v), v);
                }
            }
            else if (w == WM_KEYUP || w == WM_SYSKEYUP) {
                keys[v] = false;
            }
        }
    }

    return CallNextHookEx(keyboardHook, c, w, l);
}

static LRESULT CALLBACK mouse(int c, WPARAM w, LPARAM l) {
    if (c == HC_ACTION) {
        auto* m = reinterpret_cast<MSLLHOOKSTRUCT*>(l);

        switch (w) {
            case WM_LBUTTONDOWN:
                print("MOUSE_LEFT", 1);
                break;

            case WM_RBUTTONDOWN:
                print("MOUSE_RIGHT", 2);
                break;

            case WM_MBUTTONDOWN:
                print("MOUSE_MIDDLE", 3);
                break;

            case WM_XBUTTONDOWN:
                if (HIWORD(m->mouseData) == XBUTTON1)
                    print("MOUSE_X1", 4);
                else if (HIWORD(m->mouseData) == XBUTTON2)
                    print("MOUSE_X2", 5);
                break;

            case WM_MOUSEWHEEL:
                if (GET_WHEEL_DELTA_WPARAM(m->mouseData) > 0)
                    print("WHEEL_UP", 6);
                else
                    print("WHEEL_DOWN", 7);
                break;

            case WM_MOUSEHWHEEL:
                if (GET_WHEEL_DELTA_WPARAM(m->mouseData) > 0)
                    print("WHEEL_RIGHT", 8);
                else
                    print("WHEEL_LEFT", 9);
                break;
        }
    }

    return CallNextHookEx(mouseHook, c, w, l);
}

int main() {
    keyboardHook = SetWindowsHookExW(
        WH_KEYBOARD_LL, keyboard, GetModuleHandleW(nullptr), 0
    );

    mouseHook = SetWindowsHookExW(
        WH_MOUSE_LL, mouse, GetModuleHandleW(nullptr), 0
    );

    if (!keyboardHook || !mouseHook) {
        if (keyboardHook) UnhookWindowsHookEx(keyboardHook);
        if (mouseHook) UnhookWindowsHookEx(mouseHook);
        return 1;
    }

    std::puts("Keyboard and mouse detector active.");
    std::puts("Press CTRL+C to exit.\n");

    MSG msg;

    while (GetMessageW(&msg, nullptr, 0, 0) > 0) {
        TranslateMessage(&msg);
        DispatchMessageW(&msg);
    }

    UnhookWindowsHookEx(keyboardHook);
    UnhookWindowsHookEx(mouseHook);

    return 0;
}
