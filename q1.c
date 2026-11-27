#include <stdio.h>
#include <stdlib.h>
#include <math.h>


struct Dot
{
    int type;
    float x,y;
};

struct Line
{
    int type;
    float x1,y1,x2,y2;
};

struct Triangle
{
    int type;
    float x1,y1, x2,y2,x3, y3;
};

struct Square
{
    int type;
    float x, y,side;
};

struct Rectangle
{
    int type;
    float x,y,width,height;
};

float calculateProperty(void *shapePtr,int propertyType)
{
    int shape_type = *(int *)shapePtr;

    switch (shape_type)
    {
        case 0:
        {
            struct Dot *d = shapePtr;
            if (propertyType == 0 || propertyType== 1)
            {
                return 0;
            }
            if (propertyType ==2)
            {
                return sqrt(d->x * d->x + d->y * d->y);
            }
            break;
        }
        case 1:
        {
            struct Line *l = shapePtr;
            if (propertyType == 0)
            {
                return 0;
            }
            if (propertyType==1)
            {
                float dx = l->x2 - l->x1;
                float dy = l->y2 - l->y1;
                return sqrt(dx * dx + dy * dy);
            }
            if (propertyType ==2)
            {
                float mid_x = (l->x1 + l->x2) / 2;
                float mid_y = (l->y1 + l->y2) / 2;
                return sqrt(mid_x * mid_x + mid_y * mid_y);
            }
            break;
        }
        case 2:
        {
            struct Triangle *t = shapePtr;
            if (propertyType == 0)
            {
                float val = t->x1 * (t->y2 - t->y3) + t->x2 * (t->y3 - t->y1) + t->x3 * (t->y1 - t->y2);
                if (val < 0)
                {
                    val = -val;
                }
                return 0.5 * val;
            }
            if (propertyType == 1)
            {
                float s1 = sqrt((t->x2 - t->x1) * (t->x2 - t->x1) + (t->y2 - t->y1) * (t->y2 - t->y1));
                float s2 = sqrt((t->x3 - t->x2) * (t->x3 - t->x2) + (t->y3 - t->y2) * (t->y3 - t->y2));
                float s3 = sqrt((t->x1 - t->x3) * (t->x1 - t->x3) + (t->y1 - t->y3) * (t->y1 - t->y3));
                return s1+ s2+s3;
            }
            if (propertyType== 2)
            {
                float cx = (t->x1 + t->x2 + t->x3) / 3;
                float cy = (t->y1 + t->y2 + t->y3) / 3;
                return sqrt(cx * cx + cy * cy);
            }
            break;
        }
        case 3:
        {
            struct Square *s = shapePtr;
            if (propertyType== 0)
            {
                return s->side * s->side;
            }
            if (propertyType == 1)
            {
                return 4 * s->side;
            }
            if (propertyType ==2)
            {
                return sqrt(s->x * s->x + s->y * s->y);
            }
            break;
        }
        case 4:
        {
            struct Rectangle *r = shapePtr;
            if (propertyType == 0)
            {
                return r->width * r->height;
            }
            if (propertyType == 1)
            {
                return 2 * (r->width + r->height);
            }
            if (propertyType == 2)
            {
                return sqrt(r->x * r->x + r->y * r->y);
            }
            break;
        }
    }
    return -1;
}



int main()
{
    void *shapes[5];

    struct Dot *d = malloc(sizeof(struct Dot));
    d->type = 0;
    d->x = 3;
    d->y = 4;
    shapes[0] = d;

    struct Line *l = malloc(sizeof(struct Line));
    l->type = 1;
    l->x1 = 0;
    l->y1 = 0;
    l->x2 = 6;
    l->y2 = 8;
    shapes[1] = l;

    struct Triangle *t = malloc(sizeof(struct Triangle));
    t->type = 2;
    t->x1 = 0;
    t->y1 = 0;
    t->x2 = 4;
    t->y2 = 0;
    t->x3 = 0;
    t->y3 = 3;
    shapes[2] = t;

    struct Square *s = malloc(sizeof(struct Square));
    s->type = 3;
    s->x = 2;
    s->y = 2;
    s->side = 5;
    shapes[3] = s;

    struct Rectangle *r = malloc(sizeof(struct Rectangle));
    r->type = 4;
    r->x = 1;
    r->y = 1;
    r->width = 4;
    r->height = 6;
    shapes[4] = r;

    char *shape_names[5] = {"Dot","Line", "Triangle","Square", "Rectangle"};

    for (int i = 0; i < 5; i++)
    {
        printf("Shape: %s\n",shape_names[i]);
        printf("Area: %.2f\n", calculateProperty(shapes[i],0));
        printf("Perimeter/Length: %.2f\n",calculateProperty(shapes[i], 1));
        printf("Distance from Origin: %.2f\n\n", calculateProperty(shapes[i],2));
    }

    for (int i = 0; i < 5; i++)
    {
        free(shapes[i]);
    }

    return 0;
}