#ifndef ROBOT_H
#define ROBOT_H
#include "Point.h"

class Robot {
public:
	enum orientationType { north, south, east, west };
	void init();
	void print() const;
	void setOrientation(orientationType);
	bool forward();
	bool reverse();
	void turnCW();
	void turnAntiCW();
	bool eastEnd();
	bool westEnd();
	bool northEnd();
	bool southEnd();
	bool zag();
	bool zig();

	//operator overloading
	Robot& operator++();
	Robot operator--();
	double operator-(const Robot& rhs) const;
	bool operator==(const Robot& rhs) const;

	//accesor functions
	int getX() const;
	int getY() const;
	orientationType getOrientation() const;
private:
	Point location;
	orientationType orientation;
};

#endif

