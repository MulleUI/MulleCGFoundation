<!-- keywords: mulle-cg-foundation, CGColor, NSValue, umbrella, version, dependencies -->
# mulle-cg-foundation

Use this bundle when you touch the public bridge between `MulleCG` colors and `MulleFoundation` values, or when you change what this library exports to downstream Objective-C code.

## Understand first

```bash
mulle-sde api apropos CGColor
mulle-sde api apropos NSValue
mulle-sde api cat MulleCG
mulle-sde api cat MulleFoundation
mulle-sde code search mulleValueWithCGColor
mulle-sde code search MulleObjCDeps
```

## Local references

- `asset/dox/TOC.md`
- `src/MulleCGFoundation.h`
- `src/NSValue+CGColor.h`
- `src/NSValue+CGColor.m`
- `src/generic/import.h`
- `src/generic/README.md`
- `src/generic/MulleObjCDeps+MulleCGFoundation.h`
- `src/generic/MulleObjCDeps+MulleCGFoundation.m`
- `src/reflect/_MulleCGFoundation-export.h`

## Main local surfaces

| Scenario | Use | Local rule |
| --- | --- | --- |
| Put a `CGColor` into Foundation collections | `NSValue( CGColor)` | The public bridge is a thin category; keep call sites on the typed helper instead of open-coded `valueWithBytes:objCType:`. |
| Get a `CGColor` back out | `-mulleCGColorValue` in `src/NSValue+CGColor.m` | The repo implements a typed unboxer, but the public header currently only declares the boxer. Treat that mismatch as a local quirk. |
| Add another exported Objective-C bridge | `src/MulleCGFoundation.h` + generated export header | Public headers import `import.h`; exports flow through `src/reflect/_MulleCGFoundation-export.h`, not ad-hoc includes. |
| Change startup or downstream loader wiring | `MulleObjCDeps( MulleCGFoundation)` | The dependency category is intentionally public so dependent libraries can declare loader dependencies. |
| Change version surface | `MULLE_CG_FOUNDATION_VERSION` and `MulleCGFoundation_get_version*` | Keep compile-time and runtime version entry points aligned. |

## Primary local workflow

This repository is a very small bridge library. Most coding work falls into one of two buckets:

- extend or use the typed `NSValue`/`CGColor` boxing surface
- maintain the umbrella/export/loader glue that makes the bridge visible to downstream code

Stay thin. The local code does not add color math or drawing logic; it boxes a `CGColor`, exposes headers through the umbrella, and advertises Objective-C dependencies to consumers.

## Verify/report

If you change public headers or loader wiring, re-check the exported surface through `src/MulleCGFoundation.h`, `src/reflect/_MulleCGFoundation-export.h`, and `asset/dox/TOC.md`. In this repo, header/export drift is a more likely regression than algorithmic breakage.
