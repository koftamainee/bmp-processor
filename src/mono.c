#include "bmp.h"
#include "errors.h"
#include "filters.h"

#include "logger.h"

err_t filter_mono(Image *img) {
  if (img == NULL || img->data == NULL) {
    log_error("Passed ptr is NULL");
    return DEREFERENCING_NULL_PTR;
  }

#pragma omp parallel for
  for (int y = 0; y < img->height; y++) {
    for (int x = 0; x < img->width; x++) {
      Pixel px = get_pixel(img, x, y);
      unsigned char gray =
          (unsigned char)(0.299 * px.r + 0.587 * px.g + 0.113 * px.b);
      px.r = px.g = px.b = gray;
      set_pixel(img, x, y, px);
    }
  }
  return OK;
}
