# MulleCGFoundation

Part of [MulleUI](https://github.com/MulleUI) — UIKit-shaped modular GUI libraries for mulle-objc.

#### Part of [MulleUI](https://github.com/MulleUI) — UIKit-shaped modular GUI libraries for mulle-objc.

MulleCGFoundation bridges MulleCG types into the Objective-C Foundation world.
It provides `NSValue` boxing for `CGColor` and related types, so you can store
them in collections and use them with key-value coding.



| Release Version                                       | Release Notes  | AI Documentation
|-------------------------------------------------------|----------------|---------------
| ![Mulle kybernetiK tag](https://img.shields.io/github/tag/MulleUI/MulleCGFoundation.svg) [![Build Status](https://github.com/MulleUI/MulleCGFoundation/workflows/CI/badge.svg)](//github.com/MulleUI/MulleCGFoundation/actions) | [RELEASENOTES](RELEASENOTES.md) | [DeepWiki for MulleCGFoundation](https://deepwiki.com/MulleUI/MulleCGFoundation)




## Documentation & Guides

* [Coder Guide](asset/howto/coder/mulle-cg-foundation)
* [Debugger Guide](asset/howto/debugger/mulle-cg-foundation)
* [Verifier Guide](asset/howto/verifier/mulle-cg-foundation)




### You are here

![Overview](overview.dot.svg)





## Add

Use [mulle-sde](https://mulle-sde.github.io/) to add MulleCGFoundation to your project:

``` sh
mulle-sde add github:MulleUI/MulleCGFoundation
```

To only add the sources of MulleCGFoundation with dependency
sources use [clib](https://github.com/clibs/clib):


``` sh
clib install --out src/MulleUI MulleUI/MulleCGFoundation
```

Add `-isystem src/MulleUI` to your `CFLAGS` and compile all the sources that were downloaded with your project.


## Install

Use [mulle-sde](https://mulle-sde.github.io/) to build and install MulleCGFoundation and all dependencies:

``` sh
mulle-sde install --prefix /usr/local \
   https://github.com/MulleUI/MulleCGFoundation/archive/latest.tar.gz
```

### Manual Installation

Install the requirements:

| Requirements                                 | Description
|----------------------------------------------|-----------------------
| [MulleCG](https://github.com/MulleUI/MulleCG)             | Part of [MulleUI](https://github.com/MulleUI) — UIKit-shaped modular GUI libraries for mulle-objc.
| [MulleFoundation](https://github.com/MulleFoundation/MulleFoundation)             | 🧱 MulleFoundation amalgamates Foundations projects
| [mulle-objc-tools](https://github.com/mulle-objc/mulle-objc-tools)             | 📒 Lists mulle-objc runtime information contained in executables.

Download the latest [tar](https://github.com/MulleUI/MulleCGFoundation/archive/refs/tags/latest.tar.gz) or [zip](https://github.com/MulleUI/MulleCGFoundation/archive/refs/tags/latest.zip) archive and unpack it.

Install **MulleCGFoundation** into `/usr/local` with [cmake](https://cmake.org):

``` sh
PREFIX_DIR="/usr/local"
cmake -B build                               \
      -DMULLE_SDK_PATH="${PREFIX_DIR}"       \
      -DCMAKE_INSTALL_PREFIX="${PREFIX_DIR}" \
      -DCMAKE_PREFIX_PATH="${PREFIX_DIR}"    \
      -DCMAKE_BUILD_TYPE=Release &&
cmake --build build --config Release &&
cmake --install build --config Release
```


## Author

[Nat!](https://mulle-kybernetik.com/weblog) for Mulle kybernetiK  



