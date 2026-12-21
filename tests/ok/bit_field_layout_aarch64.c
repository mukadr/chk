/* options: -std=gnu11 --target=aarch64-linux */
/* The layout of bit-fields, as GCC gives it on this target, from which these numbers come, for structs made at random, some under #pragma pack: a bit-field goes at the next free bit, unless it would span more units of its type's alignment than its type has; under pack it never moves. A zero-width one moves the next member to its type's full alignment, even under pack. A named one aligns the struct as its type would; an unnamed one does on aarch64 alone. */
enum E { E0, E1 = 100 };
#pragma pack(push, 8)
struct S0 { long long b0 : 61; short m1; unsigned char  : 0; char m3; };
#pragma pack(pop)
#pragma pack(push, 8)
struct S1 { int m0; unsigned long  : 0; short b2 : 15; short b3 : 10; long  : 27; short m5; };
#pragma pack(pop)
#pragma pack(push, 2)
struct S2 { signed char b0 : 2; char m1[3]; char b2 : 1; char m3; _Bool b4 : 1; };
#pragma pack(pop)
#pragma pack(push, 4)
struct S3 { char b0 : 2; };
#pragma pack(pop)
#pragma pack(push, 8)
struct S4 { unsigned long long b0 : 58; int m1; unsigned  : 0; short  : 0; long long m4; char m5; unsigned b6 : 7; };
#pragma pack(pop)
#pragma pack(push, 1)
union S5 { unsigned short b0 : 3; short  : 0; long long b2 : 62; unsigned b3 : 10; long long b4 : 25; unsigned long  : 25; unsigned  : 0; };
#pragma pack(pop)
#pragma pack(push, 4)
union S6 { char m0[3]; long long  : 23; };
#pragma pack(pop)
#pragma pack(push, 8)
struct S7 { long long b0 : 36; char m1; unsigned b2 : 4; unsigned long b3 : 9; long b4 : 9; };
#pragma pack(pop)
#pragma pack(push, 4)
struct S8 { char  : 0; long  : 0; unsigned char b2 : 2; char b3 : 3; double m4; long  : 27; };
#pragma pack(pop)
#pragma pack(push, 1)
union S9 { unsigned b0 : 5; unsigned short b1 : 11; void * m2; unsigned long  : 0; char m4; };
#pragma pack(pop)
#pragma pack(push, 1)
struct S10 { short m0; long long b1 : 63; };
#pragma pack(pop)
#pragma pack(push, 2)
union S11 { int b0 : 29; unsigned b1 : 13; long m2; char m3[3]; int b4 : 9; };
#pragma pack(pop)
struct S12 { unsigned short b0 : 4; short b1 : 13; int b2 : 29; long long m3; char m4; unsigned short b5 : 10; };
#pragma pack(push, 8)
struct S13 { enum E b0 : 16; short m1; unsigned long long  : 48; short b3 : 9; };
#pragma pack(pop)
#pragma pack(push, 1)
union S14 { enum E b0 : 11; long m1; };
#pragma pack(pop)
union S15 { long b0 : 1; unsigned long b1 : 22; short  : 0; short m3; unsigned b4 : 20; double m5; };
struct S16 { signed char  : 0; int m9; };
#pragma pack(push, 4)
struct S17 { long m0; short m1; char b2 : 6; void * m3; };
#pragma pack(pop)
#pragma pack(push, 8)
union S18 { _Bool  : 0; unsigned long b1 : 11; long long m2; unsigned b3 : 14; };
#pragma pack(pop)
#pragma pack(push, 4)
union S19 { unsigned b0 : 1; char b1 : 7; short m2; _Bool b3 : 1; char m4[3]; };
#pragma pack(pop)
#pragma pack(push, 2)
struct S20 { long b0 : 7; unsigned short b1 : 1; char b2 : 6; };
#pragma pack(pop)
#pragma pack(push, 8)
struct S21 { unsigned long b0 : 13; char m1; unsigned b2 : 11; long m3; unsigned long b4 : 9; double m5; };
#pragma pack(pop)
#pragma pack(push, 4)
struct S22 { short  : 5; signed char b1 : 2; };
#pragma pack(pop)
#pragma pack(push, 2)
struct S23 { unsigned long long b0 : 13; int  : 0; };
#pragma pack(pop)
struct S24 { long m0; void * m1; char b2 : 8; short  : 6; short m4; };
#pragma pack(push, 8)
struct S25 { double m0; };
#pragma pack(pop)
#pragma pack(push, 4)
struct S26 { int  : 0; long m1; long b2 : 24; unsigned char  : 0; };
#pragma pack(pop)
#pragma pack(push, 1)
struct S27 { char m0[3]; short b1 : 11; signed char b2 : 3; int b3 : 24; char m4[3]; unsigned char  : 0; long  : 0; };
#pragma pack(pop)
struct S28 { unsigned short b0 : 10; long long b1 : 10; long m2; char m3[3]; char m4; };
#pragma pack(push, 2)
union S29 { unsigned long  : 0; unsigned  : 0; unsigned short  : 14; int m9; };
#pragma pack(pop)
struct S30 { unsigned long long  : 0; enum E  : 25; long b2 : 32; unsigned b3 : 27; unsigned short b4 : 10; unsigned short b5 : 10; };
#pragma pack(push, 2)
struct S31 { char m0[3]; int b1 : 4; double m2; short b3 : 16; };
#pragma pack(pop)
#pragma pack(push, 1)
struct S32 { void * m0; short b1 : 4; signed char b2 : 1; int b3 : 27; long long b4 : 47; unsigned char b5 : 3; unsigned short b6 : 12; };
#pragma pack(pop)
struct S33 { unsigned long long b0 : 31; unsigned long long b1 : 6; unsigned short b2 : 2; signed char b3 : 3; int b4 : 23; _Bool b5 : 1; };
struct S34 { long m0; _Bool b1 : 1; long long b2 : 24; signed char b3 : 6; long long b4 : 60; short m5; unsigned long long b6 : 39; };
#pragma pack(push, 2)
struct S35 { _Bool b0 : 1; long long b1 : 36; };
#pragma pack(pop)
#pragma pack(push, 4)
struct S36 { _Bool b0 : 1; char m1; };
#pragma pack(pop)
#pragma pack(push, 8)
struct S37 { long long b0 : 50; int m1; enum E b2 : 19; char  : 5; enum E b4 : 20; signed char  : 2; unsigned long long b6 : 13; };
#pragma pack(pop)
#pragma pack(push, 2)
struct S38 { double m0; char m1[3]; enum E b2 : 9; _Bool  : 0; };
#pragma pack(pop)
#pragma pack(push, 4)
struct S39 { unsigned  : 30; unsigned long b1 : 1; unsigned b2 : 16; char m3[3]; int b4 : 28; char b5 : 2; unsigned char b6 : 8; };
#pragma pack(pop)
struct S40 { unsigned char b0 : 4; unsigned long  : 12; enum E  : 31; };
#pragma pack(push, 4)
struct S41 { signed char b0 : 4; unsigned char  : 7; long long m2; char m3; short  : 16; short b5 : 6; };
#pragma pack(pop)
#pragma pack(push, 2)
struct S42 { long long m0; char b1 : 3; int m2; short m3; long long  : 13; signed char b5 : 5; };
#pragma pack(pop)
#pragma pack(push, 1)
struct S43 { long m0; unsigned  : 11; double m2; signed char b3 : 8; signed char b4 : 2; _Bool b5 : 1; unsigned b6 : 31; };
#pragma pack(pop)
#pragma pack(push, 1)
struct S44 { long m0; int m1; unsigned  : 20; short m3; short b4 : 4; void * m5; double m6; };
#pragma pack(pop)
#pragma pack(push, 1)
struct S45 { unsigned char b0 : 3; long b1 : 6; };
#pragma pack(pop)
union S46 { signed char  : 7; short b1 : 13; char m2; double m3; };
struct S47 { char m0; short b1 : 15; unsigned long b2 : 19; unsigned char b3 : 5; unsigned long  : 13; _Bool b5 : 1; };
#pragma pack(push, 1)
union S48 { long long b0 : 43; double m1; };
#pragma pack(pop)
struct S49 { int m0; long long b1 : 9; _Bool b2 : 1; char b3 : 6; };
_Static_assert(sizeof (struct S0) == 16 && _Alignof (struct S0) == 8, "S0 size");
_Static_assert(__builtin_offsetof (struct S0, m1) == 8, "S0 m1");
_Static_assert(__builtin_offsetof (struct S0, m3) == 10, "S0 m3");
_Static_assert(sizeof (struct S1) == 24 && _Alignof (struct S1) == 8, "S1 size");
_Static_assert(__builtin_offsetof (struct S1, m0) == 0, "S1 m0");
_Static_assert(__builtin_offsetof (struct S1, m5) == 16, "S1 m5");
_Static_assert(sizeof (struct S2) == 7 && _Alignof (struct S2) == 1, "S2 size");
_Static_assert(__builtin_offsetof (struct S2, m1) == 1, "S2 m1");
_Static_assert(__builtin_offsetof (struct S2, m3) == 5, "S2 m3");
_Static_assert(sizeof (struct S3) == 1 && _Alignof (struct S3) == 1, "S3 size");
_Static_assert(sizeof (struct S4) == 32 && _Alignof (struct S4) == 8, "S4 size");
_Static_assert(__builtin_offsetof (struct S4, m1) == 8, "S4 m1");
_Static_assert(__builtin_offsetof (struct S4, m4) == 16, "S4 m4");
_Static_assert(__builtin_offsetof (struct S4, m5) == 24, "S4 m5");
_Static_assert(sizeof (union S5) == 8 && _Alignof (union S5) == 4, "S5 size");
_Static_assert(sizeof (union S6) == 4 && _Alignof (union S6) == 4, "S6 size");
_Static_assert(__builtin_offsetof (union S6, m0) == 0, "S6 m0");
_Static_assert(sizeof (struct S7) == 16 && _Alignof (struct S7) == 8, "S7 size");
_Static_assert(__builtin_offsetof (struct S7, m1) == 5, "S7 m1");
_Static_assert(sizeof (struct S8) == 16 && _Alignof (struct S8) == 8, "S8 size");
_Static_assert(__builtin_offsetof (struct S8, m4) == 4, "S8 m4");
_Static_assert(sizeof (union S9) == 8 && _Alignof (union S9) == 8, "S9 size");
_Static_assert(__builtin_offsetof (union S9, m2) == 0, "S9 m2");
_Static_assert(__builtin_offsetof (union S9, m4) == 0, "S9 m4");
_Static_assert(sizeof (struct S10) == 10 && _Alignof (struct S10) == 1, "S10 size");
_Static_assert(__builtin_offsetof (struct S10, m0) == 0, "S10 m0");
_Static_assert(sizeof (union S11) == 8 && _Alignof (union S11) == 2, "S11 size");
_Static_assert(__builtin_offsetof (union S11, m2) == 0, "S11 m2");
_Static_assert(__builtin_offsetof (union S11, m3) == 0, "S11 m3");
_Static_assert(sizeof (struct S12) == 24 && _Alignof (struct S12) == 8, "S12 size");
_Static_assert(__builtin_offsetof (struct S12, m3) == 8, "S12 m3");
_Static_assert(__builtin_offsetof (struct S12, m4) == 16, "S12 m4");
_Static_assert(sizeof (struct S13) == 16 && _Alignof (struct S13) == 8, "S13 size");
_Static_assert(__builtin_offsetof (struct S13, m1) == 2, "S13 m1");
_Static_assert(sizeof (union S14) == 8 && _Alignof (union S14) == 1, "S14 size");
_Static_assert(__builtin_offsetof (union S14, m1) == 0, "S14 m1");
_Static_assert(sizeof (union S15) == 8 && _Alignof (union S15) == 8, "S15 size");
_Static_assert(__builtin_offsetof (union S15, m3) == 0, "S15 m3");
_Static_assert(__builtin_offsetof (union S15, m5) == 0, "S15 m5");
_Static_assert(sizeof (struct S16) == 4 && _Alignof (struct S16) == 4, "S16 size");
_Static_assert(__builtin_offsetof (struct S16, m9) == 0, "S16 m9");
_Static_assert(sizeof (struct S17) == 20 && _Alignof (struct S17) == 4, "S17 size");
_Static_assert(__builtin_offsetof (struct S17, m0) == 0, "S17 m0");
_Static_assert(__builtin_offsetof (struct S17, m1) == 8, "S17 m1");
_Static_assert(__builtin_offsetof (struct S17, m3) == 12, "S17 m3");
_Static_assert(sizeof (union S18) == 8 && _Alignof (union S18) == 8, "S18 size");
_Static_assert(__builtin_offsetof (union S18, m2) == 0, "S18 m2");
_Static_assert(sizeof (union S19) == 4 && _Alignof (union S19) == 4, "S19 size");
_Static_assert(__builtin_offsetof (union S19, m2) == 0, "S19 m2");
_Static_assert(__builtin_offsetof (union S19, m4) == 0, "S19 m4");
_Static_assert(sizeof (struct S20) == 2 && _Alignof (struct S20) == 2, "S20 size");
_Static_assert(sizeof (struct S21) == 32 && _Alignof (struct S21) == 8, "S21 size");
_Static_assert(__builtin_offsetof (struct S21, m1) == 2, "S21 m1");
_Static_assert(__builtin_offsetof (struct S21, m3) == 8, "S21 m3");
_Static_assert(__builtin_offsetof (struct S21, m5) == 24, "S21 m5");
_Static_assert(sizeof (struct S22) == 2 && _Alignof (struct S22) == 2, "S22 size");
_Static_assert(sizeof (struct S23) == 4 && _Alignof (struct S23) == 4, "S23 size");
_Static_assert(sizeof (struct S24) == 24 && _Alignof (struct S24) == 8, "S24 size");
_Static_assert(__builtin_offsetof (struct S24, m0) == 0, "S24 m0");
_Static_assert(__builtin_offsetof (struct S24, m1) == 8, "S24 m1");
_Static_assert(__builtin_offsetof (struct S24, m4) == 18, "S24 m4");
_Static_assert(sizeof (struct S25) == 8 && _Alignof (struct S25) == 8, "S25 size");
_Static_assert(__builtin_offsetof (struct S25, m0) == 0, "S25 m0");
_Static_assert(sizeof (struct S26) == 12 && _Alignof (struct S26) == 4, "S26 size");
_Static_assert(__builtin_offsetof (struct S26, m1) == 0, "S26 m1");
_Static_assert(sizeof (struct S27) == 16 && _Alignof (struct S27) == 8, "S27 size");
_Static_assert(__builtin_offsetof (struct S27, m0) == 0, "S27 m0");
_Static_assert(__builtin_offsetof (struct S27, m4) == 8, "S27 m4");
_Static_assert(sizeof (struct S28) == 24 && _Alignof (struct S28) == 8, "S28 size");
_Static_assert(__builtin_offsetof (struct S28, m2) == 8, "S28 m2");
_Static_assert(__builtin_offsetof (struct S28, m3) == 16, "S28 m3");
_Static_assert(__builtin_offsetof (struct S28, m4) == 19, "S28 m4");
_Static_assert(sizeof (union S29) == 8 && _Alignof (union S29) == 8, "S29 size");
_Static_assert(__builtin_offsetof (union S29, m9) == 0, "S29 m9");
_Static_assert(sizeof (struct S30) == 16 && _Alignof (struct S30) == 8, "S30 size");
_Static_assert(sizeof (struct S31) == 14 && _Alignof (struct S31) == 2, "S31 size");
_Static_assert(__builtin_offsetof (struct S31, m0) == 0, "S31 m0");
_Static_assert(__builtin_offsetof (struct S31, m2) == 4, "S31 m2");
_Static_assert(sizeof (struct S32) == 20 && _Alignof (struct S32) == 1, "S32 size");
_Static_assert(__builtin_offsetof (struct S32, m0) == 0, "S32 m0");
_Static_assert(sizeof (struct S33) == 16 && _Alignof (struct S33) == 8, "S33 size");
_Static_assert(sizeof (struct S34) == 32 && _Alignof (struct S34) == 8, "S34 size");
_Static_assert(__builtin_offsetof (struct S34, m0) == 0, "S34 m0");
_Static_assert(__builtin_offsetof (struct S34, m5) == 24, "S34 m5");
_Static_assert(sizeof (struct S35) == 6 && _Alignof (struct S35) == 2, "S35 size");
_Static_assert(sizeof (struct S36) == 2 && _Alignof (struct S36) == 1, "S36 size");
_Static_assert(__builtin_offsetof (struct S36, m1) == 1, "S36 m1");
_Static_assert(sizeof (struct S37) == 24 && _Alignof (struct S37) == 8, "S37 size");
_Static_assert(__builtin_offsetof (struct S37, m1) == 8, "S37 m1");
_Static_assert(sizeof (struct S38) == 14 && _Alignof (struct S38) == 2, "S38 size");
_Static_assert(__builtin_offsetof (struct S38, m0) == 0, "S38 m0");
_Static_assert(__builtin_offsetof (struct S38, m1) == 8, "S38 m1");
_Static_assert(sizeof (struct S39) == 16 && _Alignof (struct S39) == 4, "S39 size");
_Static_assert(__builtin_offsetof (struct S39, m3) == 6, "S39 m3");
_Static_assert(sizeof (struct S40) == 8 && _Alignof (struct S40) == 8, "S40 size");
_Static_assert(sizeof (struct S41) == 16 && _Alignof (struct S41) == 4, "S41 size");
_Static_assert(__builtin_offsetof (struct S41, m2) == 4, "S41 m2");
_Static_assert(__builtin_offsetof (struct S41, m3) == 12, "S41 m3");
_Static_assert(sizeof (struct S42) == 20 && _Alignof (struct S42) == 2, "S42 size");
_Static_assert(__builtin_offsetof (struct S42, m0) == 0, "S42 m0");
_Static_assert(__builtin_offsetof (struct S42, m2) == 10, "S42 m2");
_Static_assert(__builtin_offsetof (struct S42, m3) == 14, "S42 m3");
_Static_assert(sizeof (struct S43) == 24 && _Alignof (struct S43) == 1, "S43 size");
_Static_assert(__builtin_offsetof (struct S43, m0) == 0, "S43 m0");
_Static_assert(__builtin_offsetof (struct S43, m2) == 10, "S43 m2");
_Static_assert(sizeof (struct S44) == 34 && _Alignof (struct S44) == 1, "S44 size");
_Static_assert(__builtin_offsetof (struct S44, m0) == 0, "S44 m0");
_Static_assert(__builtin_offsetof (struct S44, m1) == 8, "S44 m1");
_Static_assert(__builtin_offsetof (struct S44, m3) == 15, "S44 m3");
_Static_assert(__builtin_offsetof (struct S44, m5) == 18, "S44 m5");
_Static_assert(__builtin_offsetof (struct S44, m6) == 26, "S44 m6");
_Static_assert(sizeof (struct S45) == 2 && _Alignof (struct S45) == 1, "S45 size");
_Static_assert(sizeof (union S46) == 8 && _Alignof (union S46) == 8, "S46 size");
_Static_assert(__builtin_offsetof (union S46, m2) == 0, "S46 m2");
_Static_assert(__builtin_offsetof (union S46, m3) == 0, "S46 m3");
_Static_assert(sizeof (struct S47) == 16 && _Alignof (struct S47) == 8, "S47 size");
_Static_assert(__builtin_offsetof (struct S47, m0) == 0, "S47 m0");
_Static_assert(sizeof (union S48) == 8 && _Alignof (union S48) == 1, "S48 size");
_Static_assert(__builtin_offsetof (union S48, m1) == 0, "S48 m1");
_Static_assert(sizeof (struct S49) == 8 && _Alignof (struct S49) == 8, "S49 size");
_Static_assert(__builtin_offsetof (struct S49, m0) == 0, "S49 m0");
struct T0 { int  : 1; unsigned long long b1 : 30; unsigned char b2 : 6; char m3; short  : 0; int b5 : 6; };
union T1 { signed char  : 7; unsigned  : 21; _Bool b2 : 1; long long b3 : 61; char  : 2; long long m5; };
struct T2 { char m0[3]; signed char b1 : 6; enum E b2 : 12; };
struct T3 { char b0 : 7; long long  : 0; unsigned char  : 0; unsigned b3 : 23; };
struct T4 { short b0 : 15; void * m1; unsigned char b2 : 6; long m3; char m4; };
struct T5 { int m0; char b1 : 4; int m2; int b3 : 18; unsigned long b4 : 32; long b5 : 11; char b6 : 8; };
struct T6 { char b0 : 1; char m1[3]; short b2 : 2; };
struct T7 { char m0[3]; signed char b1 : 4; int b2 : 25; };
union T8 { char  : 2; enum E b1 : 7; unsigned short b2 : 16; unsigned long b3 : 26; int b4 : 22; unsigned short b5 : 6; };
struct T9 { char b0 : 8; long long  : 31; short  : 0; unsigned short b3 : 14; };
struct T10 { _Bool b0 : 1; _Bool b1 : 1; };
union T11 { unsigned long b0 : 26; char b1 : 5; double m2; double m3; unsigned char b4 : 4; long  : 0; long long m6; };
struct T12 { unsigned b0 : 21; char b1 : 7; unsigned short b2 : 13; int m3; short  : 4; char  : 6; };
struct T13 { unsigned short b0 : 7; long long m1; enum E b2 : 11; long m3; long long m4; char b5 : 2; short b6 : 1; };
struct T14 { unsigned short  : 13; char m1; long long m2; unsigned char b3 : 6; char m4[3]; };
struct T15 { signed char b0 : 3; unsigned  : 0; char b2 : 1; long long b3 : 4; enum E b4 : 14; };
struct T16 { int b0 : 26; char b1 : 6; long b2 : 18; long b3 : 22; double m4; enum E b5 : 32; };
struct T17 { int  : 0; unsigned short b1 : 5; long b2 : 17; short m3; void * m4; unsigned long b5 : 18; };
struct T18 { double m0; void * m1; long long  : 27; };
struct T19 { unsigned char  : 6; char b1 : 2; unsigned short  : 16; unsigned char b3 : 4; long m4; };
struct T20 { unsigned long long b0 : 24; void * m1; long b2 : 30; };
struct T21 { long long b0 : 63; long long b1 : 44; char  : 0; unsigned short  : 10; unsigned long b4 : 21; char b5 : 8; unsigned char b6 : 7; };
struct T22 { int m0; };
struct T23 { long long m0; double m1; int m2; short m3; };
struct T24 { unsigned long b0 : 7; long long b1 : 8; long b2 : 26; };
struct T25 { enum E b0 : 26; double m1; unsigned char  : 0; long long m3; long m4; };
struct T26 { char m0[3]; enum E  : 3; int b2 : 23; };
union T27 { enum E b0 : 10; };
struct T28 { unsigned long  : 23; unsigned  : 0; long b2 : 21; char m3; enum E b4 : 14; };
union T29 { unsigned short  : 0; unsigned b1 : 3; unsigned long b2 : 1; double m3; char  : 4; };
struct T30 { short m0; signed char  : 7; double m2; char m3; int b4 : 4; double m5; };
struct T31 { long m0; signed char  : 8; long m2; long b3 : 25; };
struct T32 { int m0; unsigned char  : 8; unsigned long long b2 : 23; long b3 : 29; unsigned  : 11; int m5; unsigned char  : 0; };
struct T33 { long long b0 : 6; void * m1; int m2; signed char b3 : 8; unsigned long b4 : 32; long long m5; };
struct T34 { unsigned long long b0 : 11; unsigned long b1 : 2; unsigned long b2 : 13; int m3; unsigned long long b4 : 2; };
struct T35 { short  : 0; _Bool b1 : 1; short m2; char m3[3]; };
union T36 { char m0; signed char  : 0; double m2; };
struct T37 { unsigned long long b0 : 57; char m1[3]; char m2[3]; unsigned short b3 : 4; _Bool b4 : 1; int  : 0; };
union T38 { long  : 26; int m9; };
struct T39 { signed char b0 : 3; _Bool b1 : 1; _Bool  : 1; unsigned  : 12; };
_Static_assert(sizeof (struct T0) == 8 && _Alignof (struct T0) == 8, "T0 size");
_Static_assert(__builtin_offsetof (struct T0, m3) == 5, "T0 m3");
_Static_assert(sizeof (union T1) == 8 && _Alignof (union T1) == 8, "T1 size");
_Static_assert(__builtin_offsetof (union T1, m5) == 0, "T1 m5");
_Static_assert(sizeof (struct T2) == 8 && _Alignof (struct T2) == 4, "T2 size");
_Static_assert(__builtin_offsetof (struct T2, m0) == 0, "T2 m0");
_Static_assert(sizeof (struct T3) == 16 && _Alignof (struct T3) == 8, "T3 size");
_Static_assert(sizeof (struct T4) == 40 && _Alignof (struct T4) == 8, "T4 size");
_Static_assert(__builtin_offsetof (struct T4, m1) == 8, "T4 m1");
_Static_assert(__builtin_offsetof (struct T4, m3) == 24, "T4 m3");
_Static_assert(__builtin_offsetof (struct T4, m4) == 32, "T4 m4");
_Static_assert(sizeof (struct T5) == 24 && _Alignof (struct T5) == 8, "T5 size");
_Static_assert(__builtin_offsetof (struct T5, m0) == 0, "T5 m0");
_Static_assert(__builtin_offsetof (struct T5, m2) == 8, "T5 m2");
_Static_assert(sizeof (struct T6) == 6 && _Alignof (struct T6) == 2, "T6 size");
_Static_assert(__builtin_offsetof (struct T6, m1) == 1, "T6 m1");
_Static_assert(sizeof (struct T7) == 8 && _Alignof (struct T7) == 4, "T7 size");
_Static_assert(__builtin_offsetof (struct T7, m0) == 0, "T7 m0");
_Static_assert(sizeof (union T8) == 8 && _Alignof (union T8) == 8, "T8 size");
_Static_assert(sizeof (struct T9) == 8 && _Alignof (struct T9) == 8, "T9 size");
_Static_assert(sizeof (struct T10) == 1 && _Alignof (struct T10) == 1, "T10 size");
_Static_assert(sizeof (union T11) == 8 && _Alignof (union T11) == 8, "T11 size");
_Static_assert(__builtin_offsetof (union T11, m2) == 0, "T11 m2");
_Static_assert(__builtin_offsetof (union T11, m3) == 0, "T11 m3");
_Static_assert(__builtin_offsetof (union T11, m6) == 0, "T11 m6");
_Static_assert(sizeof (struct T12) == 16 && _Alignof (struct T12) == 4, "T12 size");
_Static_assert(__builtin_offsetof (struct T12, m3) == 8, "T12 m3");
_Static_assert(sizeof (struct T13) == 48 && _Alignof (struct T13) == 8, "T13 size");
_Static_assert(__builtin_offsetof (struct T13, m1) == 8, "T13 m1");
_Static_assert(__builtin_offsetof (struct T13, m3) == 24, "T13 m3");
_Static_assert(__builtin_offsetof (struct T13, m4) == 32, "T13 m4");
_Static_assert(sizeof (struct T14) == 24 && _Alignof (struct T14) == 8, "T14 size");
_Static_assert(__builtin_offsetof (struct T14, m1) == 2, "T14 m1");
_Static_assert(__builtin_offsetof (struct T14, m2) == 8, "T14 m2");
_Static_assert(__builtin_offsetof (struct T14, m4) == 17, "T14 m4");
_Static_assert(sizeof (struct T15) == 8 && _Alignof (struct T15) == 8, "T15 size");
_Static_assert(sizeof (struct T16) == 32 && _Alignof (struct T16) == 8, "T16 size");
_Static_assert(__builtin_offsetof (struct T16, m4) == 16, "T16 m4");
_Static_assert(sizeof (struct T17) == 24 && _Alignof (struct T17) == 8, "T17 size");
_Static_assert(__builtin_offsetof (struct T17, m3) == 4, "T17 m3");
_Static_assert(__builtin_offsetof (struct T17, m4) == 8, "T17 m4");
_Static_assert(sizeof (struct T18) == 24 && _Alignof (struct T18) == 8, "T18 size");
_Static_assert(__builtin_offsetof (struct T18, m0) == 0, "T18 m0");
_Static_assert(__builtin_offsetof (struct T18, m1) == 8, "T18 m1");
_Static_assert(sizeof (struct T19) == 16 && _Alignof (struct T19) == 8, "T19 size");
_Static_assert(__builtin_offsetof (struct T19, m4) == 8, "T19 m4");
_Static_assert(sizeof (struct T20) == 24 && _Alignof (struct T20) == 8, "T20 size");
_Static_assert(__builtin_offsetof (struct T20, m1) == 8, "T20 m1");
_Static_assert(sizeof (struct T21) == 24 && _Alignof (struct T21) == 8, "T21 size");
_Static_assert(sizeof (struct T22) == 4 && _Alignof (struct T22) == 4, "T22 size");
_Static_assert(__builtin_offsetof (struct T22, m0) == 0, "T22 m0");
_Static_assert(sizeof (struct T23) == 24 && _Alignof (struct T23) == 8, "T23 size");
_Static_assert(__builtin_offsetof (struct T23, m0) == 0, "T23 m0");
_Static_assert(__builtin_offsetof (struct T23, m1) == 8, "T23 m1");
_Static_assert(__builtin_offsetof (struct T23, m2) == 16, "T23 m2");
_Static_assert(__builtin_offsetof (struct T23, m3) == 20, "T23 m3");
_Static_assert(sizeof (struct T24) == 8 && _Alignof (struct T24) == 8, "T24 size");
_Static_assert(sizeof (struct T25) == 32 && _Alignof (struct T25) == 8, "T25 size");
_Static_assert(__builtin_offsetof (struct T25, m1) == 8, "T25 m1");
_Static_assert(__builtin_offsetof (struct T25, m3) == 16, "T25 m3");
_Static_assert(__builtin_offsetof (struct T25, m4) == 24, "T25 m4");
_Static_assert(sizeof (struct T26) == 8 && _Alignof (struct T26) == 4, "T26 size");
_Static_assert(__builtin_offsetof (struct T26, m0) == 0, "T26 m0");
_Static_assert(sizeof (union T27) == 4 && _Alignof (union T27) == 4, "T27 size");
_Static_assert(sizeof (struct T28) == 16 && _Alignof (struct T28) == 8, "T28 size");
_Static_assert(__builtin_offsetof (struct T28, m3) == 7, "T28 m3");
_Static_assert(sizeof (union T29) == 8 && _Alignof (union T29) == 8, "T29 size");
_Static_assert(__builtin_offsetof (union T29, m3) == 0, "T29 m3");
_Static_assert(sizeof (struct T30) == 32 && _Alignof (struct T30) == 8, "T30 size");
_Static_assert(__builtin_offsetof (struct T30, m0) == 0, "T30 m0");
_Static_assert(__builtin_offsetof (struct T30, m2) == 8, "T30 m2");
_Static_assert(__builtin_offsetof (struct T30, m3) == 16, "T30 m3");
_Static_assert(__builtin_offsetof (struct T30, m5) == 24, "T30 m5");
_Static_assert(sizeof (struct T31) == 32 && _Alignof (struct T31) == 8, "T31 size");
_Static_assert(__builtin_offsetof (struct T31, m0) == 0, "T31 m0");
_Static_assert(__builtin_offsetof (struct T31, m2) == 16, "T31 m2");
_Static_assert(sizeof (struct T32) == 24 && _Alignof (struct T32) == 8, "T32 size");
_Static_assert(__builtin_offsetof (struct T32, m0) == 0, "T32 m0");
_Static_assert(__builtin_offsetof (struct T32, m5) == 16, "T32 m5");
_Static_assert(sizeof (struct T33) == 40 && _Alignof (struct T33) == 8, "T33 size");
_Static_assert(__builtin_offsetof (struct T33, m1) == 8, "T33 m1");
_Static_assert(__builtin_offsetof (struct T33, m2) == 16, "T33 m2");
_Static_assert(__builtin_offsetof (struct T33, m5) == 32, "T33 m5");
_Static_assert(sizeof (struct T34) == 16 && _Alignof (struct T34) == 8, "T34 size");
_Static_assert(__builtin_offsetof (struct T34, m3) == 4, "T34 m3");
_Static_assert(sizeof (struct T35) == 8 && _Alignof (struct T35) == 2, "T35 size");
_Static_assert(__builtin_offsetof (struct T35, m2) == 2, "T35 m2");
_Static_assert(__builtin_offsetof (struct T35, m3) == 4, "T35 m3");
_Static_assert(sizeof (union T36) == 8 && _Alignof (union T36) == 8, "T36 size");
_Static_assert(__builtin_offsetof (union T36, m0) == 0, "T36 m0");
_Static_assert(__builtin_offsetof (union T36, m2) == 0, "T36 m2");
_Static_assert(sizeof (struct T37) == 16 && _Alignof (struct T37) == 8, "T37 size");
_Static_assert(__builtin_offsetof (struct T37, m1) == 8, "T37 m1");
_Static_assert(__builtin_offsetof (struct T37, m2) == 11, "T37 m2");
_Static_assert(sizeof (union T38) == 8 && _Alignof (union T38) == 8, "T38 size");
_Static_assert(__builtin_offsetof (union T38, m9) == 0, "T38 m9");
_Static_assert(sizeof (struct T39) == 4 && _Alignof (struct T39) == 4, "T39 size");
