#ifndef __SCREEN_FACTORY_H
#define __SCREEN_FACTORY_H

#include "screen_manager.h"
#include "screen_base.h"
#include "screen_boot.h"
#include "screen_charge.h"
#include "screen_lock.h"
#include "screen_FSMessage.h"

class ScreenFactory {
public:
  static ScreenBase* createScreen(ScreenType screenType, TFT_eSPI &screen, EvseManager *evse,
                                  Scheduler *scheduler, ManualOverride *manual) {
    switch (screenType) {
      case SCREEN_BOOT:
        return new BootScreen(screen, evse, scheduler, manual);
      case SCREEN_CHARGE:
        return new ChargeScreen(screen, evse, scheduler, manual);
      case SCREEN_LOCK:
        return new LockScreen(screen, evse, scheduler, manual);
      // Add additional screen types here
      case SCREEN_FSMESSAGE:
        return new FSMessageScreen(screen, evse, scheduler, manual);
      default:
        return nullptr;
    }
  }
};

#endif // __SCREEN_FACTORY_H
