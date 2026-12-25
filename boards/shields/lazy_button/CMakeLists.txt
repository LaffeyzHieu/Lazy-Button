# Custom LVGL status screen for Lazy Button.
if(CONFIG_ZMK_DISPLAY)
  zephyr_library()
  zephyr_library_sources(custom_status_screen.c)
  zephyr_library_include_directories(${ZEPHYR_LVGL_MODULE_DIR})
  zephyr_library_include_directories(${ZEPHYR_BASE}/lib/gui/lvgl/)
  zephyr_library_include_directories(${CMAKE_SOURCE_DIR}/include)
endif()
