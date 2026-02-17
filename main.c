#include "api/physics.h"
#include <stdio.h>
#include <string.h>
#include <math.h>
#include <stdlib.h>

#ifdef _WIN32
#include <conio.h>
#include <windows.h>
#else
#include <unistd.h>
#endif

int main() {
    set_nonblocking(1);
#ifdef _WIN32
    HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);
    CONSOLE_CURSOR_INFO ci;
    GetConsoleCursorInfo(hOut, &ci);
    ci.bVisible = FALSE;
    SetConsoleCursorInfo(hOut, &ci);
    system("cls");
#else
    printf("\033[2J\033[?25l");
#endif

    char screen[HEIGHT][WIDTH];
    Entity objects[OBJ_COUNT];
    init_objects(objects);
    int hX = 40, hY = 10, hW = 20, hH = 8, paused = 0;

    while (1) {
        char c = 0;
#ifdef _WIN32
        if (_kbhit()) c = _getch();
#else
        if (read(0, &c, 1) > 0);
#endif
        if (c == 'q') break;
        if (c == ' ') paused = !paused;
        if (c == 'r') init_objects(objects);
        if (!paused && c != 0) {
            if (c == 'w') objects[0].vy -= 1.5f;
            if (c == 's') objects[0].vy += 1.0f;
            if (c == 'a') objects[0].vx -= 1.0f;
            if (c == 'd') objects[0].vx += 1.0f;
        }

        for (int i = 0; i < HEIGHT; i++) memset(screen[i], ' ', WIDTH);
        for (int i = 0; i < hH; i++) {
            for (int j = 0; j < hW; j++) {
                if (i == 0 || i == hH - 1 || j == 0 || j == hW - 1)
                    if (hY + i < HEIGHT && hX + j < WIDTH) screen[hY + i][hX + j] = 'H';
            }
        }

        if (!paused) {
            for (int i = 0; i < OBJ_COUNT; i++) {
                objects[i].vy += 0.12f;
                objects[i].x += objects[i].vx;
                objects[i].y += objects[i].vy;
                objects[i].angle += objects[i].ang_vel;
                objects[i].vx *= 0.99f;
                objects[i].ang_vel *= 0.98f;
                handle_house_collision(&objects[i], hX, hY, hW, hH);
                if (objects[i].y + (objects[i].height / 2) >= HEIGHT) {
                    objects[i].y = HEIGHT - (objects[i].height / 2) - 0.1f;
                    objects[i].vy *= -0.6f;
                }
                if (objects[i].x - objects[i].radius <= 0 || objects[i].x + objects[i].radius >= WIDTH) {
                    objects[i].vx *= -0.6f;
                }
                for (int j = i + 1; j < OBJ_COUNT; j++) resolve_collisions(&objects[i], &objects[j]);
            }
        }

        for (int k = 0; k < OBJ_COUNT; k++) {
            float s = sin(objects[k].angle), co = cos(objects[k].angle);
            for (float rI = -objects[k].height / 2; rI < objects[k].height / 2; rI += 0.5f) {
                for (float rJ = -objects[k].width / 2; rJ < objects[k].width / 2; rJ += 0.5f) {
                    int rx = (int)(objects[k].x + (rJ * co - rI * s));
                    int ry = (int)(objects[k].y + (rJ * s + rI * co));
                    if (rx >= 0 && rx < WIDTH && ry >= 0 && ry < HEIGHT) screen[ry][rx] = objects[k].symbol;
                }
            }
        }

        clear_and_home();
        for (int i = 0; i < HEIGHT; i++) {
            fwrite(screen[i], 1, WIDTH, stdout);
            putchar('\n');
        }
        usleep_cross(33000);
    }

    set_nonblocking(0);
#ifdef _WIN32
    ci.bVisible = TRUE;
    SetConsoleCursorInfo(hOut, &ci);
#else
    printf("\033[?25h\033[2J");
#endif
    return 0;
}