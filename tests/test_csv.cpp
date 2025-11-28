#include <gtest/gtest.h>
#include "CsvDB.h"
#include <fstream>

TEST(CsvDB, LoadAndFind)
{
    std::string tmp = "base_test.csv";
    {
        std::ofstream ofs(tmp);
        ofs << "aaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaa;Bad\n";
    }

    CsvDB db;
    ASSERT_TRUE(db.load(tmp));
    EXPECT_NE(nullptr, db.find("aaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaa"));
    EXPECT_EQ(nullptr, db.find("bbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbb"));
    std::remove(tmp.c_str());
}
