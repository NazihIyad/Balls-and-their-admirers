#include "raylib.h"
#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>

#define WIDTH 400
#define HEIGHT 400
#define TITLE "Balls and their admirers"
#define BALL_COUNT 100
#define FPS 60
#define VEL_MAX 5
#define RADIUS_MAX 20
#define RADIUS_MIN 5

Color COLORS[] = {
    LIGHTGRAY, GRAY,   DARKGRAY, YELLOW,     GOLD,      ORANGE,  PINK,
    RED,       MAROON, GREEN,    LIME,       DARKGREEN, SKYBLUE, BLUE,
    DARKBLUE,  PURPLE, VIOLET,   DARKPURPLE, BEIGE,     BROWN,   DARKBROWN,
};

typedef struct Ball {
    float posx;
    float posy;
    float velx;
    float vely;
    float radius;
    Color color;
    struct Ball *follows;
} Ball;

Ball balls[BALL_COUNT];

Ball *init_ball_random(Ball *p) {
    p->posx = GetRandomValue(0, WIDTH);
    p->posy = GetRandomValue(0, HEIGHT);
    p->velx = GetRandomValue(-VEL_MAX, VEL_MAX);
    p->vely = GetRandomValue(-VEL_MAX, VEL_MAX);
    p->radius = GetRandomValue(RADIUS_MIN, RADIUS_MAX);
    p->color = COLORS[GetRandomValue(0, sizeof(COLORS)/sizeof(COLORS[0]) - 1)];

    Ball *leader;
    do {
        leader = &balls[GetRandomValue(0, BALL_COUNT - 1)];
    } while (leader == p);
    p->follows = leader;

    return p;
}

void init_balls_random() {
    for (int i = 0; i < BALL_COUNT; i++) {
        init_ball_random(&balls[i]);
    }
}

Ball *draw_ball(Ball *p) {
    DrawCircle(p->posx, p->posy, p->radius, p->color);
    return p;
}

Ball *update_vel_for_following(Ball *p) {
    float errx = p->follows->posx - p->posx;
    float erry = p->follows->posy - p->posy;
    p->velx = (errx > 0) ? 1 : -1;
    p->vely = (erry > 0) ? 1 : -1;
    return p;
}


Ball *update_pos(Ball *p) {
    p->posx += p->velx;
    if (p->posx > WIDTH) p->posx = 0;
    if (p->posx < 0)     p->posx = WIDTH;

    p->posy += p->vely;
    if (p->posy > HEIGHT) p->posy = 0;
    if (p->posy < 0)      p->posy = HEIGHT;

    return p;
}


void update_elements() {
    for (size_t i = 0; i < BALL_COUNT; ++i) {
        draw_ball(update_pos(update_vel_for_following(&balls[i])));
    }
}

int main() {
    InitWindow(WIDTH, HEIGHT, TITLE);
    SetTargetFPS(FPS);

    init_balls_random();

    while (!WindowShouldClose()) {
        BeginDrawing();
        ClearBackground(RAYWHITE);
        update_elements();
        EndDrawing();
    }

    CloseWindow();
}
