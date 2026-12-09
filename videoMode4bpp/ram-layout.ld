/* The palette occupies SRAM's first aligned page; data/BSS follow it.
 * AVR's default script sets _end after .noinit, which is now below BSS.
 * Restore the real heap/stack boundary after that assignment. */
SECTIONS
{
  .kfu4_end (NOLOAD) :
  {
    _end = ABSOLUTE(MAX(__bss_end, __noinit_end));
    __heap_start = ABSOLUTE(_end);
  }
}
INSERT AFTER .noinit;
ASSERT(ADDR(.noinit) == 0x800100 && SIZEOF(.noinit) == 256,
       "Packed palette must occupy the first SRAM page")
ASSERT(ADDR(.data) == 0x800200, "Data must follow the packed palette")
ASSERT(vram == 0x800220 && ADDR(.bss) == 0x800220,
       "Packed VRAM must lead the aligned BSS")
ASSERT(__data_end <= 0x800220, "Initialized data must fit before VRAM")
ASSERT((ram_tiles & 31) == 0 && free_tile_index <= 0x801000,
       "RAM tiles must be aligned below the ROM pointer boundary")
ASSERT(DEFINED(spritePairs) ? (spritePairs & 15) == 0 : 1,
       "Sprite pair lookup requires 16-byte alignment")
ASSERT((spriteColors & 3) == 0,
       "Sprite color lookup requires four-byte alignment")
/* Tile55 spends32 bytes; sprite staging moves out of the gameplay stack. */
ASSERT(_end <= 0x800fc8, "Packed game requires at least312 bytes for stack")

ASSERT(__heap_start == _end, "Heap must follow static RAM")
