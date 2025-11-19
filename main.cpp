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

int main(int argc, char* argv[]) {
    if (argc != 2) {
        std::cerr << "ERROR: Invalid number of arguments. Usage: " << argv[0] << " <input_file>" << std::endl;
        return 1;
    }
    
    std::string filename = argv[1];
    std::map<uint32_t, std::vector<uint32_t>> stations;
    std::map<uint32_t, std::vector<TimeRange>> chargerReports;
    
    if (!parseInput(filename, stations, chargerReports)) {
        std::cerr << "ERROR: Failed to parse input file" << std::endl;
        return 1;
    }
    
    std::map<uint32_t, int> stationUptime;
    
    for (const auto& station : stations) {
        uint32_t stationId = station.first;
        const auto& chargerIds = station.second;
        
        std::vector<TimeRange> allReports;
        
        for (uint32_t chargerId : chargerIds) {
            if (chargerReports.find(chargerId) != chargerReports.end()) {
                for (const auto& report : chargerReports.at(chargerId)) {
                    allReports.push_back(report);
                }
            }
        }
        
        if (allReports.empty()) {
            stationUptime[stationId] = 0;
        } else {
            stationUptime[stationId] = calculateUptimePercentage(allReports);
        }
    }
    
    for (const auto& uptime : stationUptime) {
        std::cout << uptime.first << " " << uptime.second << std::endl;
    }
    
    return 0;
}