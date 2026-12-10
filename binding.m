#import <assert.h>
#import <bare.h>
#import <js.h>

#import "lib/color.h"
#import "lib/path.h"

static js_value_t *
bare_core_graphics_exports(js_env_t *env, js_value_t *exports) {
  int err;

  bare_foundation_registry_t *registry = bare_foundation_registry_create(env, exports);

#define V(name, fn) \
  { \
    js_value_t *val; \
    err = js_create_function(env, name, -1, fn, registry, &val); \
    assert(err == 0); \
    err = js_set_named_property(env, exports, name, val); \
    assert(err == 0); \
  }

  V("claim", bare_foundation_claim)
  V("wrapper", bare_foundation_wrapper)
  V("registrySize", bare_foundation_registry_size)
  V("handle", bare_foundation_handle)
  V("adopt", bare_foundation_adopt)

  V("pathCreateWithRect", bare_core_graphics_path_create_with_rect)
  V("pathCreateWithEllipseInRect", bare_core_graphics_path_create_with_ellipse_in_rect)
  V("pathCreateWithRoundedRect", bare_core_graphics_path_create_with_rounded_rect)
  V("pathCreateMutable", bare_core_graphics_path_create_mutable)
  V("pathCreateMutableCopy", bare_core_graphics_path_create_mutable_copy)
  V("pathGetBoundingBox", bare_core_graphics_path_get_bounding_box)
  V("pathIsEmpty", bare_core_graphics_path_is_empty)
  V("pathEqualToPath", bare_core_graphics_path_equal_to_path)
  V("pathMoveToPoint", bare_core_graphics_path_move_to_point)
  V("pathAddLineToPoint", bare_core_graphics_path_add_line_to_point)
  V("pathAddCurveToPoint", bare_core_graphics_path_add_curve_to_point)
  V("pathAddRect", bare_core_graphics_path_add_rect)
  V("pathAddArc", bare_core_graphics_path_add_arc)
  V("pathCloseSubpath", bare_core_graphics_path_close_subpath)

  V("colorCreateSRGB", bare_core_graphics_color_create_srgb)
  V("colorGetAlpha", bare_core_graphics_color_get_alpha)
  V("colorGetNumberOfComponents", bare_core_graphics_color_get_number_of_components)
  V("colorGetComponents", bare_core_graphics_color_get_components)
  V("colorEqualToColor", bare_core_graphics_color_equal_to_color)
#undef V

  return exports;
}

BARE_MODULE(bare_core_graphics, bare_core_graphics_exports)
