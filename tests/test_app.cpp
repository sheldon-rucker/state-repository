#include <gtest/gtest.h>
#include <gmock/gmock.h>

#include "app.hpp"

namespace agent_demo::test {

class AppTest : public ::testing::Test {
protected:
    void SetUp() override {
        config_.name = "TestApp";
        config_.max_connections = 5;
        config_.verbose = false;
    }

    Config config_;
};

TEST_F(AppTest, Constructor_ValidConfig_CreatesApp) {
    EXPECT_NO_THROW(App app(config_));
}

TEST_F(AppTest, GetName_ReturnsConfiguredName) {
    App app(config_);
    EXPECT_EQ(app.getName(), "TestApp");
}

TEST_F(AppTest, Run_ReturnsZero) {
    App app(config_);
    EXPECT_EQ(app.run(), 0);
}

TEST_F(AppTest, ProcessInput_ValidInput_ReturnsUppercase) {
    App app(config_);
    auto result = app.processInput("hello");
    EXPECT_EQ(result, "HELLO");
}

TEST_F(AppTest, ProcessInput_MixedCase_ReturnsUppercase) {
    App app(config_);
    auto result = app.processInput("Hello World");
    EXPECT_EQ(result, "HELLO WORLD");
}

TEST_F(AppTest, ProcessInput_EmptyInput_ThrowsException) {
    App app(config_);
    EXPECT_THROW(app.processInput(""), std::invalid_argument);
}

TEST_F(AppTest, ProcessInput_MultipleInputs_AllProcessed) {
    App app(config_);

    EXPECT_EQ(app.processInput("first"), "FIRST");
    EXPECT_EQ(app.processInput("second"), "SECOND");
    EXPECT_EQ(app.processInput("third"), "THIRD");
}

}  // namespace agent_demo::test
