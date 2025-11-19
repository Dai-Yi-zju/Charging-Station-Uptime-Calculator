#ifndef SOLVE_H
#define SOLVE_H

#include <cstdint>
#include <vector>
#include <map>
#include <utility>

struct TimeRange {
    uint64_t start;
    uint64_t end;
    bool available;
    
    TimeRange(uint64_t s, uint64_t e, bool a) : start(s), end(e), available(a) {}
};

bool parseInput(const std::string& filename, 
                std::map<uint32_t, std::vector<uint32_t>>& stations,
                std::map<uint32_t, std::vector<TimeRange>>& chargerReports);
int calculateUptimePercentage(const std::vector<TimeRange>& reports);
std::vector<std::pair<uint64_t, uint64_t>> mergeTimeRanges(const std::vector<TimeRange>& reports, bool availableOnly);

#endif