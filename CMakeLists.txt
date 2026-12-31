cmake_minimum_required(VERSION 3.13)

set(PICO_BOARD pico2_w)

include(pico_sdk_import.cmake)

project(device C CXX ASM)
set(CMAKE_C_STANDARD 11)
set(CMAKE_CXX_STANDARD 17)

pico_sdk_init()

add_executable(device
    src/device.c
    # src/asm_routine.S
)

target_include_directories(device PRIVATE ${CMAKE_CURRENT_LIST_DIR}/lib)

target_link_libraries(device pico_stdlib pico_multicore pico_cyw43_arch_lwip_threadsafe_background hardware_pwm)

pico_enable_stdio_usb(device 1)
pico_enable_stdio_uart(device 0)

pico_add_extra_outputs(device)