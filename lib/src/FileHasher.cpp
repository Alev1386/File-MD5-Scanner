#include "FileHasher.h"
#include "md5.h"
#include <fstream>
#include <vector>
#include <sstream>
#include <iomanip>

std::string FileHasher::md5_of_file(const std::string &path)
{
    MD5_CTX ctx;
    MD5_Init(&ctx);

    std::ifstream ifs(path, std::ios::binary);
    if (!ifs)
        return std::string();

    std::vector<char> buf(64 * 1024);
    while (ifs)
    {
        ifs.read(buf.data(), buf.size());
        std::streamsize r = ifs.gcount();
        if (r > 0)
            MD5_Update(&ctx, reinterpret_cast<unsigned char *>(buf.data()), (size_t)r);
    }

    unsigned char digest[16];
    MD5_Final(digest, &ctx);

    std::ostringstream oss;
    oss << std::hex << std::setfill('0');
    for (int i = 0; i < 16; ++i)
        oss << std::setw(2) << (int)digest[i];
    return oss.str();
}
