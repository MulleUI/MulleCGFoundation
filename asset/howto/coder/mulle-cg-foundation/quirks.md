<!-- keywords: quirks, pitfalls, CGColor, NSValue, export, MulleObjCDeps -->
# quirks

## Public header and implementation do not fully match

- `src/NSValue+CGColor.m` implements both `+mulleValueWithCGColor:` and `-mulleCGColorValue`.
- `src/NSValue+CGColor.h` only declares `+mulleValueWithCGColor:`.
- `asset/dox/TOC.md` documents the unboxer as part of the API anyway.

Treat `-mulleCGColorValue` as a real local surface with a header mismatch. If you need callers to use it cleanly, fix the public declaration instead of spreading local forward declarations.

## Boxing is a struct copy, not shared object state

- `+mulleValueWithCGColor:` delegates straight to `valueWithBytes:objCType:`.
- `-mulleCGColorValue` copies bytes back out with `getValue:size:`.
- Mutating a later `CGColor` local does not change the `NSValue`, and unboxing yields a copy.

This bridge is for transport and storage, not shared mutable color state.

## The public Objective-C include path is deliberate

- Public Objective-C headers use `src/generic/import.h`.
- `src/generic/README.md` explicitly says Objective-C headers should import `import.h` and sources should use the private variant.

Do not replace that pattern with direct dependency imports in public headers.

## Generated export files are not the authoring point

- `src/MulleCGFoundation.h` pulls in `src/reflect/_MulleCGFoundation-export.h`.
- The reflect files say edits will be lost.

If the exported header set changes, update it through normal mulle-sde file/export workflow and regenerate; do not patch `src/reflect/*` directly.

## `MulleObjCDeps+MulleCGFoundation` is public on purpose

The header comment in `src/generic/MulleObjCDeps+MulleCGFoundation.h` says downstream libraries need this category to declare their loader dependencies correctly. Do not hide it just because it looks like build glue.

## There are no local demos or tests to lean on

This repo currently has no checked-in demo/example/test paths for this surface. When behavior is unclear, the reliable local sources are:

- `asset/dox/TOC.md`
- `src/NSValue+CGColor.h`
- `src/NSValue+CGColor.m`
- `src/MulleCGFoundation.h`
