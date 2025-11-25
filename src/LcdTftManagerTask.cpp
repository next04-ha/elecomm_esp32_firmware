#include "LcdTftManagerTask.h"
#include <string.h>
#include "input.h"

// Oggetto globale (se vuoi richiamarlo da altre parti come lcdTftManager.mostraMessaggioTemporaneo())
LcdTftManagerTask lcdTftManager;

void LcdTftManagerTask::begin() {
    lcd.begin(evse, scheduler, manual);
    DBUGF("After lcd.begin: %d", ESPAL.getFreeHeap());
}

void LcdTftManagerTask::coloraSchermo(int colore, unsigned long durataMs) {
    lcd.fill_screen(colore);

    delay(durataMs);

    // Torna alla schermata precedente
    lcd.fill_screen(TFT_BGR);
    begin();
}

void LcdTftManagerTask::mostraSchermataPrincipale() {
    begin();
}



void LcdTftManagerTask::showFSMessage(const char* messaggio, unsigned long durataMs,
                   uint32_t bg_color, uint8_t text_size)
{
    Serial.println("[LcdTftManagerTask::showFSMessage] chiamata"); // debug
    
    /*
    if(lcd.getScreenManager()->getCurrentScreen() && 
        lcd.getScreenManager()->getCurrentScreen() == SCREEN_FSMESSAGE){
        return;
        //se sono già nella schermata non devo essere chiamato
    }*/

    if(!lcd.getScreenManager()) return;
    Serial.println("[LcdTftManagerTask::showFSMessage] superato controllo su _screenManager"); // debug

    // Usa la wrapper per esporre il metodo showFSMessage
    ScreenManagerWrapper wrapper(lcd.getScreenManager());
    wrapper.showFSMessage(String(messaggio), durataMs, bg_color, text_size);
}