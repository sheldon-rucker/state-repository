#include <gtest/gtest.h>

#include <string>

#include "protocol.hpp"

namespace state_repo::test {

class ProtocolParseTest : public ::testing::Test {
protected:
};

// SET command tests
TEST_F(ProtocolParseTest, Parse_ValidSetCommand_ReturnsSetRequest)
{
    auto req = parseRequest("SET foo bar");
    EXPECT_EQ(req.command, Command::SET);
    EXPECT_EQ(req.key, "foo");
    EXPECT_EQ(req.value, "bar");
}

TEST_F(ProtocolParseTest, Parse_SetWithSpacesInValue_ReturnsFullValue)
{
    auto req = parseRequest("SET mykey hello world with spaces");
    EXPECT_EQ(req.command, Command::SET);
    EXPECT_EQ(req.key, "mykey");
    EXPECT_EQ(req.value, "hello world with spaces");
}

TEST_F(ProtocolParseTest, Parse_SetWithEmptyValue_ReturnsUnknown)
{
    auto req = parseRequest("SET key");
    EXPECT_EQ(req.command, Command::UNKNOWN);
}

TEST_F(ProtocolParseTest, Parse_SetWithNoArguments_ReturnsUnknown)
{
    auto req = parseRequest("SET");
    EXPECT_EQ(req.command, Command::UNKNOWN);
}

// GET command tests
TEST_F(ProtocolParseTest, Parse_ValidGetCommand_ReturnsGetRequest)
{
    auto req = parseRequest("GET mykey");
    EXPECT_EQ(req.command, Command::GET);
    EXPECT_EQ(req.key, "mykey");
}

TEST_F(ProtocolParseTest, Parse_GetWithNoKey_ReturnsUnknown)
{
    auto req = parseRequest("GET");
    EXPECT_EQ(req.command, Command::UNKNOWN);
}

TEST_F(ProtocolParseTest, Parse_GetWithMultipleTokens_ReturnsUnknown)
{
    auto req = parseRequest("GET key1 key2");
    EXPECT_EQ(req.command, Command::UNKNOWN);
}

// LIST command tests
TEST_F(ProtocolParseTest, Parse_ValidListCommand_ReturnsListRequest)
{
    auto req = parseRequest("LIST");
    EXPECT_EQ(req.command, Command::LIST);
}

TEST_F(ProtocolParseTest, Parse_ListWithExtraArgs_StillReturnsList)
{
    // LIST ignores extra arguments
    auto req = parseRequest("LIST extra");
    EXPECT_EQ(req.command, Command::LIST);
}

// DELETE command tests
TEST_F(ProtocolParseTest, Parse_ValidDeleteCommand_ReturnsDeleteRequest)
{
    auto req = parseRequest("DELETE mykey");
    EXPECT_EQ(req.command, Command::DELETE);
    EXPECT_EQ(req.key, "mykey");
}

TEST_F(ProtocolParseTest, Parse_DeleteWithNoKey_ReturnsUnknown)
{
    auto req = parseRequest("DELETE");
    EXPECT_EQ(req.command, Command::UNKNOWN);
}

TEST_F(ProtocolParseTest, Parse_DeleteWithMultipleTokens_ReturnsUnknown)
{
    auto req = parseRequest("DELETE key1 key2");
    EXPECT_EQ(req.command, Command::UNKNOWN);
}

// Edge cases
TEST_F(ProtocolParseTest, Parse_EmptyLine_ReturnsUnknown)
{
    auto req = parseRequest("");
    EXPECT_EQ(req.command, Command::UNKNOWN);
}

TEST_F(ProtocolParseTest, Parse_UnknownCommand_ReturnsUnknown)
{
    auto req = parseRequest("INVALID foo bar");
    EXPECT_EQ(req.command, Command::UNKNOWN);
}

TEST_F(ProtocolParseTest, Parse_LowercaseCommand_ReturnsUnknown)
{
    auto req = parseRequest("set foo bar");
    EXPECT_EQ(req.command, Command::UNKNOWN);
}

TEST_F(ProtocolParseTest, Parse_CommandWithLeadingSpaces_ReturnsUnknown)
{
    auto req = parseRequest("  SET foo bar");
    EXPECT_EQ(req.command, Command::UNKNOWN);
}

// Response formatting tests
class ProtocolFormatTest : public ::testing::Test {
protected:
};

TEST_F(ProtocolFormatTest, FormatOk_ReturnsCorrectFormat)
{
    EXPECT_EQ(formatOk(), "OK\n");
}

TEST_F(ProtocolFormatTest, FormatValue_ReturnsCorrectFormat)
{
    EXPECT_EQ(formatValue("testvalue"), "VALUE testvalue\n");
}

TEST_F(ProtocolFormatTest, FormatValue_EmptyValue_ReturnsCorrectFormat)
{
    EXPECT_EQ(formatValue(""), "VALUE \n");
}

TEST_F(ProtocolFormatTest, FormatNotFound_ReturnsCorrectFormat)
{
    EXPECT_EQ(formatNotFound(), "NOT_FOUND\n");
}

TEST_F(ProtocolFormatTest, FormatList_EmptyList_ReturnsZeroCount)
{
    std::vector<std::string> keys;
    EXPECT_EQ(formatList(keys), "COUNT 0\n");
}

TEST_F(ProtocolFormatTest, FormatList_MultipleKeys_ReturnsCorrectFormat)
{
    std::vector<std::string> keys = {"apple", "banana", "cherry"};
    std::string expected = "COUNT 3\napple\nbanana\ncherry\n";
    EXPECT_EQ(formatList(keys), expected);
}

TEST_F(ProtocolFormatTest, FormatError_ReturnsCorrectFormat)
{
    EXPECT_EQ(formatError("invalid_command"), "ERROR invalid_command\n");
}

// Validation tests
class ProtocolValidationTest : public ::testing::Test {
protected:
};

TEST_F(ProtocolValidationTest, ValidateKey_ValidKey_ReturnsEmpty)
{
    EXPECT_EQ(validateKey("valid_key"), "");
}

TEST_F(ProtocolValidationTest, ValidateKey_EmptyKey_ReturnsError)
{
    EXPECT_EQ(validateKey(""), "key_empty");
}

TEST_F(ProtocolValidationTest, ValidateKey_TooLongKey_ReturnsError)
{
    std::string long_key(MAX_KEY_LENGTH + 1, 'a');
    EXPECT_EQ(validateKey(long_key), "key_too_long");
}

TEST_F(ProtocolValidationTest, ValidateKey_MaxLengthKey_ReturnsEmpty)
{
    std::string max_key(MAX_KEY_LENGTH, 'a');
    EXPECT_EQ(validateKey(max_key), "");
}

TEST_F(ProtocolValidationTest, ValidateKey_KeyWithSpace_ReturnsError)
{
    EXPECT_EQ(validateKey("key with space"), "key_contains_whitespace");
}

TEST_F(ProtocolValidationTest, ValidateKey_KeyWithTab_ReturnsError)
{
    EXPECT_EQ(validateKey("key\twith\ttab"), "key_contains_whitespace");
}

TEST_F(ProtocolValidationTest, ValidateKey_KeyWithNewline_ReturnsError)
{
    EXPECT_EQ(validateKey("key\nwith\nnewline"), "key_contains_whitespace");
}

TEST_F(ProtocolValidationTest, ValidateValue_ValidValue_ReturnsEmpty)
{
    EXPECT_EQ(validateValue("valid value with spaces"), "");
}

TEST_F(ProtocolValidationTest, ValidateValue_EmptyValue_ReturnsEmpty)
{
    EXPECT_EQ(validateValue(""), "");
}

TEST_F(ProtocolValidationTest, ValidateValue_TooLongValue_ReturnsError)
{
    std::string long_value(MAX_VALUE_LENGTH + 1, 'a');
    EXPECT_EQ(validateValue(long_value), "value_too_long");
}

TEST_F(ProtocolValidationTest, ValidateValue_MaxLengthValue_ReturnsEmpty)
{
    std::string max_value(MAX_VALUE_LENGTH, 'a');
    EXPECT_EQ(validateValue(max_value), "");
}

TEST_F(ProtocolValidationTest, ValidateValue_ValueWithNewline_ReturnsError)
{
    EXPECT_EQ(validateValue("value\nwith\nnewline"), "value_contains_newline");
}

TEST_F(ProtocolValidationTest, ValidateValue_ValueWithCarriageReturn_ReturnsError)
{
    EXPECT_EQ(validateValue("value\rwith\rcarriage"), "value_contains_newline");
}

}  // namespace state_repo::test
