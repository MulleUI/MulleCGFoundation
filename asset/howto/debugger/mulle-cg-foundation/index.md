<!-- keywords: debugger, mulle-cg-foundation, CGColor, NSValue, exports, dependencies -->
# mulle-cg-foundation

Use this when debugging public-surface regressions in this bridge library: `CGColor` boxing/unboxing, umbrella/export drift, or Objective-C loader dependency wiring.

## Understand first

```bash
mulle-sde api apropos CGColor
mulle-sde api apropos NSValue
mulle-sde api cat MulleCG
mulle-sde code search mulleValueWithCGColor
mulle-sde code search mulleCGColorValue
mulle-sde code search MULLE_CG_FOUNDATION_VERSION
mulle-sde code search MulleObjCDeps+MulleCGFoundation
```

## Local references

- `asset/dox/TOC.md`
- `src/MulleCGFoundation.h`
- `src/MulleCGFoundation.m`
- `src/NSValue+CGColor.h`
- `src/NSValue+CGColor.m`
- `src/generic/README.md`
- `src/generic/MulleObjCDeps+MulleCGFoundation.h`
- `src/generic/MulleObjCDeps+MulleCGFoundation.m`
- `src/reflect/_MulleCGFoundation-export.h`

## Main local surfaces

| Scenario | Check first | Local signal |
| --- | --- | --- |
| `CGColor` round-trip fails or a collection path crashes | `src/NSValue+CGColor.h`, `src/NSValue+CGColor.m`, `asset/dox/TOC.md` | The implementation boxes and unboxes by raw struct copy. The header only declares the boxer, while the docs and `.m` file also expose the unboxer. |
| Downstream code cannot see a public header or category | `src/MulleCGFoundation.h`, `src/reflect/_MulleCGFoundation-export.h` | The umbrella imports the generated export header; public-surface drift usually shows up here first. |
| Dependent library fails during Objective-C loader setup | `src/generic/MulleObjCDeps+MulleCGFoundation.h`, `src/generic/MulleObjCDeps+MulleCGFoundation.m` | The dependency category is intentionally public and returns the generated `objc-deps.inc` list. |
| Compile-time and runtime version checks disagree | `src/MulleCGFoundation.h`, `src/MulleCGFoundation.m` | The runtime getter is just `MULLE_CG_FOUNDATION_VERSION`; if versions drift, fix the macro/export path, not a hidden cache. |

## Primary local workflow

This repo is tiny, so debugger work is mostly drift hunting:

- decide whether the failure is bridge API drift, export drift, or loader drift
- compare `asset/dox/TOC.md` against the public header and the one implementation file
- treat generated reflect files as evidence of the exported surface, not as the place to author fixes

There are no checked-in demos, examples, or tests here, so the fastest reliable path is to triangulate between the docs, public headers, and the few implementation files above.

## Verify/report

Report the exact drift point, not just the symptom: missing declaration in `src/NSValue+CGColor.h`, missing export in `src/reflect/_MulleCGFoundation-export.h`, or stale loader wiring in `src/generic/MulleObjCDeps+MulleCGFoundation.m`.
