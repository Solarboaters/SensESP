#include <Arduino.h>
#include <ArduinoJson.h>
#include <unity.h>

#include "sensesp/transforms/frequency.h"

using namespace sensesp;

class TestFrequency : public Frequency {
 public:
  using Frequency::set_at;
};

void test_same_tick_inputs_are_accumulated() {
  TestFrequency frequency;
  int notifications = 0;
  frequency.attach([&]() { ++notifications; });

  frequency.set_at(9, 1000);  // Establish the baseline only.
  frequency.set_at(2, 1000);
  frequency.set_at(3, 1000);
  TEST_ASSERT_EQUAL_INT(0, notifications);

  frequency.set_at(1, 2000);
  TEST_ASSERT_EQUAL_INT(1, notifications);
  TEST_ASSERT_EQUAL_FLOAT(6.0f, frequency.get());

  frequency.set_at(0, 3000);
  TEST_ASSERT_EQUAL_INT(2, notifications);
  TEST_ASSERT_EQUAL_FLOAT(0.0f, frequency.get());
}

void test_adjacent_ticks_emit_separately() {
  TestFrequency frequency;
  int notifications = 0;
  frequency.attach([&]() { ++notifications; });

  frequency.set_at(0, 1000);
  frequency.set_at(2, 1001);
  TEST_ASSERT_EQUAL_INT(1, notifications);
  TEST_ASSERT_EQUAL_FLOAT(2000.0f, frequency.get());

  frequency.set_at(3, 1002);
  TEST_ASSERT_EQUAL_INT(2, notifications);
  TEST_ASSERT_EQUAL_FLOAT(3000.0f, frequency.get());
}

void setUp() {}
void tearDown() {}
void setup() {
  delay(2000);
  UNITY_BEGIN();
  RUN_TEST(test_same_tick_inputs_are_accumulated);
  RUN_TEST(test_adjacent_ticks_emit_separately);
  UNITY_END();
}
void loop() {}
