
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

typedef struct
{
    int *arr;
    int capacity;
    int front;
    int rear;
    int count;

    pthread_mutex_t mutex;
    pthread_cond_t not_full;
    pthread_cond_t not_empty;

} Buffer;

typedef struct
{
    int start;
    int end;

} ProducerArgs;

int *input;
Buffer buffer;

int producers_done = 0;
int total_producers;

int total_consumed = 0;
long long total_sum = 0;

int initializeBuffer(int capacity)
{
    buffer.arr = malloc(capacity * sizeof(int));

    if (buffer.arr == NULL)
    {
        return 0;
    }

    buffer.capacity = capacity;
    buffer.front = 0;
    buffer.rear = -1;
    buffer.count = 0;

    if (pthread_mutex_init(&buffer.mutex, NULL) != 0)
    {
        free(buffer.arr);
        return 0;
    }

    if (pthread_cond_init(&buffer.not_full, NULL) != 0)
    {
        pthread_mutex_destroy(&buffer.mutex);
        free(buffer.arr);
        return 0;
    }

    if (pthread_cond_init(&buffer.not_empty, NULL) != 0)
    {
        pthread_cond_destroy(&buffer.not_full);
        pthread_mutex_destroy(&buffer.mutex);
        free(buffer.arr);
        return 0;
    }

    return 1;
}

void insert(int value)
{
    pthread_mutex_lock(&buffer.mutex);

    while (buffer.count == buffer.capacity)
    {
        pthread_cond_wait(&buffer.not_full, &buffer.mutex);
    }

    buffer.rear = (buffer.rear + 1) % buffer.capacity;
    buffer.arr[buffer.rear] = value;
    buffer.count++;

    pthread_cond_signal(&buffer.not_empty);

    pthread_mutex_unlock(&buffer.mutex);
}

int removeItem(int *value)
{
    pthread_mutex_lock(&buffer.mutex);

    while (buffer.count == 0 &&
           producers_done < total_producers)
    {
        pthread_cond_wait(&buffer.not_empty, &buffer.mutex);
    }

    if (buffer.count == 0 &&
        producers_done == total_producers)
    {
        pthread_mutex_unlock(&buffer.mutex);
        return 0;
    }

    *value = buffer.arr[buffer.front];

    buffer.front = (buffer.front + 1) % buffer.capacity;
    buffer.count--;

    total_consumed++;
    total_sum += *value;

    pthread_cond_signal(&buffer.not_full);

    pthread_mutex_unlock(&buffer.mutex);

    return 1;
}

void *produce(void *arg)
{
    ProducerArgs *data = (ProducerArgs *)arg;

    for (int i = data->start; i < data->end; i++)
    {
        insert(input[i]);
    }

    pthread_mutex_lock(&buffer.mutex);

    producers_done++;

    pthread_cond_broadcast(&buffer.not_empty);

    pthread_mutex_unlock(&buffer.mutex);

    return NULL;
}

void *consume(void *arg)
{
    int value;

    while (removeItem(&value))
    {
    }

    return NULL;
}

void destroyBuffer()
{
    pthread_mutex_destroy(&buffer.mutex);
    pthread_cond_destroy(&buffer.not_full);
    pthread_cond_destroy(&buffer.not_empty);

    free(buffer.arr);
}

int main()
{
    int N, P, C, S;

    scanf("%d %d %d %d", &N, &P, &C, &S);

    if (N < 1 || N > 100000 ||
        P < 1 || P > 10 ||
        C < 1 || C > 10 ||
        S < 1 || S > 1000)
    {
        printf("Invalid input\n");
        return 1;
    }

    input = malloc(N * sizeof(int));

    if (input == NULL)
    {
        printf("Memory not allocated\n");
        return 1;
    }

    for (int i = 0; i < N; i++)
    {
        if (scanf("%d", &input[i]) != 1 || input[i] <= 0)
        {
            printf("Invalid input\n");
            free(input);
            return 1;
        }
    }

    if (!initializeBuffer(S))
    {
        printf("Buffer initialization failed\n");
        free(input);
        return 1;
    }

    pthread_t producer_threads[P];
    pthread_t consumer_threads[C];

    ProducerArgs producer_args[P];

    total_producers = P;

    int created_producers = 0;
    int created_consumers = 0;

    for (int i = 0; i < C; i++)
    {
        if (pthread_create(&consumer_threads[i], NULL,
                           consume, NULL) != 0)
        {
            break;
        }

        created_consumers++;
    }

    if (created_consumers == 0)
    {
        total_producers = 0;
        destroyBuffer();
        free(input);
        return 1;
    }

    for (int i = 0; i < P; i++)
    {
        producer_args[i].start = (i * N) / P;
        producer_args[i].end = ((i + 1) * N) / P;

        if (pthread_create(&producer_threads[i], NULL,
                           produce, &producer_args[i]) != 0)
        {
            break;
        }

        created_producers++;
    }

    if (created_producers < P)
    {
        pthread_mutex_lock(&buffer.mutex);
        total_producers = created_producers + 1;
        pthread_mutex_unlock(&buffer.mutex);

        for (int i = (created_producers * N) / P; i < N; i++)
        {
            insert(input[i]);
        }

        pthread_mutex_lock(&buffer.mutex);

        producers_done++;

        pthread_cond_broadcast(&buffer.not_empty);

        pthread_mutex_unlock(&buffer.mutex);
    }

    for (int i = 0; i < created_producers; i++)
    {
        pthread_join(producer_threads[i], NULL);
    }

    for (int i = 0; i < created_consumers; i++)
    {
        pthread_join(consumer_threads[i], NULL);
    }

    printf("Total elements consumed: %d\n", total_consumed);
    printf("Sum of elements: %lld\n", total_sum);

    destroyBuffer();
    free(input);

    return 0;
}


