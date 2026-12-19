#pragma once

#include <MiLightRadio.h>
#include <MiLightRemoteConfig.h>
#include <MiLightRadioConfig.h>
#include <MiLightRadioFactory.h>

class RadioSwitchboard {
public:
  RadioSwitchboard(
    std::shared_ptr<MiLightRadioFactory> radioFactory,
    GroupStateStore* stateStore,
    Settings& settings
  );

  std::shared_ptr<MiLightRadio> switchRadio(const MiLightRemoteConfig* remote);
  std::shared_ptr<MiLightRadio> switchRadio(size_t index);
  size_t getNumRadios() const;

  bool available();
  void write(uint8_t* packet, size_t length);
  size_t read(uint8_t* packet);

  struct HealthStats {
    uint32_t checks = 0;
    uint32_t problems = 0;
    uint32_t reinitFailures = 0;
    RadioHealth lastProblem = RadioHealth::OK;
    unsigned long lastProblemAt = 0;
    // Per-cause counters
    uint32_t chipUnresponsive = 0;
    uint32_t configLost = 0;
    uint32_t txTimeouts = 0;
    // Register values read back when the last problem was detected
    RadioHealthSnapshot lastProblemSnapshot;
  };

  // Checks that the current radio still has the configuration we gave it
  // and re-initializes it if not. Returns what the check found (before any
  // re-initialization).
  RadioHealth ensureHealthy();
  const HealthStats& getHealthStats() const;

private:
  HealthStats healthStats;

  std::vector<std::shared_ptr<MiLightRadio>> radios;
  std::shared_ptr<MiLightRadio> currentRadio;
};