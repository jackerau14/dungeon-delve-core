#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "front_end_controller.h"
#include <algorithm>
#include <memory>
#include <string>
#include <vector>

namespace {
constexpr int id_new = 101;
constexpr int id_ability_start = 1000;
FrontEndController game;
HWND roster_list = nullptr;
HWND encounter_text = nullptr;
HWND event_log = nullptr;
std::vector<HWND> ability_buttons;
std::vector<std::string> visible_abilities;

void refresh() {
    const FrontEndState state = game.snapshot();
    SendMessageA(roster_list, LB_RESETCONTENT, 0, 0);
    for (const auto& member : state.roster)
        SendMessageA(roster_list, LB_ADDSTRING, 0, reinterpret_cast<LPARAM>(member.c_str()));
    SetWindowTextA(encounter_text, state.encounter.c_str());
    std::string history;
    for (const auto& event : state.events) history += event + "\r\n";
    SetWindowTextA(event_log, history.c_str());
    SendMessageA(event_log, EM_SETSEL, history.size(), history.size());
    SendMessageA(event_log, EM_SCROLLCARET, 0, 0);
    for (HWND button : ability_buttons) EnableWindow(button, !state.finished);
}

void create_ability_buttons(HWND window, HINSTANCE instance) {
    // Enumerate from the registry, never from a static name list.
    visible_abilities = game.snapshot().abilities;
    for (HWND button : ability_buttons) DestroyWindow(button);
    ability_buttons.clear();
    for (std::size_t i = 0; i < visible_abilities.size(); ++i) {
        const int col = static_cast<int>(i % 5);
        const int row = static_cast<int>(i / 5);
        HWND button = CreateWindowExA(0, "BUTTON", visible_abilities[i].c_str(),
            WS_CHILD | WS_VISIBLE | BS_PUSHBUTTON, 24 + col * 112, 220 + row * 40,
            104, 32, window,
            reinterpret_cast<HMENU>(static_cast<INT_PTR>(id_ability_start + static_cast<int>(i))),
            instance, nullptr);
        ability_buttons.push_back(button);
    }
}

LRESULT CALLBACK procedure(HWND window, UINT message, WPARAM wparam, LPARAM lparam) {
    switch (message) {
    case WM_CREATE: {
        const auto instance = reinterpret_cast<LPCREATESTRUCT>(lparam)->hInstance;
        CreateWindowExA(0, "STATIC", "PARTY", WS_CHILD | WS_VISIBLE,
                        12, 12, 280, 20, window, nullptr, instance, nullptr);
        CreateWindowExA(0, "STATIC", "ENCOUNTER", WS_CHILD | WS_VISIBLE,
                        312, 12, 280, 20, window, nullptr, instance, nullptr);
        roster_list = CreateWindowExA(WS_EX_CLIENTEDGE, "LISTBOX", "",
                        WS_CHILD | WS_VISIBLE | WS_VSCROLL | LBS_NOSEL,
                        12, 36, 280, 140, window, nullptr, instance, nullptr);
        encounter_text = CreateWindowExA(WS_EX_CLIENTEDGE, "STATIC", "",
                        WS_CHILD | WS_VISIBLE | SS_LEFT,
                        312, 36, 280, 140, window, nullptr, instance, nullptr);
        CreateWindowExA(0, "STATIC", "REGISTERED ABILITIES (Kobold's turn)",
                        WS_CHILD | WS_VISIBLE, 12, 188, 400, 20, window, nullptr, instance, nullptr);
        CreateWindowExA(0, "BUTTON", "New Encounter", WS_CHILD | WS_VISIBLE,
                        452, 182, 140, 26, window,
                        reinterpret_cast<HMENU>(static_cast<INT_PTR>(id_new)), instance, nullptr);
        CreateWindowExA(0, "STATIC", "EVENT LOG", WS_CHILD | WS_VISIBLE,
                        12, 315, 200, 20, window, nullptr, instance, nullptr);
        event_log = CreateWindowExA(WS_EX_CLIENTEDGE, "EDIT", "",
                        WS_CHILD | WS_VISIBLE | WS_VSCROLL | ES_MULTILINE | ES_READONLY | ES_AUTOVSCROLL,
                        12, 340, 580, 180, window, nullptr, instance, nullptr);
        create_ability_buttons(window, instance);
        refresh();
        return 0;
    }
    case WM_COMMAND: {
        const int id = LOWORD(wparam);
        if (id == id_new) { game.reset(); refresh(); return 0; }
        const int idx = id - id_ability_start;
        if (idx >= 0 && static_cast<std::size_t>(idx) < visible_abilities.size()) {
            try { game.take_turn(visible_abilities[static_cast<std::size_t>(idx)]); }
            catch (const std::exception& error) {
                MessageBoxA(window, error.what(), "Encounter error", MB_OK | MB_ICONWARNING);
            }
            refresh();
            return 0;
        }
        break;
    }
    case WM_DESTROY: PostQuitMessage(0); return 0;
    }
    return DefWindowProcA(window, message, wparam, lparam);
}
}

int WINAPI WinMain(HINSTANCE instance, HINSTANCE, LPSTR, int show) {
    WNDCLASSA kind{};
    kind.lpfnWndProc = procedure;
    kind.hInstance = instance;
    kind.lpszClassName = "DungeonDelveFrontEnd";
    kind.hCursor = LoadCursor(nullptr, IDC_ARROW);
    kind.hbrBackground = reinterpret_cast<HBRUSH>(COLOR_BTNFACE + 1);
    if (!RegisterClassA(&kind)) return 1;
    HWND window = CreateWindowExA(0, kind.lpszClassName, "Dungeon Delve - Build 07",
        WS_OVERLAPPEDWINDOW, CW_USEDEFAULT, CW_USEDEFAULT, 625, 585,
        nullptr, nullptr, instance, nullptr);
    if (!window) return 1;
    ShowWindow(window, show);
    UpdateWindow(window);
    MSG event{};
    while (GetMessageA(&event, nullptr, 0, 0) > 0) {
        TranslateMessage(&event);
        DispatchMessageA(&event);
    }
    return static_cast<int>(event.wParam);
}
