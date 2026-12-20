/* expect: 'T' is declared again as a typedef of another type: the first is on line 4 */
/* An enum is compatible with its integer type, but not the same type. */
enum E { A };
typedef enum E T;
typedef unsigned T;
