#pragma once

inline constexpr int MEMORY_SIZE = 4096;
inline constexpr int PROGRAM_START = 0x200;

inline constexpr int DISPLAY_WIDTH = 64;
inline constexpr int DISPLAY_HEIGHT = 32;
inline constexpr int NUM_PIXELS = DISPLAY_WIDTH * DISPLAY_HEIGHT;

inline constexpr int DISPLAY_MULTIPLIER = 10;

inline constexpr int REAL_DISPLAY_WIDTH = DISPLAY_WIDTH * DISPLAY_MULTIPLIER;
inline constexpr int REAL_DISPLAY_HEIGHT = DISPLAY_HEIGHT * DISPLAY_MULTIPLIER;
inline constexpr int REAL_NUM_PIXELS = REAL_DISPLAY_WIDTH * REAL_DISPLAY_HEIGHT;

