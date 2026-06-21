<!-- keywords: CGColor, NSValue, exports, loader, diagnostics -->
# mulle-cg-foundation

Use this when a user's code fails at the `CGColor`/`NSValue` bridge or when the category seems to disappear from downstream Objective-C code.

## Understand first

```bash
mulle-sde api apropos CGColor
mulle-sde api apropos NSValue
mulle-sde code search mulleValueWithCGColor
mulle-sde code search mulleCGColorValue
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

## Main local checks

| Symptom | Check first | Local rule |
| --- | --- | --- |
| `mulleCGColorValue` is missing at compile time | `src/NSValue+CGColor.h`, `src/NSValue+CGColor.m`, `asset/dox/TOC.md` | The implementation and docs expose the unboxer, but the public header only declares `+mulleValueWithCGColor:`. |
| Unboxing crashes or yields garbage | `src/NSValue+CGColor.m`, `asset/dox/TOC.md` | `-mulleCGColorValue` does a raw `getValue:size:` copy of `sizeof( CGColor)`. Only call it on an `NSValue` created with `+mulleValueWithCGColor:`. |
| Downstream code cannot see the category or fails during load setup | `src/MulleCGFoundation.h`, `src/reflect/_MulleCGFoundation-export.h`, `src/generic/MulleObjCDeps+MulleCGFoundation.h` | Public visibility comes from the umbrella plus the generated export header, and loader dependencies are declared by the public `MulleObjCDeps` category. |
| Compile-time and runtime version checks disagree | `src/MulleCGFoundation.h`, `src/MulleCGFoundation.m` | The runtime getter just returns `MULLE_CG_FOUNDATION_VERSION`; version bugs here are surface drift, not hidden state. |

## Local verifier delta

There are no repo-specific trace environment variables, debug-only helper classes, or checked-in verification demos/tests in this repository. Verification is mostly source-surface triage:

- bridge misuse: compare the `NSValue( CGColor)` header, implementation, and TOC docs
- export drift: compare the umbrella header with `src/reflect/_MulleCGFoundation-export.h`
- loader drift: check the public `MulleObjCDeps( MulleCGFoundation)` category

Treat `src/reflect/_MulleCGFoundation-export.h` as generated evidence of the current export surface, not the place to author a fix.

## Verify/report

Report the exact drift point: missing `-mulleCGColorValue` declaration, unboxing of a non-`CGColor` `NSValue`, missing export from the generated umbrella surface, or stale Objective-C loader wiring.
