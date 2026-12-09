/* The parser sees the program after its macros are expanded. */
#define SIZE 10
#define BEGIN {
#define END }
#define INT_PTR int *
int table[SIZE];
INT_PTR p;
int main(void)
BEGIN
    return SIZE * 2;
END
