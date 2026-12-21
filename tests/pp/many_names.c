/*
 * chk numbers each name it reads, in a table that grows. The names pasted here, 4096 of them, make it grow
 * more than once: a macro defined before still has its number after, and so does one undefined or defined since.
 */
#define before kept
#define gone wrong
#undef gone
#define none(x)
#define names1(n) none(n##0 n##1 n##2 n##3 n##4 n##5 n##6 n##7)
#define names2(n) names1(n##0) names1(n##1) names1(n##2) names1(n##3) names1(n##4) names1(n##5) names1(n##6) names1(n##7)
#define names3(n) names2(n##0) names2(n##1) names2(n##2) names2(n##3) names2(n##4) names2(n##5) names2(n##6) names2(n##7)
#define names4(n) names3(n##0) names3(n##1) names3(n##2) names3(n##3) names3(n##4) names3(n##5) names3(n##6) names3(n##7)
names4(many)
#define after defined_since
#define many0000 a_name_seen_before
before gone after many0000 many7777
#undef before
#undef after
before after never_defined
#ifdef many7777
wrong
#endif
#undef never_seen_until_here
never_seen_until_here
/* Two names of one length and one hash: only their text tells them apart. */
#define same_lrbxw one_of_them
same_lrbxw same_vscra
