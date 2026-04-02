/*
 * cpu_hog.c
 *
 * CPU-bound infinite loop.
 *
 */

int main() {
    int quitter = 1;
    int operator = 10;

    while (quitter == 1){
        operator *= 10;
        operator = (operator / 10);
    }
}
