#include <stdio.h>
#include <ctype.h>

int map_colors(char color){
    if (tolower((unsigned char)color) == 'r'){
        return 1;
    }
    else if (tolower((unsigned char)color) == 'o'){
        return 2;
    }
    else if (tolower((unsigned char)color) == 'y'){
        return 3;
    }
    else if (tolower((unsigned char)color) == 'g'){
        return 4;
    }
    else if (tolower((unsigned char)color) == 'b'){
        return 5;
    }
    else if (tolower((unsigned char)color) == 'v'){
        return 6;
    } else {
        printf("ERROR: invalid color %c \n", color);
        return -1;
    }
}

int main() {
    FILE *fptr;
    fptr = fopen("input.txt", "r");
    
    char color;
    int mapped_color;
    int recent = 1; //implictly starts on 'r'
    int current = 0;
    int diff;
    int sum = 0;

    while(fscanf(fptr, "%c", &color) == 1) 
    {
        mapped_color = map_colors(color);
        
        current = mapped_color;
        diff = current - recent;
        if (diff <= 0) {
            diff += 6;
        }
        sum += diff;
        recent = current;
    }

    printf("distance: %d", sum);

    fclose(fptr);
    return 0;
}