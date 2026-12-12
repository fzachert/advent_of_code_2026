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
    Tree,
    Ground
};

using Coordinate = std::array<int64_t, 2>;
using Corners = std::array<Coordinate, 3>;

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
            row.push_back(c == '#' ? Element::Tree : Element::Ground);
        }

        result.push_back(row);
    }
    return result;
}

std::vector<Corners> generateSquareCoordinates(size_t length, bool rotate)
{
    std::vector<Corners> result;
    for (int64_t l = 1; l < length; l++)
    {
        Corners corners;
        corners[0] = {0, l};
        corners[1] = {l, l};
        corners[2] = {l, 0};
        result.push_back(corners);

        if (rotate)
        {
            for (int64_t r = 1; r < l; r++)
            {
                Corners corners;
                corners[0] = {r, l - r};
                corners[1] = {corners[0][0] + l - r, corners[0][1] - r};
                corners[2] = {corners[1][0] - r, corners[1][1] - l + r};
                result.push_back(corners);
            }
        }
    }
    return result;
}

bool checkCorner(const Coordinate &coord, const Coordinate &offset, const std::vector<std::vector<Element>> &worldMap)
{
    const auto length = worldMap.size();
    Coordinate newCoord = {coord[0] + offset[0], coord[1] + offset[1]};
    if (newCoord[0] < 0 || newCoord[1] < 0 || newCoord[0] >= length || newCoord[1] >= length)
    {
        return false;
    }
    return worldMap[newCoord[0]][newCoord[1]] == Element::Tree;
}

size_t countSquares(const std::vector<std::vector<Element>> &worldMap, bool rotate)
{
    size_t length = worldMap.size();
    size_t numSquares = 0;

    const auto squareOffsets = generateSquareCoordinates(length, rotate);

    for (size_t rowIdx = 0; rowIdx < length; rowIdx++)
    {
        for (size_t colIdx = 0; colIdx < length; colIdx++)
        {
            if (worldMap[rowIdx][colIdx] != Element::Tree)
            {
                continue;
            }

            for (const auto squareOffset : squareOffsets)
            {
                bool hasTrees = true;

                for (const auto cornerOffset : squareOffset)
                {
                    if (!checkCorner({rowIdx, colIdx}, cornerOffset, worldMap))
                    {
                        hasTrees = false;
                        break;
                    }
                }

                if (hasTrees)
                {
                    // std::cout << "Found square at " << rowIdx << " " << colIdx << std::endl;
                    // for (const auto cornerOffset : squareOffset)
                    // {
                    //     std::cout << "c:  " << cornerOffset[0] << " " << cornerOffset[1] << std::endl;
                    // }
                    // std::cout << "-----" << std::endl;
                    // // std::cout <<
                    numSquares++;
                }
            }

            // for (size_t squareSize = 1; squareSize + rowIdx < length && squareSize + colIdx < length; squareSize++)
            // {
            //     if (worldMap[rowIdx + squareSize][colIdx] == Element::Tree && worldMap[rowIdx][colIdx + squareSize] == Element::Tree && worldMap[rowIdx + squareSize][colIdx + squareSize] == Element::Tree)
            //     {
            //         numSquares++;
            //     }
            // }
        }
    }

    return numSquares;
}

int main()
{
    const auto worldMap = readInput("input.txt");
    const auto numSquaresNoRotation = countSquares(worldMap, false);
    std::cout << "Result 1: " << numSquaresNoRotation << std::endl;
    const auto numSquaresRotated = countSquares(worldMap, true);
    std::cout << "Result 2: " << numSquaresRotated << std::endl;

    return 0;
}