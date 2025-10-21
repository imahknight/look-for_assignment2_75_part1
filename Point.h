#ifndef POINT_H
#define POINT_H

class Point {
private:
	int x;
	int y;
public:
	void print() const;
	void set(int, int);
	int getX() const;
	int getY() const;
};

#endif