#import "NSValue+CGColor.h"


@implementation NSValue( CGColor)

+ (NSValue *) mulleValueWithCGColor:(CGColor) color
{
   return( [self valueWithBytes:&color
                       objCType:@encode( CGColor)]);
}

- (CGColor) mulleCGColorValue
{
   CGColor   color;

   [self getValue:&color
             size:sizeof( CGColor)];
   return( color);
}


@end