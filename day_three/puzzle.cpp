#include <string>
#include <vector>
#include <iostream>
#include <fstream>

void get_input(std::vector<std::string>& input)
{
	std::ifstream file("input.txt");
	std::string line;

	while(std::getline(file, line))
	{
		input.push_back(line);
	}

	file.close();
}

/*
	Determine how many squares is contained within a map
	A square is a region where four corners are demarcated with a #
*/
int task_one()
{
	// Set state
	std::vector<std::string> square_map;
	get_input(square_map);
	int squares = 0;

	// Iterate through all possible top left corners
	for (size_t i = 0; i < square_map.size() - 1; ++i)
	{
		// This starts at the top left of the square and has to check outwards
		for (size_t j = 0; j < square_map[i].size() - 1; ++j)
		{
			// Quick disregard
			if (square_map[i][j] != '#') continue;
			
			// These point to the right and bottom borders
			// They are size_t to make g++ happy (they can never be negative anyway)
			size_t across = j + 1;
			size_t down = i + 1;
			while (across < square_map.size())
			{
				if (down > square_map.size() - 1) break;

				// Check the four corners
				if (square_map[i][j] == '#' &&
					square_map[i][across] == '#' &&
					square_map[down][j] == '#' &&
					square_map[down][across] == '#')
					++squares;

				++across;
				++down;
			}
		}
	}

	return squares;
}

// The same as task one, but squares may be rotated
int task_two()
{
	// Get state 
	std::vector<std::string> square_map;
	get_input(square_map);
	int squares = 0;

	// Iterate through all possible top left corners
	for (size_t i = 0; i < square_map.size() - 1; ++i)
	{
		for (size_t j = 0; j < square_map.size() - 1; ++j)
		{
			// Still quick disregard
			if (square_map[i][j] != '#') continue;
		
			// I sense these are still needed
			size_t across = j + 1;
			size_t down = i + 1;
			size_t iterations = 0; // Iterations say how many possible rotations there are
		
			// Check for conventional squares first
			while (across < square_map.size())
			{
				if (down > square_map.size() - 1) break;

				// Check the four corners
				if (square_map[i][j] == '#' &&
					square_map[i][across] == '#' &&
					square_map[down][j] == '#' &&
					square_map[down][across] == '#')
					++squares;

				// No possible rotations (out of bounds)
				if (j == 0 || i == 0) 
				{
					++across;
					++down;
					++iterations;
					continue;
				}
		
				// Check all possible rotations
				for (size_t x = 1; x <= iterations; ++x)
				{
					if (x > i || x > j || x > down || x > across) continue;

					if (square_map[i - x][across - x] == '#' &&
						square_map[down - x][j - x] == '#' &&
						square_map[down - x][across - x] == '#')
					++squares;
				}
			
				// Update state
				++across;
				++down;
				++iterations;
			}
		}
	}

	return squares;
}

int main()
{
	int one = task_one();
	std::cout << "Task one: " << one << std::endl;

	int two = task_two();
	std::cout << "Task two: " << two << std::endl;
	
	return 0;
}
