#pragma once
#include <iostream>

class Figure {
public:
    virtual ~Figure() {}
    virtual void draw() = 0;
    virtual void erase() = 0;
    virtual void move() = 0;
    virtual bool isActive() const = 0;
    virtual void setActive(bool active) = 0;
};
