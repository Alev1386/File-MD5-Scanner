#include "Scanner.h"
#include <chrono>
#include <iostream>

Scanner::Scanner(std::string csv, std::string log, std::string root, unsigned threads)
    : csv_path_(std::move(csv)), log_path_(std::move(log)), root_path_(std::move(root)), threads_(threads ? threads : std::thread::hardware_concurrency())
{
    if (threads_ == 0)
        threads_ = 2;
}

void Scanner::process_file(const fs::path &p)
{
    total_.fetch_add(1, std::memory_order_relaxed);

    const auto md5 = FileHasher::md5_of_file(p.string());
    if (md5.empty())
    {
        errors_.fetch_add(1, std::memory_order_relaxed);
        return;
    }

    if (const std::string *verdict = db_.find(md5))
    {
        if (*verdict != "clean")
        {
            malicious_.fetch_add(1, std::memory_order_relaxed);
            logger_.log(p.string(), md5, *verdict);
        }
    }
}

ScanReport Scanner::run()
{
    total_.store(0);
    malicious_.store(0);
    errors_.store(0);

    ScanReport rep{};
    const auto t0 = std::chrono::steady_clock::now();

    if (!db_.load(csv_path_))
    {
        std::cerr << "Failed to load CSV: " << csv_path_ << "\n";
        return rep;
    }
    if (!logger_.open(log_path_))
    {
        std::cerr << "Failed to open log: " << log_path_ << "\n";
        return rep;
    }

    {
        ThreadPool pool(threads_);

        try
        {
            for (fs::recursive_directory_iterator it(root_path_, fs::directory_options::skip_permission_denied), end; it != end; ++it)
            {
                const auto &entry = *it;
                if (!entry.is_regular_file())
                    continue;
                const auto path = entry.path();
                pool.enqueue([this, path]
                             { process_file(path); });
            }
        }
        catch (const fs::filesystem_error &)
        {
            errors_.fetch_add(1, std::memory_order_relaxed);
        }
    }

    const auto t1 = std::chrono::steady_clock::now();
    rep.total_files = total_.load();
    rep.malicious_files = malicious_.load();
    rep.error_files = errors_.load();
    rep.elapsed_ms = std::chrono::duration_cast<std::chrono::milliseconds>(t1 - t0).count();
    return rep;
}
