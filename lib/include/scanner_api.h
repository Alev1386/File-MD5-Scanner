#pragma once
#include <cstdint>

#ifdef _WIN32
#ifdef SCANNER_EXPORTS
#define SCANNER_API __declspec(dllexport)
#else
#define SCANNER_API __declspec(dllimport)
#endif
#else
#define SCANNER_API
#endif

struct ScanReport
{
    std::uint64_t total_files = 0;
    std::uint64_t malicious_files = 0;
    std::uint64_t error_files = 0;
    std::uint64_t elapsed_ms = 0;
};

extern "C" SCANNER_API ScanReport scan_directory(
    const char *base_csv,
    const char *log_path,
    const char *scan_path,
    unsigned int threads);
