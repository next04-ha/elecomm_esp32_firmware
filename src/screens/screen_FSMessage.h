#ifndef __SCREEN_FSMESSAGE_H
#define __SCREEN_FSMESSAGE_H

#include "screen_base.h"
#include "screen_renderer.h"

#define FS_MESSAGE_X       TFT_SCREEN_WIDTH/2
#define FS_MESSAGE_Y       TFT_SCREEN_HEIGHT/2
#define FS_MESSAGE_WIDTH   (TFT_SCREEN_WIDTH - 40)
#define FS_MESSAGE_HEIGHT  80
#define FS_MESSAGE_TIMEOUT 3000  // tempo in ms prima di chiudere automaticamente

//COPIATI DA screen_charge.cpp . Il nome WHITE_AREA sostituito con MSG_AREA
#define BUTTON_BAR_X            0
#define BUTTON_BAR_Y            (TFT_SCREEN_HEIGHT - BUTTON_BAR_HEIGHT)
#define BUTTON_BAR_HEIGHT       55
#define BUTTON_BAR_WIDTH        TFT_SCREEN_WIDTH

#define DISPLAY_AREA_X          0
#define DISPLAY_AREA_Y          0
#define DISPLAY_AREA_WIDTH      TFT_SCREEN_WIDTH
#define DISPLAY_AREA_HEIGHT     (TFT_SCREEN_HEIGHT - BUTTON_BAR_HEIGHT)

#define MSG_AREA_BOARDER      8
#define MSG_AREA_X            MSG_AREA_BOARDER
#define MSG_AREA_Y            45
#define MSG_AREA_WIDTH        (DISPLAY_AREA_WIDTH - (2 * 8))
#define MSG_AREA_HEIGHT       (DISPLAY_AREA_HEIGHT - (MSG_AREA_Y + 20))
//FINE COPIATI DA screen_charge.cpp

class FSMessageScreen : public ScreenBase
{
public:
  FSMessageScreen(TFT_eSPI &screen, EvseManager &evse, Scheduler &scheduler, ManualOverride &manual) :
    ScreenBase(screen, evse, scheduler, manual),
    _timeout(FS_MESSAGE_TIMEOUT),
    _active(false) {}

  // Inizializza lo schermo
  void init() override {
    ScreenBase::init();
    //_active = false;
    //_timeout = FS_MESSAGE_TIMEOUT+1;

    /* //correzione dimensione testos
    if(_screen.drawString(_message, 0, 0) * _text_size > MSG_AREA_WIDTH){
      //il messaggio non entra in una riga
      Serial.println("il messaggio supera lo spazio disponibile");
      _text_size=1;
    }*/


    Serial.printf("[FSMessageScreen::init] _message='%s' _timeout=%lu _active=%d millis()=%lu\n",
                  _message.c_str(), _timeout, _active, millis());
  }

  // Mostra un messaggio con timeout opzionale
  void showMessage(const String &msg, unsigned long timeout = FS_MESSAGE_TIMEOUT,
                   uint32_t bg_color=TFT_OPENEVSE_BACK, uint8_t text_size=1) {
    _message = msg;
    _timeout = millis() + timeout;
    _bg_color = bg_color;
    _text_size = text_size;
    _active = true;
    Serial.printf("[FSMessageScreen::showMessage] _message='%s' _timeout=%lu _active=%d millis()=%lu\n",
                  _message.c_str(), _timeout, _active, millis());
  }

  // Aggiorna lo schermo, ritorna true se ancora attivo
  unsigned long update() override;

  // Controlla se il messaggio è ancora attivo
  bool isActive() const { return _active; }

private:
  String _message;
  unsigned long _timeout;
  bool _active;
  uint32_t _bg_color=TFT_OPENEVSE_BACK;
  uint8_t _text_size=1;
};

#endif // __SCREEN_FSMESSAGE_H