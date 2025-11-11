#include "bmp.h"
#include "errors.h"
#include "filters.h"
#include "logger.h"
#include <math.h>
#include <stdlib.h>

err_t filter_blur(Image *img, float coeff) {
  if (img == NULL || img->data == NULL) {
    log_error("Passed ptr is NULL");
    return DEREFERENCING_NULL_PTR;
  }

  if (coeff < 1.0f)
    coeff = 1.0f;
  int k = (int)ceil(3.0f * coeff);
  int kernel_size = 2 * k + 1;

  float *kernel = (float *)malloc(kernel_size * sizeof(float));
  if (!kernel) {
    log_fatal("Failed to allocate memory for Gaussian kernel");
    return MEMORY_ALLOCATION_ERROR;
  }

  float sum = 0.0f;
  for (int i = -k; i <= k; i++) {
    float value = expf(-(i * i) / (2.0f * coeff * coeff));
    kernel[i + k] = value;
    sum += value;
  }
  for (int i = 0; i < kernel_size; i++)
    kernel[i] /= sum;

  Image temp = {img->width, img->height, img->stride,
                malloc(img->stride * img->height)};
  if (!temp.data) {
    free(kernel);
    log_fatal("Failed to allocate memory for temporary blur buffer");
    return MEMORY_ALLOCATION_ERROR;
  }

#pragma omp parallel for
  for (int y = 0; y < img->height; y++) {
    for (int x = 0; x < img->width; x++) {
      float sum_r = 0, sum_g = 0, sum_b = 0;
      for (int i = -k; i <= k; i++) {
        Pixel px = get_pixel(img, x + i, y);
        float w = kernel[i + k];
        sum_r += px.r * w;
        sum_g += px.g * w;
        sum_b += px.b * w;
      }
      Pixel out_px = {.r = sum_r, .g = sum_g, .b = sum_b};
      set_pixel(&temp, x, y, out_px);
    }
  }

#pragma omp parallel for
  for (int y = 0; y < img->height; y++) {
    for (int x = 0; x < img->width; x++) {
      float sum_r = 0, sum_g = 0, sum_b = 0;
      for (int j = -k; j <= k; j++) {
        Pixel px = get_pixel(&temp, x, y + j);
        float w = kernel[j + k];
        sum_r += px.r * w;
        sum_g += px.g * w;
        sum_b += px.b * w;
      }
      Pixel out_px = {.r = sum_r, .g = sum_g, .b = sum_b};
      set_pixel(img, x, y, out_px);
    }
  }

  free(kernel);
  free(temp.data);
  return OK;
}
