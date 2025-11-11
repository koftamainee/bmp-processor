#include "bmp.h"
#include "errors.h"
#include "filters.h"
#include "logger.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

typedef struct {
  char flag[16];
  char arg[16];
} Operation;

static void random_name(char *buf, size_t sz) {
  static const char chars[] =
      "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789";
  for (int i = 0; i < 10; i++)
    buf[i] = chars[rand() % (sizeof(chars) - 1)];
  buf[10] = '\0';
  strcat(buf, ".bmp");
}

static err_t apply_operation(Image *img, const char *flag, const char *arg) {
  if (strcmp(flag, "-mono") == 0)
    return filter_mono(img);
  if (strcmp(flag, "-negate") == 0)
    return filter_negate(img);
  if (strcmp(flag, "-rgb") == 0)
    return filter_rgb(img);
  if (strcmp(flag, "-blur") == 0) {
    if (!arg)
      return INVALID_CLI_ARGUMENT;
    return filter_blur(img, atof(arg));
  }
  if (strcmp(flag, "-bounds") == 0) {
    if (!arg)
      return INVALID_CLI_ARGUMENT;
    return filter_bounds(img, arg[0]);
  }
  return INVALID_CLI_ARGUMENT;
}

static err_t process(Image *src, const char *flag, const char *arg,
                     const char *base_name) {
  Image copy = {
      .width = src->width, .height = src->height, .stride = src->stride};
  copy.data = malloc(copy.stride * copy.height);
  if (!copy.data)
    return MEMORY_ALLOCATION_ERROR;
  memcpy(copy.data, src->data, copy.stride * copy.height);

  err_t err = apply_operation(&copy, flag, arg);
  if (err) {
    log_error("Failed to apply %s: %d", flag, err);
    free(copy.data);
    return err;
  }

  char tmp[32], out_file[512];
  random_name(tmp, sizeof(tmp));
  snprintf(out_file, sizeof(out_file), "%s-%s", base_name, tmp);

  err = bmp_save(out_file, &copy);
  if (!err)
    log_info("Saved '%s'", out_file);
  else
    log_error("Failed to save '%s': %d", out_file, err);

  free(copy.data);
  return err;
}

int main(int argc, char *argv[]) {
  log_add_fp(stdout, LOG_INFO);
  srand((unsigned)time(NULL));

  if (argc < 3) {
    log_error("Usage: %s <input.bmp> [flags]", argv[0]);
    return INVALID_CLI_ARGUMENT;
  }

  Image img = {0};
  err_t err = bmp_load(argv[1], &img);
  if (err) {
    log_error("Failed to load BMP '%s': %d", argv[1], err);
    return err;
  }

  char base_name[256];
  strncpy(base_name, argv[1], sizeof(base_name) - 1);
  base_name[sizeof(base_name) - 1] = '\0';
  char *dot = strrchr(base_name, '.');
  if (dot)
    *dot = '\0';

  for (int i = 2; i < argc; i++) {
    const char *flag = argv[i];
    const char *arg = (i + 1 < argc && (strcmp(flag, "-blur") == 0 ||
                                        strcmp(flag, "-bounds") == 0))
                          ? argv[++i]
                          : NULL;
    process(&img, flag, arg, base_name);
  }

  image_free(&img);
  return 0;
}
