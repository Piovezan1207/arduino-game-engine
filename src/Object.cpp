#include "Object.h"

Object::Object(size size, color color) {
    this->objSize = size;
    this->objColor = color;
}

void Object::setSize(size size) {
    this->objSize = size;
}

void Object::setColor(color color) {
    this->objColor = color;
}