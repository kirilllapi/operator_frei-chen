#include <stdio.h>
#include <stdlib.h>
#include <time.h>


/// @brief Выводит сообщение об ошибке в стандартный вывод и в лог-файл.
/// @param message Сообщение об ошибке, которое нужно вывести.
void print_error(const char* message)
{
    fprintf(stdout, "%s\n", message);
    exit(EXIT_FAILURE);
}



/// @brief Выводит сообщение d стандартный вывод и в лог-файл.
/// @param message Сообщение, которое нужно вывести.
void print_log(const char* message)
{
    fprintf(stdout, "%s\n", message);
}



