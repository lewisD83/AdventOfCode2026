#include <iostream>
#include <sstream>
#include <fstream>
#include <map>

using namespace std;

int main() 
{
	// build a read-Stream
	std::ifstream source;

	// Location to our two input files, just manually cause i can't be arsed
	std::string input1 = "D:\\Projects\\AdventOfCode\\2026\\Day02\\Input1.txt";
	std::string input2 = "D:\\Projects\\AdventOfCode\\2026\\Day02\\Input2.txt";

	// Open the sample problem
	source.open(input2, std::ios_base::in);

	// Check if there was a problem opening the file
	if (!source)
	{
		std::cout << "Can't open file!";
	}


	int Answer = 0;
	int Answer2 = 0;
	int currentWaypoint = 0;
	const string base = "roygbv";
	const int len = 6;

	// Because the sequence of roygbv just repeats infinitely, we can think of it like that each colour is a point on a circle and just rotating between colours
	// We can give each colour its own index which can be used for distance calcualtions between two colours, like below:
	/* 
		0		1		2	
		r	--	o	--	y
		|				|
		|				|
		v	--	b	--	g
		5		4		3
	 
	*/

	// So if we are on 'y' and going to 'v' then we can just do (5 - 2) = 3
	// Then if we have to rotate fully passed 'r' then we can just take our above distance calc and just subtract it from 6 which would be a full rotation

	// Assign roygbv to a unique index
	map<char, int> pointMap = { {'r', 0}, {'o', 1}, {'y', 2}, {'g', 3}, {'b', 4}, {'v', 5} };

	// Map to hold the collective count of each colour in the program
	map<char, int> waypointCount;

	// Read stream line by line
	for (std::string line; std::getline(source, line);)
	{
		// Make a stream for the line itself
		std::istringstream in(line);

		// Grab the line to convert to an int
		std::string program;
		in >> program;

		int answerTemp = (program.length() * 6) - 5;

		// Loop through each character in the robot's program
		for (char w : program)
		{
			// Increment the running count of this colour, for part 2
			waypointCount[w]++;

			// Get the index of the character we assigned in the point map
			int idx = pointMap[w];

			if (currentWaypoint < idx)
			{
				Answer += idx - currentWaypoint;
			}
			else
			{
				Answer += len - (currentWaypoint - idx);
			}

			currentWaypoint = idx;
		}

		cout << Answer << "\n";

		// Part2

		// So for part to we can make some assumptions
		// When the robot's program is reordered so that only the largest distances are done next, you end up with large repeating colours
		// If we are on a colour then we know that traveling to the same colour is 6, so we can just take the entire count of one colour and multiply that by 6 and add to the answer and do this for all colours
		
		// However this won't be the full answer as we need to account for the times when the colour we are on eventually travels to another colour which won't have a distance 
		for (auto& [c, f] : waypointCount)
		{
			Answer2 += (6 * (f - 1));
		}
	}
}