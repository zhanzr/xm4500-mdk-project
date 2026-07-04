# XMC4500F100K1024 Relax Kit test.

LED + UART.

## dhrystone

120 MHz, Standard Lib

### Flash cached
ARMCLANG 6.24
#### With FPU
===================================================
-O1
MicroSecond for one run through Dhrystone[4-6239]:       3.117
Dhrystones per Second:  320769.844
DMIPS/MHz:      1.521
===================================================
-Omax
MicroSecond for one run through Dhrystone[4-2522]:       1.259
Dhrystones per Second:  794281.188
DMIPS/MHz:      3.767
===================================================


### Flash uncached
ARMCLANG 6.24
#### With FPU
===================================================
-O1
MicroSecond for one run through Dhrystone[5-13537]:      6.766
Dhrystones per Second:  147797.812
DMIPS/MHz:      0.584
===================================================
-Ofast
MicroSecond for one run through Dhrystone[5-12384]:      6.189
Dhrystones per Second:  161563.938
DMIPS/MHz:      0.639
===================================================


### PSRAM
```C
__attribute__((section("RAM_CODE"))) 
void MyCriticalFunction(void) {
    // This code will execute from PSRAM
}


#pragma clang section text="RAM_CODE"

void FunctionOne(void) {
    // Executes from PSRAM
}

void FunctionTwo(void) {
    // Executes from PSRAM
}

#pragma clang section text="" // Reset back to default flash execution
```
#### Without FPU
===================================================
-O1
MicroSecond for one run through Dhrystone[4-6406]:       3.201
Dhrystones per Second:  312402.375
DMIPS/MHz:      1.482
===================================================
-Omax
MicroSecond for one run through Dhrystone[4-2655]:       1.325
Dhrystones per Second:  754432.312
DMIPS/MHz:      3.578
===================================================







