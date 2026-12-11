
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Shape types 
#define DOT 0
#define LINE 1
#define TRIANGLE 2
#define SQUARE 3
#define RECTANGLE 4

// Property types 
#define AREA 0
#define PERIMETER 1   // length for a line 
#define DISTANCE 2    // distance from origin to the shape's reference point 

// Every struct starts with int type 
typedef struct { int type; float x, y; } Dot;
typedef struct { int type; float x1, y1, x2, y2; } Line;
typedef struct { int type; float x1, y1, x2, y2, x3, y3; } Triangle;
typedef struct { int type; float x, y, side; } Square;            //(x,y) = corner 
typedef struct { int type; float x, y, width, height; } Rectangle; //(x,y) = corner 

// Distance between two points 
float dist(float xa, float ya, float xb, float yb) {
    return sqrt((xa - xb) * (xa - xb) + (ya - yb) * (ya - yb));
}

// Generic function: works out the shape type from the first member and returns the requested property.
float calculateProperty(void *shapePtr, int propertyType) {
    int type = *(int *)shapePtr;      // read the type tag 
    float area = 0, perimeter = 0;
    float cx = 0, cy = 0;             // reference point used for the distance 

    switch (type) {
    case DOT: {
        Dot *d = (Dot *)shapePtr;
        cx = d->x; cy = d->y;
        break;                        // area and perimeter stay 0 
    }
    case LINE: {
        Line *l = (Line *)shapePtr;
        perimeter = dist(l->x1, l->y1, l->x2, l->y2);   //length 
        cx = (l->x1 + l->x2) / 2;                       // midpoint
        cy = (l->y1 + l->y2) / 2;
        break;
    }
    case TRIANGLE: {
        Triangle *t = (Triangle *)shapePtr;
        area = fabs(t->x1 * (t->y2 - t->y3) + t->x2 * (t->y3 - t->y1) + t->x3 * (t->y1 - t->y2)) / 2;
        perimeter = dist(t->x1, t->y1, t->x2, t->y2)
                  + dist(t->x2, t->y2, t->x3, t->y3)
                  + dist(t->x3, t->y3, t->x1, t->y1);
        cx = (t->x1 + t->x2 + t->x3) / 3;               // centroid 
        cy = (t->y1 + t->y2 + t->y3) / 3;
        break;
    }
    case SQUARE: {
        Square *s = (Square *)shapePtr;
        area = s->side * s->side;
        perimeter = 4 * s->side;
        cx = s->x + s->side / 2;                        // centre 
        cy = s->y + s->side / 2;
        break;
    }
    case RECTANGLE: {
        Rectangle *r = (Rectangle *)shapePtr;
        area = r->width * r->height;
        perimeter = 2 * (r->width + r->height);
        cx = r->x + r->width / 2;                       //centre 
        cy = r->y + r->height / 2;
        break;
    }
    default:
        printf("Unknown shape type %d\n", type);
        return -1;
    }

    // Return what was asked for 
    if (propertyType == AREA) return area;
    if (propertyType == PERIMETER) return perimeter;
    return dist(cx, cy, 0, 0);        /* DISTANCE */
}

int main() {
    //Dynamically allocate one of each shape 
    Dot *d = (Dot *)malloc(sizeof(Dot));
    Line *l = (Line *)malloc(sizeof(Line));
    Triangle *t = (Triangle *)malloc(sizeof(Triangle));
    Square *s = (Square *)malloc(sizeof(Square));
    Rectangle *r = (Rectangle *)malloc(sizeof(Rectangle));

    // Fill in the values 
    *d = (Dot){DOT, 3, 4};
    *l = (Line){LINE, 0, 0, 3, 4};
    *t = (Triangle){TRIANGLE, 0, 0, 4, 0, 0, 3};
    *s = (Square){SQUARE, 1, 1, 2};
    *r = (Rectangle){RECTANGLE, 2, 2, 4, 3};

    // Store everything in one array of void pointers 
	void *shapes[5] = {d, l, t, s, r};
    const char *names[5] = {"Dot", "Line", "Triangle", "Square", "Rectangle"};

    // Print the properties of every shape the same way 
    for (int i = 0; i < 5; i++) {
        printf("%s:\n", names[i]);
        printf("  Area              = %.2f\n", calculateProperty(shapes[i], AREA));
        printf("  Perimeter/Length  = %.2f\n", calculateProperty(shapes[i], PERIMETER));
        printf("  Distance(Origin)  = %.2f\n", calculateProperty(shapes[i], DISTANCE));
    }

    // Free memory 
    for (int i = 0; i < 5; i++) {
        free(shapes[i]);
    }
    return 0;
}
