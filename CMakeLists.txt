
add_library(common_obj OBJECT  util.c util.h log.h log.c)
target_compile_options(common_obj PRIVATE -Wall -Wextra -pedantic)
target_include_directories(common_obj PUBLIC .)
include_directories(${CMAKE_SOURCE_DIR}/src)


add_library(radar_direct_obj OBJECT radar_direct.cpp radar.h
               bgt60_conf.c
                bgt60.c)

message(" checking taget platform : ${TARGET_PLATFORM} \n")

target_sources(radar_direct_obj PRIVATE bgt60_platform_rpi.c gpio.c gpio.h spi.c spi.h)
target_link_libraries(radar_direct_obj PUBLIC pthread)

