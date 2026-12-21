#include <Arduino.h>
#include <ArduinoJson.h>
#include <unity.h>

#include "sensesp/transforms/time_counter.h"

using namespace sensesp;

class TestCounter : public TimeCounter<bool> {
 public:
  TestCounter() : TimeCounter<bool>("") {}

  // After the first input, move the interval start back instead of sleeping.
  void simulate_elapsed(uint64_t ms) { start_time_ms_ -= ms; }

  bool edit_seconds(double seconds) {
    JsonDocument doc;
    doc["duration_s"] = seconds;
    return from_json(doc.as<JsonObject>());
  }
};

void test_edit_running_counter_rebases_elapsed_time() {
  TestCounter counter;
  counter.set(true);
  counter.simulate_elapsed(60000);
  TEST_ASSERT_TRUE(counter.edit_seconds(3600));
  counter.set(true);
  TEST_ASSERT_FLOAT_WITHIN(1, 3600, counter.get());
  counter.set(false);
  TEST_ASSERT_FLOAT_WITHIN(1, 3600, counter.get());
}

void test_legacy_duration_edit() {
  TestCounter counter;
  counter.set(true);
  counter.simulate_elapsed(60000);
  JsonDocument doc;
  doc["duration"] = 120000;
  auto config = doc.as<JsonObject>();
  TEST_ASSERT_TRUE(counter.from_json(config));
  counter.set(false);
  TEST_ASSERT_FLOAT_WITHIN(1, 120, counter.get());
}

void test_edit_while_stopped_does_not_count_idle_time() {
  TestCounter counter;
  counter.set(false);
  TEST_ASSERT_TRUE(counter.edit_seconds(120));
  counter.simulate_elapsed(60000);
  counter.set(false);
  TEST_ASSERT_FLOAT_WITHIN(1, 120, counter.get());
}

void test_restart_counts_only_running_time_after_edit() {
  TestCounter counter;
  counter.set(true);
  counter.simulate_elapsed(60000);
  TEST_ASSERT_TRUE(counter.edit_seconds(120));
  counter.simulate_elapsed(5000);
  counter.set(false);
  TEST_ASSERT_FLOAT_WITHIN(1, 125, counter.get());

  counter.simulate_elapsed(30000);
  counter.set(true);
  TEST_ASSERT_FLOAT_WITHIN(1, 125, counter.get());
  counter.simulate_elapsed(8000);
  counter.set(false);
  TEST_ASSERT_FLOAT_WITHIN(1, 133, counter.get());
}

void test_latest_running_edit_replaces_previous_total() {
  TestCounter counter;
  counter.set(true);
  TEST_ASSERT_TRUE(counter.edit_seconds(3600));
  counter.simulate_elapsed(20000);
  counter.set(true);
  TEST_ASSERT_FLOAT_WITHIN(1, 3620, counter.get());

  TEST_ASSERT_TRUE(counter.edit_seconds(900));
  counter.simulate_elapsed(5000);
  counter.set(true);
  TEST_ASSERT_FLOAT_WITHIN(1, 905, counter.get());
}

void test_saved_duration_is_restored_before_first_input() {
  TestCounter counter;
  counter.set(true);
  counter.simulate_elapsed(42000);
  counter.set(false);

  JsonDocument doc;
  auto saved = doc.to<JsonObject>();
  TEST_ASSERT_TRUE(counter.to_json(saved));
  TestCounter restored;
  TEST_ASSERT_TRUE(restored.from_json(saved));
  restored.set(true);
  TEST_ASSERT_FLOAT_WITHIN(1, 42, restored.get());
  restored.simulate_elapsed(5000);
  restored.set(false);
  TEST_ASSERT_FLOAT_WITHIN(1, 47, restored.get());
}

void setUp() {}
void tearDown() {}
void setup() {
  delay(2000);
  UNITY_BEGIN();
  RUN_TEST(test_edit_running_counter_rebases_elapsed_time);
  RUN_TEST(test_legacy_duration_edit);
  RUN_TEST(test_edit_while_stopped_does_not_count_idle_time);
  RUN_TEST(test_restart_counts_only_running_time_after_edit);
  RUN_TEST(test_latest_running_edit_replaces_previous_total);
  RUN_TEST(test_saved_duration_is_restored_before_first_input);
  UNITY_END();
}
void loop() {}
