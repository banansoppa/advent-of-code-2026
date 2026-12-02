#include "stdio.h"
#include <assert.h>
#include "stdbool.h"

typedef struct {
    unsigned short count;
    short next;
} Entry;

Entry count_arr[900] = {0};

short text_to_number(char *buf) {
    return (buf[0] - '0')*100 + (buf[1] -'0')*10 + (buf[2] - '0');
}

Entry *get_number(short number) {
    assert(number < 1000 && number > 99);
    return &count_arr[number - 100];
}

bool epic_compare(short number1, short number2, bool flip) {
    if(flip) return number1 < number2;
    return number1 < number2;
}

int main(int argc, char **argv) {
    if(argc < 2) {
        printf("argc must be 2\n");
        return 1;
    }
    bool flip = argc > 2;
    char current_number[4];
    FILE *file = fopen(argv[1], "r");
    if(!file) {
        printf("file failed\n");
        return 1;
    }
    fgets(current_number, 4, file);
    fseek(file, 1, SEEK_CUR);
    short number = text_to_number(current_number);
    assert(number < 1000 && number > 99);
    count_arr[number - 100].count++;
    count_arr[number - 100].next = -1;
    short start = number;
    bool end = 0;
    while(!end) {
        end = !fgets(current_number, 4, file);
        if(end)
            break;
        number = text_to_number(current_number);
        get_number(number)->count++;;
        if(get_number(number)->next == 0) {
            get_number(number)->next = start;
            start = number;
        }
        fseek(file, 1, SEEK_CUR);
    }
    //printf("last thing %s", current_number);
    short curr = start;
    Entry sizes[3] = {0}; //0 - largest, 1 - second, 2 - third
    if(!flip) {
        sizes[0].count = 9999;
        sizes[1].count = 9999;
        sizes[2].count = 9999;
    }
    while(curr >= 100) {
        unsigned short count = get_number(curr)->count;
        if(epic_compare(count, sizes[0].count, flip)) {
            sizes[2] = sizes[1];
            sizes[1] = sizes[0];
            sizes[0].count = count;
            sizes[0].next = curr;
        } else if(epic_compare(count, sizes[1].count, flip)) {
            sizes[2] = sizes[1];
            sizes[1].count = count;
            sizes[1].next = curr;
        } else if(epic_compare(count, sizes[2].count, flip)) {
            sizes[2].count = count;
            sizes[2].next = curr;
        }
        curr = get_number(curr)->next;
    }
    for(int i = 0; i < 3; ++i) {
        for(int j = 0; j < i; ++j) {
            printf("next ");
        }
        if(flip) printf("biggest");
        else printf("smallest");
        printf(": %d %d\n", sizes[i].next, sizes[i].count);
    }
    printf("product %ld\n", ((long)sizes[0].next)*sizes[2].next*sizes[1].next);
    return 0;
}
