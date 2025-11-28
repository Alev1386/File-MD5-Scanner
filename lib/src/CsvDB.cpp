#include "CsvDB.h"
#include <fstream>
#include <algorithm>
#include <cctype>

void CsvDB::trim(std::string &s)
{
    auto issp = [](unsigned char c)
    { return std::isspace(c); };
    while (!s.empty() && issp(s.front()))
    {
        s.erase(s.begin());
    }
    while (!s.empty() && issp(s.back()))
    {
        s.pop_back();
    }
}

void CsvDB::to_lower(std::string &s)
{
    std::transform(s.begin(), s.end(), s.begin(), [](unsigned char c)
                   { return std::tolower(c); });
}

bool CsvDB::load(const std::string &path)
{
    std::ifstream ifs(path);
    if (!ifs)
        return false;

    std::string line;
    while (std::getline(ifs, line))
    {
        if (line.empty())
        {
            continue;
        }
        auto pos = line.find(';');
        if (pos == std::string::npos)
        {
            continue;
        }
        std::string hash = line.substr(0, pos);
        std::string verdict = line.substr(pos + 1);
        trim(hash);
        trim(verdict);
        to_lower(hash);
        if (!hash.empty() && !verdict.empty())
        {
            db_.emplace(std::move(hash), std::move(verdict));
        }
    }
    return true;
}

const std::string *CsvDB::find(const std::string &md5) const
{
    auto it = db_.find(md5);
    return (it == db_.end() ? nullptr : &it->second);
}
