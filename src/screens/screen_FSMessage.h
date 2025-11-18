#ifndef __SCREEN_FSMESSAGE_H
#define __SCREEN_FSMESSAGE_H

#pragma once

#include "screen_base.h"
#include <Arduino.h>

class FSMessageScreen : public ScreenBase
{
public:
    FSMessageScreen(TFT_eSPI &screen, EvseManager &evse, Scheduler &scheduler, ManualOverride &manual);

    void onEnter();
    void onExit();
    unsigned long update() override;
    void setMessage(const String &msg, uint32_t duration) {
    _msg = msg;
    _duration = duration;
}

private:
    String _msg;
    uint32_t _duration;
    uint32_t _startTime;
};

#endif // __SCREEN_FSMESSAGE_H