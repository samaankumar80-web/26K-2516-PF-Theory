
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define DOT 0
#define LINE 1
#define AREA 0
#define PERIMETER 1   // length for a line
#define DISTANCE 2

typedef struct { int type; double x; double y; } Dot;
typedef struct { int type; double x1, y1; double x2, y2; } Line;

// Generic property function (Dot and Line versions, using double) 
double calculateProperty(void *shapePtr, int propertyType) {
    int type = *(int *)shapePtr;     // read the type tag 
    if (type == DOT) {
        Dot *d = (Dot *)shapePtr;
        if (propertyType == DISTANCE) return sqrt(d->x * d->x + d->y * d->y);
        return 0;                    // a dot has no area or length 
    }
    if (type == LINE) {
        Line *l = (Line *)shapePtr;
        if (propertyType == PERIMETER) {
            return sqrt((l->x2 - l->x1) * (l->x2 - l->x1) + (l->y2 - l->y1) * (l->y2 - l->y1));
        }
        if (propertyType == DISTANCE) {   // distance of the midpoint 
            double mx = (l->x1 + l->x2) / 2, my = (l->y1 + l->y2) / 2;
            return sqrt(mx * mx + my * my);
        }
        return 0;
    }
    return -1;                       // unknown type 
}

// Returns a dynamic array of hull edges and sets *hullEdgeCount 
Line *computeConvexHull(const Dot *points, int n, int *hullEdgeCount) {
    Line *edges = (Line *)malloc(n * sizeof(Line));   // hull has at most n edges 
    int count = 0;

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            if (i == j) continue;
            // skip two identical points 
            if (points[i].x == points[j].x && points[i].y == points[j].y) continue;

            double dx = points[j].x - points[i].x;
            double dy = points[j].y - points[i].y;
            double len2 = dx * dx + dy * dy;
            int ok = 1;

            // Check every other point against the line i -> j 
            for (int k = 0; k < n && ok; k++) {
                double cross = dx * (points[k].y - points[i].y) - dy * (points[k].x - points[i].x);
                if (cross < -1e-9) {
                    ok = 0;                          // point is on the right: not an edge 
                } else if (fabs(cross) <= 1e-9) {
                    // point on the same line: it must lie inside the segment i-j
                    double dot = (points[k].x - points[i].x) * dx + (points[k].y - points[i].y) * dy;
                    if (dot < -1e-9 || dot > len2 + 1e-9) ok = 0;
                }
            }

            if (ok) {
                edges[count].type = LINE;            // type must be 1
                edges[count].x1 = points[i].x;
                edges[count].y1 = points[i].y;
                edges[count].x2 = points[j].x;
                edges[count].y2 = points[j].y;
                count++;
            }
        }
    }
    *hullEdgeCount = count;
    return edges;
}

int main() {
    // 1. Read N and the points 
    FILE *fp = fopen("points.txt", "r");
    if (fp == NULL) {
        printf("Error: could not open points.txt\n");
        return 1;
    }
    int n;
    fscanf(fp, "%d", &n);
    Dot *points = (Dot *)malloc(n * sizeof(Dot));
    for (int i = 0; i < n; i++) {
        points[i].type = DOT;
        fscanf(fp, "%lf,%lf", &points[i].x, &points[i].y);   // "x,y" format
    }
    fclose(fp);

    // 2. Compute the hull 
    int edgeCount = 0;
    Line *hull = computeConvexHull(points, n, &edgeCount);

    // 3. Print each edge with its length and add up the perimeter 
    double perimeter = 0;
    printf("Convex hull edges:\n");
    for (int i = 0; i < edgeCount; i++) {
        double len = calculateProperty(&hull[i], PERIMETER);
        printf("Edge %d: (%.4f, %.4f) -> (%.4f, %.4f)  length = %.4f\n",
               i + 1, hull[i].x1, hull[i].y1, hull[i].x2, hull[i].y2, len);
        perimeter += len;
    }
    printf("Total perimeter = %.4f\n", perimeter);

    // 4. Free memory 
    free(points);
    free(hull);
    return 0;
}
