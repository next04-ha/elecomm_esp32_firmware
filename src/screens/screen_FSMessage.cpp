#ifdef ENABLE_SCREEN_LCD_TFT

#include "emonesp.h"
#include "screens/screen_FSMessage.h"
#include "lcd_common.h"

unsigned long FSMessageScreen::update()
{
  if(!_active)
    return 0;

  // Clear the screen area for the message
  _screen.fillSmoothRoundRect(FS_MESSAGE_X, FS_MESSAGE_Y, FS_MESSAGE_WIDTH, FS_MESSAGE_HEIGHT, 10, TFT_OPENEVSE_BACK);

  // Render the message centered inside the box
  render_centered_text_box(_message.c_str(),
                           FS_MESSAGE_X,
                           FS_MESSAGE_Y + 10,
                           FS_MESSAGE_WIDTH,
                           &FreeSans9pt7b,
                           TFT_WHITE,
                           TFT_OPENEVSE_BACK,
                           true,
                           1,
                           _screen);

  // Controlla se è scaduto il timeout
  if(_timeout > 0 && millis() >= _timeout)
  {
    _active = false;
    _timeout = 0;
  }

  // Ritorna 100 ms come intervallo di update consigliato
  return 100;
}

#endif // ENABLE_SCREEN_LCD_TFT