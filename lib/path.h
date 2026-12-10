#import "bridging.h"

static js_value_t *
bare_core_graphics_path_create_with_rect(js_env_t *env, js_callback_info_t *info) {
  BARE_CORE_GRAPHICS_STATIC_ARGS(5)

  CGRect rect;
  if (!bare_core_graphics__read_rect(env, &argv[0], &rect)) return NULL;

  CGAffineTransform storage;
  const CGAffineTransform *transform;
  if (!bare_core_graphics__read_transform(env, argv[4], &storage, &transform)) return NULL;

  return bare_core_graphics__bridge_created(env, registry, CGPathCreateWithRect(rect, transform));
}

static js_value_t *
bare_core_graphics_path_create_with_ellipse_in_rect(js_env_t *env, js_callback_info_t *info) {
  BARE_CORE_GRAPHICS_STATIC_ARGS(5)

  CGRect rect;
  if (!bare_core_graphics__read_rect(env, &argv[0], &rect)) return NULL;

  CGAffineTransform storage;
  const CGAffineTransform *transform;
  if (!bare_core_graphics__read_transform(env, argv[4], &storage, &transform)) return NULL;

  return bare_core_graphics__bridge_created(env, registry, CGPathCreateWithEllipseInRect(rect, transform));
}

static js_value_t *
bare_core_graphics_path_create_with_rounded_rect(js_env_t *env, js_callback_info_t *info) {
  BARE_CORE_GRAPHICS_STATIC_ARGS(7)

  CGRect rect;
  if (!bare_core_graphics__read_rect(env, &argv[0], &rect)) return NULL;

  double corner_width, corner_height;
  if (!bare_core_graphics__read_double(env, argv[4], "cornerWidth", &corner_width)) return NULL;
  if (!bare_core_graphics__read_double(env, argv[5], "cornerHeight", &corner_height)) return NULL;

  CGAffineTransform storage;
  const CGAffineTransform *transform;
  if (!bare_core_graphics__read_transform(env, argv[6], &storage, &transform)) return NULL;

  return bare_core_graphics__bridge_created(env, registry, CGPathCreateWithRoundedRect(rect, corner_width, corner_height, transform));
}

static js_value_t *
bare_core_graphics_path_create_mutable(js_env_t *env, js_callback_info_t *info) {
  BARE_CORE_GRAPHICS_STATIC_ARGS(0)

  return bare_core_graphics__bridge_created(env, registry, CGPathCreateMutable());
}

static js_value_t *
bare_core_graphics_path_create_mutable_copy(js_env_t *env, js_callback_info_t *info) {
  BARE_CORE_GRAPHICS_ARGS(1, CGPathGetTypeID(), "CGPath", "path", path)

  return bare_core_graphics__bridge_created(env, registry, CGPathCreateMutableCopy((CGPathRef) path));
}

static js_value_t *
bare_core_graphics_path_get_bounding_box(js_env_t *env, js_callback_info_t *info) {
  BARE_CORE_GRAPHICS_ARGS(1, CGPathGetTypeID(), "CGPath", "path", path)

  return bare_core_graphics__from_rect(env, CGPathGetBoundingBox((CGPathRef) path));
}

static js_value_t *
bare_core_graphics_path_is_empty(js_env_t *env, js_callback_info_t *info) {
  BARE_CORE_GRAPHICS_ARGS(1, CGPathGetTypeID(), "CGPath", "path", path)

  js_value_t *result;
  err = js_get_boolean(env, CGPathIsEmpty((CGPathRef) path), &result);
  assert(err == 0);

  return result;
}

static js_value_t *
bare_core_graphics_path_move_to_point(js_env_t *env, js_callback_info_t *info) {
  BARE_CORE_GRAPHICS_ARGS(4, CGPathGetTypeID(), "CGPath", "path", path)

  CGAffineTransform storage;
  const CGAffineTransform *transform;
  if (!bare_core_graphics__read_transform(env, argv[1], &storage, &transform)) return NULL;

  double x, y;
  if (!bare_core_graphics__read_double(env, argv[2], "x", &x)) return NULL;
  if (!bare_core_graphics__read_double(env, argv[3], "y", &y)) return NULL;

  CGPathMoveToPoint((CGMutablePathRef) path, transform, x, y);

  return NULL;
}

static js_value_t *
bare_core_graphics_path_add_line_to_point(js_env_t *env, js_callback_info_t *info) {
  BARE_CORE_GRAPHICS_ARGS(4, CGPathGetTypeID(), "CGPath", "path", path)

  CGAffineTransform storage;
  const CGAffineTransform *transform;
  if (!bare_core_graphics__read_transform(env, argv[1], &storage, &transform)) return NULL;

  double x, y;
  if (!bare_core_graphics__read_double(env, argv[2], "x", &x)) return NULL;
  if (!bare_core_graphics__read_double(env, argv[3], "y", &y)) return NULL;

  CGPathAddLineToPoint((CGMutablePathRef) path, transform, x, y);

  return NULL;
}

static js_value_t *
bare_core_graphics_path_add_curve_to_point(js_env_t *env, js_callback_info_t *info) {
  BARE_CORE_GRAPHICS_ARGS(8, CGPathGetTypeID(), "CGPath", "path", path)

  CGAffineTransform storage;
  const CGAffineTransform *transform;
  if (!bare_core_graphics__read_transform(env, argv[1], &storage, &transform)) return NULL;

  static const char *names[] = {"cp1x", "cp1y", "cp2x", "cp2y", "x", "y"};

  double values[6];

  for (size_t i = 0; i < 6; i++) {
    if (!bare_core_graphics__read_double(env, argv[i + 2], names[i], &values[i])) return NULL;
  }

  CGPathAddCurveToPoint((CGMutablePathRef) path, transform, values[0], values[1], values[2], values[3], values[4], values[5]);

  return NULL;
}

static js_value_t *
bare_core_graphics_path_add_rect(js_env_t *env, js_callback_info_t *info) {
  BARE_CORE_GRAPHICS_ARGS(6, CGPathGetTypeID(), "CGPath", "path", path)

  CGAffineTransform storage;
  const CGAffineTransform *transform;
  if (!bare_core_graphics__read_transform(env, argv[1], &storage, &transform)) return NULL;

  CGRect rect;
  if (!bare_core_graphics__read_rect(env, &argv[2], &rect)) return NULL;

  CGPathAddRect((CGMutablePathRef) path, transform, rect);

  return NULL;
}

static js_value_t *
bare_core_graphics_path_add_arc(js_env_t *env, js_callback_info_t *info) {
  BARE_CORE_GRAPHICS_ARGS(8, CGPathGetTypeID(), "CGPath", "path", path)

  CGAffineTransform storage;
  const CGAffineTransform *transform;
  if (!bare_core_graphics__read_transform(env, argv[1], &storage, &transform)) return NULL;

  static const char *names[] = {"x", "y", "radius", "startAngle", "endAngle"};

  double values[5];

  for (size_t i = 0; i < 5; i++) {
    if (!bare_core_graphics__read_double(env, argv[i + 2], names[i], &values[i])) return NULL;
  }

  bool clockwise;
  if (!bare_core_graphics__read_bool(env, argv[7], "clockwise", &clockwise)) return NULL;

  CGPathAddArc((CGMutablePathRef) path, transform, values[0], values[1], values[2], values[3], values[4], clockwise);

  return NULL;
}

static js_value_t *
bare_core_graphics_path_close_subpath(js_env_t *env, js_callback_info_t *info) {
  BARE_CORE_GRAPHICS_ARGS(1, CGPathGetTypeID(), "CGPath", "path", path)

  CGPathCloseSubpath((CGMutablePathRef) path);

  return NULL;
}

static js_value_t *
bare_core_graphics_path_equal_to_path(js_env_t *env, js_callback_info_t *info) {
  BARE_CORE_GRAPHICS_ARGS(2, CGPathGetTypeID(), "CGPath", "path1", path1)

  CFTypeRef path2;
  if (!bare_core_graphics__read_nullable_cf_type(env, registry, argv[1], "path2", CGPathGetTypeID(), "CGPath", &path2)) return NULL;

  js_value_t *result;
  err = js_get_boolean(env, CGPathEqualToPath((CGPathRef) path1, (CGPathRef) path2), &result);
  assert(err == 0);

  return result;
}
