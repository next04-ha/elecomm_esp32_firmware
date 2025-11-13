#pragma once
#include "lcd_tft.h"
#include <Arduino.h>
#include "lcd_common.h"

class LcdTftManagerTask {
public:
    void begin();
    void mostraMessaggioTemporaneo(const char* messaggio, unsigned long durataMs);
    void coloraSchermo(int colore, unsigned long durataMs);
    void mostraSchermataPrincipale();
};

// dichiarazione globale (così puoi usare lcdManager ovunque)
extern LcdTftManagerTask lcdTftManager;