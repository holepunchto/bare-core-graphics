const binding = require('../binding')
const registry = require('bare-foundation-registry')
const wrap = require('./wrap')
const { WRAP } = wrap

module.exports = exports = class CoreGraphicsPath {
  constructor(...args) {
    const tag = args[0] === WRAP ? args[1] : null

    this._tag = tag === null ? this._init(...args) : tag

    this._token = binding.claim(this._tag, this)
  }

  get [registry.tag]() {
    return this._tag
  }

  get [registry.handle]() {
    return binding.handle(this._tag)
  }

  static [registry.from](handle) {
    return wrap(CoreGraphicsPath, binding.adopt(handle))
  }

  _init() {
    throw new TypeError('Path cannot be constructed')
  }

  // `CGPathCreateWithRect`.
  static createWithRect(x, y, width, height, transform) {
    return wrap(CoreGraphicsPath, binding.pathCreateWithRect(x, y, width, height, transform))
  }

  // `CGPathCreateWithEllipseInRect`.
  static createWithEllipseInRect(x, y, width, height, transform) {
    return wrap(
      CoreGraphicsPath,
      binding.pathCreateWithEllipseInRect(x, y, width, height, transform)
    )
  }

  // `CGPathCreateWithRoundedRect`.
  static createWithRoundedRect(x, y, width, height, cornerWidth, cornerHeight, transform) {
    return wrap(
      CoreGraphicsPath,
      binding.pathCreateWithRoundedRect(x, y, width, height, cornerWidth, cornerHeight, transform)
    )
  }

  // `CGPathCreateMutableCopy`.
  createMutableCopy() {
    const CoreGraphicsMutablePath = require('./mutable-path')

    return wrap(CoreGraphicsMutablePath, binding.pathCreateMutableCopy(this._tag))
  }

  // `CGPathGetBoundingBox`.
  getBoundingBox() {
    return binding.pathGetBoundingBox(this._tag)
  }

  // `CGPathIsEmpty`.
  isEmpty() {
    return binding.pathIsEmpty(this._tag)
  }

  // `CGPathEqualToPath`.
  equalToPath(path2) {
    return binding.pathEqualToPath(this._tag, registry.adopt(binding, path2))
  }

  [Symbol.for('bare.inspect')]() {
    return {
      __proto__: { constructor: CoreGraphicsPath }
    }
  }
}
