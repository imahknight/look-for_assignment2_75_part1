//Robot game. You can play against computer to find coins. The first person to find two out of 3 coins wins. You and the computer take turns and move one step per turn. You can move wherever you want along the grid while the computer must traverse using zig-zag movement.

#include "Robot.h"
#include "Point.h"
#include "World.h"
#include <iostream>
#include <cstdlib>
#include <ctime>
#include <string>
#include <fstream>

//human-only movement functions

bool moveNorth(Robot& human);
bool moveSouth(Robot& human);
bool moveEast(Robot& human);
bool moveWest(Robot& human);
void printGrid(const Robot& human, const Robot& computer);

int main() {
	std::srand(static_cast<unsigned int>(std::time(nullptr)));

	std::ifstream in("commands.txt");
	if (in.is_open()) {
		std::string line;
		std::cout << "Past commands:\n";
		while (std::getline(in, line)) {
			std::cout << line << "\n";
		}
		in.close();
		std::ofstream clear("commands.txt", std::ios::trunc);
		if (clear.is_open()) {
			clear.close();
		}
	}

	World world;
	Robot computer;
	Robot human;

	//setting location to (0,0)
	computer.init();
	human.init();

	int humanFound = 0;
	int computerFound = 0;
	int found = 0;

	//randomizes coin locations and prevents duplicates
	for (int i = 0; i < 3; ++i) {
		int x, y;
		bool duplicate;
		do {
			x = std::rand() % 10;
			y = std::rand() % 10;
			duplicate = false;
			for (int j = 0; j < i; ++j) {
				Point p = world.getCoin(j);
				if (p.getX() == x && p.getY() == y) {
					duplicate = true;
				}
			}
		} while (duplicate);
		world.set(i, x, y);
	}

	//array shows how many coins have been found
	bool seen[3] = { false, false, false };

	{
		int humanX = human.getX(), humanY = human.getY();
		for (int i = 0; i < 3; ++i) {
			Point p = world.getCoin(i);
			if (!seen[i] && p.getX() == humanX && p.getY() == humanY) {
				seen[i] = true;
				++humanFound;
				++found;
				std::cout << "You found a coin at (" << humanX << ", " << humanY << ")!\n";
				break;
			}
		}
	}
	{
		int computerX = computer.getX(), computerY = computer.getY();
		for (int i = 0; i < 3; ++i) {
			Point p = world.getCoin(i);
			if (!seen[i] && p.getX() == computerX && p.getY() == computerY) {
				seen[i] = true;
				++computerFound;
				++found;
				std::cout << "Computer found a coin at (" << computerX << ", " << computerY << ")!\n";
				break;
			}
		}
	}

	std::cout << "Game is starting!!!\n";
	std::cout << "Movement Controls:\nn - north\ns - south\nw - west\ne - east\nq - quit\nMust get 2 coins to win!!!\n";
	std::cout << "You are at (" << human.getX() << ", " << human.getY()
		<< "), Computer is at (" << computer.getX() << ", " << computer.getY() << ").\n";

	printGrid(human, computer);
	std::cout << "Distance: " << (human - computer) << "\n";
	if (human == computer) std::cout << "The robots are overlapping!\n";

	while (humanFound < 2 && computerFound < 2 && found < 3) {
		char c;
		bool moved;
		do {
			std::cout << "\nEnter your move: \nn - north\ns - south\nw - west\ne - east\nq - quit\n";
			moved = false;

			if (!(std::cin >> c)) {
				std::cout << "You quit. Program ended.\n";
				return 0;
			}
			std::ofstream out("commands.txt", std::ios::app);
			if (out.is_open()) {
				out << c << "\n";
				out.close();
			}

			switch (c) {
			case 'n':
			case 'N':
				moved = moveNorth(human);
				if (!moved) std::cout << "You hit the wall and can't go north.\n";
				break;
			case 's':
			case 'S':
				moved = moveSouth(human);
				if (!moved) std::cout << "You hit the wall and can't go south.\n";
				break;
			case 'e':
			case 'E':
				moved = moveEast(human);
				if (!moved) std::cout << "You hit the wall and can't go east.\n";
				break;
			case 'w':
			case 'W':
				moved = moveWest(human);
				if (!moved) std::cout << "You hit the wall and can't go west.\n";
				break;
			case 'q':
			case 'Q':
				std::cout << "You quit. Program ended.\n";
				return 0;
			default:
				std::cout << "Invalid input. Try again.\n";
				break;
			}
		} while (!moved);

		std::cout << "You (Y) moved to (" << human.getX() << ", " << human.getY() << ").\n";

		{
			int humanX = human.getX(), humanY = human.getY();
			for (int i = 0; i < 3; ++i) {
				Point p = world.getCoin(i);
				if (!seen[i] && p.getX() == humanX && p.getY() == humanY) {
					seen[i] = true;
					++humanFound;
					++found;
					std::cout << "You found a coin! (Total: " << humanFound << ")\n";
					break;
				}
			}
		}

		if (humanFound < 2 && found < 3) {
			bool computerMoved = false;
			if (computer.forward()) {
				computerMoved = true;
			}
			else {
				if (computer.eastEnd()) {
					computer.turnAntiCW();
					if (computer.forward()) {
						computerMoved = true;
					}
					computer.turnAntiCW();
				}
				else if (computer.westEnd()) {
					computer.turnCW();
					if (computer.forward()) {
						computerMoved = true;
					}
					computer.turnCW();
				}
			}

			if (computerMoved) {
				std::cout << "Computer (C) moved to (" << computer.getX() << ", " << computer.getY() << ").\n";
				int computerX = computer.getX(), computerY = computer.getY();
				for (int i = 0; i < 3; ++i) {
					Point p = world.getCoin(i);
					if (!seen[i] && p.getX() == computerX && p.getY() == computerY) {
						seen[i] = true;
						++computerFound;
						++found;
						std::cout << "Computer has found a coin! (Total: " << computerFound << ")\n";
						break;
					}
				}
			}
			else {
				std::cout << "Computer can't move anymore.\n";
			}
		}

		printGrid(human, computer);
		std::cout << "Distance: " << (human - computer) << "\n";
		if (human == computer) std::cout << "The robots are overlapping!\n";
	}

	std::cout << "\nGame Over\n\n";
	std::cout << "Score\nYou: " << humanFound << "\nComputer: " << computerFound << "\n";

	if (humanFound >= 2) {
		std::cout << "You won!\n";
	}
	else if (computerFound >= 2) {
		std::cout << "Computer won!\n";
	}
	else if (humanFound > computerFound) {
		std::cout << "You won!\n";
	}
	else if (computerFound > humanFound) {
		std::cout << "Computer won!\n";
	}
	else {
		std::cout << "Tie.\n";
	}

	return 0;
}

//function definitions
bool moveNorth(Robot& human) {
	if (human.getY() == 0) {
		return false;
	}
	human.setOrientation(Robot::south);
	return human.forward();
}
bool moveSouth(Robot& human) {
	if (human.getY() == 9) {
		return false;
	}
	human.setOrientation(Robot::north);
	return human.forward();
}
bool moveEast(Robot& human) {
	if (human.getX() == 9) {
		return false;
	}
	human.setOrientation(Robot::east);
	return human.forward();
}
bool moveWest(Robot& human) {
	if (human.getX() == 0) {
		return false;
	}
	human.setOrientation(Robot::west);
	return human.forward();
}
void printGrid(const Robot& human, const Robot& computer) {
	for (int y = 0; y <= 9; ++y) {
		for (int x = 0; x <= 9; ++x) {
			bool h = human.getX() == x && human.getY() == y;
			bool c = computer.getX() == x && computer.getY() == y;
			if (h && c) std::cout << "O ";
			else if (h) std::cout << "Y ";
			else if (c) std::cout << "C ";
			else std::cout << ". ";
		}
		std::cout << "\n";
	}
}