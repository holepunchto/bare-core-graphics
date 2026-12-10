#import "bridging.h"

static js_value_t *
bare_core_graphics_color_create_srgb(js_env_t *env, js_callback_info_t *info) {
  BARE_CORE_GRAPHICS_STATIC_ARGS(4)

  static const char *names[] = {"red", "green", "blue", "alpha"};

  double components[4];

  for (size_t i = 0; i < 4; i++) {
    if (!bare_core_graphics__read_double(env, argv[i], names[i], &components[i])) return NULL;
  }

  return bare_core_graphics__bridge_created(env, registry, CGColorCreateSRGB(components[0], components[1], components[2], components[3]));
}

static js_value_t *
bare_core_graphics_color_get_alpha(js_env_t *env, js_callback_info_t *info) {
  BARE_CORE_GRAPHICS_ARGS(1, CGColorGetTypeID(), "CGColor", "color", color)

  js_value_t *result;
  err = js_create_double(env, CGColorGetAlpha((CGColorRef) color), &result);
  assert(err == 0);

  return result;
}

static js_value_t *
bare_core_graphics_color_get_number_of_components(js_env_t *env, js_callback_info_t *info) {
  BARE_CORE_GRAPHICS_ARGS(1, CGColorGetTypeID(), "CGColor", "color", color)

  js_value_t *result;
  err = js_create_int64(env, (int64_t) CGColorGetNumberOfComponents((CGColorRef) color), &result);
  assert(err == 0);

  return result;
}

// The components are a C array without a length, so its length comes from
// `CGColorGetNumberOfComponents`, and it crosses as an array.
static js_value_t *
bare_core_graphics_color_get_components(js_env_t *env, js_callback_info_t *info) {
  BARE_CORE_GRAPHICS_ARGS(1, CGColorGetTypeID(), "CGColor", "color", color)

  const CGFloat *components = CGColorGetComponents((CGColorRef) color);

  js_value_t *result;

  if (components == NULL) {
    err = js_get_null(env, &result);
    assert(err == 0);

    return result;
  }

  size_t count = CGColorGetNumberOfComponents((CGColorRef) color);

  err = js_create_array_with_length(env, count, &result);
  assert(err == 0);

  for (size_t i = 0; i < count; i++) {
    js_value_t *value;
    err = js_create_double(env, components[i], &value);
    assert(err == 0);

    err = js_set_element(env, result, (uint32_t) i, value);
    assert(err == 0);
  }

  return result;
}

static js_value_t *
bare_core_graphics_color_equal_to_color(js_env_t *env, js_callback_info_t *info) {
  BARE_CORE_GRAPHICS_ARGS(2, CGColorGetTypeID(), "CGColor", "color1", color1)

  CFTypeRef color2;
  if (!bare_core_graphics__read_nullable_cf_type(env, registry, argv[1], "color2", CGColorGetTypeID(), "CGColor", &color2)) return NULL;

  js_value_t *result;
  err = js_get_boolean(env, CGColorEqualToColor((CGColorRef) color1, (CGColorRef) color2), &result);
  assert(err == 0);

  return result;
}
