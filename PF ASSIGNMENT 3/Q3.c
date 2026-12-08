/*ASSINGMENT 3 QUESTION 3
* Name:    Ibraheem Riaz
* Roll No: 26K-0009
* Class:   BAI 1A
*/


#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define AREA 1
#define PERIMETER 2
#define ORIGIN_DISTANCE 3

typedef struct { int type; float x, y; } Dot;
typedef struct { int type; float x1, y1, x2, y2; } Line;
typedef struct { int type; float x1, y1, x2, y2, x3, y3; } Triangle;
typedef struct { int type; float x, y, side; } Square;
typedef struct { int type; float x, y, width, height; } Rectangle;

float distance(float x1, float y1, float x2, float y2) {
    return sqrtf((x2 - x1) * (x2 - x1) + (y2 - y1) * (y2 - y1));
}

/* For shapes with area, the origin distance is measured to the centre point
   (midpoint for a line, centroid for a triangle). */
float calculateProperty(void *shapePtr, int propertyType) {
    int type = *(int *)shapePtr;

    switch (type) {
    case 0: {
        Dot *d = (Dot *)shapePtr;
        if (propertyType == ORIGIN_DISTANCE)
            return distance(0, 0, d->x, d->y);
        return 0;
    }
    case 1: {
        Line *l = (Line *)shapePtr;
        if (propertyType == AREA)
            return 0;
        if (propertyType == PERIMETER)
            return distance(l->x1, l->y1, l->x2, l->y2);
        return distance(0, 0, (l->x1 + l->x2) / 2, (l->y1 + l->y2) / 2);
    }
    case 2: {
        Triangle *t = (Triangle *)shapePtr;
        if (propertyType == AREA)
            return fabsf(t->x1 * (t->y2 - t->y3) + t->x2 * (t->y3 - t->y1) + t->x3 * (t->y1 - t->y2)) / 2;
        if (propertyType == PERIMETER)
            return distance(t->x1, t->y1, t->x2, t->y2)
                 + distance(t->x2, t->y2, t->x3, t->y3)
                 + distance(t->x3, t->y3, t->x1, t->y1);
        return distance(0, 0, (t->x1 + t->x2 + t->x3) / 3, (t->y1 + t->y2 + t->y3) / 3);
    }
    case 3: {
        Square *s = (Square *)shapePtr;
        if (propertyType == AREA)
            return s->side * s->side;
        if (propertyType == PERIMETER)
            return 4 * s->side;
        return distance(0, 0, s->x + s->side / 2, s->y + s->side / 2);
    }
    case 4: {
        Rectangle *r = (Rectangle *)shapePtr;
        if (propertyType == AREA)
            return r->width * r->height;
        if (propertyType == PERIMETER)
            return 2 * (r->width + r->height);
        return distance(0, 0, r->x + r->width / 2, r->y + r->height / 2);
    }
    }
    return 0;
}

int main() {
    const char *names[] = {"Dot", "Line", "Triangle", "Square", "Rectangle"};
    void *shapes[5];

    Dot *dot = (Dot *)malloc(sizeof(Dot));
    dot->type = 0; dot->x = 3; dot->y = 4;

    Line *line = (Line *)malloc(sizeof(Line));
    line->type = 1; line->x1 = 0; line->y1 = 0; line->x2 = 3; line->y2 = 4;

    Triangle *tri = (Triangle *)malloc(sizeof(Triangle));
    tri->type = 2;
    tri->x1 = 0; tri->y1 = 0; tri->x2 = 4; tri->y2 = 0; tri->x3 = 0; tri->y3 = 3;

    Square *sq = (Square *)malloc(sizeof(Square));
    sq->type = 3; sq->x = 1; sq->y = 1; sq->side = 2;

    Rectangle *rect = (Rectangle *)malloc(sizeof(Rectangle));
    rect->type = 4; rect->x = 2; rect->y = 1; rect->width = 4; rect->height = 3;

    shapes[0] = dot;
    shapes[1] = line;
    shapes[2] = tri;
    shapes[3] = sq;
    shapes[4] = rect;

    for (int i = 0; i < 5; i++) {
        int type = *(int *)shapes[i];
        printf("%-10s area = %6.2f   perimeter/length = %6.2f   distance from origin = %6.2f\n",
               names[type],
               calculateProperty(shapes[i], AREA),
               calculateProperty(shapes[i], PERIMETER),
               calculateProperty(shapes[i], ORIGIN_DISTANCE));
    }

    for (int i = 0; i < 5; i++)
        free(shapes[i]);
    return 0;
}
