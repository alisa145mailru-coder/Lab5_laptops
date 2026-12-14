#include <limits.h>
#include <stdlib.h>
#include <string.h>
#include "laptops.h"

/* ===== Загрузка из файла ===== */
int load_laptops(LaptopList *list) {
    FILE *file = fopen("laptops.txt", "a+");
    if (file == NULL) {
        return 0;
    }
    rewind(file);

    Laptop laptop = {0};
    int ok = 0;
    while (1) {
        int result = read_line(file, laptop.brand, 100);
        if (result == 0) {
            ok = !ferror(file);
            break;
        }
        if (result != 1 || !has_text(laptop.brand)) {
            break;
        }
        if (read_line(file, laptop.model, 100) != 1 || !has_text(laptop.model)) {
            break;
        }
        if (!read_number(file, &laptop.ram)) {
            break;
        }
        if (!read_number(file, &laptop.price)) {
            break;
        }
        if (!append_laptop(list, &laptop)) {
            break;
        }
    }
    fclose(file);
    return ok;
}

/* ===== Сохранение ===== */
int save_laptops(const LaptopList *list) {
    FILE *file = fopen("laptops.txt.tmp", "w");
    if (file == NULL) {
        return 0;
    }
    const Laptop *laptop = list->first;
    while (laptop != NULL) {
        if (!fprintf(file, "%s\n%s\n%d\n%d\n",
                     laptop->brand, laptop->model,
                     laptop->ram, laptop->price)) {
            fclose(file);
            remove("laptops.txt.tmp");
            return 0;
        }
        laptop = laptop->next;
    }
    fclose(file);
    remove("laptops.txt");
    if (rename("laptops.txt.tmp", "laptops.txt") != 0) {
        return 0;
    }
    return 1;
}

/* ===== Чтение строки ===== */
int read_line(FILE *file, char *text, int size) {
    if (fgets(text, size, file) == NULL) {
        if (ferror(file)) {
            return -1;
        }
        return 0;
    }
    text[strcspn(text, "\r\n")] = '\0';
    return 1;
}

/* ===== Чтение числа ===== */
int read_number(FILE *file, int *number) {
    char line[64];
    int result = read_line(file, line, sizeof(line));
    if (result != 1) {
        return 0;
    }
    char *end = NULL;
    long value = strtol(line, &end, 10);
    if (end == line || *end != '\0' || value < INT_MIN || value > INT_MAX) {
        return 0;
    }
    *number = (int)value;
    return 1;
}

int has_text(const char *text) {
    while (*text) {
        if (*text != ' ' && *text != '\t') {
            return 1;
        }
        text++;
    }
    return 0;
}

/* ===== Ввод ноутбука с клавиатуры ===== */
int read_laptop(Laptop *laptop) {
    char line[64];
    printf("Бренд: ");
    if (read_line(stdin, laptop->brand, 100) != 1 || !has_text(laptop->brand)) {
        return 0;
    }
    printf("Модель: ");
    if (read_line(stdin, laptop->model, 100) != 1 || !has_text(laptop->model)) {
        return 0;
    }
    printf("ОЗУ (ГБ): ");
    if (fgets(line, sizeof(line), stdin) == NULL) {
        return 0;
    }
    laptop->ram = atoi(line);
    printf("Цена (руб.): ");
    if (fgets(line, sizeof(line), stdin) == NULL) {
        return 0;
    }
    laptop->price = atoi(line);
    return 1;
}

/* ===== Выбор ноутбука по номеру ===== */
int choose_laptop(const LaptopList *list) {
    if (list->count == 0) {
        printf("Список пуст.\n");
        return -1;
    }
    print_laptops(list);
    printf("Введите номер ноутбука: ");
    char line[64];
    if (fgets(line, sizeof(line), stdin) == NULL) {
        return -1;
    }
    int number = atoi(line);
    if (number < 1 || number > list->count) {
        printf("Неверный номер.\n");
        return -1;
    }
    return number;
}

/* ===== Получить указатель на ноутбук по номеру ===== */
Laptop *get_laptop(LaptopList *list, int number) {
    if (number < 1 || number > list->count) {
        return NULL;
    }
    Laptop *laptop = list->first;
    for (int i = 1; i < number; i++) {
        laptop = laptop->next;
    }
    return laptop;
}

/* ===== Добавление в конец ===== */
int append_laptop(LaptopList *list, const Laptop *laptop) {
    Laptop *node = (Laptop *)malloc(sizeof(Laptop));
    if (node == NULL) {
        return 0;
    }
    *node = *laptop;
    node->next = NULL;
    if (list->last == NULL) {
        list->first = node;
        list->last = node;
    } else {
        list->last->next = node;
        list->last = node;
    }
    list->count++;
    return 1;
}

/* ===== Удаление ===== */
int delete_laptop(LaptopList *list, int number) {
    Laptop *prev = NULL;
    Laptop *laptop = list->first;
    for (int i = 1; i < number && laptop != NULL; i++) {
        prev = laptop;
        laptop = laptop->next;
    }
    if (laptop == NULL) {
        return 0;
    }
    if (prev == NULL) {
        list->first = laptop->next;
    } else {
        prev->next = laptop->next;
    }
    if (laptop == list->last) {
        list->last = prev;
    }
    free(laptop);
    list->count--;
    return 1;
}

/* ===== Редактирование ===== */
int edit_laptop(LaptopList *list, int number) {
    Laptop *laptop = get_laptop(list, number);
    if (laptop == NULL) {
        return 0;
    }
    return read_laptop(laptop);
}

/* ===== Освобождение списка ===== */
void free_laptops(LaptopList *list) {
    Laptop *laptop = list->first;
    while (laptop != NULL) {
        Laptop *next = laptop->next;
        free(laptop);
        laptop = next;
    }
    list->first = NULL;
    list->last = NULL;
    list->count = 0;
}

/* ===== Печать ===== */
void print_laptop(const Laptop *laptop, int number) {
    printf("%d. %s %s | ОЗУ %d ГБ | %d руб.\n",
           number, laptop->brand, laptop->model,
           laptop->ram, laptop->price);
}

void print_laptops(const LaptopList *list) {
    if (list->count == 0) {
        printf("Список пуст.\n");
        return;
    }
    const Laptop *laptop = list->first;
    int number = 1;
    while (laptop != NULL) {
        print_laptop(laptop, number);
        laptop = laptop->next;
        number++;
    }
}

/* ===== Поиск по 2 параметрам: бренд + макс. цена ===== */
void search_laptops(const LaptopList *list) {
    if (list->count == 0) {
        printf("Список пуст.\n");
        return;
    }
    char brand[100];
    char line[64];
    printf("Бренд: ");
    if (read_line(stdin, brand, 100) != 1 || !has_text(brand)) {
        return;
    }
    printf("Максимальная цена: ");
    if (fgets(line, sizeof(line), stdin) == NULL) {
        return;
    }
    int max_price = atoi(line);

    int found = 0;
    const Laptop *laptop = list->first;
    int number = 1;
    while (laptop != NULL) {
        if (strcmp(laptop->brand, brand) == 0 && laptop->price <= max_price) {
            print_laptop(laptop, number);
            found++;
        }
        laptop = laptop->next;
        number++;
    }
    if (found == 0) {
        printf("Ничего не найдено.\n");
    }
}
