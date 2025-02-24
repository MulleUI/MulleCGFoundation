#import "import.h"

#include <stdint.h>

/*
 *  (c) 2024 nat <|ORGANIZATION|>
 *
 *  version:  major, minor, patch
 */
#define MULLE_CG_FOUNDATION_VERSION  ((0UL << 20) | (7 << 8) | 56)


static inline unsigned int   MulleCGFoundation_get_version_major( void)
{
   return( MULLE_CG_FOUNDATION_VERSION >> 20);
}


static inline unsigned int   MulleCGFoundation_get_version_minor( void)
{
   return( (MULLE_CG_FOUNDATION_VERSION >> 8) & 0xFFF);
}


static inline unsigned int   MulleCGFoundation_get_version_patch( void)
{
   return( MULLE_CG_FOUNDATION_VERSION & 0xFF);
}


MULLE_CG_FOUNDATION_GLOBAL
uint32_t   MulleCGFoundation_get_version( void);


#import "_MulleCGFoundation-export.h"

/*
   Add your library headers here for exposure to library
   consumers.
*/
// #import "MyClass.h"
