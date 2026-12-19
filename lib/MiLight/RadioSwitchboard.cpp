#include <RadioSwitchboard.h>

RadioSwitchboard::RadioSwitchboard(
  std::shared_ptr<MiLightRadioFactory> radioFactory,
  GroupStateStore* stateStore,
  Settings& settings
) {
  for (size_t i = 0; i < MiLightRadioConfig::NUM_CONFIGS; i++) {
    std::shared_ptr<MiLightRadio> radio = radioFactory->create(MiLightRadioConfig::ALL_CONFIGS[i]);
    radio->begin();
    radios.push_back(radio);
  }

  for (size_t i = 0; i < MiLightRemoteConfig::NUM_REMOTES; i++) {
    MiLightRemoteConfig::ALL_REMOTES[i]->packetFormatter->initialize(stateStore, &settings);
  }
}

size_t RadioSwitchboard::getNumRadios() const {
  return radios.size();
}

std::shared_ptr<MiLightRadio> RadioSwitchboard::switchRadio(size_t radioIx) {
  if (radioIx >= getNumRadios()) {
    return NULL;
  }

  if (this->currentRadio != radios[radioIx]) {
    this->currentRadio = radios[radioIx];
    this->currentRadio->configure();
  }

  return this->currentRadio;
}

std::shared_ptr<MiLightRadio> RadioSwitchboard::switchRadio(const MiLightRemoteConfig* remote) {
  std::shared_ptr<MiLightRadio> radio = NULL;

  for (size_t i = 0; i < radios.size(); i++) {
    if (&this->radios[i]->config() == &remote->radioConfig) {
      radio = switchRadio(i);
      break;
    }
  }

  return radio;
}

void RadioSwitchboard::write(uint8_t* packet, size_t len) {
  if (this->currentRadio == nullptr) {
    return;
  }

  this->currentRadio->write(packet, len);
}

size_t RadioSwitchboard::read(uint8_t* packet) {
  if (currentRadio == nullptr) {
    return 0;
  }

  size_t length;
  currentRadio->read(packet, length);

  return length;
}

bool RadioSwitchboard::available() {
  if (currentRadio == nullptr) {
    return false;
  }

  return currentRadio->available();
}

RadioHealth RadioSwitchboard::ensureHealthy() {
  if (currentRadio == nullptr) {
    return RadioHealth::OK;
  }

  healthStats.checks++;
  RadioHealth health = currentRadio->checkHealth();

  if (health == RadioHealth::OK) {
    return health;
  }

  healthStats.problems++;
  healthStats.lastProblem = health;
  healthStats.lastProblemAt = millis();
  healthStats.lastProblemSnapshot = currentRadio->lastHealthSnapshot();
  switch (health) {
    case RadioHealth::CHIP_UNRESPONSIVE: healthStats.chipUnresponsive++; break;
    case RadioHealth::CONFIG_LOST:       healthStats.configLost++; break;
    case RadioHealth::TX_TIMEOUT:        healthStats.txTimeouts++; break;
    default: break;
  }

  const RadioHealthSnapshot& snap = healthStats.lastProblemSnapshot;
  Serial.printf_P(
    PSTR("Radio health check failed (%s: connected=%d rate=%u crc=%u pa=%u), re-initializing radio (problem #%u)\n"),
    radioHealthName(health),
    snap.chipConnected, snap.dataRate, snap.crcLength, snap.paLevel,
    healthStats.problems
  );

  // begin() re-runs the full chip setup and applies this radio's config
  currentRadio->begin();

  RadioHealth after = currentRadio->checkHealth();
  if (after != RadioHealth::OK) {
    healthStats.reinitFailures++;
    Serial.printf_P(PSTR("Radio still unhealthy after re-init (%s)\n"), radioHealthName(after));
  }

  return health;
}

const RadioSwitchboard::HealthStats& RadioSwitchboard::getHealthStats() const {
  return healthStats;
}
