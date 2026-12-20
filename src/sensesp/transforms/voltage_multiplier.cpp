#include "voltage_multiplier.h"

namespace sensesp {

VoltageMultiplier::VoltageMultiplier(uint16_t R1, uint16_t R2,
                                     const String& config_path)
    : FloatTransform(config_path), R1_{R1}, R2_{R2} {
  load();
}

void VoltageMultiplier::set(const float& input) {
  // Ohms Law at work!
  this->emit(input * (((float)R1_ + (float)R2_) / (float)R2_));
}

bool VoltageMultiplier::to_json(JsonObject& root) {
  root["R1"] = R1_;
  root["R2"] = R2_;
  return true;
};

bool VoltageMultiplier::from_json(const JsonObject& config) {
  const JsonVariantConst r1 = config["R1"];
  const JsonVariantConst r2 = config["R2"];
  const uint16_t value1 = r1.as<uint16_t>();
  const uint16_t value2 = r2.as<uint16_t>();
  // Check both values before changing either resistor.
  if (!r1.is<double>() || !r2.is<double>() ||
      r1.as<double>() != value1 || r2.as<double>() != value2 || value2 == 0) {
    return false;
  }
  R1_ = value1;
  R2_ = value2;
  return true;
}

const String ConfigSchema(const VoltageMultiplier& obj) {
  return R"({"type":"object","properties":{"R1":{"title":"R1","type":"number","description":"The measured value of resistor R1"},"R2":{"title":"R2","type":"number","description":"The measured value of resistor R2"}}})";
}

}  // namespace sensesp
