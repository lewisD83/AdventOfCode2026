#include <iostream>
#include <sstream>
#include <fstream>
#include <vector>

#include <SFML/Graphics.hpp>
#include <SFML/Graphics/CircleShape.hpp>
#include "SFML/Graphics/ConvexShape.hpp"
#include <SFML/Graphics/RenderWindow.hpp>
#include <SFML/Graphics/Font.hpp>
#include <SFML/Graphics/Text.hpp>

using namespace std;

// Window to render the sim
sf::RenderWindow window;

// Vector to hold all the found squares
std::vector<sf::ConvexShape> Squares;

// Width and height between nodes on the grid
float cellW = 7.f;
float cellH = 7.f;

// Print the problem grid
void PrintGrid(const vector<string>& grid)
{
	for (int y = 0; y < grid.size(); y++)
	{
		for (int x = 0; x < grid.size(); x++)
		{
			bool isTree = grid[y][x] == '#';

			// Draw a tree if we find one
			if (isTree)
			{
				sf::CircleShape Tree(2.0f);
				Tree.setFillColor(sf::Color::Green);

				sf::Vector2f Pos((x * cellW), (y * cellH));
				Tree.setPosition(Pos);
				window.draw(Tree);
			}
		}
	}
}

// Given a valid grid, check neighbours of a given x  & y and see if all 4 points on the square are trees
bool IsSquare(const vector<string>& grid, int x, int y, int xOffset, int yOffset, bool doDiagonal = false)
{
	// Out of bounds
	if ((x + xOffset) >= grid[0].length() || (y + yOffset) >= grid.size())
	{
		return false;
	}	

	// Coords of the top left corner
	int x1, x2, x3, x4;
	int y1, y2, y3, y4;

	if (doDiagonal)
	{
		// Coords of the top left corner
		x1 = x;
		y1 = y;

		// Coords of the top right corner rotated
		x2 = x + xOffset;
		y2 = y + yOffset;

		// Coords of the bot right corner rotated
		x3 = x2 - yOffset;
		y3 = y2 + xOffset;

		// Coords of the bot left corner rotated
		x4 = x3 - xOffset;
		y4 = y3 - yOffset;
	}
	else
	{
		// Coords of the top left corner
		x1 = x;
		y1 = y;

		// Coords of the top right corner
		x2 = x + xOffset;
		y2 = y;

		// Coords of the bot right corner
		x3 = x + xOffset;
		y3 = y + yOffset;

		// Coords of the bot left corner
		x4 = x;
		y4 = y + yOffset;
	}

	// Out of bounds
	if (x1 >= grid[0].length() || y1 >= grid.size() ||
		x2 >= grid[0].length() || y2 >= grid.size() ||
		x3 >= grid[0].length() || y3 >= grid.size() ||
		x4 >= grid[0].length() || y4 >= grid.size()
		)
	{
		return false;
	}

	// Are all these points trees?
	if (grid[y1][x1] == '#' &&	// Top Left corner
		grid[y2][x2] == '#' &&	// Top Right corner
		grid[y3][x3] == '#' &&	// Bot Right corner 
		grid[y4][x4] == '#'		// Bot Left corner 
		)
	{
		float X1 = (x1 * cellW);
		float Y1 = (y1 * cellH);
		float X2 = (x2 * cellW);
		float Y2 = (y2 * cellH);
		float X3 = (x3 * cellW);
		float Y3 = (y3 * cellH);
		float X4 = (x4 * cellW);
		float Y4 = (y4 * cellH);

		// Setup a square shape to be rendered later
		sf::ConvexShape quad(4);
		quad.setPoint(0, sf::Vector2f{ X1, Y1 });
		quad.setPoint(1, sf::Vector2f{ X2, Y2 });
		quad.setPoint(2, sf::Vector2f{ X3, Y3 });
		quad.setPoint(3, sf::Vector2f{ X4, Y4 });
		quad.setFillColor(sf::Color(255, 0, 0, 100));
		quad.setOutlineColor(sf::Color::White);
		quad.setOutlineThickness(1.f);

		Squares.push_back(std::move(quad));

		return true; 
	}	

	return false;
}

// Go through a given grid and return the number of squares in it
int FindSquares(const vector<string>& grid)
{
	int count = 0;
	auto limtX = grid[0].length();
	auto limtY = grid.size();

	for (int y = 0; y < limtY; y++)
	{
		for (int x = 0; x < limtX; x++)
		{
			// Ignore coords that don't have a tree in them
			if (grid[y][x] != '#')
				continue;

			int offset = 0;

			while (offset < limtX)
			{
				offset++;

				if (IsSquare(grid, x, y, offset, offset))
				{
					count++;
				}
			}
		}
	}

	return count;
}

// Go through a given grid and return the number of squares in it
int FindDiagonalSquares(const vector<string>& grid)
{
	int count = 0;
	auto limtX = grid[0].length();
	auto limtY = grid.size();

	for (int y = 0; y < limtY; y++)
	{
		for (int x = 0; x < limtX; x++)
		{
			// Ignore coords that don't have a tree in them
			if (grid[y][x] != '#')
				continue;

			int offsetX = 0;
			int offsetY = 0;

			while (offsetX < limtX)
			{
				offsetX++;

				while (offsetY < limtY)
				{
					offsetY++;

					if (IsSquare(grid, x, y, offsetX, offsetY, true))
					{
						count++;
					}
				}

				offsetY = 0;
			}
		}
	}

	return count;
}

int main()
{
	window.create(
		sf::VideoMode::getDesktopMode(),
		"Day03",
		sf::Style::Default,
		sf::State::Windowed);

	// build a read-Stream
	ifstream source;

	// Location to our two input files, just manually cause i can't be arsed
	string input1 = "D:\\Projects\\AdventOfCode\\2026\\Day03\\Input1.txt";
	string input2 = "D:\\Projects\\AdventOfCode\\2026\\Day03\\Input2.txt";
	string input3 = "D:\\Projects\\AdventOfCode\\2026\\Day03\\Input3.txt";

	// Open the sample problem
	source.open(input3, ios_base::in);

	// Check if there was a problem opening the file
	if (!source)
	{
		printf("Error");
	}

	sf::Font font;
	if (!font.openFromFile("D:\\Projects\\AdventOfCode\\SFML-x64\\examples\\text\\resources\\tuffy.ttf"))
	{
		printf("Error");
	}

	// Text to show the count of the sqaures
	sf::Text text(font);
	text.setFillColor(sf::Color::Red);
	text.setPosition(sf::Vector2f(1200.f, 100.f));

	// Hold our answers
	int Answer = 0;
	int Answer2 = 0;

	// Vector of strings to represent our grid of trees
	vector<string> grid;

	// Read stream line by line
	for (string line; getline(source, line);)
	{
		// Make a stream for the line itself
		istringstream in(line);
		grid.push_back(line);
	}

	int squares = FindSquares(grid);
	int diagSquares = FindDiagonalSquares(grid);

	Answer = squares;
	Answer2 = squares + diagSquares;

	printf("Found %d squares.\n", squares);
	printf("Found %d diagonal squares.\n", diagSquares);
	printf("Part 1 Answer = %d.\n", Answer);
	printf("Part 2 Answer = %d.\n", Answer2);

	bool showSquaresIndividually = true;

	// Start our visual simulation
	while (window.isOpen())
	{
		while (const std::optional event = window.pollEvent())
		{
			if (event->is<sf::Event::Closed>())
				window.close();

			if (const auto* key = event->getIf<sf::Event::KeyPressed>())
			{
				if (key->code == sf::Keyboard::Key::Escape)
					window.close();
			}
		}

		window.clear();

		for (int i = 0; i < Squares.size(); i++)
		{
			char buf[64];
			std::snprintf(buf, sizeof(buf), "Count %d", i);
			std::string s(buf);

			text.setString(s);
		
			// If true show each found square instead of showing all squares on the screen at once
			if (showSquaresIndividually)
			{
				window.clear();
				window.draw(Squares[i]);
				PrintGrid(grid);

				window.draw(text);
				window.display();
			}
			// Show all squares but change them to transparent 
			else
			{
				Squares[i].setFillColor(sf::Color::Transparent);
				Squares[i].setOutlineColor(sf::Color(255, 0, 0, 120));
				Squares[i].setOutlineThickness(1.f);

				window.draw(Squares[i]);
				window.draw(text);

			}
		}
		showSquaresIndividually = false;

		PrintGrid(grid);
		window.display();
	}
}