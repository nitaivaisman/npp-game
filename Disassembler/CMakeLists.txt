cmake_minimum_required(VERSION 4.2.2)
project(Disassembler LANGUAGES CXX)

add_executable(Disassembler
		main.cpp
		Disassembler.cpp
		Disassembler.h
		Opcodes.h
)


