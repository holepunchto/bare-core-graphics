const binding = require('../binding')
const wrap = require('./wrap')
const CoreGraphicsPath = require('./path')

module.exports = exports = class CoreGraphicsMutablePath extends CoreGraphicsPath {
  _init() {
    throw new TypeError('MutablePath cannot be constructed')
  }

  // `CGPathCreateMutable`.
  static createMutable() {
    return wrap(CoreGraphicsMutablePath, binding.pathCreateMutable())
  }

  // `CGPathMoveToPoint`.
  moveToPoint(transform, x, y) {
    binding.pathMoveToPoint(this._tag, transform, x, y)
    return this
  }

  // `CGPathAddLineToPoint`.
  addLineToPoint(transform, x, y) {
    binding.pathAddLineToPoint(this._tag, transform, x, y)
    return this
  }

  // `CGPathAddCurveToPoint`.
  addCurveToPoint(transform, cp1x, cp1y, cp2x, cp2y, x, y) {
    binding.pathAddCurveToPoint(this._tag, transform, cp1x, cp1y, cp2x, cp2y, x, y)
    return this
  }

  // `CGPathAddRect`.
  addRect(transform, x, y, width, height) {
    binding.pathAddRect(this._tag, transform, x, y, width, height)
    return this
  }

  // `CGPathAddArc`.
  addArc(transform, x, y, radius, startAngle, endAngle, clockwise) {
    binding.pathAddArc(this._tag, transform, x, y, radius, startAngle, endAngle, clockwise)
    return this
  }

  // `CGPathCloseSubpath`.
  closeSubpath() {
    binding.pathCloseSubpath(this._tag)
    return this
  }

  [Symbol.for('bare.inspect')]() {
    return {
      __proto__: { constructor: CoreGraphicsMutablePath }
    }
  }
}
