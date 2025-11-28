#pragma once
#include <unordered_map>
#include <string>

class CsvDB
{
private:
    static void trim(std::string &s);
    static void to_lower(std::string &s);

    std::unordered_map<std::string, std::string> db_;

public:
    bool load(const std::string &path);
    const std::string *find(const std::string &md5) const;
};
