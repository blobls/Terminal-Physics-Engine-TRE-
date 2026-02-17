#ifndef PHYSICS_H
#define PHYSICS_H

#define WIDTH 80
#define HEIGHT 24
#define OBJ_COUNT 4

typedef struct {
    float x, y;
    float vx, vy;
    float width, height;
    float angle;
    float ang_vel;
    float radius;
    float mass;
    char symbol;
} Entity;

void set_nonblocking(int state);
void clear_and_home();
void init_objects(Entity *objs);
void resolve_collisions(Entity *a, Entity *b);
void handle_house_collision(Entity *e, int hX, int hY, int hW, int hH);
void usleep_cross(unsigned int usec);

#endif