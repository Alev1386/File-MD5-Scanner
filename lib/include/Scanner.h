#pragma once
#include <string>
#include <atomic>
#include <filesystem>
#include "CsvDB.h"
#include "FileHasher.h"
#include "Logger.h"
#include "ThreadPool.h"
#include "scanner_api.h"

namespace fs = std::filesystem;

class Scanner
{
public:
    Scanner(std::string csv, std::string log, std::string root, unsigned threads);
    ScanReport run();

private:
    void process_file(const fs::path &p);

    std::string csv_path_;
    std::string log_path_;
    std::string root_path_;
    unsigned threads_;

    CsvDB db_;
    Logger logger_;
    std::atomic<std::uint64_t> total_{0};
    std::atomic<std::uint64_t> malicious_{0};
    std::atomic<std::uint64_t> errors_{0};
};
