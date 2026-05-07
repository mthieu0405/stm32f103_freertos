# STM32F103C8T6 FreeRTOS Project

FreeRTOS template project for STM32F103C8T6 (Blue Pill), structured by:
- `Core`: startup, vector table, low-level chip init, interrupt handlers.
- `FreeRTOS/Config`: project-specific `FreeRTOSConfig.h`.
- `Board`: board support (clock helper, LED, UART debug).
- `App`: user tasks and RTOS object creation.
- `Linker`: linker script for STM32F103C8T6 flash/ram layout.

## 1) Fetch dependencies

This project expects FreeRTOS-Kernel source code from:
https://github.com/FreeRTOS/FreeRTOS-Kernel/tree/main

Clone into `third_party/FreeRTOS-Kernel`:

```powershell
cd stm32f103_freertos
git clone https://github.com/FreeRTOS/FreeRTOS-Kernel.git third_party/FreeRTOS-Kernel
```

## 2) Build with CMake + arm-none-eabi-gcc

```powershell
cmake -S . -B build -G "Ninja" -DCMAKE_TOOLCHAIN_FILE=cmake/toolchain-arm-none-eabi.cmake
cmake --build build
```

Output ELF: `build/stm32f103_freertos.elf`

## 3) Build + flash in one command (Windows PowerShell)

```powershell
cd stm32f103_freertos
.\flash.ps1
```

Useful options:

```powershell
# Build only (skip flashing)
.\flash.ps1 -NoFlash

# Custom OpenOCD path
.\flash.ps1 -OpenOcdPath "C:\path\to\openocd.exe"
```

## 4) Flash (manual example)

```powershell
st-flash write build/stm32f103_freertos.bin 0x8000000
```

Or OpenOCD:

```powershell
openocd -f interface/stlink.cfg -f target/stm32f1x.cfg -c "program build/stm32f103_freertos.elf verify reset exit"
```

## 5) Included RTOS demos

- LED task (`PC13`) toggles every 500 ms.
- UART task prints heartbeat text periodically.
- Queue demo: producer sends counters, consumer logs them.

## 6) Notes

- MCU: Cortex-M3, no FPU.
- Clock target: 72MHz from HSE 8MHz + PLL x9.
- SysTick used as FreeRTOS tick (`1000 Hz`).
