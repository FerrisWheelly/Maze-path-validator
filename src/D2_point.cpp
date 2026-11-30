#include "PROJECT_H.h"

// Constructor → initializes a point with given x and y coordinates
D2_point::D2_point(int x, int y) {
    this->x = x;
    this->y = y;
}

// Setter function → updates the coordinates of the point
void D2_point::set(int x, int y) {
    this->x = x;
    this->y = y;
}

// Getter for x-coordinate
int D2_point::getx() const {
    return x;
}

// Getter for y-coordinate
int D2_point::gety() const {
    return y;
}