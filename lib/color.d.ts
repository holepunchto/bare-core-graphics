import { tag, handle, from, Handle, Wrapper } from 'bare-foundation-registry'

/** A color, as a `CGColorRef`. */
interface CoreGraphicsColor {
  /** `CGColorGetAlpha`. */
  getAlpha(): number

  /** `CGColorGetNumberOfComponents`. The number of components, alpha included. */
  getNumberOfComponents(): number

  /**
   * `CGColorGetComponents`. The components in the color space of the color, alpha last, as many as
   * `getNumberOfComponents()` gives, or `null` for a color that has none.
   */
  getComponents(): number[] | null

  /** `CGColorEqualToColor`, with a color from this or another addon, or `null`. */
  equalToColor(color2: Wrapper | null): boolean

  readonly [tag]: number

  readonly [handle]: Handle
}

declare class CoreGraphicsColor {
  protected constructor()

  static [from](handle: Handle): CoreGraphicsColor

  /** `CGColorCreateSRGB`. */
  static createSRGB(red: number, green: number, blue: number, alpha: number): CoreGraphicsColor
}

export = CoreGraphicsColor
