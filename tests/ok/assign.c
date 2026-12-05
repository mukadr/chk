int main(void)
{
    int a;
    int b;
    int c = a = 1;
    return a = b = c = 2;
}

int f(void) { int x; return (x) = 3; }

int g(void) { int x; int y; return x = y == 1 || -y; }
