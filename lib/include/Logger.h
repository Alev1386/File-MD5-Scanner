#pragma once
#include <fstream>
#include <mutex>
#include <string>

class Logger
{
private:
    std::mutex m;
    std::ofstream ofs_;

public:
    bool open(const std::string &path);
    void log(const std::string &file_path, const std::string &md5, const std::string &verdict);
};
