#include <string>
#include <vector>
#include <fstream>
#include <iostream>
#include <algorithm>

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
	Summary pending
	This puzzle is complex
	How is it day four
*/
int task_one()
{
	std::vector<std::string> barcodes;
	get_input(barcodes);
	int instructions = 0;

	// Iterate through all barcodes
	for (size_t i = 0; i < barcodes.size(); ++i)
	{
		std::string code = barcodes[i];
		// This will be used for quick disregards
		std::vector<char> chars;

		// Count how many characters in barcode
		// This will be used for quick disregards
		for (size_t j = 0; j < code.size(); ++j)
		{
			if (code [j] == '?') continue;

			// Check if this character is in the vector
			if (std::find(chars.begin(), chars.end(), code[j]) == chars.end())
				chars.push_back(code[j]);
		}
		// Must be resolvable by repeating string
		if (chars.size() <= 1) 
		{
			++instructions;
			continue;
		}

		// Handle more complex barcodes
		// Possible method is to check if any repeating sequence with the chars
		// in the barcode can actually fill the barcode
		// Find the smallest repeating sequence
	}

	return instructions;
}

int main()
{
	int one = task_one();
	std::cout << "Task one: " << one << std::endl;

	return 0;
}
