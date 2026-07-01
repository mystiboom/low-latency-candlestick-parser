#include "parser.h"
#include <iostream>
#include <charconv>

MarketDataLoader::MarketDataLoader(const char* filepath) : hFile(NULL), hMapping(NULL), fileData(nullptr), fileSize(0) {
    hFile = CreateFileA(filepath, GENERIC_READ, FILE_SHARE_READ, NULL, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, NULL);
    if (hFile == INVALID_HANDLE_VALUE) {
        std::cerr << "Failed to open file.\n";
        return;
    }

    LARGE_INTEGER size;
    if (!GetFileSizeEx(hFile, &size)) return;
    fileSize = size.QuadPart;

    hMapping = CreateFileMappingA(hFile, NULL, PAGE_READONLY, 0, 0, NULL);
    if (hMapping == NULL) return;

    fileData = (char*)MapViewOfFile(hMapping, FILE_MAP_READ, 0, 0, 0);
}

MarketDataLoader::~MarketDataLoader() {
    if (fileData) UnmapViewOfFile(fileData);
    if (hMapping) CloseHandle(hMapping);
    if (hFile && hFile != INVALID_HANDLE_VALUE) CloseHandle(hFile);
}

std::string_view MarketDataLoader::get_raw_data() const {
    if (fileData && fileSize > 0) {
        return std::string_view(fileData, fileSize);
    }
    return "";
}

void MarketDataLoader::parse_csv(std::vector<Candle>& output_buffer) {
    std::string_view data = get_raw_data();
    if (data.empty()) return;

    const char* ptr = data.data();
    const char* end = ptr + data.size();

    // Skip the CSV header line
    while (ptr < end && *ptr != '\n') ptr++;
    if (ptr < end) ptr++; 

    // High-speed parsing loop
    while (ptr < end) {
        Candle c{};
        
        auto res = std::from_chars(ptr, end, c.timestamp);
        ptr = res.ptr + 1; 
        
        res = std::from_chars(ptr, end, c.open);
        ptr = res.ptr + 1;
        
        res = std::from_chars(ptr, end, c.high);
        ptr = res.ptr + 1;
        
        res = std::from_chars(ptr, end, c.low);
        ptr = res.ptr + 1;
        
        res = std::from_chars(ptr, end, c.close);
        ptr = res.ptr + 1;
        
        res = std::from_chars(ptr, end, c.volume);
        
        ptr = res.ptr;
        while (ptr < end && (*ptr == '\n' || *ptr == '\r')) ptr++;

        output_buffer.push_back(c);
    }
}