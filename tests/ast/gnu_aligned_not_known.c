/* options: -std=gnu11 */
/* An aligned whose value isn't known yet, as chk reads no floating constant's, is still an integer constant: the typedef's alignment isn't known then either, as the enumerator shows, until a later aligned gives one. The kernel's call_single_data_t is aligned to the sizeof of a struct. */
typedef int later __attribute__((aligned((int) 8.0)));
typedef int known __attribute__((aligned((int) 8.0), aligned(4)));
typedef later again;
enum { LATER = _Alignof (later), KNOWN = _Alignof (known), AGAIN = __alignof__ (again) };
