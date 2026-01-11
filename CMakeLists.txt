cmake_minimum_required(VERSION 3.16)
# 设置为交叉编译
set(CMAKE_SYSTEM_NAME Generic)
set(CMAKE_SYSTEM_PROCESSOR ARM)

# 禁止测试编译器（交叉编译场景必须开启）
set(CMAKE_TRY_COMPILE_TARGET_TYPE STATIC_LIBRARY)

# -------------------------- 工具链路径配置（关键修改） --------------------------
set(ARM_GCC_ROOT "D:/ARM_GCC/arm-gnu-toolchain-14.3.rel1-mingw-w64-i686-arm-none-eabi/bin")
set(TOOLCHAIN_PREFIX ${ARM_GCC_ROOT}/arm-none-eabi-)
set(CMAKE_C_COMPILER ${TOOLCHAIN_PREFIX}gcc.exe)
set(CMAKE_CXX_COMPILER ${TOOLCHAIN_PREFIX}g++.exe)
set(CMAKE_ASM_COMPILER ${TOOLCHAIN_PREFIX}gcc.exe)
set(CMAKE_OBJCOPY ${TOOLCHAIN_PREFIX}objcopy.exe)
set(CMAKE_OBJDUMP ${TOOLCHAIN_PREFIX}objdump.exe)
set(CMAKE_SIZE ${TOOLCHAIN_PREFIX}size.exe)
# 强制信任编译器（避免检测失败）
set(CMAKE_C_COMPILER_WORKS 1)
set(CMAKE_CXX_COMPILER_WORKS 1)
set(CMAKE_ASM_COMPILER_WORKS 1)
# --------------------------------------------------------------------------------

project(DEMO C CXX ASM)
## 强制设置可执行文件后缀为 .elf
set(CMAKE_EXECUTABLE_SUFFIX ".elf")
# 移除 Windows 特定链接选项（解决之前的链接错误）
set(CMAKE_SHARED_LIBRARY_LINK_C_FLAGS "")
set(CMAKE_SHARED_LIBRARY_LINK_CXX_FLAGS "")
set(CMAKE_EXE_LINKER_FLAGS_INIT "-nostdlib")

# 芯片配置 - STM32F103C8T6
set(MCU_TYPE STM32F103xB)
set(CPU cortex-m3)
set(FPU soft)

# 编译选项（后续内容不变，保持你原有的配置）
set(CMAKE_C_STANDARD 99)
set(CMAKE_CXX_STANDARD 14)

add_compile_options(
    -mcpu=${CPU}
    -mthumb
    -mfloat-abi=soft
    -ffunction-sections
    -fdata-sections
    -fstack-usage
    -Wall
    -Wextra
    -Wpedantic
    -g3
    -Og
    -D${MCU_TYPE}
    -DUSE_HAL_DRIVER
    -DUSE_FULL_ASSERT
)

# 后续的链接标志、包含目录、源文件配置等保持不变...
add_link_options(
    -mcpu=${CPU}
    -mthumb
    -mfloat-abi=soft
    -specs=nosys.specs
    -specs=nano.specs
    -Wl,--gc-sections
    -Wl,--print-memory-usage
    -Wl,-Map=${PROJECT_BINARY_DIR}/${PROJECT_NAME}.map
    -T${CMAKE_SOURCE_DIR}/STM32F103XX_FLASH.ld
)

include_directories(
    Core/Inc
    Drivers/STM32F1xx_HAL_Driver/Inc
    Drivers/STM32F1xx_HAL_Driver/Inc/Legacy
    Drivers/CMSIS/Device/ST/STM32F1xx/Include
    Drivers/CMSIS/Include
    HardWare/inc
)

set(STARTUP_ASM_SOURCES startup_stm32f103xb.s)
set(CORE_SOURCES
    Core/Src/main.c
    Core/Src/gpio.c
    Core/Src/sys.c
    Core/Src/delay.c
    Core/Src/tim.c
    Core/Src/usart.c
    Core/Src/Communication.c
    Core/Src/stm32f1xx_it.c
    Core/Src/stm32f1xx_hal_msp.c
    Core/Src/system_stm32f1xx.c

    HardWare/src/sound_detection.c
    HardWare/src/vibration.c
    HardWare/src/PIR_detection.c
    HardWare/src/flame_detection.c
    HardWare/src/OLED.c
    HardWare/src/DHT11.c
    HardWare/src/Control.c
)
file(GLOB_RECURSE HAL_SOURCES "Drivers/STM32F1xx_HAL_Driver/Src/*.c")

add_executable(${PROJECT_NAME}
    ${STARTUP_ASM_SOURCES}
    ${CORE_SOURCES}
    ${HAL_SOURCES}
)

set_source_files_properties(${STARTUP_ASM_SOURCES} PROPERTIES
    COMPILE_FLAGS "-x assembler-with-cpp"
)

set(HEX_FILE ${PROJECT_BINARY_DIR}/${PROJECT_NAME}.hex)
set(BIN_FILE ${PROJECT_BINARY_DIR}/${PROJECT_NAME}.bin)
add_custom_command(TARGET ${PROJECT_NAME} POST_BUILD
    COMMAND ${CMAKE_OBJCOPY} -O ihex $<TARGET_FILE:${PROJECT_NAME}> ${HEX_FILE}
    COMMAND ${CMAKE_OBJCOPY} -O binary -S $<TARGET_FILE:${PROJECT_NAME}> ${BIN_FILE}
    COMMENT "Generating HEX and BIN files"
)

add_custom_command(TARGET ${PROJECT_NAME} POST_BUILD
    COMMAND ${CMAKE_SIZE} $<TARGET_FILE:${PROJECT_NAME}>
    COMMENT "=== Firmware Size Information ==="
)

add_custom_target(clean_all
    COMMAND ${CMAKE_COMMAND} -E remove_directory ${PROJECT_BINARY_DIR}
    COMMENT "Cleaning all build files"
)