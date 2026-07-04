# XMC4500F100K1024 Relax Kit test.

LED + UART.

## dhrystone

120 MHz, Standard Lib

### Flash cached
ARMCLANG 6.24
#### With FPU
===================================================
-O1
2K performance run parameters for coremark.
CoreMark Size    : 666
Total ticks      : 40884
Total time (secs): 40.884000
Iterations/Sec   : 244.594462
Iterations       : 10000
Compiler version : GCCClang 20.0.0git
Compiler flags   : -xc -std=c11 --target=arm-arm-none-eabi -mcpu=cortex-m4 -mfpu=fpv4-sp-d16 -mfloat-abi=hard -c -fno-rtti -funsigned-char -fshort-enums -fshort-wchar
Memory location  : STACK
seedcrc          : 0xe9f5
[0]crclist       : 0xe714
[0]crcmatrix     : 0x1fd7
[0]crcstate      : 0x8e3a
[0]crcfinal      : 0x988c
Correct operation validated. See readme.txt for run and reporting rules.
CoreMark 1.0 : 244.594462 / GCCClang 20.0.0git -xc -std=c11 --target=arm-arm-none-eabi -mcpu=cortex-m4 -mfpu=fpv4-sp-d16 -mfloat-abi=hard -c -fno-rtti -funsigned-char -fshort-enums -fshort-wchar / STACK
===================================================
-Omax
2K performance run parameters for coremark.
CoreMark Size    : 666
Total ticks      : 24076
Total time (secs): 24.076000
Iterations/Sec   : 415.351387
Iterations       : 10000
Compiler version : GCCClang 20.0.0git
Compiler flags   : -xc -std=c11 --target=arm-arm-none-eabi -mcpu=cortex-m4 -mfpu=fpv4-sp-d16 -mfloat-abi=hard -c -fno-rtti -funsigned-char -fshort-enums -fshort-wchar
Memory location  : STACK
seedcrc          : 0xe9f5
[0]crclist       : 0xe714
[0]crcmatrix     : 0x1fd7
[0]crcstate      : 0x8e3a
[0]crcfinal      : 0x988c
Correct operation validated. See readme.txt for run and reporting rules.
CoreMark 1.0 : 415.351387 / GCCClang 20.0.0git -xc -std=c11 --target=arm-arm-none-eabi -mcpu=cortex-m4 -mfpu=fpv4-sp-d16 -mfloat-abi=hard -c -fno-rtti -funsigned-char -fshort-enums -fshort-wchar / STACK
===================================================


### Flash uncached
ARMCLANG 6.24
#### With FPU
===================================================
-O1
2K performance run parameters for coremark.
CoreMark Size    : 666
Total ticks      : 110020
Total time (secs): 110.020000
Iterations/Sec   : 90.892565
Iterations       : 10000
Compiler version : GCCClang 20.0.0git
Compiler flags   : -xc -std=c11 --target=arm-arm-none-eabi -mcpu=cortex-m4 -mfpu=fpv4-sp-d16 -mfloat-abi=hard -c -fno-rtti -funsigned-char -fshort-enums -fshort-wchar
Memory location  : STACK
seedcrc          : 0xe9f5
[0]crclist       : 0xe714
[0]crcmatrix     : 0x1fd7
[0]crcstate      : 0x8e3a
[0]crcfinal      : 0x988c
Correct operation validated. See readme.txt for run and reporting rules.
CoreMark 1.0 : 90.892565 / GCCClang 20.0.0git -xc -std=c11 --target=arm-arm-none-eabi -mcpu=cortex-m4 -mfpu=fpv4-sp-d16 -mfloat-abi=hard -c -fno-rtti -funsigned-char -fshort-enums -fshort-wchar / STACK
===================================================
-Omax
2K performance run parameters for coremark.
CoreMark Size    : 666
Total ticks      : 58260
Total time (secs): 58.260000
Iterations/Sec   : 171.644353
Iterations       : 10000
Compiler version : GCCClang 20.0.0git
Compiler flags   : -xc -std=c11 --target=arm-arm-none-eabi -mcpu=cortex-m4 -mfpu=fpv4-sp-d16 -mfloat-abi=hard -c -fno-rtti -funsigned-char -fshort-enums -fshort-wchar
Memory location  : STACK
seedcrc          : 0xe9f5
[0]crclist       : 0xe714
[0]crcmatrix     : 0x1fd7
[0]crcstate      : 0x8e3a
[0]crcfinal      : 0x988c
Correct operation validated. See readme.txt for run and reporting rules.
CoreMark 1.0 : 171.644353 / GCCClang 20.0.0git -xc -std=c11 --target=arm-arm-none-eabi -mcpu=cortex-m4 -mfpu=fpv4-sp-d16 -mfloat-abi=hard -c -fno-rtti -funsigned-char -fshort-enums -fshort-wchar / STACK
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
2K performance run parameters for coremark.
CoreMark Size    : 666
Total ticks      : 41633
Total time (secs): 41.633000
Iterations/Sec   : 240.194077
Iterations       : 10000
Compiler version : GCCClang 20.0.0git
Compiler flags   : -xc -std=c11 --target=arm-arm-none-eabi -mcpu=cortex-m4 -mfpu=fpv4-sp-d16 -mfloat-abi=hard -c -fno-rtti -funsigned-char -fshort-enums -fshort-wchar
Memory location  : STACK
seedcrc          : 0xe9f5
[0]crclist       : 0xe714
[0]crcmatrix     : 0x1fd7
[0]crcstate      : 0x8e3a
[0]crcfinal      : 0x988c
Correct operation validated. See readme.txt for run and reporting rules.
CoreMark 1.0 : 240.194077 / GCCClang 20.0.0git -xc -std=c11 --target=arm-arm-none-eabi -mcpu=cortex-m4 -mfpu=fpv4-sp-d16 -mfloat-abi=hard -c -fno-rtti -funsigned-char -fshort-enums -fshort-wchar / STACK
===================================================
-Omax
2K performance run parameters for coremark.
CoreMark Size    : 666
Total ticks      : 23699
Total time (secs): 23.699000
Iterations/Sec   : 421.958732
Iterations       : 10000
Compiler version : GCCClang 20.0.0git
Compiler flags   : -xc -std=c11 --target=arm-arm-none-eabi -mcpu=cortex-m4 -mfpu=fpv4-sp-d16 -mfloat-abi=hard -c -fno-rtti -funsigned-char -fshort-enums -fshort-wchar
Memory location  : STACK
seedcrc          : 0xe9f5
[0]crclist       : 0xe714
[0]crcmatrix     : 0x1fd7
[0]crcstate      : 0x8e3a
[0]crcfinal      : 0x988c
Correct operation validated. See readme.txt for run and reporting rules.
CoreMark 1.0 : 421.958732 / GCCClang 20.0.0git -xc -std=c11 --target=arm-arm-none-eabi -mcpu=cortex-m4 -mfpu=fpv4-sp-d16 -mfloat-abi=hard -c -fno-rtti -funsigned-char -fshort-enums -fshort-wchar / STACK
===================================================







