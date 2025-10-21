#include "Point.h"
#include <iostream>

void Point::print() const {
	std::cout << "(" << x << ", " << y << ")";
}
void Point::set(int x, int y) {
	this->x = x;
	this->y = y;
}
int Point::getX() const {
	return x;
}
int Point::getY() const {
	return y;
}