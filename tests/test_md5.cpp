#include <gtest/gtest.h>
#include <filesystem>
#include "FileHasher.h"

TEST(MD5, FileHash)
{
    auto exe_dir = std::filesystem::current_path();
    std::filesystem::path p = exe_dir / "data" / "test.txt";
    ASSERT_TRUE(std::filesystem::exists(p)) << p.string();
    auto h = FileHasher::md5_of_file(p.string());
    EXPECT_EQ(h, "900150983cd24fb0d6963f7d28e17f72");
}
