#include <gtest/gtest.h>

extern "C"
{
    #include "calculator.h"
    #include "add.h"  // Need to include this for the fake declaration
}

#include "fff.h"

DEFINE_FFF_GLOBALS;

// Define fake function for example_add that calculator depends on
FAKE_VALUE_FUNC(uint32_t, example_add, uint32_t, uint32_t);

class CalculatorWithFakeAddTests : public testing::Test
{
public:
    void SetUp()
    {
        RESET_FAKE(example_add);
        FFF_RESET_HISTORY();
    }
};

TEST_F(CalculatorWithFakeAddTests, When_calculate_sum_of_three_is_called_Then_example_add_is_called_twice)
{
    // Given - Set up fake behavior
    uint32_t return_values[] = {15u, 21u};  // First call returns 15 (10+5), second returns 21 (15+6)
    SET_RETURN_SEQ(example_add, return_values, 2);
    
    // When
    uint32_t result = calculate_sum_of_three(10u, 5u, 6u);
    
    // Then
    EXPECT_EQ(21u, result);
    EXPECT_EQ(2u, example_add_fake.call_count);
    
    // Verify first call: example_add(10, 5)
    EXPECT_EQ(10u, example_add_fake.arg0_history[0]);
    EXPECT_EQ(5u, example_add_fake.arg1_history[0]);
    
    // Verify second call: example_add(15, 6) where 15 is the return from first call
    EXPECT_EQ(15u, example_add_fake.arg0_history[1]);
    EXPECT_EQ(6u, example_add_fake.arg1_history[1]);
}

TEST_F(CalculatorWithFakeAddTests, When_calculate_double_sum_is_called_Then_example_add_is_called_twice)
{
    // Given - Set up fake to return predictable values
    uint32_t return_values[] = {100u, 200u};  // First call returns 100, second returns 200
    SET_RETURN_SEQ(example_add, return_values, 2);
    
    // When
    uint32_t result = calculate_double_sum(30u, 70u);
    
    // Then
    EXPECT_EQ(200u, result);
    EXPECT_EQ(2u, example_add_fake.call_count);
    
    // Verify first call: example_add(30, 70)
    EXPECT_EQ(30u, example_add_fake.arg0_history[0]);
    EXPECT_EQ(70u, example_add_fake.arg1_history[0]);
    
    // Verify second call: example_add(100, 100) where 100 is the return from first call
    EXPECT_EQ(100u, example_add_fake.arg0_history[1]);
    EXPECT_EQ(100u, example_add_fake.arg1_history[1]);
}

TEST_F(CalculatorWithFakeAddTests, When_example_add_fails_Then_calculator_propagates_the_result)
{
    // Given - Make fake return an error value
    example_add_fake.return_val = 0xFFFFFFFF;  // Error value
    
    // When
    uint32_t result = calculate_sum_of_three(1u, 2u, 3u);
    
    // Then
    EXPECT_EQ(0xFFFFFFFF, result);
    EXPECT_EQ(2u, example_add_fake.call_count);  // Should be called twice - the calculator implementation doesn't check for errors
}