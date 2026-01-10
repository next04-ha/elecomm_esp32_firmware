#ifdef ENABLE_SCREEN_LCD_TFT

#include "emonesp.h"
#include "screens/screen_FSMessage.h"
#include "lcd_common.h"

// To enable temporary forced minimum visibility of 1s for FSMessage, define FSMSG_FORCE_MIN_VISIBLE here or via build:
// #define FSMSG_FORCE_MIN_VISIBLE

unsigned long FSMessageScreen::update()
{
  Serial.printf("[FSMessageScreen::update]\t chiamata al tempo millis()=%lu, _timeout=%lu, _message=%s\n", millis(), _timeout, _message.c_str()); // debug

  if (!_active)
    return 0;

  // Draw only if needed
  static bool _needsRedraw = true;

  if (_needsRedraw) {
    //_screen.fillScreen(TFT_MAGENTA);
    _screen.fillSmoothRoundRect(MSG_AREA_X, MSG_AREA_Y, MSG_AREA_WIDTH, MSG_AREA_HEIGHT, 6, _bg_color);
  

    render_centered_text_box(_message.c_str(),
                             0,
                             FS_MESSAGE_Y,
                             MSG_AREA_WIDTH,
                             &FreeSans9pt7b,
                             TFT_BLACK,   //colore del testo
                             _bg_color,   //colore dello sfondo del testo
                             false,        //se avere lo sfondo del testo
                             _text_size,
>>>>>>> 7482e3801abbeb94b3a839bf80e90b8335f20f0b
                             _screen);
    _needsRedraw = false;
  }

  // Check timeout
  if (_timeout > 0 && millis() >= _timeout) {
    Serial.println("[FSMessageScreen::update] timeout scaduto");
    _active = false;
    _timeout = 0;
    _needsRedraw = true; // reset for next activation
  }

  return 100; // update interval
}

#endif // ENABLE_SCREEN_LCD_TFT