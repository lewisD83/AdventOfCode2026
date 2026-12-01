// Dusty Shed

#include <iostream>
#include <sstream>
#include <fstream>
#include <vector>
#include <algorithm>
#include <map>
#include <ranges> // Required for std::views::values

int main(int argc, char* argv[])
{
	// build a read-Stream
	std::ifstream source;

	// Location to our two input files, just manually cause i can't be arsed
	std::string input1 = "D:\\Projects\\AdventOfCode\\2026\\Day01\\Input1.txt";
	std::string input2 = "D:\\Projects\\AdventOfCode\\2026\\Day01\\Input2.txt";

	// Open the sample problem
	source.open(input2, std::ios_base::in);

	// Check if there was a problem opening the file
	if (!source)
	{
		std::cout << "Can't open file!";
	}

	int Answer = 0;	
	std::map<int, int> IDCounts;
	std::vector<std::pair<int, int>> Top3(3);

	// Read stream line by line
	for (std::string line; std::getline(source, line);)
	{
		// Make a stream for the line itself
		std::istringstream in(line);

		// Grab the line to convert to an int
		int ID = 0;
		in >> ID;

		// Increment the count
		IDCounts[ID]++;
	}

	// Part 1
	{
		auto values = IDCounts | std::views::values;

		std::partial_sort_copy(
			IDCounts.begin(), IDCounts.end(),
			Top3.begin(), Top3.end(),
			[](const auto& a, const auto& b) {
				return a.second > b.second; // Sort descending by value
			}
		);

		
		Answer = Top3[0].first * Top3[1].first * Top3[2].first;
		printf("Answer2: %d\n", Answer);
	}

	// Part 2
	{
		auto values = IDCounts | std::views::values;

		std::partial_sort_copy(
			IDCounts.begin(), IDCounts.end(),
			Top3.begin(), Top3.end(),
			[](const auto& a, const auto& b) {
				return a.second < b.second; // Sort ascending by value
			}
		);

		
		Answer = Top3[0].first * Top3[1].first * Top3[2].first;
		printf("Answer2: %d\n", Answer);
	}
}