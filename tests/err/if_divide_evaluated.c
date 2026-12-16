/* expect: division by zero in '#if' */
/* the unevaluated part ends with its operand: this division is evaluated */
#if (0 && 1 / 0) || 1 / 0
#endif
