/* A baseline JPEG encoder (jpeg.c). */
#ifndef AC3_JPEG_H
#define AC3_JPEG_H
#include <stdint.h>

typedef struct Jpeg Jpeg;
Jpeg *jpeg_begin(int width, int height, int quality);                           /* quality 1..99; NULL: no memory */
void jpeg_rows(Jpeg *j, const uint8_t *rgb, int stride, int rows);              /* 16 rows, from the top; fewer only at the end */
uint8_t *jpeg_end(Jpeg *j, uint32_t *size);                                     /* the file (free() it), or NULL */
#endif
