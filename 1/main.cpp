#include <iostream>
#include <fstream>
#include <set>
#include <list>
#include <vector>
#include <unordered_map>
#include <map>
#include <algorithm>

int main()
{
    std::ifstream inputFile("input.txt"); // Changed from "input.txt" to "example.txt"
    if (!inputFile.is_open())
    {
        std::cout << "Failed to open" << std::endl;
        return 1;
    }

    std::string line;
    std::map<uint64_t, size_t> counts;
    while (std::getline(inputFile, line))
    {
        uint64_t number = std::stoul(line);
        counts[number]++;
        std::cout << "Number " << number << std::endl;
    }

    std::cout << "Number of counts: " << counts.size() << std::endl;

    std::vector<std::pair<uint64_t, size_t>> sortedCounts(counts.begin(), counts.end());
    std::sort(sortedCounts.begin(), sortedCounts.end(), [](const auto &a, const auto &b)
              {
                  return a.second > b.second; // Sort by count in descending order
              });

    std::cout << "Top IDs " << sortedCounts[0].first << "(" << sortedCounts[0].second << ") "
              << sortedCounts[1].first << "(" << sortedCounts[1].second << ") "
              << sortedCounts[2].first << "(" << sortedCounts[2].second << ") " << std::endl;
    uint64_t result1 = sortedCounts[0].first * sortedCounts[1].first * sortedCounts[2].first;
    size_t numIds = sortedCounts.size();
    uint64_t result2 = sortedCounts[numIds - 1].first * sortedCounts[numIds - 2].first * sortedCounts[numIds - 3].first;

    std::cout << "Result " << result1 << std::endl;
    std::cout << "Result " << result2 << std::endl;

    return 0;
}