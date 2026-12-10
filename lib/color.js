const binding = require('../binding')
const registry = require('bare-foundation-registry')
const wrap = require('./wrap')
const { WRAP } = wrap

module.exports = exports = class CoreGraphicsColor {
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
    return wrap(CoreGraphicsColor, binding.adopt(handle))
  }

  _init() {
    throw new TypeError('Color cannot be constructed')
  }

  // `CGColorCreateSRGB`.
  static createSRGB(red, green, blue, alpha) {
    return wrap(CoreGraphicsColor, binding.colorCreateSRGB(red, green, blue, alpha))
  }

  // `CGColorGetAlpha`.
  getAlpha() {
    return binding.colorGetAlpha(this._tag)
  }

  // `CGColorGetNumberOfComponents`.
  getNumberOfComponents() {
    return binding.colorGetNumberOfComponents(this._tag)
  }

  // `CGColorGetComponents`.
  getComponents() {
    return binding.colorGetComponents(this._tag)
  }

  // `CGColorEqualToColor`.
  equalToColor(color2) {
    return binding.colorEqualToColor(this._tag, registry.adopt(binding, color2))
  }

  [Symbol.for('bare.inspect')]() {
    return {
      __proto__: { constructor: CoreGraphicsColor }
    }
  }
}
