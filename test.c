#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
// #include <standardloop/logger.h>
#include "logger.h"

#define NTHREADS 4
#define NLINES 5
static void *worker(void *arg)
{
    int id = (int)(long)arg;
    for (int i = 0; i < NLINES; i++)
    {
        Log(TRACE, "thread id: %d", id);
    }
    return NULL;
}

int main(void)
{

    struct LoggerOptions options = {.log_level = TRACE,
                                    .log_type = STANDARD_FMT,
                                    .timestamp = true,
                                    .flush = true,
                                    .newline = true,
                                    .color = true,
                                    .display_level = true};
    LoggerInit(options);
    LoggerConfigPrint();

    Log(TRACE, "testing");

    struct LoggerOptions options_again = {.log_level = TRACE,
                                          .log_type = JSON_FMT,
                                          .timestamp = false,
                                          .flush = true,
                                          .newline = true,
                                          .color = true,
                                          .display_level = false};
    LoggerInit(options_again);
    Log(TRACE, "testing");

    pthread_t t[NTHREADS];
    for (long i = 0; i < NTHREADS; i++)
    {
        pthread_create(&t[i], NULL, worker, (void *)i);
    }
    for (int i = 0; i < NTHREADS; i++)
    {
        pthread_join(t[i], NULL);
    }
    return EXIT_SUCCESS;
}
