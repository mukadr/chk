int main(void)
{
    int i;

    for (i = 0; i < 10; i = i + 1) {
        if (i == 2)
            continue;
        if (i == 5)
            break;
    }

    while (1)
        break;

    do {
        continue;
    } while (0);

    return i;
}
