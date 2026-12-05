int main(void)
{
    int x;
    x = 1;
    x;
    1 + 2;
    {
        int y = x;
        y = y + 1;
        {
            int z;
            z = y;
        }
    }
    {}
    {
        ;
        ;
    }
    return x;
}
