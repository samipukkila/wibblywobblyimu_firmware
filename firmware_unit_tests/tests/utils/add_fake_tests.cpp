#include <gtest/gtest.h>

extern "C"
{
    #include "add.h"
}

#include "fff.h"

DEFINE_FFF_GLOBALS;

// Define fake function for example_add
FAKE_VALUE_FUNC(uint32_t, example_add, uint32_t, uint32_t);

class AddFakeTests : public testing::Test
{
public:
    void SetUp()
    {
        RESET_FAKE(example_add);
        FFF_RESET_HISTORY();
    }
};

TEST_F(AddFakeTests, When_example_add_is_called_Then_fake_records_call)
{
    // Given
    example_add_fake.return_val = 42u;
    
    // When
    uint32_t result = example_add(10u, 20u);
    
    // Then
    EXPECT_EQ(42u, result);
    EXPECT_EQ(1u, example_add_fake.call_count);
    EXPECT_EQ(10u, example_add_fake.arg0_val);
    EXPECT_EQ(20u, example_add_fake.arg1_val);
}

TEST_F(AddFakeTests, When_example_add_is_called_multiple_times_Then_fake_records_all_calls)
{
    // Given
    uint32_t return_values[] = {100u, 200u, 300u};
    SET_RETURN_SEQ(example_add, return_values, 3);
    
    // When
    uint32_t result1 = example_add(1u, 2u);
    uint32_t result2 = example_add(3u, 4u);
    uint32_t result3 = example_add(5u, 6u);
    
    // Then
    EXPECT_EQ(100u, result1);
    EXPECT_EQ(200u, result2);
    EXPECT_EQ(300u, result3);
    EXPECT_EQ(3u, example_add_fake.call_count);
    
    // Check all argument history
    EXPECT_EQ(1u, example_add_fake.arg0_history[0]);
    EXPECT_EQ(2u, example_add_fake.arg1_history[0]);
    EXPECT_EQ(3u, example_add_fake.arg0_history[1]);
    EXPECT_EQ(4u, example_add_fake.arg1_history[1]);
    EXPECT_EQ(5u, example_add_fake.arg0_history[2]);
    EXPECT_EQ(6u, example_add_fake.arg1_history[2]);
}