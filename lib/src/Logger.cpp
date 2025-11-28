#include "Logger.h"
#include <chrono>
#include <ctime>
#include <iomanip>

bool Logger::open(const std::string &path)
{
    ofs_.open(path, std::ios::app);
    return ofs_.is_open();
}

void Logger::log(const std::string &file_path, const std::string &md5, const std::string &verdict)
{
    std::lock_guard<std::mutex> lk(m);
    using clock = std::chrono::system_clock;

    const auto now = clock::now();
    const std::time_t tt = clock::to_time_t(now);
    std::tm tm{};
#ifdef _WIN32
    localtime_s(&tm, &tt);
#else
    tm = *std::localtime(&tt);
#endif

    ofs_ << "[" << std::put_time(&tm, "%F %T") << "]" << file_path << ";" << md5 << ";" << verdict << "\n";
    ofs_.flush();
}