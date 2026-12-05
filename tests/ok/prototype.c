int add(int, int);
int add(int a, int b);
void nothing(void);
int old();

int main(void)
{
    nothing();
    return add(1, 2);
}

int add(int a, int b) { return a + b; }

void nothing(void) { }
