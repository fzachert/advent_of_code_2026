#include <iostream>
#include <fstream>
#include <sstream>
#include <set>
#include <list>
#include <vector>
#include <unordered_map>
#include <map>
#include <algorithm>

size_t travelPath(const std::string &waypoints, const std::string &program)
{
    size_t wpId{1};
    size_t progId{0};
    size_t travelDist{1};

    for (progId = 0; progId < program.size(); progId++)
    {
        bool foundChar = false;
        while (!foundChar)
        {
            foundChar = program[progId] == waypoints[wpId];
            wpId = (wpId + 1) % waypoints.size(); // ensure to travel at least one step (catch case of  repeating program chars)
            travelDist++;
        }
        if (!foundChar)
        {
            std::cerr << "Failed to find char " << program[progId] << "(ID: " << progId << ")" << std::endl;
        }
    }

    return travelDist - 1;
}

std::vector<std::string> generatePrograms(const std::string &waypoints, const std::string &program)
{
    std::vector<std::string> programs;

    std::string sortedWaypoints = waypoints;
    std::sort(sortedWaypoints.begin(), sortedWaypoints.end());

    std::map<char, size_t> counts;
    for (char c : program)
    {
        counts[c]++;
    }

    while (std::next_permutation(sortedWaypoints.begin(), sortedWaypoints.end()))
    {
        std::stringstream p;
        for (char c : sortedWaypoints)
        {
            p << std::string(counts[c], c);
        }
        programs.push_back(p.str());
    }
    std::cout << "Generated " << programs.size() << " programs" << std::endl;
    return programs;
}

size_t evaluatePrograms(const std::string &waypoints, const std::vector<std::string> &programs)
{
    size_t maxDist = 0;

    size_t cnt = 0;
    for (const auto &program : programs)
    {
        const auto dist = travelPath(waypoints, program);
        maxDist = std::max(dist, maxDist);
        // std::cout << "Progress " << double(cnt) / double(programs.size()) << std::endl;
        cnt++;
    }
    return maxDist;
}

int main()
{
    std::ifstream inputFile("input.txt"); // Changed from "input.txt" to "example.txt"
    if (!inputFile.is_open())
    {
        std::cout << "Failed to open" << std::endl;
        return 1;
    }

    const auto waypoints = "roygbv";

    std::string line;
    if (!std::getline(inputFile, line))
    {
        std::cerr << "Failed to read path" << std::endl;
        return 1;
    }
    const auto program = line;

    size_t result1 = travelPath(waypoints, program);
    std::cout << "Result 1: " << result1 << std::endl;

    const auto programs = generatePrograms(waypoints, program);
    size_t result2 = evaluatePrograms(waypoints, programs);
    std::cout << "Result 2: " << result2 << std::endl;

    return 0;
}