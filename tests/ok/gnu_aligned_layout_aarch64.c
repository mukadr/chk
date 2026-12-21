/* options: -std=gnu11 --target=aarch64-linux */
/* GNU C's aligned, on structs and on members made at random, with packed and #pragma pack, as GCC lays them out on this target, from which these numbers come: aligned on a member raises its alignment, never lowers it, unless the member is packed, when it gives it exactly; of several, the largest. On a struct it raises the struct's alignment; of several, the last, as on a typedef. #pragma pack caps them all. aligned alone is 16. */
enum E { E0, E1 = 100 };
struct S0 { unsigned char b0 : 5; long long m1; short m2; _Bool b3 : 1; int  : 0; long b5 : 6; } __attribute__((aligned(8)));
#pragma pack(push, 8)
struct S1 { long long b0 : 59; };
#pragma pack(pop)
#pragma pack(push, 1)
struct S2 { short b0 : 1; } __attribute__((packed));
#pragma pack(pop)
#pragma pack(push, 1)
struct S3 { _Bool b0 : 1; };
#pragma pack(pop)
struct S4 { long long m0; char m1[3]; unsigned long b2 : 31; enum E b3 : 23; char m4[3] __attribute__((packed)); signed char b5 : 6; short m6; } __attribute__((packed)) __attribute__((aligned(8)));
#pragma pack(push, 1)
struct S5 { enum E  : 7; _Bool b1 : 1; unsigned b2 : 15; void * m3 __attribute__((aligned(8))); } __attribute__((aligned(16)));
#pragma pack(pop)
struct S6 { enum E b0 : 24; unsigned short b1 : 13; char m2; } __attribute__((aligned));
#pragma pack(push, 8)
struct S7 { _Bool b0 : 1; int b1 : 3; unsigned long long b2 : 55 __attribute__((packed)); double m3 __attribute__((packed)); } __attribute__((aligned(4)));
#pragma pack(pop)
#pragma pack(push, 4)
union S8 { long b0 : 13; int m1; unsigned b2 : 28 __attribute__((packed)); unsigned long b3 : 12; _Bool b4 : 1; char m5; } __attribute__((packed));
#pragma pack(pop)
#pragma pack(push, 2)
struct S9 { int m0; short b1 : 4; } __attribute__((packed)) __attribute__((aligned(2)));
#pragma pack(pop)
#pragma pack(push, 8)
struct S10 { enum E b0 : 31; unsigned short b1 : 5; long long m2; short m3 __attribute__((packed)) __attribute__((aligned)); char m4 __attribute__((aligned(2))); unsigned char b5 : 1; };
#pragma pack(pop)
#pragma pack(push, 8)
struct S11 { unsigned short  : 0 __attribute__((packed)); unsigned long long b1 : 48; unsigned long  : 29; } __attribute__((packed)) __attribute__((aligned(16))) __attribute__((aligned(16)));
#pragma pack(pop)
struct S12 { long long b0 : 26; };
#pragma pack(push, 4)
struct S13 { short b0 : 8; char m1[3]; } __attribute__((packed)) __attribute__((aligned(1)));
#pragma pack(pop)
#pragma pack(push, 2)
struct S14 { long b0 : 28; };
#pragma pack(pop)
struct S15 { char m0[3]; unsigned char  : 6; unsigned long long b2 : 21 __attribute__((packed)); };
struct S16 { long b0 : 30 __attribute__((packed)); long m1 __attribute__((packed)) __attribute__((aligned(16))); } __attribute__((aligned(32)));
struct S17 { signed char b0 : 1 __attribute__((packed)); long  : 2; int b2 : 2; long long  : 0; char m4[3]; unsigned long  : 31 __attribute__((packed)); } __attribute__((packed)) __attribute__((aligned(16)));
#pragma pack(push, 4)
struct S18 { unsigned long b0 : 6; unsigned b1 : 8; long b2 : 21 __attribute__((packed)); };
#pragma pack(pop)
#pragma pack(push, 1)
struct S19 { long m0; } __attribute__((packed));
#pragma pack(pop)
union S20 { unsigned long b0 : 29 __attribute__((packed)); short  : 11 __attribute__((packed)); void * m2 __attribute__((aligned(8))); char m3[3] __attribute__((packed)); };
#pragma pack(push, 4)
struct S21 { long long m0 __attribute__((packed)); unsigned b1 : 19; long m2; double m3 __attribute__((packed)); unsigned char b4 : 2 __attribute__((packed)); short m5 __attribute__((aligned(16))); double m6; } __attribute__((packed));
#pragma pack(pop)
struct S22 { signed char b0 : 3; unsigned char b1 : 8; _Bool b2 : 1 __attribute__((packed)); char m3; void * m4 __attribute__((packed)); };
struct S23 { unsigned short  : 0; unsigned  : 19; unsigned b2 : 2; long b3 : 4; } __attribute__((packed));
struct S24 { int  : 26; long long b1 : 61; signed char b2 : 2; };
#pragma pack(push, 2)
struct S25 { double m0 __attribute__((packed)); } __attribute__((aligned));
#pragma pack(pop)
#pragma pack(push, 1)
struct S26 { _Bool b0 : 1 __attribute__((packed)); char m1[3]; unsigned char  : 6; } __attribute__((aligned(2)));
#pragma pack(pop)
struct S27 { short b0 : 7; char b1 : 4 __attribute__((packed)); unsigned long b2 : 30; void * m3; int m4 __attribute__((aligned)); } __attribute__((aligned(1))) __attribute__((aligned(4)));
#pragma pack(push, 8)
struct S28 { long  : 0; void * m1; unsigned short b2 : 3; long long m3; signed char b4 : 4; short m5 __attribute__((aligned)); short m6; };
#pragma pack(pop)
#pragma pack(push, 4)
union S29 { long  : 31; signed char  : 8; double m2; char m3[3]; unsigned long long b4 : 9; unsigned char b5 : 8; unsigned long b6 : 22; } __attribute__((aligned(2))) __attribute__((aligned(2)));
#pragma pack(pop)
#pragma pack(push, 2)
union S30 { signed char b0 : 2 __attribute__((packed)); unsigned short b1 : 11; } __attribute__((packed));
#pragma pack(pop)
struct S31 { double m0; long b1 : 29; } __attribute__((packed)) __attribute__((aligned));
struct S32 { unsigned char  : 0; char b1 : 6; char b2 : 2; void * m3; };
#pragma pack(push, 1)
struct S33 { double m0 __attribute__((aligned(32))) __attribute__((aligned(2))); enum E b1 : 4; long b2 : 23; enum E b3 : 12; long long m4 __attribute__((packed)); unsigned char b5 : 8 __attribute__((packed)); int b6 : 30; };
#pragma pack(pop)
union S34 { short m0 __attribute__((aligned)); } __attribute__((aligned(8)));
#pragma pack(push, 2)
struct S35 { unsigned short b0 : 2; double m1; enum E b2 : 28; char m3; int b4 : 15; double m5 __attribute__((aligned(8))); short m6 __attribute__((aligned(1))); } __attribute__((packed)) __attribute__((aligned));
#pragma pack(pop)
#pragma pack(push, 8)
struct S36 { unsigned long b0 : 11; unsigned b1 : 22; unsigned b2 : 10; char m3[3] __attribute__((aligned(8))); unsigned long long b4 : 2; long m5; unsigned short b6 : 12; } __attribute__((packed)) __attribute__((aligned));
#pragma pack(pop)
#pragma pack(push, 4)
struct S37 { char m0[3] __attribute__((aligned(1))); long b1 : 30 __attribute__((packed)); long b2 : 14; long long b3 : 37; short b4 : 4; long  : 15; char m6; } __attribute__((packed));
#pragma pack(pop)
struct S38 { enum E b0 : 19; unsigned long long b1 : 27 __attribute__((packed)); int  : 0; unsigned long b3 : 17; };
struct S39 { char b0 : 6; unsigned short  : 15; };
#pragma pack(push, 2)
struct S40 { int b0 : 4; int m1; unsigned short b2 : 1; };
#pragma pack(pop)
#pragma pack(push, 8)
struct S41 { unsigned long b0 : 20 __attribute__((packed)); } __attribute__((aligned(2)));
#pragma pack(pop)
#pragma pack(push, 8)
struct S42 { long long b0 : 64; signed char b1 : 8; unsigned short b2 : 1 __attribute__((packed)); double m3; short b4 : 14; unsigned b5 : 10; } __attribute__((packed));
#pragma pack(pop)
#pragma pack(push, 8)
struct S43 { unsigned b0 : 32; } __attribute__((packed));
#pragma pack(pop)
struct S44 { long  : 0; char b1 : 8; short m2; signed char b3 : 4; };
struct S45 { int b0 : 32; long long b1 : 39; };
struct S46 { int b0 : 9; char m1[3]; } __attribute__((aligned));
#pragma pack(push, 2)
struct S47 { int  : 0; long m1; short b2 : 2; } __attribute__((packed));
#pragma pack(pop)
#pragma pack(push, 8)
struct S48 { int b0 : 24; int b1 : 10; short m2; } __attribute__((packed)) __attribute__((aligned(8)));
#pragma pack(pop)
#pragma pack(push, 2)
struct S49 { char m0; } __attribute__((packed)) __attribute__((aligned));
#pragma pack(pop)
#pragma pack(push, 2)
struct S50 { enum E b0 : 23; short b1 : 5; } __attribute__((aligned(2))) __attribute__((aligned(16)));
#pragma pack(pop)
struct S51 { short b0 : 3; } __attribute__((packed)) __attribute__((aligned(1)));
#pragma pack(push, 4)
struct S52 { _Bool b0 : 1 __attribute__((packed)); enum E b1 : 10 __attribute__((packed)); } __attribute__((packed)) __attribute__((aligned(1))) __attribute__((aligned(8)));
#pragma pack(pop)
#pragma pack(push, 2)
struct S53 { int b0 : 32; int m1; unsigned char b2 : 6 __attribute__((packed)); } __attribute__((packed));
#pragma pack(pop)
#pragma pack(push, 2)
struct S54 { unsigned char b0 : 7; char b1 : 1; unsigned long long b2 : 44; signed char b3 : 1 __attribute__((packed)); short m4 __attribute__((aligned)); signed char b5 : 7; long m6; } __attribute__((packed));
#pragma pack(pop)
#pragma pack(push, 4)
struct S55 { short b0 : 8; };
#pragma pack(pop)
struct S56 { long long m0 __attribute__((aligned(2))) __attribute__((aligned(4))); long m1; _Bool b2 : 1; unsigned b3 : 6; unsigned char  : 0 __attribute__((packed)); _Bool b5 : 1; int b6 : 3; };
#pragma pack(push, 4)
union S57 { unsigned long b0 : 14; enum E b1 : 20; void * m2; char m3[3]; int b4 : 18; long m5 __attribute__((aligned(1))); signed char b6 : 6 __attribute__((packed)); };
#pragma pack(pop)
struct S58 { double m0 __attribute__((packed)); unsigned long  : 0 __attribute__((packed)); void * m2; long long m3 __attribute__((aligned)); char m4 __attribute__((aligned)); unsigned b5 : 16; long m6 __attribute__((packed)); } __attribute__((packed)) __attribute__((aligned(4)));
#pragma pack(push, 2)
struct S59 { enum E b0 : 7; } __attribute__((packed));
#pragma pack(pop)
_Static_assert(sizeof (struct S0) == 24 && _Alignof (struct S0) == 8, "S0 size");
_Static_assert(__builtin_offsetof (struct S0, m1) == 8, "S0 m1");
_Static_assert(__builtin_offsetof (struct S0, m2) == 16, "S0 m2");
_Static_assert(sizeof (struct S1) == 8 && _Alignof (struct S1) == 8, "S1 size");
_Static_assert(sizeof (struct S2) == 1 && _Alignof (struct S2) == 1, "S2 size");
_Static_assert(sizeof (struct S3) == 1 && _Alignof (struct S3) == 1, "S3 size");
_Static_assert(sizeof (struct S4) == 24 && _Alignof (struct S4) == 8, "S4 size");
_Static_assert(__builtin_offsetof (struct S4, m0) == 0, "S4 m0");
_Static_assert(__builtin_offsetof (struct S4, m1) == 8, "S4 m1");
_Static_assert(__builtin_offsetof (struct S4, m4) == 18, "S4 m4");
_Static_assert(__builtin_offsetof (struct S4, m6) == 22, "S4 m6");
_Static_assert(sizeof (struct S5) == 16 && _Alignof (struct S5) == 16, "S5 size");
_Static_assert(__builtin_offsetof (struct S5, m3) == 3, "S5 m3");
_Static_assert(sizeof (struct S6) == 16 && _Alignof (struct S6) == 16, "S6 size");
_Static_assert(__builtin_offsetof (struct S6, m2) == 6, "S6 m2");
_Static_assert(sizeof (struct S7) == 16 && _Alignof (struct S7) == 8, "S7 size");
_Static_assert(__builtin_offsetof (struct S7, m3) == 8, "S7 m3");
_Static_assert(sizeof (union S8) == 4 && _Alignof (union S8) == 4, "S8 size");
_Static_assert(__builtin_offsetof (union S8, m1) == 0, "S8 m1");
_Static_assert(__builtin_offsetof (union S8, m5) == 0, "S8 m5");
_Static_assert(sizeof (struct S9) == 6 && _Alignof (struct S9) == 2, "S9 size");
_Static_assert(__builtin_offsetof (struct S9, m0) == 0, "S9 m0");
_Static_assert(sizeof (struct S10) == 24 && _Alignof (struct S10) == 8, "S10 size");
_Static_assert(__builtin_offsetof (struct S10, m2) == 8, "S10 m2");
_Static_assert(__builtin_offsetof (struct S10, m3) == 16, "S10 m3");
_Static_assert(__builtin_offsetof (struct S10, m4) == 18, "S10 m4");
_Static_assert(sizeof (struct S11) == 16 && _Alignof (struct S11) == 16, "S11 size");
_Static_assert(sizeof (struct S12) == 8 && _Alignof (struct S12) == 8, "S12 size");
_Static_assert(sizeof (struct S13) == 4 && _Alignof (struct S13) == 2, "S13 size");
_Static_assert(__builtin_offsetof (struct S13, m1) == 1, "S13 m1");
_Static_assert(sizeof (struct S14) == 4 && _Alignof (struct S14) == 2, "S14 size");
_Static_assert(sizeof (struct S15) == 7 && _Alignof (struct S15) == 1, "S15 size");
_Static_assert(__builtin_offsetof (struct S15, m0) == 0, "S15 m0");
_Static_assert(sizeof (struct S16) == 32 && _Alignof (struct S16) == 32, "S16 size");
_Static_assert(__builtin_offsetof (struct S16, m1) == 16, "S16 m1");
_Static_assert(sizeof (struct S17) == 16 && _Alignof (struct S17) == 16, "S17 size");
_Static_assert(__builtin_offsetof (struct S17, m4) == 8, "S17 m4");
_Static_assert(sizeof (struct S18) == 8 && _Alignof (struct S18) == 4, "S18 size");
_Static_assert(sizeof (struct S19) == 8 && _Alignof (struct S19) == 1, "S19 size");
_Static_assert(__builtin_offsetof (struct S19, m0) == 0, "S19 m0");
_Static_assert(sizeof (union S20) == 8 && _Alignof (union S20) == 8, "S20 size");
_Static_assert(__builtin_offsetof (union S20, m2) == 0, "S20 m2");
_Static_assert(__builtin_offsetof (union S20, m3) == 0, "S20 m3");
_Static_assert(sizeof (struct S21) == 40 && _Alignof (struct S21) == 4, "S21 size");
_Static_assert(__builtin_offsetof (struct S21, m0) == 0, "S21 m0");
_Static_assert(__builtin_offsetof (struct S21, m2) == 11, "S21 m2");
_Static_assert(__builtin_offsetof (struct S21, m3) == 19, "S21 m3");
_Static_assert(__builtin_offsetof (struct S21, m5) == 28, "S21 m5");
_Static_assert(__builtin_offsetof (struct S21, m6) == 30, "S21 m6");
_Static_assert(sizeof (struct S22) == 12 && _Alignof (struct S22) == 1, "S22 size");
_Static_assert(__builtin_offsetof (struct S22, m3) == 3, "S22 m3");
_Static_assert(__builtin_offsetof (struct S22, m4) == 4, "S22 m4");
_Static_assert(sizeof (struct S23) == 4 && _Alignof (struct S23) == 2, "S23 size");
_Static_assert(sizeof (struct S24) == 16 && _Alignof (struct S24) == 8, "S24 size");
_Static_assert(sizeof (struct S25) == 16 && _Alignof (struct S25) == 16, "S25 size");
_Static_assert(__builtin_offsetof (struct S25, m0) == 0, "S25 m0");
_Static_assert(sizeof (struct S26) == 6 && _Alignof (struct S26) == 2, "S26 size");
_Static_assert(__builtin_offsetof (struct S26, m1) == 1, "S26 m1");
_Static_assert(sizeof (struct S27) == 32 && _Alignof (struct S27) == 16, "S27 size");
_Static_assert(__builtin_offsetof (struct S27, m3) == 8, "S27 m3");
_Static_assert(__builtin_offsetof (struct S27, m4) == 16, "S27 m4");
_Static_assert(sizeof (struct S28) == 40 && _Alignof (struct S28) == 8, "S28 size");
_Static_assert(__builtin_offsetof (struct S28, m1) == 0, "S28 m1");
_Static_assert(__builtin_offsetof (struct S28, m3) == 16, "S28 m3");
_Static_assert(__builtin_offsetof (struct S28, m5) == 32, "S28 m5");
_Static_assert(__builtin_offsetof (struct S28, m6) == 34, "S28 m6");
_Static_assert(sizeof (union S29) == 8 && _Alignof (union S29) == 4, "S29 size");
_Static_assert(__builtin_offsetof (union S29, m2) == 0, "S29 m2");
_Static_assert(__builtin_offsetof (union S29, m3) == 0, "S29 m3");
_Static_assert(sizeof (union S30) == 2 && _Alignof (union S30) == 2, "S30 size");
_Static_assert(sizeof (struct S31) == 16 && _Alignof (struct S31) == 16, "S31 size");
_Static_assert(__builtin_offsetof (struct S31, m0) == 0, "S31 m0");
_Static_assert(sizeof (struct S32) == 16 && _Alignof (struct S32) == 8, "S32 size");
_Static_assert(__builtin_offsetof (struct S32, m3) == 8, "S32 m3");
_Static_assert(sizeof (struct S33) == 26 && _Alignof (struct S33) == 1, "S33 size");
_Static_assert(__builtin_offsetof (struct S33, m0) == 0, "S33 m0");
_Static_assert(__builtin_offsetof (struct S33, m4) == 13, "S33 m4");
_Static_assert(sizeof (union S34) == 16 && _Alignof (union S34) == 16, "S34 size");
_Static_assert(__builtin_offsetof (union S34, m0) == 0, "S34 m0");
_Static_assert(sizeof (struct S35) == 32 && _Alignof (struct S35) == 16, "S35 size");
_Static_assert(__builtin_offsetof (struct S35, m1) == 1, "S35 m1");
_Static_assert(__builtin_offsetof (struct S35, m3) == 13, "S35 m3");
_Static_assert(__builtin_offsetof (struct S35, m5) == 16, "S35 m5");
_Static_assert(__builtin_offsetof (struct S35, m6) == 24, "S35 m6");
_Static_assert(sizeof (struct S36) == 32 && _Alignof (struct S36) == 16, "S36 size");
_Static_assert(__builtin_offsetof (struct S36, m3) == 8, "S36 m3");
_Static_assert(__builtin_offsetof (struct S36, m5) == 12, "S36 m5");
_Static_assert(sizeof (struct S37) == 20 && _Alignof (struct S37) == 4, "S37 size");
_Static_assert(__builtin_offsetof (struct S37, m0) == 0, "S37 m0");
_Static_assert(__builtin_offsetof (struct S37, m6) == 16, "S37 m6");
_Static_assert(sizeof (struct S38) == 16 && _Alignof (struct S38) == 8, "S38 size");
_Static_assert(sizeof (struct S39) == 4 && _Alignof (struct S39) == 2, "S39 size");
_Static_assert(sizeof (struct S40) == 8 && _Alignof (struct S40) == 2, "S40 size");
_Static_assert(__builtin_offsetof (struct S40, m1) == 2, "S40 m1");
_Static_assert(sizeof (struct S41) == 8 && _Alignof (struct S41) == 8, "S41 size");
_Static_assert(sizeof (struct S42) == 24 && _Alignof (struct S42) == 8, "S42 size");
_Static_assert(__builtin_offsetof (struct S42, m3) == 10, "S42 m3");
_Static_assert(sizeof (struct S43) == 4 && _Alignof (struct S43) == 4, "S43 size");
_Static_assert(sizeof (struct S44) == 8 && _Alignof (struct S44) == 8, "S44 size");
_Static_assert(__builtin_offsetof (struct S44, m2) == 2, "S44 m2");
_Static_assert(sizeof (struct S45) == 16 && _Alignof (struct S45) == 8, "S45 size");
_Static_assert(sizeof (struct S46) == 16 && _Alignof (struct S46) == 16, "S46 size");
_Static_assert(__builtin_offsetof (struct S46, m1) == 2, "S46 m1");
_Static_assert(sizeof (struct S47) == 12 && _Alignof (struct S47) == 4, "S47 size");
_Static_assert(__builtin_offsetof (struct S47, m1) == 0, "S47 m1");
_Static_assert(sizeof (struct S48) == 8 && _Alignof (struct S48) == 8, "S48 size");
_Static_assert(__builtin_offsetof (struct S48, m2) == 5, "S48 m2");
_Static_assert(sizeof (struct S49) == 16 && _Alignof (struct S49) == 16, "S49 size");
_Static_assert(__builtin_offsetof (struct S49, m0) == 0, "S49 m0");
_Static_assert(sizeof (struct S50) == 16 && _Alignof (struct S50) == 16, "S50 size");
_Static_assert(sizeof (struct S51) == 1 && _Alignof (struct S51) == 1, "S51 size");
_Static_assert(sizeof (struct S52) == 8 && _Alignof (struct S52) == 8, "S52 size");
_Static_assert(sizeof (struct S53) == 10 && _Alignof (struct S53) == 2, "S53 size");
_Static_assert(__builtin_offsetof (struct S53, m1) == 4, "S53 m1");
_Static_assert(sizeof (struct S54) == 20 && _Alignof (struct S54) == 2, "S54 size");
_Static_assert(__builtin_offsetof (struct S54, m4) == 8, "S54 m4");
_Static_assert(__builtin_offsetof (struct S54, m6) == 11, "S54 m6");
_Static_assert(sizeof (struct S55) == 2 && _Alignof (struct S55) == 2, "S55 size");
_Static_assert(sizeof (struct S56) == 24 && _Alignof (struct S56) == 8, "S56 size");
_Static_assert(__builtin_offsetof (struct S56, m0) == 0, "S56 m0");
_Static_assert(__builtin_offsetof (struct S56, m1) == 8, "S56 m1");
_Static_assert(sizeof (union S57) == 8 && _Alignof (union S57) == 4, "S57 size");
_Static_assert(__builtin_offsetof (union S57, m2) == 0, "S57 m2");
_Static_assert(__builtin_offsetof (union S57, m3) == 0, "S57 m3");
_Static_assert(__builtin_offsetof (union S57, m5) == 0, "S57 m5");
_Static_assert(sizeof (struct S58) == 48 && _Alignof (struct S58) == 16, "S58 size");
_Static_assert(__builtin_offsetof (struct S58, m0) == 0, "S58 m0");
_Static_assert(__builtin_offsetof (struct S58, m2) == 8, "S58 m2");
_Static_assert(__builtin_offsetof (struct S58, m3) == 16, "S58 m3");
_Static_assert(__builtin_offsetof (struct S58, m4) == 32, "S58 m4");
_Static_assert(__builtin_offsetof (struct S58, m6) == 35, "S58 m6");
_Static_assert(sizeof (struct S59) == 2 && _Alignof (struct S59) == 2, "S59 size");
