#include <iostream>
#include <sstream>
#include <fstream>
#include <map>
#include <vector>
#include <algorithm>

#include <sstream>

using namespace std;

int DoCalc(const std::vector<std::string>& buttons, const std::string& buttonsPressed, std::string& res)
{
    int currentRes = 0;

    for (char c : buttonsPressed)
    {
        int index = c - '0';
        std::string button = buttons[index];

        currentRes = std::stoi(res);

        // Divide button
        if (button.find("/") != std::string::npos)
        {
            int div = button[2] - '0';
            currentRes /= div;
            res = to_string(currentRes);
        }
        // Multiply button
        else if (button.find("*") != std::string::npos)
        {
            int mult = button[2] - '0';
            currentRes *= mult;
            res = to_string(currentRes);
        }
        // Replace button
        else if (button.find("->") != std::string::npos)
        {
            char find = button[1];
            char repl = button[4];
            std::replace(res.begin(), res.end(), find, repl);
        }
        // oct button
        else if (button.find("oct") != std::string::npos)
        {
            std::ostringstream str;
            str << std::oct << currentRes;
            res = str.str();
        }
        // bksp button
        else if (button.find("bksp") != std::string::npos)
        {
            if (res.size() == 1)
            {
                res = "0";
            }
            else
            {
                res.erase(res.size() - 1);
            }
        }
        // Append button
        else
        {
            if (currentRes == 0)
            {
                res = button[1];
            }
            else
            {
                res += button[1];
            }

        }
    }

    currentRes = std::stoi(res);
    return currentRes;
}

int main()
{
    // build a read-Stream
    std::ifstream source;

    // Location to our two input files, just manually cause i can't be arsed
    std::string input1 = "Input1.txt";
    std::string input2 = "Input2.txt";

    // Open the sample problem
    source.open(input2, std::ios_base::in);

    // Check if there was a problem opening the file
    if (!source)
    {
        std::cout << "Can't open file!";
    }

    // Read stream line by line
    for (std::string line; std::getline(source, line);)
    {
        long long answer = 0;
        std::vector<std::string> buttons;               // Hold each button as a string
        std::map<std::string, int> buttonSequenceTree;  // Map of known button sequences and the result the sequence produces
        std::map<int, std::string> buttonResultTree;    // Map of known results mapped to the sequence that generates the result

        // Make a stream for the line itself
        std::istringstream in(line);

        // Go through the whole string and rip out each individual button, found between mathcing sets of []
        for (std::size_t pos = 0; pos < line.size(); )
        {
            std::size_t open = line.find('[', pos);
            if (open == std::string::npos)
                break;

            std::size_t close = line.find(']', open + 1);
            if (close == std::string::npos)
                break;

            size_t start = open;
            size_t length = close - open + 1;

            buttons.push_back(line.substr(start, length));
            pos = close + 1;
        }

        // Seed both trees with the result of no buttons pressed, which will act as the top node of the tree
        buttonSequenceTree[""] = 0;
        buttonResultTree[0] = "No Buttons Pressed";

        // Not exactly too sure 
        int buttonsToPress = 0;

        size_t sizeAfter = 0;
        size_t sizeBefore = buttonSequenceTree.size();

        // Keep trying buttons until we end up not adding any potential sequences
        while (sizeBefore != sizeAfter)
        {
            sizeBefore = buttonSequenceTree.size();

            for (auto leaf : buttonSequenceTree)
            {
                if (leaf.first.size() == buttonsToPress)
                {
                    for (int i = 0; i < buttons.size(); i++)
                    {
                        int res = 0;
                        std::string resStr = "0";

                        // Append another button to the already known sequence and see if it yields a new result
                        std::string sequence = leaf.first + to_string(i); 

                        // Do the calculation 
                        res = DoCalc(buttons, sequence, resStr);

                        // This is for part 2, we don't want to include any results over 9999
                        if (res > 9999)
                        {
                            continue;
                        }

                        // If we haven't seen this sequence before then add it to our trees
                        if (buttonResultTree.find(res) == buttonResultTree.end())
                        {
                            buttonSequenceTree[sequence] = res;
                            buttonResultTree[res] = sequence;

                        }
                    }
                }
            }

            sizeAfter = buttonSequenceTree.size();
            buttonsToPress++;
        }

        // Print the results
        for (auto node : buttonResultTree)
        {
            std::string sequenceConverted = "";

            if (node.first == 0)
            {
                sequenceConverted = node.second;
            }
            else
            {
                for (char c : node.second)
                {
                    int index = c - '0';
                    sequenceConverted += buttons[index];
                }
            }

            printf("%d: %s\n", node.first, sequenceConverted.c_str());
            answer += node.first;
        }

        printf("Unique Answers: %d\n", buttonResultTree.size());
        printf("Sum: %llu\n", answer);
    }
}
        


   