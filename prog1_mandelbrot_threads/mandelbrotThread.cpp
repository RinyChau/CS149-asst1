#include <pthread.h>
#include <stdio.h>
#include <thread>

#include "CycleTimer.h"

typedef struct {
    float x0, x1;
    float y0, y1;
    unsigned int width;
    unsigned int height;
    int maxIterations;
    int* output;
    int threadId;
    int numThreads;
} WorkerArgs;


extern void mandelbrotSerial(
    float x0, float y0, float x1, float y1,
    int width, int height,
    int startRow, int numRows,
    int maxIterations,
    int output[]);

extern void mandelbrotInterleave(
    float x0, float y0, float x1, float y1,
    int width, int height,
    int startRow,
    int maxIterations,
    int output[],
    int step);


//
// workerThreadStart --
//
// Thread entrypoint.
// void workerThreadStart(WorkerArgs * const args) {
//     double startTime = CycleTimer::currentSeconds();

//     // This logic correctly partitions the image by blocks of rows.
//     // The last thread handles any remaining rows if height is not divisible by numThreads.
//     int numRowPerThread = args->height / args->numThreads;
//     int startRow = args->threadId * numRowPerThread;
//     if (args->threadId == args->numThreads - 1) {
//         numRowPerThread = args->height - startRow;
//     }

//     // Call the serial version of the function to compute the assigned part of the image.
//     mandelbrotSerial(
//         args->x0, args->y0, args->x1, args->y1,
//         args->width, args->height,
//         startRow, numRowPerThread,
//         args->maxIterations,
//         args->output);

//     // A simple print to confirm the thread has run.
//     // Note: In performance-critical code, you might remove prints from the timed section.
//     printf("Hello world from thread %d\n", args->threadId);

//     double endTime = CycleTimer::currentSeconds();
//     double minSerial = 1e30;
//     minSerial = std::min(minSerial, endTime - startTime);
//     printf("[thread %d]:\t[%.3f] ms\n", args->threadId, minSerial * 1000);
// }

// void workerThreadStart(WorkerArgs * const args) {
//     double startTime = CycleTimer::currentSeconds();

//     // This logic correctly partitions the image by blocks of rows.
//     // The last thread handles any remaining rows if height is not divisible by numThreads.
//     int numRowPerThread = args->height / args->numThreads;
//     int startRow = args->threadId * numRowPerThread;
//     if (args->threadId == args->numThreads - 1) {
//         numRowPerThread = args->height - startRow;
//     }

//     // Call the serial version of the function to compute the assigned part of the image.
//     mandelbrotSerial(
//         args->x0, args->y0, args->x1, args->y1,
//         args->width, args->height,
//         startRow, numRowPerThread,
//         args->maxIterations,
//         args->output);

//     // A simple print to confirm the thread has run.
//     // Note: In performance-critical code, you might remove prints from the timed section.
//     printf("Hello world from thread %d\n", args->threadId);

//     double endTime = CycleTimer::currentSeconds();
//     double minSerial = 1e30;
//     minSerial = std::min(minSerial, endTime - startTime);
//     printf("[thread %d]:\t[%.3f] ms\n", args->threadId, minSerial * 1000);
// }

void workerThreadStart(WorkerArgs * const args) {
    double startTime = CycleTimer::currentSeconds();

    // This logic correctly partitions the image by blocks of rows.
    // The last thread handles any remaining rows if height is not divisible by numThreads.
    int startRow = args->threadId;

    // Call the serial version of the function to compute the assigned part of the image.
    mandelbrotInterleave(
        args->x0, args->y0, args->x1, args->y1,
        args->width, args->height,
        startRow,
        args->maxIterations,
        args->output, args->numThreads);

    // A simple print to confirm the thread has run.
    // Note: In performance-critical code, you might remove prints from the timed section.
    // printf("Hello world from thread %d\n", args->threadId);

    double endTime = CycleTimer::currentSeconds();
    double minSerial = 1e30;
    minSerial = std::min(minSerial, endTime - startTime);
    // printf("[thread %d]:\t[%.3f] ms\n", args->threadId, minSerial * 1000);
}



//
// MandelbrotThread --
//
// Multi-threaded implementation of mandelbrot set image generation.
// Threads of execution are created by spawning std::threads.
void mandelbrotThread(
    int numThreads,
    float x0, float y0, float x1, float y1,
    int width, int height,
    int maxIterations, int output[])
{
    static constexpr int MAX_THREADS = 32;

    if (numThreads > MAX_THREADS)
    {
        fprintf(stderr, "Error: Max allowed threads is %d\n", MAX_THREADS);
        exit(1);
    }

    // Creates thread objects that do not yet represent a thread.
    std::thread workers[MAX_THREADS];
    WorkerArgs args[MAX_THREADS];

    for (int i=0; i<numThreads; i++) {
      
        // TODO FOR CS149 STUDENTS: You may or may not wish to modify
        // the per-thread arguments here.  The code below copies the
        // same arguments for each thread
        args[i].x0 = x0;
        args[i].y0 = y0;
        args[i].x1 = x1;
        args[i].y1 = y1;
        args[i].width = width;
        args[i].height = height;
        args[i].maxIterations = maxIterations;
        args[i].numThreads = numThreads;
        args[i].output = output;
        args[i].threadId = i;
    }

    // Spawn the worker threads.  Note that only numThreads-1 std::threads
    // are created and the main application thread is used as a worker
    // as well.
    for (int i=1; i<numThreads; i++) {
        workers[i] = std::thread(workerThreadStart, &args[i]);
    }

    workerThreadStart(&args[0]);

    // join worker threads
    for (int i=1; i<numThreads; i++) {
        workers[i].join();
    }
}

