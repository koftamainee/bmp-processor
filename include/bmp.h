#pragma once

#include <stdint.h>
#include <stdlib.h>

#pragma pack(push, 1)

typedef struct {
  uint16_t bf_type;
  uint32_t bf_size;
  uint16_t bf_reserved1;
  uint16_t bf_reserved2;
  uint32_t bf_off_bits;
} BitmapFileHeader;

typedef struct {
  uint32_t bi_size;
  int32_t bi_width;
  int32_t bi_height;
  uint16_t bi_planes;
  uint16_t bi_bit_count;
  uint32_t bi_compression;
  uint32_t bi_size_image;
  int32_t bi_x_pels_per_meter;
  int32_t bi_y_pels_per_meter;
  uint32_t bi_clr_used;
  uint32_t bi_clr_important;
} BitmapInfoHeader;

#pragma pack(pop)

typedef struct {
  int width;
  int height;
  int stride;
  unsigned char *data;
} Image;

typedef struct {
  unsigned char b;
  unsigned char g;
  unsigned char r;
} Pixel;

int bmp_load(const char *filename, Image *out_img);

int bmp_save(const char *filename, const Image *img);

int bmp_calc_stride(int width, int bytes_per_pixel);

void image_free(Image *img);

// ---------------------------------------------------------------------------

static inline Pixel get_pixel(const Image *img, int x, int y) {
  Pixel p = {0, 0, 0};
  if (img == NULL) {
    return p;
  }
  if (x < 0 || x >= img->width || y < 0 || y >= img->height) {
    return p;
  }
  unsigned char *row = img->data + y * img->stride;
  Pixel *pix = (Pixel *)(row + x * 3);
  return *pix;
}

static inline void set_pixel(Image *img, int x, int y, Pixel px) {
  if (img == NULL) {
    return;
  }
  if (x < 0 || x >= img->width || y < 0 || y >= img->height) {
    return;
  }
  unsigned char *row = img->data + y * img->stride;
  Pixel *pix = (Pixel *)(row + x * 3);
  *pix = px;
}
