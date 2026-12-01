#include <string>
#include <iostream>
#include <vector>
#include <fstream>
#include <utility>
#include <functional>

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

int is_in_vector(const std::vector<std::pair<std::string, int>>& vec,
		const std::string& value)
{
	for (size_t i = 0; i < vec.size(); ++i)
	{
		if (vec[i].first == value) return i;
	}
	return -1;
}

/*
	Task one:
	Given an input find the three most common indicies
	Multiply them, the product is the answer
*/
int task_one()
{
	std::vector<std::string> input;
	get_input(input);
	std::cout << "Input read and parsed. \nSize: " << input.size() << std::endl;
	
	// A dictionary may be slightly more optimal but in C++ it would be very hard to read
	std::vector<std::pair<std::string, int>> occurrences;	

	// Count occurences of each item in the vector
	for (size_t i = 0; i < input.size(); ++i)
	{
		int idx = is_in_vector(occurrences, input[i]);
		if (idx > -1)
		{
			++occurrences[idx].second;
		}
		else
		{
			occurrences.push_back(std::make_pair(input[i], 1));
		}
	}

	std::cout << "\nOccurrences counted.\nUnique indices: " << occurrences.size() << std::endl;

	// Tally up
	std::sort(occurrences.begin(), occurrences.end(),
		[](const auto& a, const auto& b)
	{
		return a.second > b.second;		
	});

	std::cout << "\nResults tallied." << std::endl;

	return std::stoi(occurrences[0].first) * 
		   std::stoi(occurrences[1].first) * 
		   std::stoi(occurrences[2].first);
}

/*
	Like task one, but identify the three least common items
	All I have to change for this one is the sign of the greater than check in the 
	lambda sorting function
*/
int task_two()
{
	std::vector<std::string> input;
	get_input(input);
	std::cout << "Input read and parsed. \nSize: " << input.size() << std::endl;
	
	// A dictionary may be slightly more optimal but in C++ it would be very hard to read
	std::vector<std::pair<std::string, int>> occurrences;	

	// Count occurences of each item in the vector
	for (size_t i = 0; i < input.size(); ++i)
	{
		int idx = is_in_vector(occurrences, input[i]);
		if (idx > -1)
		{
			++occurrences[idx].second;
		}
		else
		{
			occurrences.push_back(std::make_pair(input[i], 1));
		}
	}

	std::cout << "\nOccurrences counted.\nUnique indices: " << occurrences.size() << std::endl;

	// Tally up
	std::sort(occurrences.begin(), occurrences.end(),
		[](const auto& a, const auto& b)
	{
		return a.second < b.second;		
	});

	std::cout << "\nResults tallied." << std::endl;

	return std::stoi(occurrences[0].first) * 
		   std::stoi(occurrences[1].first) * 
		   std::stoi(occurrences[2].first);
}

int main()
{
	int one = task_one();
	std::cout << "Task one: " << one << std::endl;
	
	int two = task_two();
	std::cout << "Task two: " << two << std::endl;

	return 0;
}
