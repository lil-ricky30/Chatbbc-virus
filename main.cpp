#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <conio.h>
#include <algorithm>
#include <chrono>
#include <cstdlib>
#include <ctime>
#include <iostream>
#include <string>
#include <thread>
#include <vector>

static HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);
static const char* MESSAGE = "get fucked by chatbbc";

void setColor(WORD color) {
    SetConsoleTextAttribute(hOut, color);
}

void clearScreen() {
    CONSOLE_SCREEN_BUFFER_INFO info{};
    GetConsoleScreenBufferInfo(hOut, &info);
    DWORD cells = static_cast<DWORD>(info.dwSize.X) * info.dwSize.Y;
    DWORD written = 0;
    COORD home{0, 0};
    FillConsoleOutputCharacterA(hOut, ' ', cells, home, &written);
    FillConsoleOutputAttribute(hOut, 7, cells, home, &written);
    SetConsoleCursorPosition(hOut, home);
}

void moveTo(short x, short y) {
    SetConsoleCursorPosition(hOut, COORD{x, y});
}

void maximizeConsole() {
    HWND hwnd = GetConsoleWindow();
    if (hwnd) ShowWindow(hwnd, SW_MAXIMIZE);
}

bool shouldExit() {
    return _kbhit() && _getch() == 27; // ESC
}

void pauseMs(int ms) {
    const auto end = std::chrono::steady_clock::now() +
                     std::chrono::milliseconds(ms);
    while (std::chrono::steady_clock::now() < end) {
        if (_kbhit() && _getch() == 27) std::exit(0);
        std::this_thread::sleep_for(std::chrono::milliseconds(20));
    }
}

void fakeUpdate() {
    clearScreen();
    setColor(FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_BLUE);
    moveTo(3, 3);
    std::cout << "Working on updates";
    moveTo(3, 5);
    std::cout << "Please don't turn off your computer.";
    moveTo(3, 8);

    for (int p = 0; p <= 100; p += 5) {
        moveTo(3, 8);
        std::cout << "Installing updates: " << p << "%   ";
        moveTo(3, 10);
        int bars = p / 5;
        std::cout << "[";
        for (int i = 0; i < 20; ++i) std::cout << (i < bars ? '#' : ' ');
        std::cout << "]";
        std::cout.flush();
        pauseMs(250); // 21 steps = about 5 seconds
    }
    pauseMs(100);
}

void fakeBsod() {
    // Deliberately simulated colored crash screens; no system settings are changed.
    const WORD colors[] = {
        BACKGROUND_RED | BACKGROUND_GREEN | BACKGROUND_INTENSITY, // orange-ish
        BACKGROUND_INTENSITY,                                     // bright white/black text
        BACKGROUND_RED | BACKGROUND_INTENSITY,                    // red
        BACKGROUND_GREEN | BACKGROUND_INTENSITY                   // green
    };
    const WORD textColors[] = {
        FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_BLUE,
        FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_BLUE,
        FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_BLUE,
        FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_BLUE
    };

    int pick = std::rand() % 4;
    CONSOLE_SCREEN_BUFFER_INFO info{};
    GetConsoleScreenBufferInfo(hOut, &info);
    const int width = std::max<int>(40, info.dwSize.X);
    const int height = std::max<int>(15, info.dwSize.Y);

    clearScreen();
    for (int y = 0; y < height; ++y) {
        moveTo(0, static_cast<short>(y));
        setColor(colors[pick] | textColors[pick]);
        for (int x = 0; x < width; ++x) std::cout << ' ';
    }

    setColor(colors[pick] | textColors[pick]);
    moveTo(3, 2);
    std::cout << ":(";
    moveTo(3, 4);
    std::cout << "Your PC ran into a problem and needs to restart.";
    moveTo(3, 6);
    std::cout << "0% complete";
    moveTo(3, 9);
    std::cout << "Stop code: CHATBBC_SIMULATED_ERROR";
    moveTo(3, 11);
    std::cout << "This is a fake screen. Press ESC to exit.";
    std::cout.flush();
    pauseMs(2600);
}

void spamScreen() {
    clearScreen();
    CONSOLE_SCREEN_BUFFER_INFO info{};
    GetConsoleScreenBufferInfo(hOut, &info);
    const int width = std::max<int>(20, info.dwSize.X);
    const int height = std::max<int>(8, info.dwSize.Y);

    while (true) {
        if (_kbhit() && _getch() == 27) return;

        int x = std::rand() % std::max(1, width - 24);
        int y = std::rand() % height;
        WORD colors[] = {
            FOREGROUND_RED | FOREGROUND_INTENSITY,
            FOREGROUND_GREEN | FOREGROUND_INTENSITY,
            FOREGROUND_BLUE | FOREGROUND_INTENSITY,
            FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_INTENSITY,
            FOREGROUND_RED | FOREGROUND_BLUE | FOREGROUND_INTENSITY,
            FOREGROUND_GREEN | FOREGROUND_BLUE | FOREGROUND_INTENSITY,
            FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_BLUE | FOREGROUND_INTENSITY
        };

        moveTo(static_cast<short>(x), static_cast<short>(y));
        setColor(colors[std::rand() % 7]);
        std::cout << MESSAGE;
        std::cout.flush();

        // Occasionally show a fake update or fake crash screen.
        int event = std::rand() % 180;
        if (event == 0) {
            fakeUpdate();
            clearScreen();
        } else if (event == 1) {
            fakeBsod();
            clearScreen();
        }
        std::this_thread::sleep_for(std::chrono::milliseconds(18));
    }
}

int main() {
    std::srand(static_cast<unsigned int>(std::time(nullptr)));
    SetConsoleTitleA("ChatBBC.exe - simulated prank");
    maximizeConsole();

    // Enable a reasonably large console buffer/window.
    COORD size{120, 40};
    SetConsoleScreenBufferSize(hOut, size);

    clearScreen();
    setColor(FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_BLUE);
    std::cout << "ChatBBC.exe - SIMULATION ONLY\n";
    std::cout << "Fake update screens last about 5 seconds.\n";
    std::cout << "Fake BSOD colors: orange, black, red, and green.\n";
    std::cout << "Press ESC at any time to quit.\n\n";
    std::cout << "Starting in 2 seconds...\n";
    std::this_thread::sleep_for(std::chrono::seconds(2));

    spamScreen();

    clearScreen();
    setColor(7);
    std::cout << "ChatBBC.exe closed safely.\n";
    return 0;
}
