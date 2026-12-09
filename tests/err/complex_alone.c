/* expect: '_Complex' needs 'float', 'double' or 'long double' */
/* C99 has no complex type without its floating type; GCC reads it as double _Complex */
_Complex z;
