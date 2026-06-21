<!-- keywords: quirks, debugger, CGColor, NSValue, exports, loader -->
# quirks

## Header, implementation, and docs disagree on the unboxer

- `src/NSValue+CGColor.m` implements `-mulleCGColorValue`.
- `asset/dox/TOC.md` documents it as public API.
- `src/NSValue+CGColor.h` does not declare it.

This is the first thing to check when a caller can box a `CGColor` but cannot call the typed unboxer cleanly.

## The bridge is just a struct copy

- `+mulleValueWithCGColor:` calls `valueWithBytes:objCType:`.
- `-mulleCGColorValue` calls `getValue:size:`.

There is no shared mutable object behind the bridge. If behavior changes after boxing, look at the caller's later `CGColor` handling, not at retained state inside this library.

## Generated reflect files are evidence, not the source of truth

- `src/MulleCGFoundation.h` imports `src/reflect/_MulleCGFoundation-export.h`.
- The reflect header says edits will be regenerated away.

Use the generated file to confirm what the library exports right now, but debug authoring mistakes back in the real public headers and mulle-sde reflect workflow.

## `MulleObjCDeps+MulleCGFoundation` is public by design

The header comment in `src/generic/MulleObjCDeps+MulleCGFoundation.h` says downstream libraries need this category to declare loader dependencies correctly. Do not treat it as accidental build glue when debugging missing-load problems.

## `import.h` vs `import-private.h` matters here

`src/generic/README.md` says Objective-C headers should import `import.h`, while sources use the private variant. If a debug session finds direct dependency imports leaking into a public header, that is local surface drift.

## There are no local demos or tests to reproduce against

This repo has no checked-in demo/example/test paths for the bridge. The dependable local evidence is the docs plus the small public/implementation file set above.
