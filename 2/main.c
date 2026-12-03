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

char get_distance(int pos, int to) {
    pos %= 6;
    to = char_to_num(to);
    to -= pos;
    return (to <= 0) ? to + 6 : to;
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
        int pos = 0;
        while(char_to_num(order) != 6) {
            pos += get_distance(pos, order);
            order = fgetc(file);
        }
        printf("pos is %d\n", pos);
        order = fgetc(file);
    }
}
