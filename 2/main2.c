#include "stdio.h"

char char_to_num(char c) {
    switch(c) {
        case 'r': return 0;
        case 'o': return 1;
        case 'y': return 2;
        case 'g': return 3;
        case 'b': return 4;
        case 'v': return 5;
        default: return 6;
    }
}

int char_count[6] = {0};

char get_distance(int pos, int to) {
    pos %= 6;
    //to = char_to_num(to);
    to -= pos;
    return (to <= 0) ? to + 6 : to;
}

char get_next_max(int i) {
    for(int j = 0; j < 6; ++j) {
        if(i == 0) i = 5;
        else i -= 1;
        if(char_count[i])
            return i;
    }
    return 10;
}

int main(int argc, char **argv) {
    if(argc < 2) {
        printf("Need to provide a file\n");
        return 0;
    }
    FILE *file = fopen(argv[1], "r");
    if(!file) {
        printf("file error");
        return 0;
    }
    int order = fgetc(file);
    while(order != EOF) {
        int sum = 0;
        while(char_to_num(order) != 6) {
            char_count[char_to_num(order)]++;
            order = fgetc(file);
        }
        char current = 0;
        for(int i = 0; i < 6; ++i) {
            for(int j = 0; j < char_count[current]; ++j)
                printf("%c", "roygbv"[current]);
            sum += char_count[current]*6;
            char_count[current] = 0;
            char old_curr = current;
            current = get_next_max(current);
            if(current > 5) break;
            if(char_count[current] > 0) {
                char_count[current]--;
                sum += get_distance(old_curr, current);
                printf("%c", "roygbv"[current]);
            }
        }
        printf("\nsum is %d\n", sum);
        for(int i = 0; i < 6; ++i)
            char_count[i] = 0;
        order = fgetc(file);
    }
}
