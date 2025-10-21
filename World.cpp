#include "World.h"
#include <iostream>

void World::print() const {
    for (int i = 0; i < 3; i++) {
        std::cout << "Coin " << i + 1 << ": ";
        points[i].print();
        std::cout << "\n";
    }
}

void World::set(int i, int x, int y) {
    if (i >= 0 && i < 3) {
        points[i].set(x, y);
    }
}

Point World::getCoin(int i) const {
    if (i >= 0 && i < 3) {
        return points[i];
    }
    return Point();
}