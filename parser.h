#pragma once 
#include "patterns.h"
#include <windows.h>
#include <string_view>
#include<vector>

class MarketDataLoader {
public:
    MarketDataLoader(const char* filepath);
    ~MarketDataLoader();

    //returns the string view of the entire memory mapped file
    std::string_view get_raw_data() const;

    //to parse the raw memory mapping into our candle struct 
    void parse_csv(std::vector<Candle>& output_buffer);

private:
    HANDLE hFile;
    HANDLE hMapping;
    char* fileData;
    size_t fileSize;
};

