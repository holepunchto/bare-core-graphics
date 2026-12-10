const test = require('brittle')
const registry = require('bare-foundation-registry')
const { Color, MutablePath, Path } = require('.')

function round(rect) {
  const result = {}

  for (const [key, value] of Object.entries(rect)) result[key] = Math.round(value * 1000) / 1000

  return result
}

test('a path is made from a rectangle, an ellipse or segments', (t) => {
  t.alike(Path.createWithRect(10, 20, 30, 40, null).getBoundingBox(), {
    x: 10,
    y: 20,
    width: 30,
    height: 40
  })

  const moved = Path.createWithEllipseInRect(0, 0, 10, 10, { a: 1, b: 0, c: 0, d: 1, tx: 5, ty: 5 })

  t.alike(moved.getBoundingBox(), { x: 5, y: 5, width: 10, height: 10 }, 'through the transform')

  const path = MutablePath.createMutable()

  t.ok(path.isEmpty())

  path
    .moveToPoint(null, 0, 0)
    .addLineToPoint(null, 20, 0)
    .addLineToPoint(null, 20, 10)
    .closeSubpath()

  t.absent(path.isEmpty())
  t.alike(path.getBoundingBox(), { x: 0, y: 0, width: 20, height: 10 })
})

test('a bounding box holds the control points of curves', (t) => {
  const path = MutablePath.createMutable()
    .moveToPoint(null, 0, 0)
    .addCurveToPoint(null, -10, 30, 60, 100, 50, 20)

  t.alike(path.getBoundingBox(), { x: -10, y: 0, width: 70, height: 100 })
})

test('an arc runs from the start angle to the end angle in its direction', (t) => {
  const counterclockwise = MutablePath.createMutable().addArc(
    null,
    50,
    20,
    10,
    0,
    Math.PI / 2,
    false
  )

  t.alike(round(counterclockwise.getBoundingBox()), { x: 50, y: 20, width: 10, height: 10 })

  const clockwise = MutablePath.createMutable().addArc(null, 50, 20, 10, 0, Math.PI / 2, true)

  t.alike(round(clockwise.getBoundingBox()), { x: 40, y: 10, width: 20, height: 20 })
})

test('a rounded rectangle goes through its transform', (t) => {
  const path = Path.createWithRoundedRect(0, 0, 100, 50, 10, 20, {
    a: 2,
    b: 0,
    c: 0,
    d: 1,
    tx: 5,
    ty: 0
  })

  t.alike(round(path.getBoundingBox()), { x: 5, y: 0, width: 200, height: 50 })
})

test('the bounding box of an empty path is CGRectNull', (t) => {
  t.alike(MutablePath.createMutable().getBoundingBox(), {
    x: Infinity,
    y: Infinity,
    width: 0,
    height: 0
  })
})

test('the static methods that MutablePath inherits return a Path', (t) => {
  t.absent(MutablePath.createWithRect(0, 0, 10, 10, null) instanceof MutablePath)
})

test('a handle reads back the same wrapper', (t) => {
  const path = Path.createWithRect(0, 0, 10, 10, null)

  t.is(Path[registry.from](path[registry.handle]), path)
})

test('paths compare by their elements', (t) => {
  const path = Path.createWithRect(0, 0, 10, 10, null)

  t.ok(path.equalToPath(path.createMutableCopy()))
  t.absent(path.equalToPath(Path.createWithRect(0, 0, 10, 20, null)))
  t.absent(path.equalToPath(null))
})

test('colors compare by their components', (t) => {
  const color = Color.createSRGB(1, 0.5, 0, 1)

  t.ok(color.equalToColor(Color.createSRGB(1, 0.5, 0, 1)))
  t.absent(color.equalToColor(Color.createSRGB(1, 0.5, 0, 0.5)))
  t.absent(color.equalToColor(null))
})

test('a mutable copy changes apart from its path', (t) => {
  const path = Path.createWithRect(0, 0, 10, 10, null)
  const copy = path.createMutableCopy()

  copy.addRect(null, 0, 0, 50, 50)

  t.is(path.getBoundingBox().width, 10)
  t.is(copy.getBoundingBox().width, 50)
})

test('a color reads back its components', (t) => {
  const color = Color.createSRGB(1, 0.5, 0, 0.25)

  t.is(color.getNumberOfComponents(), 4)
  t.alike(color.getComponents(), [1, 0.5, 0, 0.25])
  t.is(color.getAlpha(), 0.25)
})

test('arguments of the wrong type throw', (t) => {
  t.exception.all(() => new Path(), TypeError)
  t.exception.all(() => Path.createWithRect(0, 0, 10, '10', null), TypeError)
  t.exception.all(() => Path.createWithRect(0, 0, 10, 10, { a: 1 }), TypeError)
  t.exception.all(() => Color.createSRGB(1, 0, 0), TypeError)
  t.exception.all(() => Path.prototype.isEmpty.call(Color.createSRGB(0, 0, 0, 1)), TypeError)
  t.exception.all(
    () => Path.createWithRect(0, 0, 10, 10, null).equalToPath(Color.createSRGB(0, 0, 0, 1)),
    TypeError
  )
})

test('an error from a field of a transform is thrown', (t) => {
  const error = new Error('field')

  const transform = {
    a: 1,
    b: 0,
    c: 0,
    d: 1,
    tx: 0,
    get ty() {
      throw error
    }
  }

  try {
    Path.createWithRect(0, 0, 10, 10, transform)
    t.fail('did not throw')
  } catch (err) {
    t.is(err, error)
  }
})
