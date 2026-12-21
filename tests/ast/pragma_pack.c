/* GCC's #pragma pack: no member of a struct defined after it is aligned to more than its value, until another says otherwise. push saves the value in effect, pop gives it back, and pack() stops it. A value that isn't 1, 2, 4, 8 or 16 is ignored, as GCC warns. The tree shows the value each body was defined under. */
struct none { char c; int i; };
#pragma pack(push, 1)
struct one { char c; int i; };
#pragma pack(push)
#pragma pack(4)
struct four { char c; long l; };
#pragma pack(pop)
struct still_one { char c; int i; };
#pragma pack(pop)
struct none_again { char c; int i; };
#pragma pack(2)
union two { char c; int i; };
#pragma pack()
struct none_after_empty { char c; int i; };
#pragma pack(3)
struct three_ignored { char c; int i; };
#pragma pack(pop)
struct pop_with_nothing_saved { char c; int i; };
#pragma pack(push, 8)
#pragma pack(16)
enum not_a_struct { E };
