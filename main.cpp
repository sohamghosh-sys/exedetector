#include <windows.h>
#include <vector>
#include <string>
#include "scanner.h"

// Global handle for listbox
HWND hList;

// Window procedure
LRESULT CALLBACK WindowProcedure(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {

    switch (msg) {

    case WM_CREATE:
        // Create button
        CreateWindow(
            L"BUTTON", L"Scan EXEs",
            WS_VISIBLE | WS_CHILD,
            10, 10, 120, 30,
            hwnd, (HMENU)1, NULL, NULL
        );

        // Create listbox
        hList = CreateWindow(
            L"LISTBOX", L"",
            WS_VISIBLE | WS_CHILD | WS_BORDER | LBS_NOTIFY | WS_VSCROLL,
            10, 50, 560, 300,
            hwnd, (HMENU)2, NULL, NULL
        );
        break;

    case WM_COMMAND:
        // Button click
        if (LOWORD(wParam) == 1) {

            // Clear previous results
            SendMessage(hList, LB_RESETCONTENT, 0, 0);

            // Call scanner
            std::vector<std::wstring> results = ScanForExeFiles();

            // Add results to listbox
            for (const auto& exe : results) {
                SendMessage(hList, LB_ADDSTRING, 0, (LPARAM)exe.c_str());
            }

            MessageBox(hwnd, L"Scan Complete!", L"Done", MB_OK);
        }
        break;

    case WM_DESTROY:
        PostQuitMessage(0);
        break;

    default:
        return DefWindowProc(hwnd, msg, wParam, lParam);
    }

    return 0;
}

// Entry point
int WINAPI WinMain(HINSTANCE hInst, HINSTANCE, LPSTR, int nCmdShow) {

    const wchar_t CLASS_NAME[] = L"ExeDetectorWindow";

    // Window class
    WNDCLASS wc = {};
    wc.lpfnWndProc = WindowProcedure;
    wc.hInstance = hInst;
    wc.lpszClassName = CLASS_NAME;

    RegisterClass(&wc);

    // Create window
    HWND hwnd = CreateWindow(
        CLASS_NAME,
        L"EXE Detector",
        WS_OVERLAPPEDWINDOW,
        CW_USEDEFAULT, CW_USEDEFAULT,
        600, 420,
        NULL, NULL, hInst, NULL
    );

    if (hwnd == NULL) return 0;

    ShowWindow(hwnd, nCmdShow);

    // Message loop
    MSG msg = {};
    while (GetMessage(&msg, NULL, 0, 0)) {
        TranslateMessage(&msg);
        DispatchMessage(&msg);
    }

    return 0;
}