#include <string>
#include <iostream>
#include <vector>
#include <fstream>
#include <unordered_map>

std::string get_input()
{
	std::ifstream file("input.txt");
	std::string line;

	while(std::getline(file, line))
	{
		return line;
	}

	// Shouldn't get to this point
	return "-1";
}

/*
   Find how many spaces a robot moves. It moves to the next coloured instruction
   It follows an infinite tape of roygbv
*/
int task_one()
{
	// Get input and state
	std::string input = get_input();
	int position = 1;

	// Iterate through commands
	for (size_t i = 0; i < input.size(); ++i)
	{
		// r = 1, o = 2, y = 3, g = 4, b = 5, v = 0
		int current = position % 6;
		if (current == 0) current = 6;
		int jump_value;

		switch (input[i])
		{
			case 'r':
				jump_value = 1;
				break;
			case 'o':
				jump_value = 2;
				break;
			case 'y':
				jump_value = 3;
				break;
			case 'g':
				jump_value = 4;
				break;
			case 'b':
				jump_value = 5;
				break;
			case 'v':
				jump_value = 6;
				break;
			default:
				continue;
		}

		// Calculate jump amount
		if (current < jump_value) position += jump_value - current;
		else if (current == jump_value) position += 6;
		// I had to work this out with a whiteboard. I cannot write the intuition
		else position += (6 - current) + jump_value;
	}

	// The -1 accounts for the fact that position starts on one
	return position - 1;
}

/* Rearrange puzzle input so that the robot travels the furthest distance, 
   then compute new distance
*/
int task_two()
{
	// Set state
	std::string input = get_input();

	// Because the tape always starts on r, you should arrange it into r->v->b->g->y->o
	std::unordered_map<char, int> flag_counts = 
	{
		{'r', 0},
		{'o', 0},
		{'y', 0},
		{'g', 0},
		{'b', 0},
		{'v', 0}
	};

	for (size_t i = 0; i < input.size(); ++i)
	{
		++flag_counts[input[i]];
	}

	// You can mathematically solve this one
	// 6 for each member of each category
	// -1 for each phase transition
	return	(flag_counts['r'] * 6) - 1 +
			(flag_counts['v'] * 6) - 1 +
			(flag_counts['b'] * 6) - 1 + 
			(flag_counts['g'] * 6) - 1 +
			(flag_counts['y'] * 6) - 1 +
			(flag_counts['o'] * 6);
}

int main()
{
	int one = task_one();
	std::cout << "Task one: " << one << std::endl;

	int two = task_two();
	std::cout << "Task two: " << two << std::endl;

	return 0;
}
