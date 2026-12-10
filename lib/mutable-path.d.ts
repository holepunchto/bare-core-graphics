import CoreGraphicsPath = require('./path')

type Transform = CoreGraphicsPath.AffineTransform | null

/** A path that can be changed, as a `CGMutablePathRef`. */
interface CoreGraphicsMutablePath extends CoreGraphicsPath {
  /** `CGPathMoveToPoint`. */
  moveToPoint(transform: Transform, x: number, y: number): this

  /** `CGPathAddLineToPoint`. */
  addLineToPoint(transform: Transform, x: number, y: number): this

  /** `CGPathAddCurveToPoint`. */
  addCurveToPoint(
    transform: Transform,
    cp1x: number,
    cp1y: number,
    cp2x: number,
    cp2y: number,
    x: number,
    y: number
  ): this

  /** `CGPathAddRect`. */
  addRect(transform: Transform, x: number, y: number, width: number, height: number): this

  /** `CGPathAddArc`. */
  addArc(
    transform: Transform,
    x: number,
    y: number,
    radius: number,
    startAngle: number,
    endAngle: number,
    clockwise: boolean
  ): this

  /** `CGPathCloseSubpath`. */
  closeSubpath(): this
}

declare class CoreGraphicsMutablePath extends CoreGraphicsPath {
  protected constructor()

  /** `CGPathCreateMutable`. */
  static createMutable(): CoreGraphicsMutablePath
}

export = CoreGraphicsMutablePath
