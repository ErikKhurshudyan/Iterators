#include <gtest/gtest.h>
#include <string>
#include "headers/Sequence_buffer.hpp"

typedef Sequence_buffer<std::string, 8> SB8;

TEST(SequenceBuffer, PushBackAndFlush)
{
    std::string out;
    SB8 sb(out);

    sb.push_back('H');
    sb.push_back('e');
    sb.push_back('l');
    sb.push_back('l');
    sb.push_back('o');

    EXPECT_EQ(std::string(""), out);

    sb.flush();
    EXPECT_EQ(std::string("Hello"), out);

    for (int i = 0; i < 20; ++i) {
        sb.push_back('x');
    }
    EXPECT_TRUE(out.size() >= 5); // at least "Hello"
    EXPECT_NE(out.find("xxxx"), std::string::npos);
}

TEST(SequenceBuffer, AppendLargeAndSmall)
{
    std::string out;
    SB8 sb(out);

    const char* big = "abcdefghijklmnopqrstuvwxyz"; // len 26
    sb.append(big, 26u);

    EXPECT_EQ(std::string("abcdefghijklmnopqrstuvwxyz"), out);

   
    const char* small = "12345";
    sb.append(small, 5u);
    sb.flush();
    EXPECT_EQ(std::string("abcdefghijklmnopqrstuvwxyz12345"), out);
}

TEST(SequenceBuffer, CopyConstructorAndAssignment)
{
    std::string out1, out2;
    SB8 src(out1);

    src.push_back('A');
    src.push_back('B');
    SB8 copy = src;
    copy.flush();
    EXPECT_EQ(std::string("AB"), out1); 
    SB8 other(out2);
    other = src; 
    other.flush();
    EXPECT_EQ(std::string("ABAB"), out1);
}

TEST(SequenceBuffer, MakeSequenceBufferHelper)
{
    std::string out;
    SB8 sb = make_sequence_buffer<std::string, 8>(out);
    sb.push_back('z');
    sb.flush();
    EXPECT_EQ(std::string("z"), out);
}

int
main(int argc, char** argv)
{
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}


