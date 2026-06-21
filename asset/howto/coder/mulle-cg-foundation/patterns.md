<!-- keywords: patterns, CGColor, NSValue, export, loader -->
# patterns

## Box `CGColor` only at Foundation boundaries

The documented happy path is: create or receive a `CGColor`, box it once, then store the `NSValue`.

```objc
CGColor   color;
NSValue   *value;

color = CGColorMakeWithRGBA( 1.0, 0.0, 0.0, 1.0);
value = [NSValue mulleValueWithCGColor:color];

[palette setObject:value
            forKey:@"accent"];
```

Use this shape for arrays, dictionaries, and other Foundation-only seams. Keep the rest of the code on raw `CGColor` values.

## Unbox once, then stay in `CGColor`

`src/NSValue+CGColor.m` copies the struct out with `getValue:size:`. Treat the result as a plain value and do subsequent work in `MulleCG`.

```objc
NSValue   *value;
CGColor   color;

value = [palette objectForKey:@"accent"];
color = [value mulleCGColorValue];

/* use color with MulleCG drawing code */
```

Comparison: unlike UIKit/AppKit color wrappers, this repo does not introduce an object color type of its own. The object boundary is still `NSValue`.

## Mirror the existing public-header shape for new bridge categories

When you add another Objective-C bridge header, follow the local public-header pattern:

```objc
#ifdef __has_include
# if __has_include( "NSValue.h")
#  import "NSValue.h"
# endif
#endif

#import "import.h"
```

That keeps dependency imports centralized in `src/generic/import.h` and avoids pulling private headers into the public surface.

## Export new headers through the umbrella path, not by hand

The umbrella header imports `src/reflect/_MulleCGFoundation-export.h`, and that generated file currently exports both the `NSValue` category and the `MulleObjCDeps` category.

For new public bridge code:

1. add the public header in `src/`
2. keep `src/MulleCGFoundation.h` as the stable umbrella
3. let the generated export header carry the full public list

Do not hand-edit files under `src/reflect/`.

## Keep loader glue separate from bridge logic

`src/generic/MulleObjCDeps+MulleCGFoundation.m` owns downstream Objective-C loader dependencies. Keep that category focused on startup wiring; keep boxing helpers in their own category source file.
