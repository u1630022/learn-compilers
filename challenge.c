#include <stdio.h>


int main() {
    int sum = calc(10);
    printf("Sum is %d\n", sum);
    return 0;
}

int calc(int rounds) {
    int sum = 0;
    for (int i = 0; i < rounds; i++) {
        if (i % 2 == 0) {
            sum += i;
        }
    }

    return sum;
}
