import { tag, handle, from, Handle, Wrapper } from 'bare-foundation-registry'
import CoreGraphicsMutablePath = require('./mutable-path')

/** A path, as a `CGPathRef`. */
interface CoreGraphicsPath {
  /** `CGPathCreateMutableCopy`. */
  createMutableCopy(): CoreGraphicsMutablePath

  /**
   * `CGPathGetBoundingBox`. The smallest rectangle that holds every point of the path, the control
   * points of curves included. `CGPathGetPathBoundingBox` leaves them out, but is not bound.
   */
  getBoundingBox(): CoreGraphicsPath.Rect

  /** `CGPathIsEmpty`. */
  isEmpty(): boolean

  /** `CGPathEqualToPath`, with a path from this or another addon, or `null`. */
  equalToPath(path2: Wrapper | null): boolean

  readonly [tag]: number

  readonly [handle]: Handle
}

declare class CoreGraphicsPath {
  protected constructor()

  static [from](handle: Handle): CoreGraphicsPath

  /** `CGPathCreateWithRect`. */
  static createWithRect(
    x: number,
    y: number,
    width: number,
    height: number,
    transform: CoreGraphicsPath.AffineTransform | null
  ): CoreGraphicsPath

  /** `CGPathCreateWithEllipseInRect`. */
  static createWithEllipseInRect(
    x: number,
    y: number,
    width: number,
    height: number,
    transform: CoreGraphicsPath.AffineTransform | null
  ): CoreGraphicsPath

  /** `CGPathCreateWithRoundedRect`. */
  static createWithRoundedRect(
    x: number,
    y: number,
    width: number,
    height: number,
    cornerWidth: number,
    cornerHeight: number,
    transform: CoreGraphicsPath.AffineTransform | null
  ): CoreGraphicsPath
}

declare namespace CoreGraphicsPath {
  export interface Rect {
    x: number
    y: number
    width: number
    height: number
  }

  /** A `CGAffineTransform`. */
  export interface AffineTransform {
    a: number
    b: number
    c: number
    d: number
    tx: number
    ty: number
  }
}

export = CoreGraphicsPath
