/*
 * Proyecto Pomodoro
 *
 * El programa recibe dos argumentos por consola:
 *
 * 1. El primer argumento corresponde al periodo de tiempo para concentracion,
 *    su valor por defecto sera de 25 minutos.
 *
 * 2. El segundo argumento corresponde al periodo de tiempo para descanso entre sesiones,
 *    su valor por defecto sera de 5 minutos.
 */

#include <cstdio>
#include <string>
#include <chrono>
#include <thread>

void timer(const char *session_type, int min)
{
    int total_seconds = min * 60;

    while (total_seconds >= 0)
    {
        int min_remaining = total_seconds / 60;
        int seconds_remaining = total_seconds % 60;
        // \033[K secuencia de escape erease in line
        printf("\r%s: %02d:%02d\033[K", session_type, min_remaining, seconds_remaining);
        fflush(stdout);

        std::this_thread::sleep_for(std::chrono::seconds(1));
        total_seconds--;
    }
}

int main(int argc, char const *argv[])
{
    int focus_session_time = 25; // minutos
    int break_time = 5;          // minutos

    if (argc == 2)
    {
        focus_session_time = std::stoi(argv[1]);
    }

    if (argc == 3)
    {
        focus_session_time = std::stoi(argv[1]);
        break_time = std::stoi(argv[2]);
    }

    timer("Focus session", focus_session_time);
    timer("Break", break_time);
    printf("\rPomodoro.\033[K\n");

    return 0;
}