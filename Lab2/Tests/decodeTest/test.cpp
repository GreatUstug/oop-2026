#include <gtest/gtest.h>
#include "../../decode/decode.h"
#include <sstream>

int main(int argc, char** argv) {
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}

// DecodingHTML

TEST(DecodingHTML, EmptyString) {
    std::istringstream input("\n");
    auto oldCin = std::cin.rdbuf(input.rdbuf());

    testing::internal::CaptureStdout();
    DecodingHTML();
    std::string output = testing::internal::GetCapturedStdout();

    std::cin.rdbuf(oldCin);
    EXPECT_EQ(output, "\n");
}

TEST(DecodingHTML, NoEntities) {
    std::istringstream input("Hello World\n");
    auto oldCin = std::cin.rdbuf(input.rdbuf());

    testing::internal::CaptureStdout();
    DecodingHTML();
    std::string output = testing::internal::GetCapturedStdout();

    std::cin.rdbuf(oldCin);
    EXPECT_EQ(output, "Hello World\n");
}

TEST(DecodingHTML, QuotEntity) {
    std::istringstream input("&quot;Hello&quot;\n");
    auto oldCin = std::cin.rdbuf(input.rdbuf());

    testing::internal::CaptureStdout();
    DecodingHTML();
    std::string output = testing::internal::GetCapturedStdout();

    std::cin.rdbuf(oldCin);
    EXPECT_EQ(output, "\"Hello\"\n");
}

TEST(DecodingHTML, AposEntity) {
    std::istringstream input("&apos;Hello&apos");
    auto oldCin = std::cin.rdbuf(input.rdbuf());

    testing::internal::CaptureStdout();
    DecodingHTML();
    std::string output = testing::internal::GetCapturedStdout();

    std::cin.rdbuf(oldCin);
    EXPECT_EQ(output, "'Hello&apos\n");
}

TEST(DecodingHTML, LtEntity) {
    std::istringstream input("&lt;div&gt;\n");
    auto oldCin = std::cin.rdbuf(input.rdbuf());

    testing::internal::CaptureStdout();
    DecodingHTML();
    std::string output = testing::internal::GetCapturedStdout();

    std::cin.rdbuf(oldCin);
    EXPECT_EQ(output, "<div>\n");
}

TEST(DecodingHTML, GtEntity) {
    std::istringstream input("&gt;Hello&lt;\n");
    auto oldCin = std::cin.rdbuf(input.rdbuf());

    testing::internal::CaptureStdout();
    DecodingHTML();
    std::string output = testing::internal::GetCapturedStdout();

    std::cin.rdbuf(oldCin);
    EXPECT_EQ(output, ">Hello<\n");
}

TEST(DecodingHTML, AmpEntity) {
    std::istringstream input("&amp;\n");
    auto oldCin = std::cin.rdbuf(input.rdbuf());

    testing::internal::CaptureStdout();
    DecodingHTML();
    std::string output = testing::internal::GetCapturedStdout();

    std::cin.rdbuf(oldCin);
    EXPECT_EQ(output, "&\n");
}

TEST(DecodingHTML, MultipleEntities) {
    std::istringstream input("&lt;div&gt;Hello &amp; World&lt;/div&gt;\n");
    auto oldCin = std::cin.rdbuf(input.rdbuf());

    testing::internal::CaptureStdout();
    DecodingHTML();
    std::string output = testing::internal::GetCapturedStdout();

    std::cin.rdbuf(oldCin);
    EXPECT_EQ(output, "<div>Hello & World</div>\n");
}

TEST(DecodingHTML, ConsecutiveEntities) {
    std::istringstream input("&lt;&gt;&amp;&quot;&apos;\n");
    auto oldCin = std::cin.rdbuf(input.rdbuf());

    testing::internal::CaptureStdout();
    DecodingHTML();
    std::string output = testing::internal::GetCapturedStdout();

    std::cin.rdbuf(oldCin);
    EXPECT_EQ(output, "<>&\"'\n");
}

TEST(DecodingHTML, UnknownEntity) {
    std::istringstream input("&unknown;Hello\n");
    auto oldCin = std::cin.rdbuf(input.rdbuf());

    testing::internal::CaptureStdout();
    DecodingHTML();
    std::string output = testing::internal::GetCapturedStdout();

    std::cin.rdbuf(oldCin);
    EXPECT_EQ(output, "&unknown;Hello\n");
}

TEST(DecodingHTML, EntityWithoutSemicolon) {
    std::istringstream input("&quotHello\n");
    auto oldCin = std::cin.rdbuf(input.rdbuf());

    testing::internal::CaptureStdout();
    DecodingHTML();
    std::string output = testing::internal::GetCapturedStdout();

    std::cin.rdbuf(oldCin);
    EXPECT_EQ(output, "&quotHello\n");
}

TEST(DecodingHTML, AmpersandAlone) {
    std::istringstream input("Hello & World\n");
    auto oldCin = std::cin.rdbuf(input.rdbuf());

    testing::internal::CaptureStdout();
    DecodingHTML();
    std::string output = testing::internal::GetCapturedStdout();

    std::cin.rdbuf(oldCin);
    EXPECT_EQ(output, "Hello & World\n");
}

TEST(DecodingHTML, MultipleAmpersands) {
    std::istringstream input("&amp;&amp;&amp;\n");
    auto oldCin = std::cin.rdbuf(input.rdbuf());

    testing::internal::CaptureStdout();
    DecodingHTML();
    std::string output = testing::internal::GetCapturedStdout();

    std::cin.rdbuf(oldCin);
    EXPECT_EQ(output, "&&&\n");
}

TEST(DecodingHTML, MixedTextAndEntities) {
    std::istringstream input("Start &lt;tag&gt; &amp; &quot;text&quot; &apos;end&apos;\n");
    auto oldCin = std::cin.rdbuf(input.rdbuf());

    testing::internal::CaptureStdout();
    DecodingHTML();
    std::string output = testing::internal::GetCapturedStdout();

    std::cin.rdbuf(oldCin);
    EXPECT_EQ(output, "Start <tag> & \"text\" 'end'\n");
}

TEST(DecodingHTML, NumericEntityNotSupported) {
    std::istringstream input("&#65;\n");
    auto oldCin = std::cin.rdbuf(input.rdbuf());

    testing::internal::CaptureStdout();
    DecodingHTML();
    std::string output = testing::internal::GetCapturedStdout();

    std::cin.rdbuf(oldCin);
    EXPECT_EQ(output, "&#65;\n");
}

TEST(DecodingHTML, LongString) {
    std::string longStr = "a&apos;b&quot;c&lt;d&gt;e&amp;f";
    for (int i = 0; i < 10; i++) {
        longStr += longStr;
    }
    std::istringstream input(longStr + "\n");
    auto oldCin = std::cin.rdbuf(input.rdbuf());

    testing::internal::CaptureStdout();
    DecodingHTML();
    std::string output = testing::internal::GetCapturedStdout();

    std::cin.rdbuf(oldCin);

    std::string expected = "a'b\"c<d>e&f";
    for (int i = 0; i < 10; i++) {
        expected += expected;
    }
    EXPECT_EQ(output, expected + "\n");
}

//тест на&& apos;(зацикливание)