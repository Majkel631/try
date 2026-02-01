#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <time.h>

int numbers[10];
pthread_mutex_t print_mutex;

void* worker(void* arg)
{
    int id = *(int*)arg;

    for (int i = id; i < 10; i += 3)
    {
        pthread_mutex_lock(&print_mutex);
        printf("[Watek %d] Element [%d] = %d\n", id, i, numbers[i]);
        pthread_mutex_unlock(&print_mutex);
    }

    return NULL;
}

int main()
{
    pthread_t threads[3];
    int ids[3] = {0, 1, 2};

    srand(time(NULL));

    for (int i = 0; i < 10; i++)
    {
        numbers[i] = rand() % 100;
    }

    pthread_mutex_init(&print_mutex, NULL);

    for (int i = 0; i < 3; i++)
    {
        pthread_create(&threads[i], NULL, worker, &ids[i]);
    }

    for (int i = 0; i < 3; i++)
    {
        pthread_join(threads[i], NULL);
    }

    pthread_mutex_destroy(&print_mutex);

    return 0;
}
