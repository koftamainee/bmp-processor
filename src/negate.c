#include "bmp.h"
#include "errors.h"
#include "filters.h"
#include "logger.h"

err_t filter_negate(Image *img) {
  if (img == NULL || img->data == NULL) {
    log_error("Passed ptr is NULL");
    return DEREFERENCING_NULL_PTR;
  }

#pragma omp parallel for
  for (int y = 0; y < img->height; y++) {
    for (int x = 0; x < img->width; x++) {
      Pixel px = get_pixel(img, x, y);
      px.r = 255 - px.r;
      px.g = 255 - px.g;
      px.b = 255 - px.b;
      set_pixel(img, x, y, px);
    }
  }
  return OK;
}
