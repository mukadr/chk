/* options: -std=gnu11 --target=aarch64-linux */
/* GNU C's packed, on structs and on members, made at random, some under #pragma pack, as GCC lays them out on this target, from which these numbers come: a packed member is 1-aligned, and a packed bit-field never moves to a unit of its type; but under #pragma pack a bit-field aligns the struct as its type would, capped by the pack, packed or not. A zero-width one keeps its type's alignment. */
enum E { E0, E1 = 100 };
struct S0 { unsigned short  : 2; long long b1 : 16; enum E b2 : 21; long b3 : 7; unsigned long long b4 : 59; unsigned long long b5 : 6 __attribute__((packed)); enum E b6 : 29; };
#pragma pack(push, 8)
struct S1 { unsigned b0 : 25; short  : 12; short b2 : 5 __attribute__((packed)); };
#pragma pack(pop)
#pragma pack(push, 8)
struct S2 { long b0 : 30; signed char b1 : 5; long m2; } __attribute__((packed));
#pragma pack(pop)
#pragma pack(push, 4)
struct S3 { char m0; char b1 : 3 __attribute__((packed)); long long b2 : 20 __attribute__((packed)); short m3; unsigned long b4 : 11; } __attribute__((packed));
#pragma pack(pop)
#pragma pack(push, 2)
struct S4 { signed char b0 : 5; double m1; unsigned char b2 : 7; };
#pragma pack(pop)
#pragma pack(push, 2)
union S5 { char m0; unsigned long  : 0; enum E b2 : 27 __attribute__((packed)); } __attribute__((packed));
#pragma pack(pop)
#pragma pack(push, 1)
union S6 { int m0; double m1; };
#pragma pack(pop)
struct S7 { short m0 __attribute__((packed)); };
#pragma pack(push, 8)
struct S8 { short m0; } __attribute__((packed));
#pragma pack(pop)
union S9 { long long b0 : 21; signed char b1 : 4; long  : 0; char m3[3]; int m4; unsigned b5 : 13; unsigned char  : 6; };
#pragma pack(push, 2)
union S10 { unsigned short b0 : 15; unsigned long long b1 : 7; unsigned  : 10; char m3[3]; int  : 5; unsigned long  : 25; } __attribute__((packed));
#pragma pack(pop)
#pragma pack(push, 1)
struct S11 { char  : 2; int m9; };
#pragma pack(pop)
#pragma pack(push, 1)
struct S12 { long long b0 : 17; long long b1 : 34; unsigned long  : 10 __attribute__((packed)); unsigned short  : 0; void * m4; } __attribute__((packed));
#pragma pack(pop)
struct S13 { char b0 : 2; double m1; char b2 : 3; _Bool b3 : 1; _Bool b4 : 1; };
#pragma pack(push, 4)
union S14 { enum E  : 21; unsigned long long b1 : 9; long m2; char b3 : 1; long b4 : 19; long b5 : 28; };
#pragma pack(pop)
#pragma pack(push, 4)
struct S15 { unsigned short b0 : 8 __attribute__((packed)); double m1; long long  : 51; char  : 2; };
#pragma pack(pop)
#pragma pack(push, 1)
struct S16 { short m0; double m1; unsigned char b2 : 6; long m3; } __attribute__((packed));
#pragma pack(pop)
struct S17 { short m0; unsigned b1 : 31; char m2; void * m3; long m4 __attribute__((packed)); };
#pragma pack(push, 1)
union S18 { short m0; int b1 : 25; } __attribute__((packed));
#pragma pack(pop)
#pragma pack(push, 4)
struct S19 { short b0 : 3; long long b1 : 28; };
#pragma pack(pop)
#pragma pack(push, 8)
struct S20 { unsigned long b0 : 10; unsigned  : 0; short b2 : 6; long long  : 0 __attribute__((packed)); double m4; char m5 __attribute__((packed)); signed char  : 0; };
#pragma pack(pop)
#pragma pack(push, 1)
struct S21 { long long b0 : 36; unsigned long b1 : 20; long long m2; };
#pragma pack(pop)
#pragma pack(push, 8)
union S22 { enum E b0 : 9; enum E b1 : 7; int b2 : 15; enum E b3 : 8; long b4 : 24 __attribute__((packed)); } __attribute__((packed));
#pragma pack(pop)
#pragma pack(push, 1)
struct S23 { char b0 : 5; long long  : 13 __attribute__((packed)); unsigned long long b2 : 45 __attribute__((packed)); long  : 0; char b4 : 6; long m5; };
#pragma pack(pop)
#pragma pack(push, 4)
struct S24 { short b0 : 11 __attribute__((packed)); long b1 : 25 __attribute__((packed)); unsigned  : 2; } __attribute__((packed));
#pragma pack(pop)
struct S25 { long long  : 62; long long m1; };
struct S26 { int b0 : 28; unsigned char b1 : 3; int b2 : 32; unsigned b3 : 18; unsigned short b4 : 16; char  : 0; char b6 : 4; };
struct S27 { long long m0; long b1 : 20; char m2; signed char b3 : 5; double m4; unsigned b5 : 10; unsigned long long b6 : 30; };
#pragma pack(push, 8)
struct S28 { char b0 : 7 __attribute__((packed)); double m1 __attribute__((packed)); short  : 0; long m3; };
#pragma pack(pop)
#pragma pack(push, 4)
struct S29 { _Bool b0 : 1 __attribute__((packed)); unsigned long long  : 0; unsigned short  : 0; long m3; unsigned  : 0; char b5 : 3; } __attribute__((packed));
#pragma pack(pop)
union S30 { enum E b0 : 5; char b1 : 6; unsigned short b2 : 8; char m3[3] __attribute__((packed)); unsigned long b4 : 22; _Bool  : 0; };
#pragma pack(push, 2)
struct S31 { double m0; unsigned short b1 : 10; void * m2; unsigned long b3 : 14; };
#pragma pack(pop)
#pragma pack(push, 4)
struct S32 { short  : 2; int m9; } __attribute__((packed));
#pragma pack(pop)
#pragma pack(push, 8)
union S33 { int b0 : 5; long long b1 : 58; };
#pragma pack(pop)
#pragma pack(push, 8)
struct S34 { unsigned long long b0 : 53; char m1[3]; } __attribute__((packed));
#pragma pack(pop)
struct S35 { unsigned b0 : 31; int m1; char b2 : 4 __attribute__((packed)); int b3 : 16; };
#pragma pack(push, 4)
struct S36 { void * m0; };
#pragma pack(pop)
#pragma pack(push, 1)
union S37 { unsigned b0 : 9 __attribute__((packed)); long b1 : 21 __attribute__((packed)); };
#pragma pack(pop)
#pragma pack(push, 1)
union S38 { char m0[3] __attribute__((packed)); enum E b1 : 22; long  : 0; };
#pragma pack(pop)
#pragma pack(push, 1)
struct S39 { unsigned long b0 : 24; unsigned long b1 : 7; char b2 : 2 __attribute__((packed)); int b3 : 6; _Bool  : 1; unsigned  : 0 __attribute__((packed)); unsigned long long b6 : 31 __attribute__((packed)); };
#pragma pack(pop)
struct S40 { short b0 : 15; int b1 : 27; long long  : 0 __attribute__((packed)); enum E b3 : 24; };
struct S41 { long m0; } __attribute__((packed));
#pragma pack(push, 2)
struct S42 { unsigned long long b0 : 1; unsigned char b1 : 2 __attribute__((packed)); long long m2; signed char b3 : 8; _Bool b4 : 1; };
#pragma pack(pop)
#pragma pack(push, 4)
struct S43 { unsigned long long b0 : 5; long long b1 : 6; int b2 : 19; enum E b3 : 19; long b4 : 18; int b5 : 31; } __attribute__((packed));
#pragma pack(pop)
struct S44 { enum E  : 1; long long m1; };
struct S45 { unsigned long b0 : 4; short m1 __attribute__((packed)); unsigned long long b2 : 3; long b3 : 3; unsigned char b4 : 2; };
#pragma pack(push, 8)
struct S46 { long  : 0; int m9; };
#pragma pack(pop)
#pragma pack(push, 4)
struct S47 { char m0[3] __attribute__((packed)); unsigned char b1 : 4; long m2; enum E b3 : 14 __attribute__((packed)); };
#pragma pack(pop)
#pragma pack(push, 2)
union S48 { char m0[3]; unsigned b1 : 19; };
#pragma pack(pop)
#pragma pack(push, 8)
struct S49 { signed char b0 : 4; long long m1; char m2; short b3 : 15; long long m4; };
#pragma pack(pop)
#pragma pack(push, 8)
struct S50 { long long m0 __attribute__((packed)); signed char  : 0; };
#pragma pack(pop)
#pragma pack(push, 1)
struct S51 { short b0 : 8; int  : 0 __attribute__((packed)); short m2; } __attribute__((packed));
#pragma pack(pop)
#pragma pack(push, 2)
struct S52 { unsigned char b0 : 6; } __attribute__((packed));
#pragma pack(pop)
struct S53 { unsigned char  : 8; long b1 : 32; _Bool  : 1; char b3 : 2 __attribute__((packed)); } __attribute__((packed));
#pragma pack(push, 8)
union S54 { unsigned long  : 27; int m9; };
#pragma pack(pop)
#pragma pack(push, 8)
struct S55 { char m0[3]; unsigned long b1 : 28 __attribute__((packed)); };
#pragma pack(pop)
#pragma pack(push, 8)
struct S56 { enum E b0 : 13; short  : 1; unsigned  : 0; long long b3 : 19; unsigned long  : 31; long m5; };
#pragma pack(pop)
#pragma pack(push, 4)
struct S57 { char m0[3]; unsigned  : 14; char b2 : 1 __attribute__((packed)); };
#pragma pack(pop)
struct S58 { _Bool  : 0; long long m1; long m2; char b3 : 6; };
struct S59 { long long m0; int m1; char m2[3]; unsigned long b3 : 5; char b4 : 7; long m5; enum E b6 : 2; };
_Static_assert(sizeof (struct S0) == 24 && _Alignof (struct S0) == 8, "S0 size");
_Static_assert(sizeof (struct S1) == 8 && _Alignof (struct S1) == 4, "S1 size");
_Static_assert(sizeof (struct S2) == 16 && _Alignof (struct S2) == 8, "S2 size");
_Static_assert(__builtin_offsetof (struct S2, m2) == 5, "S2 m2");
_Static_assert(sizeof (struct S3) == 8 && _Alignof (struct S3) == 4, "S3 size");
_Static_assert(__builtin_offsetof (struct S3, m0) == 0, "S3 m0");
_Static_assert(__builtin_offsetof (struct S3, m3) == 4, "S3 m3");
_Static_assert(sizeof (struct S4) == 12 && _Alignof (struct S4) == 2, "S4 size");
_Static_assert(__builtin_offsetof (struct S4, m1) == 2, "S4 m1");
_Static_assert(sizeof (union S5) == 8 && _Alignof (union S5) == 8, "S5 size");
_Static_assert(__builtin_offsetof (union S5, m0) == 0, "S5 m0");
_Static_assert(sizeof (union S6) == 8 && _Alignof (union S6) == 1, "S6 size");
_Static_assert(__builtin_offsetof (union S6, m0) == 0, "S6 m0");
_Static_assert(__builtin_offsetof (union S6, m1) == 0, "S6 m1");
_Static_assert(sizeof (struct S7) == 2 && _Alignof (struct S7) == 1, "S7 size");
_Static_assert(__builtin_offsetof (struct S7, m0) == 0, "S7 m0");
_Static_assert(sizeof (struct S8) == 2 && _Alignof (struct S8) == 1, "S8 size");
_Static_assert(__builtin_offsetof (struct S8, m0) == 0, "S8 m0");
_Static_assert(sizeof (union S9) == 8 && _Alignof (union S9) == 8, "S9 size");
_Static_assert(__builtin_offsetof (union S9, m3) == 0, "S9 m3");
_Static_assert(__builtin_offsetof (union S9, m4) == 0, "S9 m4");
_Static_assert(sizeof (union S10) == 4 && _Alignof (union S10) == 2, "S10 size");
_Static_assert(__builtin_offsetof (union S10, m3) == 0, "S10 m3");
_Static_assert(sizeof (struct S11) == 5 && _Alignof (struct S11) == 1, "S11 size");
_Static_assert(__builtin_offsetof (struct S11, m9) == 1, "S11 m9");
_Static_assert(sizeof (struct S12) == 16 && _Alignof (struct S12) == 2, "S12 size");
_Static_assert(__builtin_offsetof (struct S12, m4) == 8, "S12 m4");
_Static_assert(sizeof (struct S13) == 24 && _Alignof (struct S13) == 8, "S13 size");
_Static_assert(__builtin_offsetof (struct S13, m1) == 8, "S13 m1");
_Static_assert(sizeof (union S14) == 8 && _Alignof (union S14) == 4, "S14 size");
_Static_assert(__builtin_offsetof (union S14, m2) == 0, "S14 m2");
_Static_assert(sizeof (struct S15) == 20 && _Alignof (struct S15) == 4, "S15 size");
_Static_assert(__builtin_offsetof (struct S15, m1) == 4, "S15 m1");
_Static_assert(sizeof (struct S16) == 19 && _Alignof (struct S16) == 1, "S16 size");
_Static_assert(__builtin_offsetof (struct S16, m0) == 0, "S16 m0");
_Static_assert(__builtin_offsetof (struct S16, m1) == 2, "S16 m1");
_Static_assert(__builtin_offsetof (struct S16, m3) == 11, "S16 m3");
_Static_assert(sizeof (struct S17) == 32 && _Alignof (struct S17) == 8, "S17 size");
_Static_assert(__builtin_offsetof (struct S17, m0) == 0, "S17 m0");
_Static_assert(__builtin_offsetof (struct S17, m2) == 8, "S17 m2");
_Static_assert(__builtin_offsetof (struct S17, m3) == 16, "S17 m3");
_Static_assert(__builtin_offsetof (struct S17, m4) == 24, "S17 m4");
_Static_assert(sizeof (union S18) == 4 && _Alignof (union S18) == 1, "S18 size");
_Static_assert(__builtin_offsetof (union S18, m0) == 0, "S18 m0");
_Static_assert(sizeof (struct S19) == 4 && _Alignof (struct S19) == 4, "S19 size");
_Static_assert(sizeof (struct S20) == 24 && _Alignof (struct S20) == 8, "S20 size");
_Static_assert(__builtin_offsetof (struct S20, m4) == 8, "S20 m4");
_Static_assert(__builtin_offsetof (struct S20, m5) == 16, "S20 m5");
_Static_assert(sizeof (struct S21) == 15 && _Alignof (struct S21) == 1, "S21 size");
_Static_assert(__builtin_offsetof (struct S21, m2) == 7, "S21 m2");
_Static_assert(sizeof (union S22) == 8 && _Alignof (union S22) == 8, "S22 size");
_Static_assert(sizeof (struct S23) == 24 && _Alignof (struct S23) == 8, "S23 size");
_Static_assert(__builtin_offsetof (struct S23, m5) == 9, "S23 m5");
_Static_assert(sizeof (struct S24) == 8 && _Alignof (struct S24) == 4, "S24 size");
_Static_assert(sizeof (struct S25) == 16 && _Alignof (struct S25) == 8, "S25 size");
_Static_assert(__builtin_offsetof (struct S25, m1) == 8, "S25 m1");
_Static_assert(sizeof (struct S26) == 16 && _Alignof (struct S26) == 4, "S26 size");
_Static_assert(sizeof (struct S27) == 32 && _Alignof (struct S27) == 8, "S27 size");
_Static_assert(__builtin_offsetof (struct S27, m0) == 0, "S27 m0");
_Static_assert(__builtin_offsetof (struct S27, m2) == 11, "S27 m2");
_Static_assert(__builtin_offsetof (struct S27, m4) == 16, "S27 m4");
_Static_assert(sizeof (struct S28) == 24 && _Alignof (struct S28) == 8, "S28 size");
_Static_assert(__builtin_offsetof (struct S28, m1) == 1, "S28 m1");
_Static_assert(__builtin_offsetof (struct S28, m3) == 16, "S28 m3");
_Static_assert(sizeof (struct S29) == 24 && _Alignof (struct S29) == 8, "S29 size");
_Static_assert(__builtin_offsetof (struct S29, m3) == 8, "S29 m3");
_Static_assert(sizeof (union S30) == 8 && _Alignof (union S30) == 8, "S30 size");
_Static_assert(__builtin_offsetof (union S30, m3) == 0, "S30 m3");
_Static_assert(sizeof (struct S31) == 20 && _Alignof (struct S31) == 2, "S31 size");
_Static_assert(__builtin_offsetof (struct S31, m0) == 0, "S31 m0");
_Static_assert(__builtin_offsetof (struct S31, m2) == 10, "S31 m2");
_Static_assert(sizeof (struct S32) == 6 && _Alignof (struct S32) == 2, "S32 size");
_Static_assert(__builtin_offsetof (struct S32, m9) == 1, "S32 m9");
_Static_assert(sizeof (union S33) == 8 && _Alignof (union S33) == 8, "S33 size");
_Static_assert(sizeof (struct S34) == 16 && _Alignof (struct S34) == 8, "S34 size");
_Static_assert(__builtin_offsetof (struct S34, m1) == 7, "S34 m1");
_Static_assert(sizeof (struct S35) == 12 && _Alignof (struct S35) == 4, "S35 size");
_Static_assert(__builtin_offsetof (struct S35, m1) == 4, "S35 m1");
_Static_assert(sizeof (struct S36) == 8 && _Alignof (struct S36) == 4, "S36 size");
_Static_assert(__builtin_offsetof (struct S36, m0) == 0, "S36 m0");
_Static_assert(sizeof (union S37) == 3 && _Alignof (union S37) == 1, "S37 size");
_Static_assert(sizeof (union S38) == 8 && _Alignof (union S38) == 8, "S38 size");
_Static_assert(__builtin_offsetof (union S38, m0) == 0, "S38 m0");
_Static_assert(sizeof (struct S39) == 12 && _Alignof (struct S39) == 4, "S39 size");
_Static_assert(sizeof (struct S40) == 16 && _Alignof (struct S40) == 8, "S40 size");
_Static_assert(sizeof (struct S41) == 8 && _Alignof (struct S41) == 1, "S41 size");
_Static_assert(__builtin_offsetof (struct S41, m0) == 0, "S41 m0");
_Static_assert(sizeof (struct S42) == 12 && _Alignof (struct S42) == 2, "S42 size");
_Static_assert(__builtin_offsetof (struct S42, m2) == 2, "S42 m2");
_Static_assert(sizeof (struct S43) == 16 && _Alignof (struct S43) == 4, "S43 size");
_Static_assert(sizeof (struct S44) == 16 && _Alignof (struct S44) == 8, "S44 size");
_Static_assert(__builtin_offsetof (struct S44, m1) == 8, "S44 m1");
_Static_assert(sizeof (struct S45) == 8 && _Alignof (struct S45) == 8, "S45 size");
_Static_assert(__builtin_offsetof (struct S45, m1) == 1, "S45 m1");
_Static_assert(sizeof (struct S46) == 8 && _Alignof (struct S46) == 8, "S46 size");
_Static_assert(__builtin_offsetof (struct S46, m9) == 0, "S46 m9");
_Static_assert(sizeof (struct S47) == 16 && _Alignof (struct S47) == 4, "S47 size");
_Static_assert(__builtin_offsetof (struct S47, m0) == 0, "S47 m0");
_Static_assert(__builtin_offsetof (struct S47, m2) == 4, "S47 m2");
_Static_assert(sizeof (union S48) == 4 && _Alignof (union S48) == 2, "S48 size");
_Static_assert(__builtin_offsetof (union S48, m0) == 0, "S48 m0");
_Static_assert(sizeof (struct S49) == 32 && _Alignof (struct S49) == 8, "S49 size");
_Static_assert(__builtin_offsetof (struct S49, m1) == 8, "S49 m1");
_Static_assert(__builtin_offsetof (struct S49, m2) == 16, "S49 m2");
_Static_assert(__builtin_offsetof (struct S49, m4) == 24, "S49 m4");
_Static_assert(sizeof (struct S50) == 8 && _Alignof (struct S50) == 1, "S50 size");
_Static_assert(__builtin_offsetof (struct S50, m0) == 0, "S50 m0");
_Static_assert(sizeof (struct S51) == 8 && _Alignof (struct S51) == 4, "S51 size");
_Static_assert(__builtin_offsetof (struct S51, m2) == 4, "S51 m2");
_Static_assert(sizeof (struct S52) == 1 && _Alignof (struct S52) == 1, "S52 size");
_Static_assert(sizeof (struct S53) == 6 && _Alignof (struct S53) == 1, "S53 size");
_Static_assert(sizeof (union S54) == 8 && _Alignof (union S54) == 8, "S54 size");
_Static_assert(__builtin_offsetof (union S54, m9) == 0, "S54 m9");
_Static_assert(sizeof (struct S55) == 8 && _Alignof (struct S55) == 8, "S55 size");
_Static_assert(__builtin_offsetof (struct S55, m0) == 0, "S55 m0");
_Static_assert(sizeof (struct S56) == 24 && _Alignof (struct S56) == 8, "S56 size");
_Static_assert(__builtin_offsetof (struct S56, m5) == 16, "S56 m5");
_Static_assert(sizeof (struct S57) == 8 && _Alignof (struct S57) == 4, "S57 size");
_Static_assert(__builtin_offsetof (struct S57, m0) == 0, "S57 m0");
_Static_assert(sizeof (struct S58) == 24 && _Alignof (struct S58) == 8, "S58 size");
_Static_assert(__builtin_offsetof (struct S58, m1) == 0, "S58 m1");
_Static_assert(__builtin_offsetof (struct S58, m2) == 8, "S58 m2");
_Static_assert(sizeof (struct S59) == 40 && _Alignof (struct S59) == 8, "S59 size");
_Static_assert(__builtin_offsetof (struct S59, m0) == 0, "S59 m0");
_Static_assert(__builtin_offsetof (struct S59, m1) == 8, "S59 m1");
_Static_assert(__builtin_offsetof (struct S59, m2) == 12, "S59 m2");
_Static_assert(__builtin_offsetof (struct S59, m5) == 24, "S59 m5");
