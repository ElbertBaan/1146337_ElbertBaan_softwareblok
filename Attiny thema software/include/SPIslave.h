#include <stdint.h>

class SPIslaveClass {
    public:
    void begin(void (*function)());
    static void sleep();
    static uint8_t transfer(uint8_t data);
    void (*interruptFunction)();
};

extern SPIslaveClass SPIslave;