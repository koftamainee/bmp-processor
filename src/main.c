#include "bmp.h"
#include "errors.h"
#include "filters.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

typedef struct {
  char flag[16];
  char arg[16];
} Operation;

static void random_name(char *buf, size_t max_len) {
  static const char chars[] =
      "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789";
  size_t name_len = 5 + (rand() % 11);
  if (name_len > max_len - 5)
    name_len = max_len - 5;

  for (size_t i = 0; i < name_len; i++)
    buf[i] = chars[rand() % (sizeof(chars) - 1)];

  strcpy(buf + name_len, ".bmp");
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

static err_t save_intermediate(Image *img, const char *base_name,
                               int is_final) {
  char out_file[512];

  if (is_final) {
    snprintf(out_file, sizeof(out_file), "%s-output.bmp", base_name);
  } else {
    char tmp[32];
    random_name(tmp, sizeof(tmp) - 1);
    snprintf(out_file, sizeof(out_file), "%s-%s", base_name, tmp);
  }

  err_t err = bmp_save(out_file, img);
  if (!err)
    printf("Successfully saved: '%s'\n", out_file);
  else
    printf("Error: Failed to save '%s' (error code: %d)\n", out_file, err);

  return err;
}

int main(int argc, char *argv[]) {
  srand((unsigned)time(NULL));

  if (argc < 3) {
    printf("Usage: %s <input.bmp> [flags]\n", argv[0]);
    printf("Available flags:\n");
    printf("  -mono              Convert to monochrome\n");
    printf("  -negate            Apply negative filter\n");
    printf("  -rgb               Apply RGB filter\n");
    printf("  -blur <amount>     Apply blur with specified amount\n");
    printf("  -bounds <char>     Apply bounds filter with character\n");
    return INVALID_CLI_ARGUMENT;
  }

  Image img = {0};
  err_t err = bmp_load(argv[1], &img);
  if (err) {
    printf("Error: Failed to load BMP file '%s' (error code: %d)\n", argv[1],
           err);
    return err;
  }

  printf("Loaded image: %s (%d x %d pixels)\n", argv[1], img.width, img.height);

  char base_name[256];
  strncpy(base_name, argv[1], sizeof(base_name) - 1);
  base_name[sizeof(base_name) - 1] = '\0';
  char *dot = strrchr(base_name, '.');
  if (dot)
    *dot = '\0';

  int num_operations = argc - 2;
  int operation_count = 0;

  printf("Applying %d operation(s):\n", num_operations);

  // Save the original as first intermediate

  for (int i = 2; i < argc; i++) {
    const char *flag = argv[i];
    const char *arg = (i + 1 < argc && (strcmp(flag, "-blur") == 0 ||
                                        strcmp(flag, "-bounds") == 0))
                          ? argv[++i]
                          : NULL;

    printf("Operation %d: %s", operation_count + 1, flag);
    if (arg)
      printf(" %s", arg);
    printf("\n");

    // Apply operation directly to the image
    err = apply_operation(&img, flag, arg);
    if (err) {
      printf("Error: Failed to apply %s (error code: %d)\n", flag, err);
      image_free(&img);
      return err;
    }

    // Check if this is the final operation
    int is_final = (operation_count == num_operations - 1);

    // Save intermediate or final result
    save_intermediate(&img, base_name, is_final);
    operation_count++;
  }

  printf("Processing complete. Final result saved as: %s-output.bmp\n",
         base_name);

  image_free(&img);
  return 0;
}
