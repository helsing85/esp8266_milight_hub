
#ifdef ARDUINO
#include "Arduino.h"
#else
#include <stdint.h>
#include <stdlib.h>
#endif

#include <MiLightRadioConfig.h>
#include <RadioHealth.h>

#ifndef _MILIGHT_RADIO_H_
#define _MILIGHT_RADIO_H_

class MiLightRadio {
  public:
    virtual ~MiLightRadio() { }

    // Read back the radio's state and report whether it still matches the
    // configuration set by begin()/configure(). Radios that can't check
    // themselves always report OK.
    virtual RadioHealth checkHealth() { return RadioHealth::OK; }
    virtual RadioHealthSnapshot lastHealthSnapshot() { return RadioHealthSnapshot(); }

    virtual int begin() = 0;
    virtual bool available() = 0;
    virtual int read(uint8_t frame[], size_t &frame_length) = 0;
    virtual int write(uint8_t frame[], size_t frame_length) = 0;
    virtual int resend() = 0;
    virtual int configure() = 0;
    virtual const MiLightRadioConfig& config() = 0;

};




#endif
