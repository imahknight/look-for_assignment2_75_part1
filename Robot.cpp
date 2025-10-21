#include "Robot.h"
#include <iostream>
#include <cmath>

void Robot::init() {
	location.set(0, 0);
	orientation = east;
}
void Robot::print() const {
	std::cout << "I am at ";
	location.print();
	std::cout << " and I am facing ";
	switch (orientation) {
	case north:
		std::cout << "north.";
		break;
	case south:
		std::cout << "south.";
		break;
	case east:
		std::cout << "east.";
		break;
	case west:
		std::cout << "west.";
		break;
	}
	std::cout << "\n";
}
void Robot::setOrientation(orientationType orientation) {
	this->orientation = orientation;
}
bool Robot::forward() {
	int x = location.getX();
	int y = location.getY();

	if ((orientation == north && y == 9) ||
		(orientation == south && y == 0) ||
		(orientation == east && x == 9) ||
		(orientation == west && x == 0)) {
		return false;
	}

	if (orientation == north) location.set(x, y + 1);
	else if (orientation == south) location.set(x, y - 1);
	else if (orientation == east) location.set(x + 1, y);
	else if (orientation == west) location.set(x - 1, y);
	return true;
}
bool Robot::reverse() {
	int x = location.getX();
	int y = location.getY();

	if ((orientation == north && y == 0) ||
		(orientation == south && y == 9) ||
		(orientation == east && x == 0) ||
		(orientation == west && x == 9)) {
		return false;
	}

	if (orientation == north) location.set(x, y - 1);
	else if (orientation == south) location.set(x, y + 1);
	else if (orientation == east)  location.set(x - 1, y);
	else if (orientation == west)  location.set(x + 1, y);
	return true;
}
void Robot::turnCW() {
	switch (orientation) {
	case north:
		orientation = east;
		break;
	case south:
		orientation = west;
		break;
	case east:
		orientation = south;
		break;
	case west:
		orientation = north;
		break;
	}
}
void Robot::turnAntiCW() {
	switch (orientation) {
	case north:
		orientation = west;
		break;
	case south:
		orientation = east;
		break;
	case east:
		orientation = north;
		break;
	case west:
		orientation = south;
		break;
	}
}
bool Robot::eastEnd() {
	if (location.getX() == 9) {
		return true;
	}
	return false;
}
bool Robot::westEnd() {
	if (location.getX() == 0) {
		return true;
	}
	return false;
}
bool Robot::northEnd() {
	if (location.getY() == 9) {
		return true;
	}
	return false;
}
bool Robot::southEnd() {
	if (location.getY() == 0) {
		return true;
	}
	return false;
}
bool Robot::zag() {
	if (!eastEnd()) {
		return false;
	}
	turnCW();
	if (!forward()) {
		return false;
	}
	turnCW();
	return true;
}
bool Robot::zig() {
	if (!westEnd()) {
		return false;
	}
	turnAntiCW();
	if (!forward()) {
		return false;
	}
	turnAntiCW();
	return true;
}
Robot& Robot::operator++() {
	forward();
	return *this;
}
Robot Robot::operator--() {
	reverse();
	return *this;
}
double Robot::operator-(const Robot& rhs) const {
	return std::sqrt(pow(static_cast<double>(rhs.getX() - getX()), 2) +
	    pow(static_cast<float>(rhs.getY() - getY()), 2)
	);
}
bool Robot::operator==(const Robot& rhs) const {
	return getX() == rhs.getX() && getY() == rhs.getY();
}
int Robot::getX() const {
	return location.getX();
}
int Robot::getY() const {
	return location.getY();
}
Robot::orientationType Robot::getOrientation() const {
	return orientation;
}