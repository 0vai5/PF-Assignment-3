#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define DOT        0
#define LINE       1
#define TRIANGLE   2
#define SQUARE     3
#define RECTANGLE  4

#define AREA       0
#define PERIMETER  1
#define DISTANCE   2

struct Dot {
	int type;
	float x, y;
};

struct Line {
	int type;
	float x1, y1, x2, y2;
};

struct Triangle {
	int type;
	float x1, y1, x2, y2, x3, y3;
};

struct Square {
	int type;
	float x, y;
	float side;
};

struct Rectangle {
	int type;
	float x, y;
	float width, height;
};

float dist(float x1, float y1, float x2, float y2) {
	return sqrt((x2 - x1) * (x2 - x1) + (y2 - y1) * (y2 - y1));
}

float calculateProperty(void *shapePtr, int propertyType) {
	int type = *(int *)shapePtr;

	switch (type) {
		case DOT: {
			struct Dot *d = (struct Dot *)shapePtr;
			switch (propertyType) {
				case AREA:      return 0;
				case PERIMETER: return 0;
				case DISTANCE:  return sqrt(d->x * d->x + d->y * d->y);
			}
			return -1;
		}
		case LINE: {
			struct Line *l = (struct Line *)shapePtr;
			switch (propertyType) {
				case AREA:      return 0;
				case PERIMETER: return dist(l->x1, l->y1, l->x2, l->y2);
				case DISTANCE: {
					float midpointX = (l->x1 + l->x2) / 2;
					float midpointY = (l->y1 + l->y2) / 2;
					return sqrt(midpointX * midpointX + midpointY * midpointY);
				}
			}
			return -1;
		}
		case TRIANGLE: {
			struct Triangle *t = (struct Triangle *)shapePtr;
			switch (propertyType) {
				case AREA:
					return fabs(t->x1 * (t->y2 - t->y3) +
					            t->x2 * (t->y3 - t->y1) +
					            t->x3 * (t->y1 - t->y2)) / 2;
				case PERIMETER:
					return dist(t->x1, t->y1, t->x2, t->y2) +
					       dist(t->x2, t->y2, t->x3, t->y3) +
					       dist(t->x3, t->y3, t->x1, t->y1);
				case DISTANCE: {
					float cx = (t->x1 + t->x2 + t->x3) / 3;
					float cy = (t->y1 + t->y2 + t->y3) / 3;
					return sqrt(cx * cx + cy * cy);
				}
			}
			return -1;
		}
		case SQUARE: {
			struct Square *s = (struct Square *)shapePtr;
			switch (propertyType) {
				case AREA:      return s->side * s->side;
				case PERIMETER: return 4 * s->side;
				case DISTANCE:  return sqrt(s->x * s->x + s->y * s->y);
			}
			return -1;
		}
		case RECTANGLE: {
			struct Rectangle *r = (struct Rectangle *)shapePtr;
			switch (propertyType) {
				case AREA:      return r->width * r->height;
				case PERIMETER: return 2 * (r->height + r->width);
				case DISTANCE:  return sqrt(r->x * r->x + r->y * r->y);
			}
			return -1;
		}
	}

	return -1;
}

int main() {
	void *shapes[5];
	const char *names[5] = {"Dot", "Line", "Triangle", "Square", "Rectangle"};
	int i;

	struct Dot *d = malloc(sizeof(struct Dot));
	if (d == NULL) {
		printf("Memory error\n");
		return 1;
	}
	d->type = DOT;
	d->x = 4;
	d->y = 6;
	shapes[0] = d;

	struct Line *l = malloc(sizeof(struct Line));
	if (l == NULL) {
		printf("Memory error\n");
		return 1;
	}
	l->type = LINE;
	l->x1 = 4;
	l->y1 = 6;
	l->x2 = 10;
	l->y2 = 12;
	shapes[1] = l;

	struct Triangle *t = malloc(sizeof(struct Triangle));
	if (t == NULL) {
		printf("Memory error\n");
		return 1;
	}
	t->type = TRIANGLE;
	t->x1 = 0;
	t->y1 = 0;
	t->x2 = 4;
	t->y2 = 0;
	t->x3 = 0;
	t->y3 = 3;
	shapes[2] = t;

	struct Square *s = malloc(sizeof(struct Square));
	if (s == NULL) {
		printf("Memory error\n");
		return 1;
	}
	s->type = SQUARE;
	s->x = 2;
	s->y = 3;
	s->side = 5;
	shapes[3] = s;

	struct Rectangle *r = malloc(sizeof(struct Rectangle));
	if (r == NULL) {
		printf("Memory error\n");
		return 1;
	}
	r->type = RECTANGLE;
	r->x = 1;
	r->y = 2;
	r->width = 4;
	r->height = 6;
	shapes[4] = r;

	for (i = 0; i < 5; i++) {
		int type = *(int *)shapes[i];
		printf("%s\n", names[type]);
		printf("  Area: %.2f\n", calculateProperty(shapes[i], AREA));
		printf("  Perimeter/Length: %.2f\n", calculateProperty(shapes[i], PERIMETER));
		printf("  Distance from origin: %.2f\n\n", calculateProperty(shapes[i], DISTANCE));
	}

	for (i = 0; i < 5; i++) {
		free(shapes[i]);
	}

	return 0;
}
