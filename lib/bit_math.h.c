/*
 * bit_math.h - Bit Manipulation Macros
 */

#ifndef BIT_MATH_H
#define BIT_MATH_H

#define SET_BIT(REG, BIT)       ((REG) |=  (1 << (BIT)))
#define CLR_BIT(REG, BIT)       ((REG) &= ~(1 << (BIT)))
#define TGL_BIT(REG, BIT)       ((REG) ^=  (1 << (BIT)))
#define GET_BIT(REG, BIT)       (((REG) >> (BIT)) & 1)

#define SET_BITS(REG, MASK)     ((REG) |=  (MASK))
#define CLR_BITS(REG, MASK)     ((REG) &= ~(MASK))
#define GET_BITS(REG, MASK)     ((REG) &   (MASK))

#endif /* BIT_MATH_H */