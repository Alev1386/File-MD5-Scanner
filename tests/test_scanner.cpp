#include <gtest/gtest.h>
#include "Scanner.h"

TEST(Scanner, SmallFolder)
{
    std::filesystem::path base = std::filesystem::current_path() / "data/base.csv";
    std::filesystem::path folder = std::filesystem::current_path() / "data/small_folder";

    Scanner s(base.string(), "scan_test.log", folder.string(), 2);

    auto rep = s.run();
    EXPECT_GE(rep.total_files, 2u);
}
