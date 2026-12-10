# Conventions

Each API maps to one Core Graphics function, under the same name, and does not combine calls or invent names. Core Graphics is a C API, so this document describes how this module turns its types and functions into JavaScript classes and methods.

## Classes

A type that Core Graphics hands out as a reference is a class. The class is named after the type without the `CG` prefix and the `Ref` suffix, so `CGPathRef` is `Path` and `CGColorRef` is `Color`. A `CGMutablePathRef` is a `MutablePath`, which extends `Path`, as a mutable path can go wherever a path can.

```js
const { Color, MutablePath, Path } = require('bare-core-graphics')
```

You never retain or release an object. An object stays alive while its wrapper does, or while Core Graphics or another addon holds it. A function that creates an object gives you its wrapper, and the object is freed once nothing holds it.

An object has one wrapper in this module, so reading the same object twice gives the same wrapper. An object can be passed to any addon that uses `bare-foundation-registry`. A path that such an addon hands back is a `Path`, unless it already has a wrapper. Core Graphics cannot tell a mutable path from one that is not, so it is never a `MutablePath`.

Another addon may keep a copy of an object rather than the object itself. A shape layer of `bare-core-animation` does that with its path. So compare paths with `equalToPath` and colors with `equalToColor`, not with `===`.

```js
// CGPathEqualToPath
path.equalToPath(layer.path)
```

## Functions

A function belongs to the class of the type it takes first. It is a method of that class, named after the rest of the function name with its first letter in lower case. It takes the other arguments in the same order. So `CGPathGetBoundingBox(path)` is `path.getBoundingBox()`, and `CGPathAddLineToPoint(path, transform, x, y)`, which takes a `CGMutablePathRef`, is `path.addLineToPoint(transform, x, y)` on a `MutablePath`.

```js
// CGPathGetBoundingBox
path.getBoundingBox()

// CGColorGetAlpha
color.getAlpha()
```

A function that returns a new object without taking one is a static method of the class of the type it returns, named in the same way.

```js
// CGPathCreateWithRect
const path = Path.createWithRect(0, 0, 100, 50, null)

// CGPathCreateMutable
const mutable = MutablePath.createMutable()
```

`MutablePath` inherits the static methods of `Path`, and they still return a `Path`.

A getter is a method, not a property, as Core Graphics has no properties. It keeps `Get` in its name.

Core Graphics has no initializers, so a class throws a `TypeError` when constructed.

```js
new Path() // throws
```

A function that returns nothing returns the object it was called on, so calls can be chained.

```js
mutable.moveToPoint(null, 0, 0).addLineToPoint(null, 100, 0).closeSubpath()
```

A struct argument is flattened into its fields, in order. A `CGRect` is `x`, `y`, `width` and `height`.

```js
// CGPathAddRect(path, NULL, CGRectMake(0, 0, 100, 50))
mutable.addRect(null, 0, 0, 100, 50)
```

Every argument is given, as C has none that can be left out. Where Core Graphics takes `NULL`, the argument is `null`. Only `null` stands for `NULL`, so `undefined` throws. The object a method is called on is never `null`.

A name keeps Core Graphics' casing, acronyms included: `createSRGB`.

## Errors

An argument of the wrong type throws a `TypeError` before Core Graphics is called. That includes an object of the wrong type, and `null` where Core Graphics does not take `NULL`.

```js
Path.createWithRect(0, 0, '100', 50, null) // throws
```

Whether a path is mutable is not checked, as Core Graphics cannot tell. So never call a method of `MutablePath` on a `Path`.

Values in range are not checked either. Core Graphics gets them as they are, so `NaN` and `Infinity` reach it unchanged.

## Values

A number is a JavaScript number, a `CGFloat` and a `size_t` included, and a `bool` is a boolean. `NULL` is `null`.

Other values cross like this:

- A struct that a function returns is a plain object with the fields flattened. A `CGRect` is `{ x, y, width, height }`. `CGRectNull`, such as the bounding box of an empty path, is `{ x: Infinity, y: Infinity, width: 0, height: 0 }`.
- A `CGAffineTransform *` is a `{ a, b, c, d, tx, ty }` object, or `null` for `NULL`. Every field must be given.
- A C array of `CGFloat` is an array. C gives no length for the components of a color, so `getComponents()` reads it from `CGColorGetNumberOfComponents`. It is `null` where Core Graphics returns `NULL`.

```js
const transform = { a: 2, b: 0, c: 0, d: 2, tx: 10, ty: 10 }

Path.createWithRect(0, 0, 100, 50, transform).getBoundingBox() // { x: 10, y: 10, width: 200, height: 100 }
```
