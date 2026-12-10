# bare-core-graphics

Core Graphics for Bare. Use it to make the paths and colors that other addons take, such as the path of a shape layer in `bare-core-animation` or the frame of text in `bare-core-text`. It runs on macOS and iOS.

Each API maps to one Core Graphics function under the same name, as [`docs/conventions.md`](docs/conventions.md) describes.

```
npm i bare-core-graphics
```

## Usage

```js
const { Color, MutablePath, Path } = require('bare-core-graphics')

// CGPathCreateWithRect
const rect = Path.createWithRect(0, 0, 100, 50, null)

rect.getBoundingBox() // { x: 0, y: 0, width: 100, height: 50 }

// CGPathCreateMutable
const triangle = MutablePath.createMutable()
  .moveToPoint(null, 0, 0)
  .addLineToPoint(null, 100, 0)
  .addLineToPoint(null, 50, 80)
  .closeSubpath()

// CGColorCreateSRGB
const red = Color.createSRGB(1, 0, 0, 1)
```

## License

Apache-2.0
