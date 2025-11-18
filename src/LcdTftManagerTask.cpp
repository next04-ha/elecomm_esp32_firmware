#include "LcdTftManagerTask.h"
#include <string.h>
#include "input.h"

// Oggetto globale (se vuoi richiamarlo da altre parti come lcdTftManager.mostraMessaggioTemporaneo())
LcdTftManagerTask lcdTftManager;

void LcdTftManagerTask::begin() {
    lcd.begin(evse, scheduler, manual);
    DBUGF("After lcd.begin: %d", ESPAL.getFreeHeap());
}

void LcdTftManagerTask::mostraMessaggioTemporaneo(const char* messaggio, unsigned long durataMs) {
    //lcd.fill_screen(TFT_BLUE);
    

    // Calcola centro dello schermo
#if defined(TFT_WIDTH) && defined(TFT_HEIGHT)
    int screen_w = TFT_WIDTH;
    int screen_h = TFT_HEIGHT;
#elif defined(LCD_WIDTH) && defined(LCD_HEIGHT)
    int screen_w = LCD_WIDTH;
    int screen_h = LCD_HEIGHT;
#else
    int screen_w = 240; // fallback
    int screen_h = 320;
#endif

    const int FONT_W = 6;
    const int FONT_H = 16;
    int x = screen_w / 2 - (strlen(messaggio) * FONT_W) / 2;
    int y = screen_h / 2 - (FONT_H / 2);

    lcd.display(messaggio, x, y, durataMs, LCD_DISPLAY_NOW);

    delay(durataMs);

    // Torna alla schermata precedente
    lcd.fill_screen(TFT_WHITE);
    mostraSchermataPrincipale();
}

void LcdTftManagerTask::coloraSchermo(int colore, unsigned long durataMs) {
    lcd.fill_screen(colore);

    delay(durataMs);

    // Torna alla schermata precedente
    /*
    lcd.fill_screen(TFT_BGR);
    begin();*/
}

void LcdTftManagerTask::mostraSchermataPrincipale() {
    lcd.getScreenManager()->setScreen(SCREEN_CHARGE);
}


/*
void LcdTftManagerTask::showFSMessage(const char* messaggio, unsigned long durataMs)
{
    Serial.println("dentro LcdTftManagerTask::showFSMessage"); // debug

    if(!lcd.getScreenManager()) return;
    Serial.println("superato controllo su _screenManager"); // debug

    // Usa la wrapper per esporre il metodo showFSMessage
    ScreenManagerWrapper wrapper(lcd.getScreenManager());
    wrapper.showFSMessage(String(messaggio), durataMs);
}*/