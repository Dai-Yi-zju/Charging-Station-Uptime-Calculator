#include <iostream>
#include <vector>
#include <cassert>
#include <fstream>
#include "solve.h"

void testMergeTimeRanges() {
    std::cout << "Testing time range merging..." << std::endl;
    
    std::vector<TimeRange> test1 = {
        TimeRange(0, 10, true),
        TimeRange(20, 30, true),
        TimeRange(40, 50, true)
    };
    auto result1 = mergeTimeRanges(test1, true);
    assert(result1.size() == 3);
    std::cout << "Test case 1 passed" << std::endl;
    
    std::vector<TimeRange> test2 = {
        TimeRange(0, 10, true),
        TimeRange(5, 15, true),
        TimeRange(12, 20, true)
    };
    auto result2 = mergeTimeRanges(test2, true);
    assert(result2.size() == 1);
    assert(result2[0].first == 0);
    assert(result2[0].second == 20);
    std::cout << "Test case 2 passed" << std::endl;
    
    std::vector<TimeRange> test3 = {
        TimeRange(0, 10, true),
        TimeRange(20, 30, false),
        TimeRange(40, 50, true)
    };
    auto result3_available = mergeTimeRanges(test3, true);
    auto result3_all = mergeTimeRanges(test3, false);
    assert(result3_available.size() == 2);
    assert(result3_all.size() == 3);
    std::cout << "Test case 3 passed" << std::endl;
}

void testCalculateUptimePercentage() {
    std::cout << "Testing uptime percentage calculation..." << std::endl;
    
    std::vector<TimeRange> test1 = {
        TimeRange(0, 100, true)
    };
    assert(calculateUptimePercentage(test1) == 100);
    std::cout << "Test case 1 passed" << std::endl;
    
    std::vector<TimeRange> test2 = {
        TimeRange(0, 100, false)
    };
    assert(calculateUptimePercentage(test2) == 0);
    std::cout << "Test case 2 passed" << std::endl;
    
    std::vector<TimeRange> test3 = {
        TimeRange(0, 50, true),
        TimeRange(50, 100, false)
    };
    assert(calculateUptimePercentage(test3) == 50);
    std::cout << "Test case 3 passed" << std::endl;
}

void testParseInput() {
    std::cout << "Testing input parsing..." << std::endl;
    
    std::ofstream testFile("test_input.txt");
    testFile << "[Stations]\n";
    testFile << "1 1001 1002\n";
    testFile << "2 1003\n";
    testFile << "[Charger Availability Reports]\n";
    testFile << "1001 0 100 true\n";
    testFile << "1002 50 150 true\n";
    testFile << "1003 0 200 false\n";
    testFile.close();
    
    std::map<uint32_t, std::vector<uint32_t>> stations;
    std::map<uint32_t, std::vector<TimeRange>> reports;
    
    bool result = parseInput("test_input.txt", stations, reports);
    assert(result == true);
    assert(stations.size() == 2);
    assert(reports.size() == 3);
    assert(stations[1].size() == 2);
    assert(stations[2].size() == 1);
    
    std::remove("test_input.txt");
    std::cout << "Input parsing test passed" << std::endl;
}

int main() {
    std::cout << "Starting unit tests..." << std::endl;
    
    testMergeTimeRanges();
    testCalculateUptimePercentage();
    testParseInput();
    
    std::cout << "All tests passed!" << std::endl;
    return 0;
}