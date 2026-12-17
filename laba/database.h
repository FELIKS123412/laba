#ifndef DATABASE_H
#define DATABASE_H

#define MAX_TRAINS 100
#define DIRECTION_LEN 64

typedef enum {
    FIELD_NUMBER = 1,
    FIELD_DIRECTION = 2,
    FIELD_DISTANCE = 3,
    FIELD_SPEED = 4
} train_field_t;

typedef struct {
    int number;
    int arr_hour;
    int arr_min;
    int dep_hour;
    int dep_min;
    char direction[DIRECTION_LEN];
    double distance;
} train_t;

double calc_travel_hours(const train_t *train);
double calc_avg_speed(const train_t *train);
void print_train(const train_t *train);
void print_trains(const train_t *trains, int size);
int load_trains_from_file(const char *filename, train_t *trains, int max_count);
int save_trains_to_file(const char *filename, const train_t *trains, int size);
train_t *search_train(train_t *trains, int size, train_field_t field, int num_value, const char *str_value);
int edit_train(train_t *train);
int compare_by_number(const void *a, const void *b);
int compare_by_direction(const void *a, const void *b);
int compare_by_distance(const void *a, const void *b);
int compare_by_speed(const void *a, const void *b);
int sort_trains(train_t *trains, int size, train_field_t field);

#endif
