#ifndef __SCREEN_FSMESSAGE_H
#define __SCREEN_FSMESSAGE_H

#include "screen_base.h"
#include "screen_renderer.h"

#define FS_MESSAGE_X       20
#define FS_MESSAGE_Y       100
#define FS_MESSAGE_WIDTH   (TFT_SCREEN_WIDTH - 40)
#define FS_MESSAGE_HEIGHT  80
#define FS_MESSAGE_TIMEOUT 3000  // tempo in ms prima di chiudere automaticamente

class FSMessageScreen : public ScreenBase
{
public:
  FSMessageScreen(TFT_eSPI &screen, EvseManager &evse, Scheduler &scheduler, ManualOverride &manual) :
    ScreenBase(screen, evse, scheduler, manual),
    _timeout(0),
    _active(false) {}

  // Inizializza lo schermo
  void init() override {
    ScreenBase::init();
    _active = false;
    _timeout = 0;
  }

  // Mostra un messaggio con timeout opzionale
  void showMessage(const String &msg, unsigned long timeout = FS_MESSAGE_TIMEOUT) {
    _message = msg;
    _timeout = millis() + timeout;
    _active = true;
  }

  // Aggiorna lo schermo, ritorna true se ancora attivo
  unsigned long update() override;

  // Controlla se il messaggio è ancora attivo
  bool isActive() const { return _active; }

private:
  String _message;
  unsigned long _timeout;
  bool _active;
};

#endif // __SCREEN_FSMESSAGE_H