cmake_minimum_required(VERSION 3.10)
project(yocto-lcd C)

add_executable(yocto-lcd yocto-lcd.c)
install(TARGETS yocto-lcd DESTINATION bin)
