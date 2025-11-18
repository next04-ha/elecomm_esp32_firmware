#ifdef ENABLE_SCREEN_LCD_TFT

#include "screen_FSMessage.h"
#include "../lcd_tft.h"
#include "screen_manager.h"
#include "lcd_common.h"

FSMessageScreen::FSMessageScreen(TFT_eSPI &screen, EvseManager &evse, Scheduler &scheduler, ManualOverride &manual) :
    ScreenBase(screen, evse, scheduler, manual)
    {}

void FSMessageScreen::onEnter()
{
    _startTime = millis();
}

void FSMessageScreen::onExit()
{
    // nulla da fare qui
}

unsigned long FSMessageScreen::update()
{
    if (millis() - _startTime >= _duration)
    {
        int16_t x = 10;
        int16_t y = (_screen.height() / 2) - 20;
      _screen.fillScreen(TFT_OPENEVSE_BACK);
      _screen.drawCircle(0, 0, 100, TFT_ORANGE);
        
      _screen.setTextSize(3);
      _screen.setTextColor(TFT_WHITE, TFT_BLACK);
      _screen.setCursor(x, y);

      _screen.drawString("PROVA", x+10, y+10);
      _screen.drawChar('A', 100, 100);
      /*
      if (_msg){
        //_screen.print(_msg);
        _screen.drawCentreString(_msg, x, y);
      }
      else Serial.print("_msg è nullptr");
        */
    }
    return 1000;//probabilmente il tempo della schermata
}

#endif // ENABLE_SCREEN_LCD_TFT