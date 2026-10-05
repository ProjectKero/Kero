#ifndef _GAME_BITARRAY
#define _GAME_BITARRAY

/* Bit `i` of a byte array of flags (bit 0 is the low bit of the first byte). */
#define BIT_ARRAY_MASK(i) (1 << ((i) & 7))
#define BIT_ARRAY_TEST(bits, i) ((bits)[(i) >> 3] & BIT_ARRAY_MASK(i))
#define BIT_ARRAY_SET(bits, i) ((bits)[(i) >> 3] |= BIT_ARRAY_MASK(i))
#define BIT_ARRAY_CLEAR(bits, i) ((bits)[(i) >> 3] &= ~BIT_ARRAY_MASK(i))

#endif
