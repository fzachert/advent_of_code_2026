#include <iostream>
#include <fstream>
#include <sstream>
#include <set>
#include <list>
#include <vector>
#include <unordered_map>
#include <map>
#include <algorithm>

enum class Element
{
    red,
    orange,
    yellow,
    green,
    blue,
    violet,
    unknown
};

std::string codeToString(const std::vector<Element> &code)
{
    std::string s;

    for (const auto elem : code)
    {
        switch (elem)
        {
        case Element::red:
            s.push_back('r');
            break;
        case Element::orange:
            s.push_back('o');
            break;
        case Element::yellow:
            s.push_back('y');
            break;
        case Element::green:
            s.push_back('g');
            break;
        case Element::blue:
            s.push_back('b');
            break;
        case Element::violet:
            s.push_back('v');
            break;
        case Element::unknown:
            s.push_back('?');
            break;
        default:
            break;
        }
    }

    return s;
}

std::vector<std::vector<Element>> readInput(const std::string &path)
{
    std::vector<std::vector<Element>> result;

    std::ifstream inputFile(path);
    if (!inputFile.is_open())
    {
        std::cout << "Failed to open" << std::endl;
        return std::vector<std::vector<Element>>();
    }

    std::string line;
    while (std::getline(inputFile, line))
    {
        std::vector<Element> row;
        for (auto c : line)
        {
            Element elem;
            switch (c)
            {
            case 'r':
                elem = Element::red;
                break;
            case 'o':
                elem = Element::orange;
                break;
            case 'y':
                elem = Element::yellow;
                break;
            case 'g':
                elem = Element::green;
                break;
            case 'b':
                elem = Element::blue;
                break;
            case 'v':
                elem = Element::violet;
                break;
            default:
                elem = Element::unknown;
                break;
            }
            row.push_back(elem);
        }

        result.push_back(row);
    }
    return result;
}

bool checkInstructionLength(const std::vector<Element> &code, size_t instrLength)
{
    std::vector<Element> instruction(code.begin(), code.begin() + instrLength);

    for (size_t codeIdx = instrLength; codeIdx < code.size(); codeIdx = codeIdx + instrLength)
    {
        for (size_t instrIdx = 0; instrIdx < instrLength && instrIdx + codeIdx < code.size(); ++instrIdx)
        {
            Element &instructionElem = instruction[instrIdx];
            const Element &codeElem = code[codeIdx + instrIdx];

            if (codeElem == Element::unknown)
            {
                continue; // wildcard code -> passes always
            }

            if (instructionElem == Element::unknown)
            {
                instructionElem = codeElem; // wildcard instruction -> takes first occurance from code
            }
            else if (instructionElem != codeElem)
            {
                return false; // found a missmatch
            }
        }
    }
    return true; // found no missmatches
}

size_t getNumberOfInstructions(const std::vector<Element> &code)
{
    size_t result = 0;

    for (size_t instrLength = 1; instrLength <= code.size(); instrLength++)
    {
        if (checkInstructionLength(code, instrLength))
        {
            return instrLength;
        }
    }

    return result;
}

size_t getNumberOfInstructions(const std::vector<std::vector<Element>> &codes)
{
    size_t result = 0;
    for (const auto &code : codes)
    {
        size_t numInstr = getNumberOfInstructions(code);
        std::cout << "Number of instructions for code " << codeToString(code) << ": " << numInstr << std::endl;
        result += numInstr;
    }

    return result;
}

std::vector<Element> combineCodes(const std::vector<std::vector<Element>> &codes)
{
    std::vector<Element> combinedCode;

    for (const auto &code : codes)
    {
        combinedCode.insert(combinedCode.end(), code.begin(), code.end());
    }
    return combinedCode;
}

int main()
{
    const auto codes = readInput("input.txt");
    const size_t result = getNumberOfInstructions(codes);
    std::cout << "Number of total instructions: " << result << std::endl;

    const auto combinedCode = combineCodes(codes);
    const size_t result2 = getNumberOfInstructions(combinedCode);
    std::cout << "Number of instructions for combined code: " << result2 << std::endl;

    return 0;
}