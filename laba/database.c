#define _CRT_SECURE_NO_WARNINGS
#include "database.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static int is_valid_train(const train_t *train) {
    if (train == NULL) {
        return 0;
    }
    if (train->number <= 0 || train->distance <= 0.0) {
        return 0;
    }
    if (train->dep_hour < 0 || train->dep_hour > 23 ||
        train->dep_min < 0 || train->dep_min > 59) {
        return 0;
    }
    if (train->arr_hour < 0 || train->arr_hour > 23 ||
        train->arr_min < 0 || train->arr_min > 59) {
        return 0;
    }
    if (train->direction[0] == '\0') {
        return 0;
    }
    return 1;
}

static void clear_stdin_line(void) {
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF) {
    }
}

static int read_int_range(const char *prompt, int *out, int min_v, int max_v) {
    int value;
    while (1) {
        printf("%s", prompt);
        int res = scanf("%d", &value);
        if (res == EOF) {
            return 0;
        }
        clear_stdin_line();
        if (res == 1 && value >= min_v && value <= max_v) {
            *out = value;
            return 1;
        }
        printf("Ошибка: введите целое число от %d до %d.\n", min_v, max_v);
    }
}

static int read_time(const char *prompt, int *hour, int *minute) {
    int h, m;
    while (1) {
        printf("%s", prompt);
        int res = scanf("%d:%d", &h, &m);
        if (res == EOF) {
            return 0;
        }
        clear_stdin_line();
        if (res == 2 && h >= 0 && h <= 23 && m >= 0 && m <= 59) {
            *hour = h;
            *minute = m;
            return 1;
        }
        printf("Ошибка: введите время в формате ЧЧ:ММ (например, 08:30).\n");
    }
}

double calc_travel_hours(const train_t *train) {
    if (train == NULL) {
        return 0.0;
    }
    int dep_total = train->dep_hour * 60 + train->dep_min;
    int arr_total = train->arr_hour * 60 + train->arr_min;

    int diff_min = arr_total - dep_total;
    if (diff_min <= 0) {
        diff_min += 24 * 60;
    }
    return diff_min / 60.0;
}

double calc_avg_speed(const train_t *train) {
    if (train == NULL) {
        return 0.0;
    }
    double hours = calc_travel_hours(train);
    if (hours <= 0.0) {
        return 0.0;
    }
    return train->distance / hours;
}

void print_train(const train_t *train) {
    if (train == NULL) {
        return;
    }
    printf("№%-5d | %-22s | %02d:%02d  | %02d:%02d   | %8.2f км | %7.2f км/ч\n",
           train->number,
           train->direction,
           train->dep_hour, train->dep_min,
           train->arr_hour, train->arr_min,
           train->distance,
           calc_avg_speed(train));
}

void print_trains(const train_t *trains, int size) {
    if (trains == NULL || size <= 0) {
        printf("Список записей пуст. Сначала загрузите данные из файла.\n");
        return;
    }

    printf("\n--------------------------------------------------------------------------------\n");
    printf(" #  | Поезд  | Направление            | Отбыт. | Прибыт. | Расстояние  | Ср. скорость\n");
    printf("--------------------------------------------------------------------------------\n");
    for (int i = 0; i < size; i++) {
        printf("%2d  | ", i + 1);
        print_train(&trains[i]);
    }
    printf("--------------------------------------------------------------------------------\n");
}

int load_trains_from_file(const char *filename, train_t *trains, int max_count) {
    if (filename == NULL || trains == NULL || max_count <= 0) {
        return -1;
    }

    FILE *in = fopen(filename, "rt");
    if (in == NULL && strchr(filename, '/') == NULL && strchr(filename, '\\') == NULL) {
        char path[160];
        snprintf(path, sizeof(path), "data/%s", filename);
        in = fopen(path, "rt");
    }
    if (in == NULL) {
        return -1;
    }

    char line[256];
    int count = 0;

    while (count < max_count && fgets(line, sizeof(line), in) != NULL) {
        int only_spaces = 1;
        for (int i = 0; line[i] != '\0'; i++) {
            if (line[i] != ' ' && line[i] != '\t' && line[i] != '\r' && line[i] != '\n') {
                only_spaces = 0;
                break;
            }
        }
        if (only_spaces) {
            continue;
        }

        train_t item;
        char extra;
        int parsed = sscanf(line, "%d %d:%d %d:%d %63s %lf %c",
                            &item.number,
                            &item.dep_hour, &item.dep_min,
                            &item.arr_hour, &item.arr_min,
                            item.direction,
                            &item.distance,
                            &extra);

        if (parsed != 7 || !is_valid_train(&item)) {
            fclose(in);
            return -2;
        }

        trains[count++] = item;
    }

    fclose(in);
    return count;
}

int save_trains_to_file(const char *filename, const train_t *trains, int size) {
    if (filename == NULL || trains == NULL || size < 0) {
        return -2;
    }

    FILE *out = fopen(filename, "wt");
    if (out == NULL) {
        return -1;
    }

    for (int i = 0; i < size; i++) {
        int written = fprintf(out, "%d %02d:%02d %02d:%02d %s %.2f\n",
                              trains[i].number,
                              trains[i].dep_hour, trains[i].dep_min,
                              trains[i].arr_hour, trains[i].arr_min,
                              trains[i].direction,
                              trains[i].distance);
        if (written < 0) {
            fclose(out);
            return -2;
        }
    }

    if (fclose(out) != 0) {
        return -2;
    }
    return 0;
}

train_t *search_train(train_t *trains, int size, train_field_t field, int num_value, const char *str_value) {
    if (trains == NULL || size <= 0) {
        return NULL;
    }

    for (int i = 0; i < size; i++) {
        if (field == FIELD_NUMBER && trains[i].number == num_value) {
            return &trains[i];
        }
        if (field == FIELD_DIRECTION && str_value != NULL &&
            strcmp(trains[i].direction, str_value) == 0) {
            return &trains[i];
        }
    }
    return NULL;
}

int edit_train(train_t *train) {
    if (train == NULL) {
        return 0;
    }

    printf("\nТекущие данные выбранной записи:\n");
    print_train(train);

    printf("\nЧто изменить?\n");
    printf("1. № поезда\n");
    printf("2. Время отбытия\n");
    printf("3. Время прибытия\n");
    printf("4. Направление\n");
    printf("5. Расстояние\n");
    printf("6. Все поля\n");
    printf("0. Отмена\n");

    int choice = 0;
    if (!read_int_range("Выберите поле: ", &choice, 0, 6) || choice == 0) {
        return 0;
    }

    if (choice == 1 || choice == 6) {
        if (!read_int_range("Новый № поезда (1..99999): ", &train->number, 1, 99999)) {
            return 0;
        }
    }
    if (choice == 2 || choice == 6) {
        if (!read_time("Новое время отбытия (ЧЧ:ММ): ", &train->dep_hour, &train->dep_min)) {
            return 0;
        }
    }
    if (choice == 3 || choice == 6) {
        if (!read_time("Новое время прибытия (ЧЧ:ММ): ", &train->arr_hour, &train->arr_min)) {
            return 0;
        }
    }
    if (choice == 4 || choice == 6) {
        printf("Новое направление (без пробелов, например Москва-Сочи): ");
        if (scanf("%63s", train->direction) != 1) {
            clear_stdin_line();
            return 0;
        }
        clear_stdin_line();
    }
    if (choice == 5 || choice == 6) {
        double dist;
        while (1) {
            printf("Новое расстояние (км, > 0): ");
            int res = scanf("%lf", &dist);
            if (res == EOF) {
                return 0;
            }
            clear_stdin_line();
            if (res == 1 && dist > 0.0) {
                train->distance = dist;
                break;
            }
            printf("Ошибка: введите положительное число.\n");
        }
    }

    printf("\nОбновлённая запись:\n");
    print_train(train);
    return 1;
}

int compare_by_number(const void *a, const void *b) {
    const train_t *t1 = (const train_t *)a;
    const train_t *t2 = (const train_t *)b;
    if (t1->number < t2->number) return -1;
    if (t1->number > t2->number) return 1;
    return 0;
}

int compare_by_direction(const void *a, const void *b) {
    const train_t *t1 = (const train_t *)a;
    const train_t *t2 = (const train_t *)b;
    return strcmp(t1->direction, t2->direction);
}

int compare_by_distance(const void *a, const void *b) {
    const train_t *t1 = (const train_t *)a;
    const train_t *t2 = (const train_t *)b;
    if (t1->distance < t2->distance) return -1;
    if (t1->distance > t2->distance) return 1;
    return 0;
}

int compare_by_speed(const void *a, const void *b) {
    const train_t *t1 = (const train_t *)a;
    const train_t *t2 = (const train_t *)b;
    double s1 = calc_avg_speed(t1);
    double s2 = calc_avg_speed(t2);
    if (s1 < s2) return -1;
    if (s1 > s2) return 1;
    return 0;
}

int sort_trains(train_t *trains, int size, train_field_t field) {
    if (trains == NULL || size <= 0) {
        return 0;
    }

    int (*cmp)(const void *, const void *) = NULL;
    switch (field) {
        case FIELD_NUMBER:
            cmp = compare_by_number;
            break;
        case FIELD_DIRECTION:
            cmp = compare_by_direction;
            break;
        case FIELD_DISTANCE:
            cmp = compare_by_distance;
            break;
        case FIELD_SPEED:
            cmp = compare_by_speed;
            break;
        default:
            return 0;
    }

    qsort(trains, (size_t)size, sizeof(train_t), cmp);
    return 1;
}
