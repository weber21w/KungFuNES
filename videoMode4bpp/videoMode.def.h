#pragma once
#include <videoMode3/videoMode3.def.h>
#undef VMODE_ASM_SOURCE
#define VMODE_ASM_SOURCE "../demos/KungFu/videoMode4bpp/core.s"
#undef VRAM_SIZE
#define VRAM_SIZE (VRAM_TILES_H*VRAM_TILES_V*2)
#define KFU_RAM_TILE_BYTES 32
