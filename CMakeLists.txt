cmake_minimum_required(VERSION 3.20)

# Project configuration
project(avr_blink LANGUAGES C)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# Target MCU configuration for ATmega328P (Arduino Uno/Nano)
set(MCU atmega328p)
set(F_CPU 16000000UL)  # 16 MHz clock
set(BAUD 9600)

# AVR toolchain paths (adjust if needed)
set(CMAKE_SYSTEM_NAME Generic)
set(CMAKE_C_COMPILER avr-gcc)
set(CMAKE_CXX_COMPILER avr-g++)
set(CMAKE_ASM_COMPILER avr-gcc)
set(CMAKE_OBJCOPY avr-objcopy)
set(CMAKE_OBJDUMP avr-objdump)
set(CMAKE_SIZE avr-size)

# Compiler flags for AVR
set(CMAKE_C_FLAGS "-mmcu=${MCU} -DF_CPU=${F_CPU} -DBAUD=${BAUD} -Os -Wall -Wextra -Werror -std=c11")
set(CMAKE_C_FLAGS "${CMAKE_C_FLAGS} -funsigned-char -funsigned-bitfields -fpack-struct -fshort-enums")
set(CMAKE_C_FLAGS "${CMAKE_C_FLAGS} -ffunction-sections -fdata-sections")

set(AVR_INCLUDE_PATH /usr/avr/include)
if(EXISTS ${AVR_INCLUDE_PATH})
    include_directories(${AVR_INCLUDE_PATH})
    message(STATUS "Added AVR include path: ${AVR_INCLUDE_PATH}")
else()
    message(WARNING "AVR include path not found: ${AVR_INCLUDE_PATH}")
endif()

# Linker flags to allow for printf
set(CMAKE_EXE_LINKER_FLAGS "-mmcu=${MCU} -Wl,--gc-sections -Wl,-u,vfprintf -lprintf_flt -lm -Wl,-Map=${PROJECT_NAME}.map")

# Disable standard executables (we're building firmware)
set(CMAKE_EXECUTABLE_SUFFIX ".elf")

# Source files
set(SOURCES
    adc.c
    hcsr04.c
    serial.c
    main.c
)

# Create the ELF executable
add_executable(${PROJECT_NAME} ${SOURCES})

# Generate HEX file for flashing
add_custom_command(
    TARGET ${PROJECT_NAME} POST_BUILD
    COMMAND ${CMAKE_OBJCOPY} -O ihex -R .eeprom ${PROJECT_NAME}.elf ${PROJECT_NAME}.hex
    COMMENT "Generating HEX file"
)

# Generate EEPROM file (if needed)
add_custom_command(
    TARGET ${PROJECT_NAME} POST_BUILD
    COMMAND ${CMAKE_OBJCOPY} -j .eeprom --set-section-flags=.eeprom="alloc,load" 
            --change-section-lma .eeprom=0 -O ihex ${PROJECT_NAME}.elf ${PROJECT_NAME}.eep
    COMMENT "Generating EEPROM file"
)

# Display size information
add_custom_command(
    TARGET ${PROJECT_NAME} POST_BUILD
    COMMAND ${CMAKE_SIZE} --format=avr --mcu=${MCU} ${PROJECT_NAME}.elf
    COMMENT "Size information:"
)

# Flash target using avrdude
# Usage: cmake --build build --target flash
# Adjust programmer and port as needed:
#   - Arduino Uno: programmer=arduino, port=/dev/ttyACM0 (Linux) or COM3 (Windows)
#   - Arduino Nano: programmer=arduino, port=/dev/ttyUSB0 (Linux) or COM3 (Windows)
#   - USBasp: programmer=usbasp, port=usb
set(AVRDUDE_PROGRAMMER arduino CACHE STRING "AVR programmer type")
set(AVRDUDE_PORT /dev/ttyACM0 CACHE STRING "AVR programmer port")
set(AVRDUDE_BAUD 115200 CACHE STRING "AVR programmer baud rate")

add_custom_target(flash
    COMMAND avrdude -c ${AVRDUDE_PROGRAMMER} -p ${MCU} -P ${AVRDUDE_PORT} -b ${AVRDUDE_BAUD} 
            -U flash:w:${PROJECT_NAME}.hex:i
    DEPENDS ${PROJECT_NAME}.elf
    COMMENT "Flashing ${PROJECT_NAME}.hex to ${MCU} via ${AVRDUDE_PROGRAMMER}"
)

# Fuse configuration targets (use with caution!)
# Default fuses for ATmega328P on Arduino Uno:
#   Low: 0xFF (16MHz external crystal)
#   High: 0xDE (bootloader enabled, 512 bytes)
#   Extended: 0xFD (BOD 2.7V)
add_custom_target(fuses
    COMMAND avrdude -c ${AVRDUDE_PROGRAMMER} -p ${MCU} -P ${AVRDUDE_PORT} -b ${AVRDUDE_BAUD}
            -U lfuse:w:0xFF:m -U hfuse:w:0xDE:m -U efuse:w:0xFD:m
    COMMENT "WARNING: Writing fuses - ensure values are correct for your hardware!"
)

# Clean target enhancement
set_property(DIRECTORY APPEND PROPERTY ADDITIONAL_MAKE_CLEAN_FILES
    "${PROJECT_NAME}.hex"
    "${PROJECT_NAME}.eep"
    "${PROJECT_NAME}.map"
)
