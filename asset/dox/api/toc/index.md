# MulleCGFoundation Library Documentation for AI
<!-- Keywords: bridge, NSValue, CGColor, Objective-C, Foundation, boxing -->
## 1. Introduction & Purpose

MulleCGFoundation is a very small bridge library that connects the MulleCG
graphics type `CGColor` with `MulleFoundation`'s `NSValue`. It solves one
problem: `CGColor` is a C struct (`struct NVGcolor`, four `float` color
components) and therefore cannot be stored directly in Objective-C collections
such as `NSArray`, `NSDictionary`, or `NSSet`, nor used where an object is
required by key-value coding. MulleCGFoundation adds a thin Objective-C
category that boxes a `CGColor` into an `NSValue` and can copy it back out.

High-level features:

- Typed boxing of `CGColor` into `NSValue` (`+mulleValueWithCGColor:`).
- Version introspection of the library itself (`MULLE_CG_FOUNDATION_VERSION`
  and `MulleCGFoundation_get_version*`).
- A generated public export surface and an Objective-C runtime dependency
  category (`MulleObjCDeps( MulleCGFoundation)`) that downstream libraries use
  for loader wiring.

It is a leaf component in the `MulleUI` ecosystem: it contains no color math and
no drawing code. All color construction/manipulation comes from its `MulleCG`
dependency; object and collection behavior comes from `MulleFoundation`.

## 2. Key Concepts & Design Philosophy

- **Bridge, not reimplementation.** The library deliberately adds no new color
  type. `CGColor` stays the value type from `MulleCG`/`mulle-gfx`, and `NSValue`
  stays the box from `MulleFoundation`.
- **Value semantics through a value box.** `CGColor` is copied by value. The
  `NSValue` wrapper gives it object semantics for the duration it lives in a
  collection, while the payload remains a plain `CGColor` struct.
- **Generic `NSValue` mechanism.** `+mulleValueWithCGColor:` is a one-line
  wrapper over `-valueWithBytes:objCType:` using `@encode(CGColor)`. Type
  information is preserved inside the `NSValue`, so the bytes can be copied
  back out with `-getValue:size:`.
- **Factory pattern.** Boxing uses a class factory method that returns an
  autoreleased object; no `alloc`/`init` is exposed.
- **Thin `mulle_` naming.** The methods carry a `mulle` prefix
  (`mulleValueWithCGColor:`) to avoid colliding with Apple or third-party
  category additions.

## 3. Core API & Data Structures

### 3.1. `src/MulleCGFoundation.h`

The umbrella header every consumer imports. It pulls in `import.h`, which in
turn exposes the generated `_MulleCGFoundation-export.h` (the public categories
and headers) and the version surface.

#### Version API

- **Purpose:** Identify the library version at compile time and at runtime.
- **Key Macros / Functions (verbatim from the header):**
  - `#define MULLE_CG_FOUNDATION_VERSION  ((0UL << 20) | (7 << 8) | 56)` —
    packed `major/minor/patch`; currently `0.7.56`.
  - `static inline unsigned int   MulleCGFoundation_get_version_major( void)` —
    returns `MULLE_CG_FOUNDATION_VERSION >> 20`.
  - `static inline unsigned int   MulleCGFoundation_get_version_minor( void)` —
    returns `(MULLE_CG_FOUNDATION_VERSION >> 8) & 0xFFF`.
  - `static inline unsigned int   MulleCGFoundation_get_version_patch( void)` —
    returns `MULLE_CG_FOUNDATION_VERSION & 0xFF`.
  - `MULLE_CG_FOUNDATION_GLOBAL uint32_t   MulleCGFoundation_get_version( void);` —
    the runtime accessor returning the full packed version.
- `MULLE_CG_FOUNDATION_GLOBAL` is `extern` for normal consumers and
  `MULLE_C_GLOBAL` for the build/`INCLUDE_DYNAMIC` cases (see
  `src/generic/import.h`).

### 3.2. `src/NSValue+CGColor.h`

The public bridge. It extends `NSValue` so that `CGColor` values can be boxed.

#### Category `NSValue( CGColor)`

- **Purpose:** Box and (by implementation) unbox a `CGColor` using `NSValue`.
- **Lifecycle Functions:** None introduced by this library. `NSValue` instances
  are created and destroyed through normal `MulleFoundation` rules.
- **Core Operations (verbatim from the public header):**
  - `+ (instancetype) mulleValueWithCGColor:(CGColor) color;` — class factory
    that returns an autoreleased `NSValue` wrapping `color`. Implemented as
    `[self valueWithBytes:&color objCType:@encode( CGColor)]`.
- **Unboxing — public header drift (important):** The matching instance method
  is implemented in `src/NSValue+CGColor.m` but is **not declared** in
  `src/NSValue+CGColor.h`:

  ```objc
  - (CGColor) mulleCGColorValue;   // signature as implemented in NSValue+CGColor.m
  ```

  It performs `[self getValue:&color size:sizeof( CGColor)]`. Treat this as a
  real but undeclared surface: calling it compiles against the runtime method
  but the compiler cannot see a declaration through the public header. This is
  a known local quirk (see section 5), not a separate API in the header.
- **`CGColor` payload:** `typedef struct NVGcolor CGColor;` with the fields
  `float rgba[4]` aliasing `float r, g, b, a`. Components are gamma-encoded
  sRGB with straight alpha, clamped to `[0.0, 1.0]`. The struct is 4 floats
  (16 bytes on common platforms).

### 3.3. `src/generic/MulleObjCDeps+MulleCGFoundation.h`

Public only inside `__MULLE_OBJC__` builds; exported through
`src/reflect/_MulleCGFoundation-export.h`.

#### Category `MulleObjCDeps( MulleCGFoundation)`

- `+ (struct _mulle_objc_dependency *) dependencies;` — returns the
  Objective-C runtime dependency table for this library (generated into
  `src/reflect/objc-deps.inc`). This exists so that dependent libraries can
  declare their loader dependency on MulleCGFoundation; it is infrastructure,
  not something application code calls directly.

## 4. Performance Characteristics

- **Boxing** (`+mulleValueWithCGColor:`): O(1). One `NSValue` object allocation
  plus a 16-byte struct copy plus a small constant `objCType` string.
- **Unboxing** (`-mulleCGColorValue`): O(1). A single 16-byte `getValue:size:`
  copy into a stack `CGColor`.
- **Memory:** Each boxed color costs the `NSValue` object overhead plus 16 bytes
  of payload, i.e. roughly a few tens of bytes per wrapped color.
- **Thread safety:** `NSValue` is immutable once created, so reading a boxed
  color from multiple threads is safe; boxing itself allocates a fresh object
  and shares no mutable state. There is no locking inside this library.
- **Trade-off:** Boxing is convenient but is pure overhead relative to a raw
  `CGColor`. Keep color math on unboxed `CGColor` values and box only at
  collection/API boundaries.

## 5. AI Usage Recommendations & Patterns

### Best Practices

- **Box at the boundary.** Work with raw `CGColor` structs for computation;
  wrap them in `NSValue` only to place them into collections or hand them to an
  object-expecting API.
- **Use the typed helper.** Prefer `+mulleValueWithCGColor:` over writing
  `valueWithBytes:objCType:` yourself, so the encoding stays consistent.
- **Factory, not `alloc`/`init`.** Boxing returns an autoreleased value; in
  non-ARC mulle-objc code retain it only if you must outlive the autorelease
  pool (and follow the normal mulle-objc memory rules).

### Common Pitfalls

- **Header drift on unboxing.** `-mulleCGColorValue` is implemented but *not*
  declared in `src/NSValue+CGColor.h`. If you need it from a clean compile unit,
  the correct fix is to add the declaration to the public header, not to
  scatter local forward declarations.
- **Wrong-payload unboxing.** Unboxing copies `sizeof( CGColor)` bytes blindly.
  Only unbox an `NSValue` that was produced by `+mulleValueWithCGColor:`;
  unboxing any other `NSValue` yields garbage or a crash.
- **Value copy, not reference.** `-mulleCGColorValue` returns a copy. Mutating
  the returned struct does not change the stored `NSValue`.
- **Scope of the library.** `CGColor` construction and manipulation live in
  `MulleCG`/`mulle-gfx`, not here. Import the MulleCG headers for
  `CGColorMakeWithRGBA()`, `CGColorMakeWithHexColor()`, etc.

### Idiomatic Usage

1. Build the color with a `MulleCG` constructor (e.g. `CGColorMakeWithRGBA`).
2. Box it with `[NSValue mulleValueWithCGColor:color]` when it must live in a
   collection or an object API.
3. Unbox with `-mulleCGColorValue` (mind the header drift) when it returns to
   drawing code.

## 6. Integration Examples

### Example 1: Boxing a `CGColor` into an `NSValue`

```objc
#import <MulleCGFoundation/MulleCGFoundation.h>

NSValue   *box( CGColor color)
{
   return( [NSValue mulleValueWithCGColor:color]);
}
```

### Example 2: Round-tripping a color through `NSValue`

```objc
#import <MulleCGFoundation/MulleCGFoundation.h>

// -mulleCGColorValue is implemented in src/NSValue+CGColor.m, but is not yet
// declared in the public header. Add the declaration there if you compile with
// strict selector checking.
void   check_roundtrip( void)
{
   NSValue   *value;
   CGColor   color;
   CGColor   restored;

   color    = CGColorMakeWithRGBA( 0.2, 0.4, 0.9, 1.0);
   value    = [NSValue mulleValueWithCGColor:color];
   restored = [value mulleCGColorValue];

   if( memcmp( &color, &restored, sizeof( CGColor)))
      mulle_printf( "roundtrip failed\n");
}
```

### Example 3: A named color palette in an `NSDictionary`

```objc
#import <MulleCGFoundation/MulleCGFoundation.h>

NSDictionary   *make_palette( void)
{
   NSMutableDictionary   *palette;

   palette = [NSMutableDictionary dictionary];

   [palette setObject:[NSValue mulleValueWithCGColor:CGColorMakeWithRGBA( 1.0, 0.0, 0.0, 1.0)]
               forKey:@"red"];
   [palette setObject:[NSValue mulleValueWithCGColor:CGColorMakeWithRGBA( 0.0, 1.0, 0.0, 1.0)]
               forKey:@"green"];
   [palette setObject:[NSValue mulleValueWithCGColor:CGColorMakeWithRGBA( 0.0, 0.0, 1.0, 1.0)]
               forKey:@"blue"];

   return( palette);
}

CGColor   lookup_color( NSDictionary *palette, NSString *name)
{
   NSValue   *value;

   value = [palette objectForKey:name];
   if( ! value)
      return( CGColorMakeWithRGBA( 0.0, 0.0, 0.0, 1.0));  // default black

   return( [value mulleCGColorValue]);
}
```

### Example 4: Reading the library version

```c
#include <MulleCGFoundation/MulleCGFoundation.h>

void   print_version( void)
{
   mulle_printf( "MulleCGFoundation %u.%u.%u\n",
                 MulleCGFoundation_get_version_major(),
                 MulleCGFoundation_get_version_minor(),
                 MulleCGFoundation_get_version_patch());
}
```

## 7. Dependencies

Direct `mulle-sde` dependencies (from `.mulle/etc/sourcetree/config`):

- `MulleCG` — provides the `CGColor` struct and all color construction and
  manipulation functions.
- `MulleFoundation` — provides `NSValue` and the Foundation collection classes
  used for boxing.
- `mulle-objc-tools` — build-time helper, configured `no-header`, `no-link`,
  `no-all-load`; it is not part of the public API surface.

Relationship to the wider tree: MulleCGFoundation sits above both `MulleCG`
(value type) and `MulleFoundation` (object/box type), and below anything in
`MulleUI` that needs to carry colors through Objective-C collections.
