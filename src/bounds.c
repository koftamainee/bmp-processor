#include "bmp.h"
#include "errors.h"
#include "filters.h"
#include "logger.h"
#include <math.h>
#include <string.h>

err_t filter_bounds(Image *img, char method) {
  if (img == NULL || img->data == NULL) {
    log_error("Passed ptr is NULL");
    return DEREFERENCING_NULL_PTR;
  }

  int k = 0;
  int Gx[3][3] = {0};
  int Gy[3][3] = {0};

  switch (method) {
  case 'R':
    k = 1;
    Gx[0][0] = 1;
    Gx[1][1] = -1;
    Gy[0][1] = 1;
    Gy[1][0] = -1;
    break;
  case 'P':
    k = 1;
    int px[3][3] = {{-1, 0, 1}, {-1, 0, 1}, {-1, 0, 1}};
    int py[3][3] = {{-1, -1, -1}, {0, 0, 0}, {1, 1, 1}};
    memcpy(Gx, px, sizeof(px));
    memcpy(Gy, py, sizeof(py));
    break;
  case 'S':
    k = 1;
    int sx[3][3] = {{-1, 0, 1}, {-2, 0, 2}, {-1, 0, 1}};
    int sy[3][3] = {{-1, -2, -1}, {0, 0, 0}, {1, 2, 1}};
    memcpy(Gx, sx, sizeof(sx));
    memcpy(Gy, sy, sizeof(sy));
    break;
  default:
    log_error("Unknown bounds method '%c'", method);
    return INVALID_CLI_ARGUMENT;
  }

  Image out = {img->width, img->height, img->stride,
               malloc(img->stride * img->height)};
  if (out.data == NULL) {
    log_fatal("Failed to allocate memory");
    return MEMORY_ALLOCATION_ERROR;
  }

  err_t err = filter_mono(img);
  if (err) {
    return err;
  }

#pragma omp parallel for
  for (int y = 0; y < img->height; y++) {
    for (int x = 0; x < img->width; x++) {
      float gx_val = 0;
      float gy_val = 0;

      for (int j = -k; j <= k; j++) {
        for (int i = -k; i <= k; i++) {
          Pixel px = get_pixel(img, x + i, y + j);
          gx_val += px.r * Gx[j + k][i + k];
          gy_val += px.r * Gy[j + k][i + k];
        }
      }

      float mag = sqrtf(gx_val * gx_val + gy_val * gy_val);
      if (mag > 255) {
        mag = 255;
      }
      Pixel out_px = {mag, mag, mag};
      set_pixel(&out, x, y, out_px);
    }
  }

  free(img->data);
  img->data = out.data;
  out.data = NULL;

  return OK;
}
