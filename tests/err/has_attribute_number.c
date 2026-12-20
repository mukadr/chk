/* options: -std=gnu11 */
/* expect: '__has_attribute' needs the name of an attribute, such as packed or gnu::packed */
/* Its operand, once macro-expanded, must be a name. */
#if __has_attribute(1)
#endif
