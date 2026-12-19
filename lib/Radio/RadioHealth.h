#pragma once

#include <stdint.h>

// Result of reading back the radio's configuration and comparing it with
// what we expect it to be.
enum class RadioHealth : uint8_t {
  // Configuration on the chip matches what was set up.
  OK = 0,
  // The chip does not answer sensibly over SPI (wiring, power, dead module).
  CHIP_UNRESPONSIVE,
  // The chip answers, but its registers no longer match our configuration.
  // Typically the module browned out / reset and is back at power-on
  // defaults (2 Mbps, auto-ack and CRC on, max PA).
  CONFIG_LOST,
  // A transmit timed out waiting for the chip (RF24 failureDetected).
  TX_TIMEOUT
};

inline const char* radioHealthName(RadioHealth health) {
  switch (health) {
    case RadioHealth::OK:                return "ok";
    case RadioHealth::CHIP_UNRESPONSIVE: return "chip_unresponsive";
    case RadioHealth::CONFIG_LOST:       return "config_lost";
    case RadioHealth::TX_TIMEOUT:        return "tx_timeout";
    default:                             return "unknown";
  }
}
