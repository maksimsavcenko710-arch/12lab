#include <gtest/gtest.h>
#include <cstdio>
#include <fstream>
#include <string>

#define main lab12_1_main
#include "lab12_1.cpp"
#undef main

namespace {

std::string readBinaryFile(const std::string& path) {
    std::ifstream f(path, std::ios::binary);
    return std::string((std::istreambuf_iterator<char>(f)),
                       std::istreambuf_iterator<char>());
}

TEST(Lab12_1_ToLowerLetter, AsciiLetters) {
    EXPECT_EQ(toLowerLetter('A'), 'a');
    EXPECT_EQ(toLowerLetter('Z'), 'z');
    EXPECT_EQ(toLowerLetter('m'), 'm');
    EXPECT_EQ(toLowerLetter('5'), '5');
    EXPECT_EQ(toLowerLetter(' '), ' ');
}

TEST(Lab12_1_ToLowerLetter, Win1251Cyrillic) {
    // 0xC0 ('А') -> 0xE0 ('а'), 0xDF ('Я') -> 0xFF ('я'), 0xB2 ('І') -> 0xB3 ('і')
    EXPECT_EQ(static_cast<unsigned char>(toLowerLetter(static_cast<char>(0xC0))), 0xE0);
    EXPECT_EQ(static_cast<unsigned char>(toLowerLetter(static_cast<char>(0xDF))), 0xFF);
    EXPECT_EQ(static_cast<unsigned char>(toLowerLetter(static_cast<char>(0xB2))), 0xB3);
    EXPECT_EQ(static_cast<unsigned char>(toLowerLetter(static_cast<char>(0xE0))), 0xE0);
}

TEST(Lab12_1_IsInWord, MatchesCaseInsensitive) {
    EXPECT_TRUE(isInWord('a', "abc"));
    EXPECT_TRUE(isInWord('A', "abc"));
    EXPECT_TRUE(isInWord('c', "ABC"));
    EXPECT_FALSE(isInWord('z', "abc"));
    EXPECT_FALSE(isInWord('a', ""));
}

TEST(Lab12_1_Files, CreateAndCopyCharsNotInWord) {
    const std::string src = "test_12_1_src.bin";
    const std::string dst = "test_12_1_dst.bin";

    ASSERT_TRUE(createCharFile(src, "Hello World!"));
    EXPECT_EQ(readBinaryFile(src), "Hello World!");

    ASSERT_TRUE(copyCharsNotInWord(src, dst, "lo"));
    EXPECT_EQ(readBinaryFile(dst), "He Wrd!");

    std::remove(src.c_str());
    std::remove(dst.c_str());
}

TEST(Lab12_1_Files, MissingSourceReturnsFalse) {
    EXPECT_FALSE(copyCharsNotInWord("nonexistent_src_12_1.bin", "test_dst.bin", "abc"));
    EXPECT_FALSE(printCharFile("nonexistent_src_12_1.bin"));
}

TEST(Lab12_1_Files, PrintCharFileOutputsContent) {
    const std::string file = "test_12_1_print.bin";
    ASSERT_TRUE(createCharFile(file, "Test123"));

    testing::internal::CaptureStdout();
    bool ok = printCharFile(file);
    std::string output = testing::internal::GetCapturedStdout();

    EXPECT_TRUE(ok);
    EXPECT_EQ(output, "Test123\n");

    std::remove(file.c_str());
}

} // namespace
