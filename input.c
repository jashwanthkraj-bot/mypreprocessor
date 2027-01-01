
#define NUM 10
#define ADD(x) ((x) + 5)

#include <header.h>

// Main function
int main()
{
    int a = NUM;
    int b = ADD(5);
    int c = getNumber();

    /* Calculate the total */
    int total = a + b + c;

    return (total == 30) ? 0 : 1;
}

