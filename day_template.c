#include <stdio.h>

int main(int argc, char *argv[]) {
    FILE *fptr;
    fptr = fopen("input.txt", "r");
    
    int num;

    while(fscanf(fptr, "%d", &num) == 1) 
    {
        printf("Read: %d\n", num);
    }

    fclose(fptr);
    return 0;
}