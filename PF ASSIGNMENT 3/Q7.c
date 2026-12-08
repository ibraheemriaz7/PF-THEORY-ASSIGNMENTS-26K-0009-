/*ASSINGMENT 3 QUESTION 7
* Name:    Ibraheem Riaz
* Roll No: 26K-0009
* Class:   BAI 1A
*/



#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define AREA 1
#define PERIMETER 2
#define ORIGIN_DISTANCE 3

typedef struct { int type; double x, y; } Dot;
typedef struct { int type; double x1, y1, x2, y2; } Line;

float calculateProperty(void *shapePtr, int propertyType) {
    int type = *(int *)shapePtr;

    if (type == 0) {
        Dot *d = (Dot *)shapePtr;
        if (propertyType == ORIGIN_DISTANCE)
            return (float)sqrt(d->x * d->x + d->y * d->y);
        return 0;
    }
    if (type == 1) {
        Line *l = (Line *)shapePtr;
        double dx = l->x2 - l->x1;
        double dy = l->y2 - l->y1;
        if (propertyType == PERIMETER)
            return (float)sqrt(dx * dx + dy * dy);
        if (propertyType == ORIGIN_DISTANCE) {
            double mx = (l->x1 + l->x2) / 2;
            double my = (l->y1 + l->y2) / 2;
            return (float)sqrt(mx * mx + my * my);
        }
    }
    return 0;
}

int comparePoints(const void *a, const void *b) {
    const Dot *p = (const Dot *)a;
    const Dot *q = (const Dot *)b;
    if (p->x < q->x) return -1;
    if (p->x > q->x) return 1;
    if (p->y < q->y) return -1;
    if (p->y > q->y) return 1;
    return 0;
}

double cross(Dot o, Dot a, Dot b) {
    return (a.x - o.x) * (b.y - o.y) - (a.y - o.y) * (b.x - o.x);
}

Line *computeConvexHull(const Dot *points, int n, int *hullEdgeCount) {
    Dot *sorted = (Dot *)malloc(n * sizeof(Dot));
    Dot *hull = (Dot *)malloc(2 * n * sizeof(Dot));
    if (sorted == NULL || hull == NULL) {
        printf("Not enough memory\n");
        exit(1);
    }
    memcpy(sorted, points, n * sizeof(Dot));
    qsort(sorted, n, sizeof(Dot), comparePoints);

    int k = 0;
    for (int i = 0; i < n; i++) {
        while (k >= 2 && cross(hull[k - 2], hull[k - 1], sorted[i]) <= 0)
            k--;
        hull[k++] = sorted[i];
    }
    for (int i = n - 2, lower = k + 1; i >= 0; i--) {
        while (k >= lower && cross(hull[k - 2], hull[k - 1], sorted[i]) <= 0)
            k--;
        hull[k++] = sorted[i];
    }
    k--;  /* the last point repeats the first one */

    int edges = (k == 2) ? 1 : k;
    if (k < 2)
        edges = 0;

    Line *result = (Line *)malloc((edges > 0 ? edges : 1) * sizeof(Line));
    if (result == NULL) {
        printf("Not enough memory\n");
        exit(1);
    }
    for (int i = 0; i < edges; i++) {
        Dot a = hull[i];
        Dot b = hull[(i + 1) % k];
        result[i].type = 1;
        result[i].x1 = a.x;
        result[i].y1 = a.y;
        result[i].x2 = b.x;
        result[i].y2 = b.y;
    }

    free(sorted);
    free(hull);
    *hullEdgeCount = edges;
    return result;
}

int main(int argc, char *argv[]) {
    const char *fileName = (argc > 1) ? argv[1] : "points.txt";

    FILE *fp = fopen(fileName, "r");
    if (fp == NULL) {
        printf("Error: could not open %s\n", fileName);
        return 1;
    }

    int n;
    if (fscanf(fp, "%d", &n) != 1 || n < 3) {
        printf("Error: the file must start with N >= 3\n");
        fclose(fp);
        return 1;
    }

    Dot *points = (Dot *)malloc(n * sizeof(Dot));
    if (points == NULL) {
        printf("Not enough memory\n");
        fclose(fp);
        return 1;
    }
    for (int i = 0; i < n; i++) {
        points[i].type = 0;
        if (fscanf(fp, "%lf,%lf", &points[i].x, &points[i].y) != 2) {
            printf("Error: could not read point %d\n", i + 1);
            free(points);
            fclose(fp);
            return 1;
        }
    }
    fclose(fp);

    int edgeCount = 0;
    Line *edges = computeConvexHull(points, n, &edgeCount);

    printf("Convex hull has %d edges:\n", edgeCount);
    float perimeter = 0;
    for (int i = 0; i < edgeCount; i++) {
        float length = calculateProperty(&edges[i], PERIMETER);
        perimeter += length;
        printf("Edge %d: (%.4f, %.4f) -> (%.4f, %.4f)  length = %.4f\n",
               i + 1, edges[i].x1, edges[i].y1, edges[i].x2, edges[i].y2, length);
    }
    printf("Total perimeter = %.4f\n", perimeter);

    free(points);
    free(edges);
    return 0;
}
