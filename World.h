#ifndef World_H
#define World_H
#include "Point.h"

class World {
private:
	Point points[3];
public:
	void print() const;
	void set(int, int, int);
	Point getCoin(int) const;
};

#endif