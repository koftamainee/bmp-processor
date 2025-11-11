#include "bmp.h"
#include "errors.h"
#include "logger.h"
#include <stdio.h>
#include <stdlib.h>

err_t bmp_load(const char *filename, Image *out_img) {
  if (filename == NULL || out_img == NULL) {
    log_error("Passed ptr is NULL");
    return DEREFERENCING_NULL_PTR;
  }

  FILE *fin = fopen(filename, "rb");
  if (fin == NULL) {
    log_error("Failed to open input bmp file");
    return OPENING_THE_FILE_ERROR;
  }

  BitmapFileHeader bmfh;
  BitmapInfoHeader bmih;
  err_t err = 0;

  if (fread(&bmfh, sizeof(bmfh), 1, fin) != 1) {
    fclose(fin);
    log_error("Failed to read bmp file header");
    return ERROR_READING_FROM_FILE;
  }

  if (fread(&bmih, sizeof(bmih), 1, fin) != 1) {
    fclose(fin);
    log_error("Failed to read bmp file content");
    return ERROR_READING_FROM_FILE;
  }

  if (bmfh.bf_type != 0x4D42) {
    fclose(fin);
    log_error("%s is not a bmp file", filename);
    return INVALID_FILE;
  }

  if (bmih.bi_bit_count != 24) {
    fclose(fin);
    log_error("%s file is not 24-bit", filename);
    return INVALID_FILE;
  }

  out_img->width = bmih.bi_width;
  out_img->height = bmih.bi_height;

  int bpp = 3; // bc 24 bits
  out_img->stride = bmp_calc_stride(out_img->width, bpp);

  size_t total = (size_t)out_img->stride * out_img->height;
  out_img->data = (unsigned char *)malloc(total);
  if (out_img->data == NULL) {
    fclose(fin);
    log_fatal("failed to allocate memory");
    return MEMORY_ALLOCATION_ERROR;
  }

  if (fseek(fin, bmfh.bf_off_bits, SEEK_SET) != 0) {
    free(out_img->data);
    fclose(fin);
    log_error("Failed to seek to pixel array");
    return ERROR_READING_FROM_FILE;
  }

  if (fread(out_img->data, 1, total, fin) != total) {
    free(out_img->data);
    fclose(fin);
    log_error("Failed to read bmp pixel data");
    return ERROR_READING_FROM_FILE;
  }

  fclose(fin);
  return OK;
}

int bmp_save(const char *filename, const Image *img) {
  if (filename == NULL || img == NULL) {
    log_error("Passed ptr is NULL");
    return DEREFERENCING_NULL_PTR;
  }
  FILE *fout = fopen(filename, "wb");
  if (fout == NULL) {
    log_error("Failed to open output file");
    return OPENING_THE_FILE_ERROR;
  }

  BitmapFileHeader bmfh = {0};
  BitmapInfoHeader bmih = {0};

  bmfh.bf_type = 0x4D42;
  bmfh.bf_off_bits = sizeof(BitmapFileHeader) + sizeof(BitmapInfoHeader);
  bmfh.bf_size = bmfh.bf_off_bits + (uint32_t)(img->stride * img->height);

  bmih.bi_size = sizeof(BitmapInfoHeader);
  bmih.bi_width = img->width;
  bmih.bi_height = img->height;
  bmih.bi_planes = 1;
  bmih.bi_bit_count = 24;
  bmih.bi_compression = 0;
  bmih.bi_size_image = img->stride * img->height;

  if (fwrite(&bmfh, sizeof(bmfh), 1, fout) != 1) {
    fclose(fout);
    log_error("Failed to write bmp file header");
    return ERROR_WRITING_TO_FILE;
  }

  if (fwrite(&bmih, sizeof(bmih), 1, fout) != 1) {
    fclose(fout);
    log_error("Failed to write bmp info header");
    return ERROR_WRITING_TO_FILE;
  }

  size_t total = (size_t)img->stride * img->height;

  if (fwrite(img->data, 1, total, fout) != total) {
    fclose(fout);
    log_error("Failed to write bmp pixel data");
    return ERROR_WRITING_TO_FILE;
  }

  fclose(fout);
  return OK;
}

int bmp_calc_stride(int width, int bytes_per_pixel) {
  int raw = width * bytes_per_pixel;

  int pad = (4 - (raw % 4)) % 4;
  return raw + pad;
}

void image_free(Image *img) {
  if (!img)
    return;
  free(img->data);
  img->data = NULL;
}
