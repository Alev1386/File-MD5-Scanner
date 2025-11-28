#include <iostream>
#include <string>
#include <cstdlib>
#include "scanner_api.h"
#include <thread>

static void usage()
{
    std::cout << "Usage:\n"
              << "  scanner.exe --base base.csv --log report.log --path C:\\folder [--threads N]\n";
}

int main(int argc, char *argv[])
{
    std::string base, log, path;
    unsigned threads = 0;

    for (int i = 1; i < argc; ++i)
    {
        std::string a = argv[i];
        auto next = [&](std::string &out)
        {
            if (i + 1 < argc)
            {
                out = argv[++i];
                return true;
            }
            return false;
        };
        if (a == "--base")
        {
            if (!next(base))
            {
                usage();
                return 1;
            }
        }
        else if (a == "--log")
        {
            if (!next(log))
            {
                usage();
                return 1;
            }
        }
        else if (a == "--path")
        {
            if (!next(path))
            {
                usage();
                return 1;
            }
        }
        else if (a == "--threads")
        {
            std::string t;
            if (!next(t))
            {
                usage();
                return 1;
            }
            threads = static_cast<unsigned>(std::strtoul(t.c_str(), nullptr, 10));
        }
        else
        {
            usage();
            return 1;
        }
    }

    if (base.empty() || log.empty() || path.empty())
    {
        usage();
        return 1;
    }
    if (threads == 0)
        threads = std::thread::hardware_concurrency();
    if (threads == 0)
        threads = 2;

    const auto rep = scan_directory(base.c_str(), log.c_str(), path.c_str(), threads);

    std::cout << "Total files: " << rep.total_files << "\n"
              << "Malicious: " << rep.malicious_files << "\n"
              << "Errors: " << rep.error_files << "\n"
              << "Elapsed (ms): " << rep.elapsed_ms << "\n";
    return 0;
}
