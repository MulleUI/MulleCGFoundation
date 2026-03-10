# MulleCGFoundation Library Documentation for AI
<!-- Keywords: bridge, CGColor, NSValue, Objective-C, Foundation -->

## 1. Introduction & Purpose

MulleCGFoundation is a minimal bridge library that connects the MulleCG graphics library with MulleFoundation's NSValue class. Its primary purpose is to enable wrapping and unwrapping of CGColor values in NSValue objects, allowing CGColor structs to be stored in Objective-C collections and passed through Foundation-based APIs. This library is part of the MulleUI ecosystem and serves as a critical integration point between the C-based MulleCG graphics primitives and Objective-C Foundation abstractions.

The library provides type-safe encapsulation of CGColor values using NSValue's generic boxing mechanism, making it possible to work with color values in contexts that require Objective-C objects rather than raw C structs.

## 2. Key Concepts & Design Philosophy

**Bridge Pattern**: MulleCGFoundation follows a bridge pattern, providing minimal glue code between two separate libraries without duplicating functionality. It does not define its own color types or operations; instead, it leverages CGColor from MulleCG and NSValue from MulleFoundation.

**Value Semantics**: CGColor is a value type (struct), not a reference type. The NSValue wrapper provides object semantics when needed (e.g., for use in NSArray, NSDictionary) while preserving the lightweight nature of the underlying color struct.

**Zero-Overhead Abstraction**: The bridge methods are thin wrappers that simply invoke NSValue's generic `valueWithBytes:objCType:` mechanism. There is no additional memory overhead beyond what NSValue itself requires.

**Type Safety**: The methods use `@encode(CGColor)` to ensure type information is preserved within NSValue, allowing for safe extraction of the color value later.

## 3. Core API & Data Structures

### 3.1. `NSValue+CGColor.h`

This is the only public header that consumers need to interact with. It extends NSValue with methods specifically for handling CGColor values.

#### Category `NSValue (CGColor)`

**Purpose**: Extends NSValue to support boxing and unboxing of CGColor structs.

**Class Methods**:

- **`+ (instancetype) mulleValueWithCGColor:(CGColor)color`**
  - **Purpose**: Creates a new NSValue instance containing a CGColor value.
  - **Parameters**: 
    - `color`: A CGColor struct (defined in MulleCG) containing RGBA components as floats (each 0.0-1.0).
  - **Returns**: An autoreleased NSValue object wrapping the color.
  - **Usage**: This is the primary way to box a CGColor for storage in collections or passing to APIs expecting objects.

**Instance Methods**:

- **`- (CGColor) mulleCGColorValue`**
  - **Purpose**: Extracts the CGColor value from an NSValue instance.
  - **Returns**: The CGColor struct stored in the NSValue.
  - **Usage**: Use this to unbox a previously wrapped CGColor value.
  - **Note**: This method will fail if called on an NSValue that does not contain a CGColor. Always ensure the NSValue was created with `mulleValueWithCGColor:`.

### 3.2. `MulleCGFoundation.h`

This is the main umbrella header for the library.

#### Version Information Functions

- **`MulleCGFoundation_get_version()`**
  - **Purpose**: Returns the library version as a 32-bit unsigned integer.
  - **Returns**: Version encoded as `(major << 20) | (minor << 8) | patch`.

- **`MulleCGFoundation_get_version_major()`**
  - **Purpose**: Returns the major version number.
  - **Returns**: Unsigned integer representing major version.

- **`MulleCGFoundation_get_version_minor()`**
  - **Purpose**: Returns the minor version number.
  - **Returns**: Unsigned integer representing minor version.

- **`MulleCGFoundation_get_version_patch()`**
  - **Purpose**: Returns the patch version number.
  - **Returns**: Unsigned integer representing patch version.

#### Version Constant

- **`MULLE_CG_FOUNDATION_VERSION`**
  - **Purpose**: Compile-time constant for version checking.
  - **Current Value**: `((0UL << 20) | (7 << 8) | 56)` = version 0.7.56

## 4. Performance Characteristics

**Boxing/Unboxing Overhead**: The `mulleValueWithCGColor:` method has O(1) time complexity. It performs a simple memory copy of the CGColor struct (16 bytes: 4 floats) into the NSValue's internal storage. The overhead is minimal—essentially one `memcpy` operation plus NSValue object allocation.

**Memory Usage**: Each NSValue wrapping a CGColor allocates:
- NSValue object overhead (typically 16-32 bytes depending on platform)
- Storage for the CGColor struct (16 bytes: 4 × float)
- Encoding string storage (small constant)

Total: approximately 48-64 bytes per wrapped color.

**Extraction Performance**: The `mulleCGColorValue` method is also O(1), performing a memory copy from NSValue's internal storage to the stack-allocated return value.

**Thread Safety**: NSValue itself is immutable once created, making the wrapped CGColor values thread-safe for read operations. The `mulleValueWithCGColor:` class method is thread-safe as it creates new instances. No external locking is required when using these APIs, as they do not maintain mutable shared state.

**Best Practice**: For tight loops or performance-critical code paths, work directly with CGColor structs rather than constantly boxing/unboxing through NSValue. Use NSValue wrapping primarily for storage and API boundaries that require Objective-C objects.

## 5. AI Usage Recommendations & Patterns

### Best Practices

- **Use NSValue wrapping only at API boundaries**: Keep your color manipulation code working with raw CGColor structs for performance. Only wrap in NSValue when you need to store colors in collections (NSArray, NSDictionary, NSSet) or pass them through Foundation APIs.

- **Naming convention**: Note the `mulle` prefix on the methods (`mulleValueWithCGColor:`, `mulleCGColorValue`). This distinguishes them from potential Apple compatibility methods and prevents naming conflicts.

- **Type safety**: Always use the typed methods rather than the generic NSValue APIs. Don't use `valueWithBytes:objCType:` directly for colors—use the provided category methods instead.

- **Memory management**: Follow standard Objective-C memory management rules. The `mulleValueWithCGColor:` class method returns an autoreleased object. In non-ARC code (which mulle-objc uses), you may need to explicitly retain if storing the value.

### Common Pitfalls

- **Don't unbox NSValues containing other types**: The `mulleCGColorValue` method assumes the NSValue contains a CGColor. Calling it on an NSValue containing a different type will result in undefined behavior or crashes.

- **CGColor is from MulleCG**: MulleCGFoundation doesn't define CGColor—it comes from the MulleCG dependency. Always include MulleCG headers (via the import chain) to access CGColor creation and manipulation functions.

- **Value semantics vs. reference semantics**: Remember that extracting a CGColor from NSValue gives you a copy of the struct, not a reference. Modifications to the extracted CGColor will not affect the value stored in the NSValue.

- **Don't use alloc/init for NSValue creation**: The category provides a class method (`+mulleValueWithCGColor:`). Use this instead of attempting to call `[[NSValue alloc] init...]`.

### Idiomatic Usage

The "mulle-sde way" for working with CGColor in Foundation contexts:

1. Create colors using MulleCG functions (e.g., `CGColorMakeWithRGBA`, `CGColorMakeWithHexColor`)
2. Box them with `+mulleValueWithCGColor:` when storing in collections
3. Unbox with `-mulleCGColorValue` when extracting for graphics operations
4. Perform all color manipulations using MulleCG functions on the unboxed CGColor structs

## 6. Integration Examples

### Example 1: Storing Colors in an NSArray

```objc
//
// Create a palette of colors and store them in an array
//
- (NSArray *) createColorPalette
{
   NSMutableArray   *palette;
   CGColor          color;
   NSValue          *value;
   
   palette = [NSMutableArray array];
   
   // Add red
   color = CGColorMakeWithRGBA( 1.0, 0.0, 0.0, 1.0);
   value = [NSValue mulleValueWithCGColor:color];
   [palette addObject:value];
   
   // Add green
   color = CGColorMakeWithRGBA( 0.0, 1.0, 0.0, 1.0);
   value = [NSValue mulleValueWithCGColor:color];
   [palette addObject:value];
   
   // Add blue
   color = CGColorMakeWithRGBA( 0.0, 0.0, 1.0, 1.0);
   value = [NSValue mulleValueWithCGColor:color];
   [palette addObject:value];
   
   return( palette);
}
```

### Example 2: Using Colors from an Array

```objc
//
// Extract and use colors from a stored palette
//
- (void) drawWithPalette:(NSArray *) palette
{
   NSValue          *value;
   CGColor          color;
   NSEnumerator     *rover;
   
   rover = [palette objectEnumerator];
   while( value = [rover nextObject])
   {
      color = [value mulleCGColorValue];
      
      // Use the color in drawing operations
      // For example, with MulleCG drawing context:
      // nvgFillColor( context, color);
      // nvgFill( context);
   }
}
```

### Example 3: Color Dictionary Mapping

```objc
//
// Store named colors in a dictionary for lookup
//
- (NSDictionary *) createNamedColorDictionary
{
   NSMutableDictionary   *colors;
   CGColor               color;
   
   colors = [NSMutableDictionary dictionary];
   
   // Add named colors
   color = CGColorMakeWithRGBA( 1.0, 0.0, 0.0, 1.0);
   [colors setObject:[NSValue mulleValueWithCGColor:color]
              forKey:@"red"];
   
   color = CGColorMakeWithHexColor( 0xFF6600FF);
   [colors setObject:[NSValue mulleValueWithCGColor:color]
              forKey:@"orange"];
   
   color = CGColorMakeWithHSLA( 0.33, 1.0, 0.5, 1.0);
   [colors setObject:[NSValue mulleValueWithCGColor:color]
              forKey:@"green"];
   
   return( colors);
}

- (CGColor) lookupColor:(NSString *) name 
           inDictionary:(NSDictionary *) colorDict
{
   NSValue   *value;
   CGColor   color;
   
   value = [colorDict objectForKey:name];
   if( ! value)
      return( CGColorMakeWithRGBA( 0.0, 0.0, 0.0, 1.0));  // default black
   
   color = [value mulleCGColorValue];
   return( color);
}
```

### Example 4: Convenience Category Extension

```objc
//
// Example of how you might extend NSArray to work with CGColor
// (This is not part of MulleCGFoundation, but shows idiomatic usage)
//
@interface NSArray (CGColorConvenience)

- (void) enumerateCGColorsUsingBlock:(void (^)(CGColor color, 
                                                NSUInteger idx, 
                                                BOOL *stop)) block;

@end

@implementation NSArray (CGColorConvenience)

- (void) enumerateCGColorsUsingBlock:(void (^)(CGColor color, 
                                                NSUInteger idx, 
                                                BOOL *stop)) block
{
   NSUInteger   i;
   NSUInteger   count;
   NSValue      *value;
   CGColor      color;
   BOOL         stop;
   
   stop  = NO;
   count = [self count];
   
   for( i = 0; i < count && ! stop; i++)
   {
      value = [self objectAtIndex:i];
      color = [value mulleCGColorValue];
      block( color, i, &stop);
   }
}

@end
```

## 7. Dependencies

MulleCGFoundation has the following direct dependencies:

- **MulleCG**: Provides the CGColor struct definition and all color manipulation functions. CGColor is typedef'd from `struct NVGcolor` (the nanovg color structure).
- **MulleFoundation**: Provides the NSValue class and Foundation framework functionality required for boxing/unboxing values.
- **mulle-objc-list**: Build infrastructure dependency (marked as `no-header`, `no-link` - used only for build configuration).

### Dependency Hierarchy

```
MulleCGFoundation
├── MulleCG (provides CGColor, color operations)
│   └── mulle-gfx (nanovg wrapper)
└── MulleFoundation (provides NSValue, Foundation classes)
    ├── MulleFoundationBase
    ├── MulleObjCOSFoundation
    ├── MulleObjCDecimalFoundation
    ├── MulleObjCCalendarFoundation
    └── MulleObjC
        └── mulle-objc-runtime
            └── mulle-core
```

### Key Transitive Dependencies

Through MulleCG, you also get access to:
- **mulle-gfx**: The nanovg graphics library wrapper
- **mulle-freetype**: Font rendering capabilities

These are not direct dependencies but are available through the MulleCG interface.
