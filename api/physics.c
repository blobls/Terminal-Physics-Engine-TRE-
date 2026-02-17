#include "physics.h"
#include <stdio.h>
#include <string.h>
#include <math.h>
#include <fcntl.h>
#include <stdlib.h>

#ifdef _WIN32
#include <io.h>
#include <conio.h>
#include <windows.h>
#define read _read
#define STDIN_FILENO 0
#else
#include <unistd.h>
#include <termios.h>
#endif

void usleep_cross(unsigned int usec) {
#ifdef _WIN32
    Sleep(usec / 1000);
#else
    usleep(usec);
#endif
}

void clear_and_home() {
#ifdef _WIN32
    HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);
    COORD coord = {0, 0};
    SetConsoleCursorPosition(hOut, coord);
#else
    printf("\033[H");
#endif
}

void set_nonblocking(int state) {
#ifdef _WIN32
    HANDLE hInput = GetStdHandle(STD_INPUT_HANDLE);
    DWORD mode;
    GetConsoleMode(hInput, &mode);
    if (state) mode &= ~(ENABLE_LINE_INPUT | ENABLE_ECHO_INPUT);
    else mode |= (ENABLE_LINE_INPUT | ENABLE_ECHO_INPUT);
    SetConsoleMode(hInput, mode);
#else
    struct termios ttystate;
    tcgetattr(STDIN_FILENO, &ttystate);
    if (state) {
        ttystate.c_lflag &= ~(ICANON | ECHO);
        ttystate.c_cc[VMIN] = 0;
    } else {
        ttystate.c_lflag |= (ICANON | ECHO);
    }
    tcsetattr(STDIN_FILENO, TCSANOW, &ttystate);
    fcntl(STDIN_FILENO, F_SETFL, state ? O_NONBLOCK : 0);
#endif
}

void init_objects(Entity *objs) {
    objs[0] = (Entity){10.0f, 10.0f, 0.0f, 0.0f, 7.0f, 5.0f, 0.0f, 0.0f, 3.0f, 5.0f, '@'};
    objs[1] = (Entity){30.0f, 5.0f, 0.5f, 0.0f, 4.0f, 2.0f, 0.0f, 0.0f, 2.0f, 2.0f, '#'};
    objs[2] = (Entity){15.0f, 15.0f, -0.5f, 0.0f, 4.0f, 2.0f, 0.0f, 0.0f, 2.0f, 2.0f, '&'};
    objs[3] = (Entity){60.0f, 16.0f, 0.0f, 0.0f, 2.0f, 2.0f, 0.0f, 0.0f, 1.0f, 1.0f, '?'};
}

void resolve_collisions(Entity *a, Entity *b) {
    float dx = b->x - a->x;
    float dy = b->y - a->y;
    float dist = sqrt(dx * dx + dy * dy);
    float minDist = a->radius + b->radius;
    if (dist < minDist && dist > 0.0001f) {
        float nx = dx / dist, ny = dy / dist;
        float rel_v = (b->vx - a->vx) * nx + (b->vy - a->vy) * ny;
        if (rel_v > 0) return;
        float j = -1.5f * rel_v / (1 / a->mass + 1 / b->mass);
        a->vx -= (j / a->mass) * nx; a->vy -= (j / a->mass) * ny;
        b->vx += (j / b->mass) * nx; b->vy += (j / b->mass) * ny;
        float overlap = (minDist - dist) * 0.5f;
        a->x -= overlap * nx; a->y -= overlap * ny;
        b->x += overlap * nx; b->y += overlap * ny;
    }
}

void handle_house_collision(Entity *e, int hX, int hY, int hW, int hH) {
    float b = -0.7f, pad = 0.5f;
    if (e->x + e->radius > hX && e->x - e->radius < hX + hW &&
        e->y + e->radius > hY && e->y - e->radius < hY + hH) {
        float distLeft = fabs(e->x - hX), distRight = fabs(e->x - (hX + hW));
        float distTop = fabs(e->y - hY), distBottom = fabs(e->y - (hY + hH));
        float minDist = distLeft;
        int side = 0; 
        if (distRight < minDist) { minDist = distRight; side = 1; }
        if (distTop < minDist) { minDist = distTop; side = 2; }
        if (distBottom < minDist) { minDist = distBottom; side = 3; }
        switch(side) {
            case 0: e->vx *= b; e->x = hX - e->radius - pad; break;
            case 1: e->vx *= b; e->x = hX + hW + e->radius + pad; break;
            case 2: e->vy *= b; e->y = hY - e->radius - pad; break;
            case 3: e->vy *= b; e->y = hY + hH + e->radius + pad; break;
        }
    }
}