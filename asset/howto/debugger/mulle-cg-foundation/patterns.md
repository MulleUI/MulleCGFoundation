<!-- keywords: patterns, debugger, CGColor, NSValue, exports, loader -->
# patterns

## Trace a `CGColor` bridge failure declaration-to-copy-site

For anything involving arrays, dictionaries, or boxed colors, read these in order:

1. `src/NSValue+CGColor.h`
2. `src/NSValue+CGColor.m`
3. `asset/dox/TOC.md`

The concrete local pattern is small:

```objc
value = [NSValue mulleValueWithCGColor:color];
color = [value mulleCGColorValue];
```

If a caller uses that shape but still fails, the likely bug is header drift or wrong `NSValue` contents, not hidden bridge state.

## Debug public-surface issues from the umbrella outward

When a downstream compile fails, start at the stable umbrella and only then inspect generated exports:

1. `src/MulleCGFoundation.h`
2. `src/reflect/_MulleCGFoundation-export.h`
3. the concrete header such as `src/NSValue+CGColor.h`

This repo keeps the public API small and explicit. If the umbrella/export pair is right, the remaining bug is usually in the specific category declaration.

## Treat loader failures as `MulleObjCDeps` problems first

If a dependent library loads without this bridge's Objective-C dependencies, inspect the public dependency category instead of the color bridge:

```objc
@interface MulleObjCDeps( MulleCGFoundation)
+ (struct _mulle_objc_dependency *) dependencies;
@end
```

Then check `src/generic/MulleObjCDeps+MulleCGFoundation.m` for the generated `objc-deps.inc` inclusion and terminator entry. The local loader path is isolated on purpose.

## Use the version macro as the single source of truth

For reported version mismatches, trace from the macro first:

```objc
#define MULLE_CG_FOUNDATION_VERSION  ((0UL << 20) | (7 << 8) | 56)
```

`src/MulleCGFoundation.m` returns that macro directly, so a mismatch report should focus on header/export/package drift, not on runtime state inside the library.
