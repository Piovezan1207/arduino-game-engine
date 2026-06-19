#ifndef OBJECT_H
#define OBJECT_H

struct color {
    int r;
    int g;
    int b;
};

struct size {
    int width;
    int height;
};

class Object {
    public:
    size objSize;
    color objColor;
    Object() {}
    Object(size size, color color);
    void setSize(size size);
    void setColor(color color);
};

#endif // OBJECT_H