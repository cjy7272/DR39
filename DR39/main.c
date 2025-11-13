#define _CRT_SECURE_NO_WARNINGS

#include <windows.h>
#include <stdio.h>
#include <conio.h>

#define COLOR_TITLE    0x0B  // 밝은 청록
#define COLOR_LABEL    0x0E  // 밝은 노랑
#define COLOR_NORMAL   0x0A  // 밝은 초록
#define COLOR_SPECIAL  0x0C  // 밝은 빨강
#define COLOR_RESET    0x07  // 기본 흰색

HANDLE hConsole;
CONSOLE_SCREEN_BUFFER_INFO csbi;
WORD defaultAttrib;

void gotoxy(int x, int y) {
    COORD coord = { (SHORT)x, (SHORT)y };
    SetConsoleCursorPosition(hConsole, coord);
}

void set_color(WORD color) {
    SetConsoleTextAttribute(hConsole, color);
}

void clear_screen() {
    DWORD written;
    DWORD size = csbi.dwSize.X * csbi.dwSize.Y;
    COORD origin = { 0, 0 };
    FillConsoleOutputCharacter(hConsole, ' ', size, origin, &written);
    FillConsoleOutputAttribute(hConsole, defaultAttrib, size, origin, &written);
    gotoxy(0, 0);
}

int main() {
    hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
    GetConsoleScreenBufferInfo(hConsole, &csbi);
    defaultAttrib = csbi.wAttributes;

    clear_screen();

    set_color(COLOR_TITLE);
    gotoxy(10, 1);
    printf("=== Windows 순수 C TUI 키 뷰어 (라이브러리 無) ===");
    set_color(COLOR_LABEL);
    gotoxy(10, 3);
    printf("아래에 키를 누르면 실시간으로 표시됩니다.");
    gotoxy(10, 4);
    printf("종료하려면 'q' 또는 ESC 키를 누르세요.");
    set_color(COLOR_LABEL);
    gotoxy(10, 6);
    printf("키 입력 기록:");
    set_color(COLOR_RESET);

    int count = 0;
    int y = 8;
    const int max_lines = 20;

    while (1) {
        if (!_kbhit()) {
            Sleep(10);
            continue;
        }

        int ch = _getch();  // 키 입력 (에코 없음)

        // 224 또는 0은 확장 키 (화살표, F1~F12 등)
        if (ch == 0 || ch == 224) {
            ch = _getch();  // 두 번째 바이트 읽기
            ch += 1000;     // 구분용 코드 (1000 이상)
        }

        count++;
        if (count > max_lines) {
            clear_screen();
            set_color(COLOR_TITLE);
            gotoxy(10, 1);
            printf("=== Windows 순수 C TUI 키 뷰어 (라이브러리 無) ===");
            set_color(COLOR_LABEL);
            gotoxy(10, 3);
            printf("아래에 키를 누르면 실시간으로 표시됩니다.");
            gotoxy(10, 4);
            printf("종료하려면 'q' 또는 ESC 키를 누르세요.");
            set_color(COLOR_LABEL);
            gotoxy(10, 6);
            printf("키 입력 기록:");
            set_color(COLOR_RESET);
            count = 1;
            y = 8;
        }

        // 기존 줄 지우기
        gotoxy(12, y);
        for (int i = 0; i < 60; i++) printf(" ");

        gotoxy(12, y);

        char keyname[32] = { 0 };
        int code = ch;
        int is_special = 0;

        // 키 해석
        if (ch == 27) {
            strcpy(keyname, "ESC");
            is_special = 1;
        }
        else if (ch == 13) {
            strcpy(keyname, "Enter");
            is_special = 1;
        }
        else if (ch == 8) {
            strcpy(keyname, "Backspace");
            is_special = 1;
        }
        else if (ch == 9) {
            strcpy(keyname, "Tab");
            is_special = 1;
        }
        else if (ch == 32) {
            strcpy(keyname, "Space");
            is_special = 1;
        }
        // 확장 키 (224 + key)
        else if (ch >= 1000) {
            is_special = 1;
            int key = ch - 1000;
            switch (key) {
            case 72: strcpy(keyname, "↑ (Up)");       code = 1072; break;
            case 80: strcpy(keyname, "↓ (Down)");     code = 1080; break;
            case 75: strcpy(keyname, "← (Left)");     code = 1075; break;
            case 77: strcpy(keyname, "→ (Right)");    code = 1077; break;
            case 71: strcpy(keyname, "Home");         code = 1071; break;
            case 79: strcpy(keyname, "End");          code = 1079; break;
            case 73: strcpy(keyname, "Page Up");      code = 1073; break;
            case 81: strcpy(keyname, "Page Down");    code = 1081; break;
            case 83: strcpy(keyname, "Delete");       code = 1083; break;
            case 59: strcpy(keyname, "F1");           code = 1059; break;
            case 60: strcpy(keyname, "F2");           code = 1060; break;
            case 61: strcpy(keyname, "F3");           code = 1061; break;
            case 62: strcpy(keyname, "F4");           code = 1062; break;
            case 63: strcpy(keyname, "F5");           code = 1063; break;
            case 64: strcpy(keyname, "F6");           code = 1064; break;
            case 65: strcpy(keyname, "F7");           code = 1065; break;
            case 66: strcpy(keyname, "F8");           code = 1066; break;
            case 67: strcpy(keyname, "F9");           code = 1067; break;
            case 68: strcpy(keyname, "F10");          code = 1068; break;
            default:
                sprintf(keyname, "확장키: %d", key);
                code = 2000 + key;
                break;
            }
        }
        // 일반 문자
        else if (ch >= 32 && ch <= 126) {
            sprintf(keyname, "'%c'", (char)ch);
        }
        else {
            sprintf(keyname, "코드: %d", ch);
            is_special = 1;
        }

        // 출력
        set_color(is_special ? COLOR_SPECIAL : COLOR_NORMAL);
        printf("[%3d] 키: %-20s | 코드: %4d", count, keyname, code);
        set_color(COLOR_RESET);

        y++;

        // 종료 조건
        if (ch == 'q' || ch == 27) {
            gotoxy(10, y + 1);
            set_color(COLOR_LABEL);
            printf("키 뷰어를 종료합니다...\n");
            set_color(COLOR_RESET);
            Sleep(800);
            break;
        }
    }

    clear_screen();
    return 0;
}