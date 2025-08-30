#pragma once
#include <stdint.h>

enum class Btn : uint8_t { Up, Down, Left, Right, Center, Back, None };

struct InputSample {
    bool pressed;   // fronte di salita (nuova pressione)
    bool held;      // tenuto giù
    bool released;  // fronte di discesa
};

struct InputState {
    // stato per ogni bottone
    InputSample up, down, left, right, center, back;
};

void input_update(InputState &st, uint32_t ms_now);

enum JoyEvt { J_NONE, J_UP, J_DOWN, J_LEFT, J_RIGHT, J_BTN };

void setupJoystick();
JoyEvt readJoystickEvent();

void handleJoyEvent(JoyEvt e);

// (usate internamente ma le dichiaro se vuoi usarle altrove)
void moveCursor(int df, int dr);
void blinkIllegalSelection();
// Update non-bloccante del flash della selezione (da chiamare nel loop)
void updateSelectionPulse();
// Update non-bloccante per BTN lungo (annulla mossa quando lockato)
void updateMoveLongPress();

