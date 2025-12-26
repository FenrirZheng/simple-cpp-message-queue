# CLAUDE.md

This file provides guidance to Claude Code (claude.ai/code) when working with code in this repository.

## Build Commands

```bash
cd ./app
# Configure and build (from project root)
cmake -B cmake-build-debug -DCMAKE_BUILD_TYPE=Debug
cmake --build cmake-build-debug

# Run the executable
./cmake-build-debug/untitled
```

## Project Overview

This is a C++20 CMake project. The main entry point is `main.cpp`.
