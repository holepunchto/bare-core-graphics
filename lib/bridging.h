#pragma once

#import <assert.h>
#import <js.h>

#import <CoreGraphics/CoreGraphics.h>
#import <Foundation/Foundation.h>

#import "registry.h"

static bool
bare_core_graphics__read_double(js_env_t *env, js_value_t *value, const char *name, double *result) {
  int err;

  js_value_type_t type;
  err = js_typeof(env, value, &type);
  assert(err == 0);

  if (type != js_number) {
    err = js_throw_type_errorf(env, NULL, "Expected a number for '%s'", name);
    assert(err == 0);

    return false;
  }

  err = js_get_value_double(env, value, result);
  assert(err == 0);

  return true;
}

static bool
bare_core_graphics__read_bool(js_env_t *env, js_value_t *value, const char *name, bool *result) {
  int err;

  js_value_type_t type;
  err = js_typeof(env, value, &type);
  assert(err == 0);

  if (type != js_boolean) {
    err = js_throw_type_errorf(env, NULL, "Expected a boolean for '%s'", name);
    assert(err == 0);

    return false;
  }

  err = js_get_value_bool(env, value, result);
  assert(err == 0);

  return true;
}

static bool
bare_core_graphics__read_rect(js_env_t *env, js_value_t **argv, CGRect *result) {
  double x, y, width, height;
  if (!bare_core_graphics__read_double(env, argv[0], "x", &x)) return false;
  if (!bare_core_graphics__read_double(env, argv[1], "y", &y)) return false;
  if (!bare_core_graphics__read_double(env, argv[2], "width", &width)) return false;
  if (!bare_core_graphics__read_double(env, argv[3], "height", &height)) return false;

  *result = CGRectMake(x, y, width, height);

  return true;
}

// Read an object of a Core Foundation type, such as a `CGPathRef`. `label`
// names the type in errors.
static bool
bare_core_graphics__read_cf_type(js_env_t *env, bare_foundation_registry_t *registry, js_value_t *value, const char *name, CFTypeID type, const char *label, CFTypeRef *result) {
  int err;

  void *object;
  if (bare_foundation_read_tag(env, registry, value, name, &object) < 0) return false;

  if (CFGetTypeID((CFTypeRef) object) != type) {
    err = js_throw_type_errorf(env, NULL, "Expected '%s' to be a %s", name, label);
    assert(err == 0);

    return false;
  }

  *result = (CFTypeRef) object;

  return true;
}

static bool
bare_core_graphics__read_nullable_cf_type(js_env_t *env, bare_foundation_registry_t *registry, js_value_t *value, const char *name, CFTypeID type, const char *label, CFTypeRef *result) {
  int err;

  bool is_null;
  err = js_is_null(env, value, &is_null);
  assert(err == 0);

  if (is_null) {
    *result = NULL;

    return true;
  }

  return bare_core_graphics__read_cf_type(env, registry, value, name, type, label, result);
}

// A `const CGAffineTransform *` is `null` or a `{ a, b, c, d, tx, ty }` object,
// every field of which must be given. `storage` holds the transform that
// `result` points to.
static bool
bare_core_graphics__read_transform(js_env_t *env, js_value_t *value, CGAffineTransform *storage, const CGAffineTransform **result) {
  int err;

  js_value_type_t type;
  err = js_typeof(env, value, &type);
  assert(err == 0);

  if (type == js_null) {
    *result = NULL;

    return true;
  }

  if (type != js_object) {
    err = js_throw_type_error(env, NULL, "Expected an object or null for 'transform'");
    assert(err == 0);

    return false;
  }

  static const char *names[] = {"a", "b", "c", "d", "tx", "ty"};

  double fields[6];

  for (size_t i = 0; i < 6; i++) {
    js_value_t *field;
    // A getter can throw, which leaves its exception pending.
    if (js_get_named_property(env, value, names[i], &field) != 0) return false;

    if (!bare_core_graphics__read_double(env, field, names[i], &fields[i])) return false;
  }

  *storage = CGAffineTransformMake(fields[0], fields[1], fields[2], fields[3], fields[4], fields[5]);
  *result = storage;

  return true;
}

static void
bare_core_graphics__set_double(js_env_t *env, js_value_t *object, const char *name, double value) {
  int err;

  js_value_t *val;
  err = js_create_double(env, value, &val);
  assert(err == 0);

  err = js_set_named_property(env, object, name, val);
  assert(err == 0);
}

static js_value_t *
bare_core_graphics__from_rect(js_env_t *env, CGRect rect) {
  int err;

  js_value_t *result;
  err = js_create_object(env, &result);
  assert(err == 0);

  bare_core_graphics__set_double(env, result, "x", rect.origin.x);
  bare_core_graphics__set_double(env, result, "y", rect.origin.y);
  bare_core_graphics__set_double(env, result, "width", rect.size.width);
  bare_core_graphics__set_double(env, result, "height", rect.size.height);

  return result;
}

static js_value_t *
bare_core_graphics__bridge_created(js_env_t *env, bare_foundation_registry_t *registry, CFTypeRef object) {
  js_value_t *result;

  @autoreleasepool {
    result = bare_foundation_bridge(env, registry, [(__bridge id) object autorelease]);
  }

  return result;
}

// Read the callback arguments into `argv`, and the object of `type` in the
// first one into `object`. Fails unless exactly `argc` arguments were passed.
#define BARE_CORE_GRAPHICS_ARGS(argc_, type, label, name, object) \
  int err; \
  size_t argc = argc_; \
  js_value_t *argv[argc_ > 0 ? argc_ : 1]; \
  bare_foundation_registry_t *registry; \
  err = js_get_callback_info(env, info, &argc, argv, NULL, (void **) &registry); \
  assert(err == 0); \
  assert(argc == argc_); \
  CFTypeRef object; \
  if (!bare_core_graphics__read_cf_type(env, registry, argv[0], name, type, label, &object)) return NULL;

#define BARE_CORE_GRAPHICS_STATIC_ARGS(argc_) \
  int err; \
  size_t argc = argc_; \
  js_value_t *argv[argc_ > 0 ? argc_ : 1]; \
  bare_foundation_registry_t *registry; \
  err = js_get_callback_info(env, info, &argc, argv, NULL, (void **) &registry); \
  assert(err == 0); \
  assert(argc == argc_);
