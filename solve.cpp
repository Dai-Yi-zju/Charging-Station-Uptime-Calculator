#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <map>
#include <set>
#include <algorithm>
#include <cstdint>
#include "solve.h"

bool compareTimeRanges(const std::pair<uint64_t, uint64_t>& a, const std::pair<uint64_t, uint64_t>& b) {
    return a.first < b.first;
}

bool parseInput(const std::string& filename, 
                std::map<uint32_t, std::vector<uint32_t>>& stations,
                std::map<uint32_t, std::vector<TimeRange>>& chargerReports) {
    std::ifstream file(filename);
    if (!file.is_open()) {
        std::cerr << "ERROR: Cannot open file: " << filename << std::endl;
        return false;
    }
    
    std::string line;
    bool inStationsSection = false;
    bool inReportsSection = false;
    
    while (std::getline(file, line)) {
        if (line.empty()) continue;
        
        if (line == "[Stations]") {
            inStationsSection = true;
            inReportsSection = false;
            continue;
        } else if (line == "[Charger Availability Reports]") {
            inStationsSection = false;
            inReportsSection = true;
            continue;
        }
        
        std::istringstream iss(line);
        
        if (inStationsSection) {
            uint32_t stationId;
            iss >> stationId;
            
            std::vector<uint32_t> chargerIds;
            uint32_t chargerId;
            while (iss >> chargerId) {
                chargerIds.push_back(chargerId);
            }
            
            stations[stationId] = chargerIds;
        } else if (inReportsSection) {
            uint32_t chargerId;
            uint64_t start, end;
            std::string availableStr;
            
            if (!(iss >> chargerId >> start >> end >> availableStr)) {
                std::cerr << "ERROR: Invalid report format: " << line << std::endl;
                return false;
            }
            
            bool available = (availableStr == "true");
            chargerReports[chargerId].emplace_back(start, end, available);
        }
    }
    
    return true;
}

int calculateUptimePercentage(const std::vector<TimeRange>& reports) {
    if (reports.empty()) {
        return 0;
    }
    
    uint64_t globalStart = UINT64_MAX;
    uint64_t globalEnd = 0;
    for (const auto& report : reports) {
        globalStart = std::min(globalStart, report.start);
        globalEnd = std::max(globalEnd, report.end);
    }
    
    if (globalStart >= globalEnd) {
        return 0;
    }
    
    auto availableRanges = mergeTimeRanges(reports, true);
    
    uint64_t totalAvailableTime = 0;
    for (const auto& range : availableRanges) {
        totalAvailableTime += (range.second - range.first);
    }
    
    uint64_t totalReportTime = globalEnd - globalStart;
    
    double percentage = (static_cast<double>(totalAvailableTime) / totalReportTime) * 100.0;
    return static_cast<int>(percentage);
}

std::vector<std::pair<uint64_t, uint64_t>> mergeTimeRanges(const std::vector<TimeRange>& reports, bool availableOnly) {
    std::vector<std::pair<uint64_t, uint64_t>> ranges;
    
    for (const auto& report : reports) {
        if (!availableOnly || report.available) {
            ranges.emplace_back(report.start, report.end);
        }
    }
    
    if (ranges.empty()) {
        return ranges;
    }
    
    std::sort(ranges.begin(), ranges.end(), compareTimeRanges);
    
    std::vector<std::pair<uint64_t, uint64_t>> merged;
    merged.push_back(ranges[0]);
    
    for (size_t i = 1; i < ranges.size(); i++) {
        auto& current = ranges[i];
        auto& last = merged.back();
        
        if (current.first <= last.second) {
            last.second = std::max(last.second, current.second);
        } else {
            merged.push_back(current);
        }
    }
    
    return merged;
}
