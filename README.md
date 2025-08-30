# MicroChess

Un gioco di scacchi completo per microcontrollore ESP32-C3 con display TFT ST7789 240x240 e controlli joystick.

## Caratteristiche

- **Piattaforma**: ESP32-C3 + display ST7789 240x240px
- **Controlli**: Joystick analogico 5-direzioni (su/giù/sinistra/destra/pulsante)
- **Grafica**: Sprite RGB565 ad alta risoluzione con trasparenza colorkey
- **Gameplay**: Scacchi completi con validazione mosse, selezione pezzi, indicatori di turno

## Componenti Hardware

- ESP32-C3 DevKit
- Display ST7789 240x240 (SPI)
- Joystick analogico 5-vie
- Collegamenti definiti in `src/config.h`

## Struttura Codice

- `src/src.ino` - Entry point Arduino con setup() e loop()
- `src/board.cpp/h` - Logica di gioco e stato scacchiera
- `src/render.cpp/h` - Driver display e rendering sprite
- `src/input.cpp/h` - Gestione joystick e input utente
- `src/ui.cpp/h` - Interfaccia utente e pannelli informativi
- `src/*.h` - Sprite auto-generati da PNG (formato RGB565)

## Build & Upload

1. Apri `src/src.ino` in Arduino IDE
2. Configura board ESP32-C3
3. Installa librerie Arduino_GFX
4. Compila e carica il firmware
5. Monitor seriale a 115200 baud per debug

