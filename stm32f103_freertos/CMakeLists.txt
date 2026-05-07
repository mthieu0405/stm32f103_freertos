cmake_minimum_required(VERSION 3.21)
project(stm32f103_freertos C ASM)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)

if(NOT CMAKE_BUILD_TYPE)
  set(CMAKE_BUILD_TYPE Debug)
endif()

set(FREERTOS_KERNEL_PATH "${CMAKE_SOURCE_DIR}/third_party/FreeRTOS-Kernel")
if(NOT EXISTS "${FREERTOS_KERNEL_PATH}/tasks.c")
  message(FATAL_ERROR "FreeRTOS-Kernel not found. Clone into third_party/FreeRTOS-Kernel.")
endif()

set(MCU_FLAGS "-mcpu=cortex-m3 -mthumb")
set(COMMON_FLAGS "${MCU_FLAGS} -ffunction-sections -fdata-sections -Wall -Wextra")

set(CMAKE_C_FLAGS "${CMAKE_C_FLAGS} ${COMMON_FLAGS}")
set(CMAKE_ASM_FLAGS "${CMAKE_ASM_FLAGS} ${MCU_FLAGS} -x assembler-with-cpp")
set(CMAKE_EXE_LINKER_FLAGS "${CMAKE_EXE_LINKER_FLAGS} ${MCU_FLAGS} -Wl,--gc-sections -T${CMAKE_SOURCE_DIR}/Linker/STM32F103C8TX_FLASH.ld")

add_executable(${PROJECT_NAME}.elf
  Core/Startup/startup_stm32f103c8tx.s
  Core/Src/main.c
  Core/Src/syscalls.c
  Core/Src/system_stm32f1xx.c
  Core/Src/stm32f1xx_it.c
  Board/Src/board.c
  App/Src/app_tasks.c
  ${FREERTOS_KERNEL_PATH}/list.c
  ${FREERTOS_KERNEL_PATH}/queue.c
  ${FREERTOS_KERNEL_PATH}/tasks.c
  ${FREERTOS_KERNEL_PATH}/timers.c
  ${FREERTOS_KERNEL_PATH}/event_groups.c
  ${FREERTOS_KERNEL_PATH}/portable/GCC/ARM_CM3/port.c
  ${FREERTOS_KERNEL_PATH}/portable/MemMang/heap_4.c
)

target_include_directories(${PROJECT_NAME}.elf PRIVATE
  Core/Inc
  Board/Inc
  App/Inc
  FreeRTOS/Config
  ${FREERTOS_KERNEL_PATH}/include
  ${FREERTOS_KERNEL_PATH}/portable/GCC/ARM_CM3
)

target_compile_definitions(${PROJECT_NAME}.elf PRIVATE
  STM32F103xB
)

add_custom_command(TARGET ${PROJECT_NAME}.elf POST_BUILD
  COMMAND ${CMAKE_OBJCOPY} -O binary ${PROJECT_NAME}.elf ${PROJECT_NAME}.bin
  COMMAND ${CMAKE_OBJCOPY} -O ihex ${PROJECT_NAME}.elf ${PROJECT_NAME}.hex
)
