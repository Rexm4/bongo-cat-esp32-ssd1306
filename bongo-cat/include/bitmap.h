#ifndef BITMAP_H__
#define BITMAP_H__

#include <stdint.h>

#define BITMAP_WIDTH  128
#define BITMAP_HEIGHT 64
#define BITMAP_SIZE   (BITMAP_WIDTH * BITMAP_HEIGHT / 8)

extern const uint8_t bongo_cat_rest[BITMAP_SIZE];

extern const uint8_t bongo_cat_right[BITMAP_SIZE];

extern const uint8_t bongo_cat_left[BITMAP_SIZE];

extern const uint8_t bongo_cat_both[BITMAP_SIZE];

#endif  // BITMAP_H__