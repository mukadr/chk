int main(void)
{
    return 1 && 0;
}

int f(void) { return 1 || 0 && 0; }

int g(void) { return 1 < 2 && 3 != 4 || !5; }

int h(void) { return (1 || 0) && !(2 == 3); }

int k(void) { return 1&&2||3; }
