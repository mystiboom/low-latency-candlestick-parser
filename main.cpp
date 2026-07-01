#include <iostream>
#include <vector>
#include <chrono>
#include "parser.h"
#include "patterns.h"

int main() {
    // 1. Pre-allocate memory to avoid runtime dynamic allocations
    std::vector<Candle> market_data;
    market_data.reserve(2000000); 

    std::cout << "Mapping file to memory...\n";
    MarketDataLoader loader("data.csv");

    // 2. Benchmark the parsing speed
    auto start_parse = std::chrono::high_resolution_clock::now();
    loader.parse_csv(market_data);
    auto end_parse = std::chrono::high_resolution_clock::now();
    
    auto parse_duration = std::chrono::duration_cast<std::chrono::milliseconds>(end_parse - start_parse).count();
    std::cout << "Successfully parsed " << market_data.size() << " candles in " << parse_duration << " ms.\n";

    // 3. Benchmark the detection engine
    int doji_count = 0;
    int hammer_count = 0;
    
    auto start_detect = std::chrono::high_resolution_clock::now();
    
    for (const auto& candle : market_data) {
        if (detectDoji(candle)) {
            doji_count++;
        }
        if (detectHammer(candle)) {
            hammer_count++;
        }
    }

    auto end_detect = std::chrono::high_resolution_clock::now();
    auto detect_duration = std::chrono::duration_cast<std::chrono::microseconds>(end_detect - start_detect).count();

    std::cout << "-----------------------------------\n";
    std::cout << "Detection Results:\n";
    std::cout << "Found " << doji_count << " Dojis.\n";
    std::cout << "Found " << hammer_count << " Hammers.\n";
    std::cout << "Engine Execution Time: " << detect_duration << " microseconds.\n";

    return 0;
}