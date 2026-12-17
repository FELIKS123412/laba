#define _CRT_SECURE_NO_WARNINGS
#include "database.h"
#include <locale.h>
#include <stdio.h>
#ifdef _WIN32
#include <windows.h>
#endif

static void clear_input_line(void) {
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF) {
    }
}

static void print_menu(void) {
    printf("\nПЕРСОНАЛЬНАЯ БАЗА ДАННЫХ\n");
    printf("1. Загрузить данные из файла\n");
    printf("2. Вывести все записи\n");
    printf("3. Изменить запись\n");
    printf("4. Найти запись\n");
    printf("5. Отсортировать записи\n");
    printf("6. Сохранить данные в новый файл\n");
    printf("0. Выход\n");
    printf("Ваш выбор: ");
}

int main(void) {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
#endif
    setlocale(LC_ALL, ".UTF-8");
    setlocale(LC_NUMERIC, "C");

    train_t trains[MAX_TRAINS];
    int count = 0;
    int running = 1;

    while (running) {
        int choice;
        print_menu();

        int res = scanf("%d", &choice);
        if (res == EOF) {
            break;
        }
        clear_input_line();

        if (res != 1) {
            printf("Ошибка: введите номер команды из меню.\n");
            continue;
        }

        switch (choice) {
            case 1: {
                char filename[128];
                printf("Введите имя файла (например, data/example.txt): ");
                if (scanf("%127s", filename) != 1) {
                    clear_input_line();
                    printf("Ошибка ввода имени файла.\n");
                    break;
                }
                clear_input_line();

                int loaded = load_trains_from_file(filename, trains, MAX_TRAINS);
                if (loaded == -1) {
                    printf("Ошибка: не удалось открыть файл '%s'.\n", filename);
                } else if (loaded == -2) {
                    printf("Ошибка: файл '%s' содержит некорректные данные.\n", filename);
                } else {
                    count = loaded;
                    printf("Успешно загружено записей: %d.\n", count);
                }
                break;
            }

            case 2:
                print_trains(trains, count);
                break;

            case 3: {
                if (count == 0) {
                    printf("Список записей пуст. Сначала загрузите данные из файла.\n");
                    break;
                }
                print_trains(trains, count);

                int idx = 0;
                printf("Введите номер записи для изменения (1..%d): ", count);
                if (scanf("%d", &idx) != 1) {
                    clear_input_line();
                    printf("Ошибка: введите целое число.\n");
                    break;
                }
                clear_input_line();

                if (idx < 1 || idx > count) {
                    printf("Ошибка: записи с номером %d не существует.\n", idx);
                    break;
                }

                if (edit_train(&trains[idx - 1])) {
                    printf("Запись №%d обновлена.\n", idx);
                } else {
                    printf("Изменение отменено или не выполнено.\n");
                }
                break;
            }

            case 4: {
                if (count == 0) {
                    printf("Список записей пуст. Сначала загрузите данные из файла.\n");
                    break;
                }

                printf("\nПо какому полю искать?\n");
                printf("1. № поезда\n");
                printf("2. Направление\n");
                printf("Ваш выбор: ");

                int field_choice = 0;
                if (scanf("%d", &field_choice) != 1) {
                    clear_input_line();
                    printf("Ошибка ввода поля поиска.\n");
                    break;
                }
                clear_input_line();

                train_t *found = NULL;
                if (field_choice == FIELD_NUMBER) {
                    int num = 0;
                    printf("Введите № поезда: ");
                    if (scanf("%d", &num) != 1) {
                        clear_input_line();
                        printf("Ошибка ввода номера поезда.\n");
                        break;
                    }
                    clear_input_line();
                    found = search_train(trains, count, FIELD_NUMBER, num, NULL);
                } else if (field_choice == FIELD_DIRECTION) {
                    char dir[DIRECTION_LEN];
                    printf("Введите направление (без пробелов, например Москва-Воронеж): ");
                    if (scanf("%63s", dir) != 1) {
                        clear_input_line();
                        printf("Ошибка ввода направления.\n");
                        break;
                    }
                    clear_input_line();
                    found = search_train(trains, count, FIELD_DIRECTION, 0, dir);
                } else {
                    printf("Неизвестное поле поиска.\n");
                    break;
                }

                if (found != NULL) {
                    printf("\nНайдена запись:\n");
                    print_train(found);
                } else {
                    printf("Совпадений не найдено.\n");
                }
                break;
            }

            case 5: {
                if (count == 0) {
                    printf("Список записей пуст. Сначала загрузите данные из файла.\n");
                    break;
                }

                printf("\nПо какому полю отсортировать?\n");
                printf("1. По № поезда\n");
                printf("2. По направлению\n");
                printf("3. По расстоянию\n");
                printf("4. По средней скорости\n");
                printf("Ваш выбор: ");

                int sort_choice = 0;
                if (scanf("%d", &sort_choice) != 1) {
                    clear_input_line();
                    printf("Ошибка ввода поля сортировки.\n");
                    break;
                }
                clear_input_line();

                if (sort_trains(trains, count, (train_field_t)sort_choice)) {
                    printf("Записи отсортированы:\n");
                    print_trains(trains, count);
                } else {
                    printf("Неизвестное поле сортировки.\n");
                }
                break;
            }

            case 6: {
                if (count == 0) {
                    printf("Список записей пуст. Сохранять нечего.\n");
                    break;
                }

                char out_filename[128];
                printf("Введите имя нового файла для сохранения (например, data/saved.txt): ");
                if (scanf("%127s", out_filename) != 1) {
                    clear_input_line();
                    printf("Ошибка ввода имени файла.\n");
                    break;
                }
                clear_input_line();

                int save_res = save_trains_to_file(out_filename, trains, count);
                if (save_res == 0) {
                    printf("Данные (%d записей) успешно сохранены в '%s'.\n", count, out_filename);
                } else if (save_res == -1) {
                    printf("Ошибка: не удалось создать файл '%s'.\n", out_filename);
                } else {
                    printf("Ошибка записи данных в файл '%s'.\n", out_filename);
                }
                break;
            }

            case 0:
                running = 0;
                printf("Выход из программы.\n");
                break;

            default:
                printf("Неизвестная команда '%d'. Выберите пункт от 0 до 6.\n", choice);
                break;
        }
    }

    return 0;
}
