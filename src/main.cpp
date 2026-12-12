
#include <Arduino.h>
#include "lcd128_32_io.h"

lcd display(21, 22);

void setup() {
    display.Init();
    display.Clear();

    display.Cursor(0, 2);
    display.Display("TINAJER");

    display.Cursor(1, 2);
    display.Display("PIDARAS");
}

void loop() {

}
