#pragma once
#include "lcd_tft.h"
#include <Arduino.h>
#include "lcd_common.h"
#include "screens/screen_manager.h"     // Per SCREEN_FSMESSAGE e ScreenManager
#include "screens/screen_FSMessage.h"

#define ENABLE_DEBUG

class LcdTftManagerTask {
public:
    void begin();
    void coloraSchermo(int colore, unsigned long durataMs);
    void mostraSchermataPrincipale();
    // Mostra un messaggio full-screen utilizzando la schermata FSMessage
    void showFSMessage(const char* messaggio, unsigned long durataMs,
                   uint32_t _bg_color=TFT_OPENEVSE_BACK, uint8_t _text_size=1);

    // Funzione comoda per ottenere la schermata FSMessage
    FSMessageScreen* getFSMessageScreen() {
        if (!lcd.getScreenManager()) return nullptr;
        auto scr = lcd.getScreenManager()->getScreen(SCREEN_FSMESSAGE);
        DBUGF("LcdTftManagerTask::getFSMessageScreen - raw screen ptr=%p", scr);
        return static_cast<FSMessageScreen*>(scr);
    }
};

class ScreenManagerWrapper {
public:
    ScreenManagerWrapper(ScreenManager* sm) : _sm(sm) {}

    void showFSMessage(const String &msg, unsigned long timeout = FS_MESSAGE_TIMEOUT, 
                        uint32_t bg_color = TFT_OPENEVSE_BACK, uint8_t text_size = 1) 
    {
        Serial.print("[ScreenManagerWrapper::showFSMessage] chiamata\n");//////////
        DBUGF(" _sm=%p", _sm);
        if(!_sm) return;
        FSMessageScreen* fs = static_cast<FSMessageScreen*>(_sm->getScreen(SCREEN_FSMESSAGE));
        DBUGF(" FSMessageScreen ptr=%p", fs);
        Serial.printf("[ScreenManagerWrapper::showFSMessage] FSMessageScreen ptr=%p", fs);//////////
        DBUGF(" Message='%s' timeout=%lu", msg.c_str(), timeout);
        Serial.printf(" Message='%s' timeout=%lu\n", msg.c_str(), timeout);//////////
        if(fs) {
            fs->showMessage(msg, timeout, bg_color, text_size);
            _sm->setScreen(SCREEN_FSMESSAGE);
        }
    }
private:
    ScreenManager* _sm;
};

// dichiarazione globale (così puoi usare lcdManager ovunque)
extern LcdTftManagerTask lcdTftManager;