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
				//if (square_map[i][j] == '#' &&
				//	square_map[i][across] == '#' &&
				//	square_map[down][j] == '#' &&
				//	square_map[down][across] == '#')
				//	++squares;

				// No possible rotations (out of bounds)
				//if (j == 0 || i == 0) 
				//{
				//	++across;
				//	++down;
				//	++iterations;
				//	continue;
				//}
	
				// Check all possible rotations by checking hypotenuses
				// NOTE: X, Y correspond to mathematical X and Y
				// BUG: This overcounts
				for (size_t x = j; x <= square_map.size(); ++x)
				{
					for (size_t y = i; y <= square_map.size(); ++y)
					{
						int x_position = across + x;
						int y_position = down + y;
						
						// Important bounds checks!
						if (y_position >= square_map.size() || x_position >= square_map.size()) continue;
						if (square_map[x_position][y_position] != '#') continue;
					
						// Move around the square
						x_position -= y;
						y_position += x;

						if (x_position < 0 || y_position >= square_map.size()) continue;
						if (square_map[x_position][y_position] != '#') continue;

						// Move again
						x_position -= x;
						y_position -= y;

						if (x_position <0 || y_position < 0) continue;
						if (square_map[x_position][y_position] != '#') continue;

						if (x_position == j) 
						{
							std::cout << "x: " << x_position << " " << x << std::endl;
							std::cout << "j: " << j << std::endl;
							std::cout << "y: " << y_position << " " << y << std::endl;
							std::cout << "i: " << i << std::endl; 
							std::cout << "\n\n\n" << std::endl;
						}
						++squares;
					}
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
