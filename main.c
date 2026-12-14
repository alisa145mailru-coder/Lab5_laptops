#include "laptops.h"

int main() {
    LaptopList list;
    list.first = NULL;
    list.last = NULL;
    list.count = 0;

    if (!load_laptops(&list)) {
        printf("Не удалось загрузить laptops.txt.\n");
        free_laptops(&list);
        return 1;
    }

    int changed = 0;
    int choice = -1;
    while (choice != 0) {
        printf("\nМагазин ноутбуков (ноутбуков: %d)\n", list.count);
        printf("1. Показать ноутбуки\n");
        printf("2. Добавить ноутбук\n");
        printf("3. Удалить ноутбук\n");
        printf("4. Редактировать ноутбук\n");
        printf("5. Найти ноутбуки по бренду и цене\n");
        printf("6. Сохранить\n");
        printf("0. Выйти\n");
        printf("Введите номер: ");

        if (!read_number(stdin, &choice)) {
            if (feof(stdin) || ferror(stdin)) {
                break;
            }
            printf("Введите номер от 0 до 6.\n");
            continue;
        }

        switch (choice) {
            case 1:
                print_laptops(&list);
                break;
            case 2: {
                Laptop laptop = {0};
                if (read_laptop(&laptop) && append_laptop(&list, &laptop)) {
                    printf("Ноутбук добавлен.\n");
                    changed = 1;
                }
                break;
            }
            case 3: {
                int number = choose_laptop(&list);
                if (number > 0 && delete_laptop(&list, number)) {
                    printf("Ноутбук удалён.\n");
                    changed = 1;
                }
                break;
            }
            case 4: {
                int number = choose_laptop(&list);
                if (number > 0) {
                    Laptop *laptop = get_laptop(&list, number);
                    if (laptop && read_laptop(laptop)) {
                        printf("Ноутбук изменён.\n");
                        changed = 1;
                    }
                }
                break;
            }
            case 5:
                search_laptops(&list);
                break;
            case 6:
                if (save_laptops(&list)) {
                    printf("Сохранено.\n");
                    changed = 0;
                }
                break;
            case 0:
                if (changed) {
                    save_laptops(&list);
                }
                break;
            default:
                printf("Введите номер от 0 до 6.\n");
        }
    }

    free_laptops(&list);
    return 0;
}
