#ifndef LAPTOPS_H
#define LAPTOPS_H
#include <stdio.h>

typedef struct Laptop {
    char brand[100];
    char model[100];
    int ram;
    int price;
    struct Laptop *next;
} Laptop;

typedef struct LaptopList {
    Laptop *first;
    Laptop *last;
    int count;
} LaptopList;

int read_line(FILE *file, char *text, int size);
int read_number(FILE *file, int *number);
int has_text(const char *text);
int read_laptop(Laptop *laptop);
int choose_laptop(const LaptopList *list);

Laptop *get_laptop(LaptopList *list, int number);
int append_laptop(LaptopList *list, const Laptop *laptop);
int delete_laptop(LaptopList *list, int number);
int edit_laptop(LaptopList *list, int number);
void free_laptops(LaptopList *list);

void print_laptop(const Laptop *laptop, int number);
void print_laptops(const LaptopList *list);
void search_laptops(const LaptopList *list);
int load_laptops(LaptopList *list);
int save_laptops(const LaptopList *list);

#endif
