#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>
#ifdef _WIN32
#include <windows.h>
#else
#include <time.h>
#endif
#include "queue.h"
#include "sort.h"

void clear_input(FILE *stream)
{
    int ch;
    while ((ch = fgetc(stream)) != '\n' && ch != EOF) {
    }
}

int read_choice(void)
{
    int ch = getchar();
    if (ch == EOF) {
        return 0;
    }
    if (ch == '\n') {
        return -1;
    }
    int end = getchar();
    if (end != '\n' && end != EOF) {
        clear_input(stdin);
        return -1;
    }
    if (ch < '0' || ch > '3') {
        return -1;
    }
    return ch - '0';
}

// Читаем одну строку без ограничения на количество чисел.
int queue_from_stream(FILE *stream, Queue *q)
{
    int ch = fgetc(stream);
    while (ch != '\n' && ch != EOF) {
        if (isspace(ch)) {
            ch = fgetc(stream);
            continue;
        }
        int sign = 1;
        if (ch == '-' || ch == '+') {
            if (ch == '-') {
                sign = -1;
            }
            ch = fgetc(stream);
        }
        long long value = 0;
        int error = !isdigit(ch);
        while (isdigit(ch)) {
            value = value * 10 + sign * (ch - '0');
            if (value < INT_MIN || value > INT_MAX) {
                error = 1;
                break;
            }
            ch = fgetc(stream);
        }
        if (error || (ch != EOF && !isspace(ch))) {
            if (ch != '\n' && ch != EOF) {
                clear_input(stream);
            }
            while (q->size > 0) {
                queue_pop(q);
            }
            return 1;
        }
        queue_push(q, (int)value);
    }
    return q->size == 0;
}

void write_queue_to_file(FILE *file, Queue *q)
{
    int n = q->size;
    for (int i = 0; i < n; i++) {
        int value = queue_pop(q);
        if (i > 0) {
            fputc(' ', file);
        }
        fprintf(file, "%d", value);
        queue_push(q, value);
    }
    fputc('\n', file);
}

void queue_to_show(Queue *q)
{
    while (q->size > 0) {
        printf("%d\n", queue_pop(q));
    }
}

int show_file(char *name)
{
    FILE *file = fopen(name, "r");
    if (file == NULL) {
        printf("Ошибка открытия файла\n");
        return 1;
    }
    char buf[1024];
    while (fgets(buf, sizeof(buf), file) != NULL) {
        fputs(buf, stdout);
    }
    int error = ferror(file);
    fclose(file);
    if (error) {
        printf("Ошибка чтения файла\n");
        return 1;
    }
    return 0;
}

double time_ms(void)
{
#ifdef _WIN32
    LARGE_INTEGER count, frequency;
    QueryPerformanceFrequency(&frequency);
    QueryPerformanceCounter(&count);
    return 1000.0 * count.QuadPart / frequency.QuadPart;
#else
    return 1000.0 * clock() / CLOCKS_PER_SEC;
#endif
}

// Скрипт передаёт две одинаковые строки для каждого замера.
int benchmark(void)
{
    Queue q = {0};
    int method = 1;
    while (queue_from_stream(stdin, &q) == 0) {
        double start = time_ms();
        if (method == 1) {
            selection_sort(&q);
            printf("%.6f ", time_ms() - start);
            method = 2;
        } else {
            quick_sort(&q);
            printf("%.6f\n", time_ms() - start);
            method = 1;
        }
        while (q.size > 0) {
            queue_pop(&q);
        }
    }
    return !feof(stdin) || method != 1;
}

int main(int argc, char *argv[])
{
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
#endif
    if (argc == 3 && strcmp(argv[1], "--file") == 0) {
        return show_file(argv[2]);
    }
    if (argc == 2 && strcmp(argv[1], "--benchmark") == 0) {
        return benchmark();
    }
    if (argc > 1) {
        printf("Ошибка аргументов. Пример запуска: lab3.exe --file result.txt\n");
        return 1;
    }

    while (1) {
        printf("Выберите действие:\n");
        printf("1-Сортировка прямым выбором\n");
        printf("2-Быстрая сортировка Хоара\n");
        printf("3-Запуск сравнения сортировок на больших данных\n");
        printf("0-Выход\n");
        printf("Ваш выбор: ");
        int choice = read_choice();
        if (choice == -1) {
            printf("Ошибка ввода\n");
            continue;
        }
        if (choice == 0) {
            printf("Выход из программы\n");
            break;
        }
        if (choice == 3) {
            if (system("uv run --with matplotlib python run_benchmark.py") != 0) {
                printf("Ошибка при построении графиков\n");
            }
            continue;
        }
        printf("Введите числа через пробел: ");
        Queue q = {0};
        if (queue_from_stream(stdin, &q) != 0) {
            if (feof(stdin) || ferror(stdin)) {
                break;
            }
            printf("Ошибка ввода\n");
            continue;
        }
        FILE *file = fopen("result.txt", "w");
        if (file == NULL) {
            printf("Ошибка открытия файла\n");
            while (q.size > 0) {
                queue_pop(&q);
            }
            continue;
        }
        fputs("Неотсортированная последовательность\n", file);
        write_queue_to_file(file, &q);

        char *title;
        if (choice == 1) {
            selection_sort(&q);
            title = "Отсортированная последовательность методом прямого выбора";
        } else {
            quick_sort(&q);
            title = "Отсортированная последовательность методом быстрой сортировки Хоара";
        }
        fprintf(file, "%s\n", title);
        write_queue_to_file(file, &q);
        int error = ferror(file);
        if (fclose(file) != 0 || error) {
            printf("Ошибка записи файла\n");
        }
        puts(title);
        queue_to_show(&q);
    }
    return 0;
}
