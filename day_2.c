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

void easyprint(int count, char color){
    for (int i = 0; i < count; i ++){
        printf("%c", color);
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

    int count[6] = {0, 0, 0, 0, 0, 0};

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
        count[current-1] += 1;
    }



    printf("Part 1 \n\nDistance: %d \n", sum);

    printf("\nPart 2 \n\n");

    recent = 0;

    int second_sum = ((count[0]) * 6);

    for(int i = 5; i>0; i--){
        if (count[i]){
            // add distance between colors and distance within one color 
            second_sum += i - recent >= 0 ? i - recent : i - recent + 6;
            second_sum += ((count[i] - 1 ) * 6) ;
            recent = i;
        }
    }

    printf("Sum: %d \n", second_sum);

    /* prints the rearranged path for part 2*/
    // easyprint(count[0], 'r');
    // easyprint(count[5], 'v');
    // easyprint(count[4], 'b');
    // easyprint(count[3], 'g');
    // easyprint(count[2], 'y');
    // easyprint(count[1], 'o');

    fclose(fptr);
    return 0;
}