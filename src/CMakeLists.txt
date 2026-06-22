# This file is meant for use with ESP-IDF or PlatformIO.
# Compilation for other platforms must be done manually.

FILE(GLOB app_sources ${CMAKE_SOURCE_DIR}/src/*.c)

idf_component_register(SRCS ${app_sources}
  PRIV_REQUIRES esp_wifi nvs_flash esp_timer
  INCLUDE_DIRS ".")

# bareiron's C predates -Werror, which IDF enables by default (e.g. intentional
# switch fall-through in crafting.c). Relax it for these sources only.
target_compile_options(${COMPONENT_LIB} PRIVATE -Wno-error)
