#pragma once

#include "bmp.h"
#include "errors.h"

err_t filter_mono(Image *img);
err_t filter_negate(Image *img);
err_t filter_rgb(Image *img);
err_t filter_blur(Image *img, float coeff);
err_t filter_bounds(Image *img, char method);
