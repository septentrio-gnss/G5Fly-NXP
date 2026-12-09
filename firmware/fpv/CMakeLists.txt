# Copyright (c) 2026 Septentrio N.V.
# SPDX-License-Identifier: Apache-2.0

cmake_minimum_required(VERSION 3.20.0)
find_package(Zephyr REQUIRED HINTS $ENV{ZEPHYR_BASE})
project(g5fly_fpv)

target_sources(app PRIVATE
	src/main.c
	src/dronecan.c
	lib/libcanard/canard.c
)

target_include_directories(app PRIVATE lib/libcanard)
