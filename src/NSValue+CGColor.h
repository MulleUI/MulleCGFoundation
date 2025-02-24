#ifdef __has_include
# if __has_include( "NSValue.h")
#  import "NSValue.h"
# endif
#endif

#import "import.h"

//
// UIColor is merely a factory for CGColor which is really the
// nanovg color struct
//
@interface NSValue( CGColor)

+ (instancetype) mulleValueWithCGColor:(CGColor) color;

@end

