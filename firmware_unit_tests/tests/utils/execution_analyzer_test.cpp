#include <fff.h>
#include <gtest/gtest.h>

extern "C" {
#include "execution_analyzer.h"
#include "return_codes.h"
#include "utils/tick_us_fake.h"
}

DEFINE_FFF_GLOBALS;

class ExecutionAnalyzerTest : public testing::Test {
 protected:
  void SetUp() override {
    TickUs_MaxTicks_fake.return_val = 3000u;
    TickUs_GetTicks_fake.return_val = 1000u;

    RESET_FAKE(TickUs_GetTicks);
    RESET_FAKE(TickUs_MaxTicks);
  }
};

TEST(ExecutionAnalyzerTest, ImmediateTerminationResultsInZeroPeriodicity) {
  // Given the analyzer is initialized
  execution_analyzer_t analyzer = EXECUTION_ANALYZER_INIT;

  // When the analyzer is started
  ExecutionAnalyzer_Begin(&analyzer);

  // And immediately stopped
  ExecutionAnalyzer_End(&analyzer);

  // Then the last periodicity should be zero
  EXPECT_EQ(ExecutionAnalyzer_GetLastPeriodicity(&analyzer), 0u);
}

TEST(ExecutionAnalyzerTest, NormalCycleMeasuresPeriodicity) {
  // Given the analyzer is initialized
  execution_analyzer_t analyzer = EXECUTION_ANALYZER_INIT;
  TickUs_GetTicks_fake.return_val = 1000u;

  // When the analyzer is started
  ExecutionAnalyzer_Begin(&analyzer);

  // When stopped after 50us
  TickUs_GetTicks_fake.return_val = 1050u;
  ExecutionAnalyzer_End(&analyzer);

  // Then the last periodicity should reflect the elapsed time
  EXPECT_EQ(ExecutionAnalyzer_GetLastPeriodicity(&analyzer), 50u);
}

TEST(ExecutionAnalyzerTest, DoubleStartReturnsError) {
  // Given the analyzer is started
  execution_analyzer_t analyzer = EXECUTION_ANALYZER_INIT;
  ExecutionAnalyzer_Begin(&analyzer);

  // When started again without ending
  uint8_t result = ExecutionAnalyzer_Begin(&analyzer);

  // Then it should return error
  EXPECT_EQ(result, RETURN_CODE_ERROR);
}

TEST(ExecutionAnalyzerTest, EndWithoutStartReturnsError) {
  // Given the analyzer is initialized
  execution_analyzer_t analyzer = EXECUTION_ANALYZER_INIT;

  // When ended without being started
  uint8_t result = ExecutionAnalyzer_End(&analyzer);

  // Then it should return error
  EXPECT_EQ(result, RETURN_CODE_ERROR);
}

TEST(ExecutionAnalyzerTest, TimerWrapAroundHandledCorrectly) {
  // Given the timer wraps around
  execution_analyzer_t analyzer = EXECUTION_ANALYZER_INIT;
  TickUs_MaxTicks_fake.return_val = 3000u;
  analyzer.execution_start_time = 2990u;
  analyzer.cycle_started = true;

  // When the cycle ends after wrap-around
  TickUs_GetTicks_fake.return_val = 10u;
  ExecutionAnalyzer_End(&analyzer);

  // Then the periodicity should be calculated correctly
  EXPECT_EQ(ExecutionAnalyzer_GetLastPeriodicity(&analyzer), 20u);
}

TEST(ExecutionAnalyzerTest, NullPointerReturnsErrorOrZero) {
  // Given a NULL pointer

  // When any API is called
  uint8_t begin_result = ExecutionAnalyzer_Begin(NULL);
  uint8_t end_result = ExecutionAnalyzer_End(NULL);
  uint32_t periodicity = ExecutionAnalyzer_GetLastPeriodicity(NULL);

  // Then it should return error or zero
  EXPECT_EQ(begin_result, RETURN_CODE_ERROR);
  EXPECT_EQ(end_result, RETURN_CODE_ERROR);
  EXPECT_EQ(periodicity, 0u);
}
