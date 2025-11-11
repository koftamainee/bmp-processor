#include "bmp.h"
#include "errors.h"
#include "filters.h"
#include "logger.h"

err_t filter_rgb(Image *img) {
  if (img == NULL || img->data == NULL) {
    log_error("Passed ptr is NULL");
    return DEREFERENCING_NULL_PTR;
  }

#pragma omp parallel for
  for (int y = 0; y < img->height; y++) {
    for (int x = 0; x < img->width; x++) {
      Pixel px = get_pixel(img, x, y);

      unsigned char old_r = px.r;
      px.r = px.b;
      px.b = px.g;
      px.g = old_r;

      set_pixel(img, x, y, px);
    }
  }

  return OK;
}
