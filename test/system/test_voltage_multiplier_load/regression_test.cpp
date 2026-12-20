#include <Arduino.h>
#include <ArduinoJson.h>
#include <unity.h>

#include "sensesp/system/serializable.h"
#include "sensesp/transforms/voltage_multiplier.h"
#include "sensesp_minimal_app_builder.h"

using namespace sensesp;

static void check_restored_gain(uint16_t r1, uint16_t r2, float expected) {
  const char* path = "/test/voltage_multiplier_restore";
  {
    VoltageMultiplier previous(1000, 1000, path);
    TEST_ASSERT_TRUE(previous.clear());
  }
  {
    VoltageMultiplier seed(r1, r2, path);
    TEST_ASSERT_TRUE(seed.save());
  }
  VoltageMultiplier restored(1000, 1000, path);
  restored.set(2);
  TEST_ASSERT_FLOAT_WITHIN(0.001, expected, restored.get());
  TEST_ASSERT_TRUE(restored.clear());
}

void test_restores_saved_resistors() {
  SensESPMinimalAppBuilder builder;
  TEST_ASSERT_NOT_NULL(builder.get_app().get());
  check_restored_gain(3000, 1000, 8);
  check_restored_gain(3000, 0, 4);  // Invalid divisor keeps both defaults.
  check_restored_gain(0, 1000, 2);  // Zero numerator gives unity gain.
}

void setUp() {}
void tearDown() {}
void setup() {
  delay(2000);
  UNITY_BEGIN();
  RUN_TEST(test_restores_saved_resistors);
  UNITY_END();
}
void loop() {}
