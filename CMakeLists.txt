# The following lines of boilerplate have to be in your project's
# CMakeLists in this exact order for cmake to work correctly
cmake_minimum_required(VERSION 3.22)

include($ENV{IDF_PATH}/tools/cmake/project.cmake)
# "Trim" the build. Include the minimal set of components, main, and anything it depends on.
idf_build_set_property(MINIMAL_BUILD ON)
# Enable TinyUSB CDC serial-state notification API (tud_cdc_n_notify_uart_state).
idf_build_set_property(COMPILE_DEFINITIONS "CFG_TUD_CDC_NOTIFY=1" APPEND)
project(esp32-cdc-loopback)
