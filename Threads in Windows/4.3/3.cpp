#include <iostream>
#include <windows.h>
DWORD WINAPI ThreadFunction(LPVOID lpParam)
{
    int threadId = *(int *)lpParam;
    for (int i = 0; i < 5; i++)
    {
        std::cout << "Thread " << threadId << " - Count: " << i << std::endl;
        Sleep(1000);
    }
    return 0;
}
int main()
{
    const int NUM_THREADS = 3;
    HANDLE threads[NUM_THREADS];
    int threadIds[NUM_THREADS];
    for (int i = 0; i < NUM_THREADS; i++)
    {
        threadIds[i] = i + 1;
        threads[i] = CreateThread(
            NULL,
            0,
            ThreadFunction,
            &threadIds[i],
            0,
            NULL
        );
        if (threads[i] == NULL)
        {
            std::cerr << "Failed to create thread " << i << std::endl;
            return 1;
        }
    }
    WaitForMultipleObjects(NUM_THREADS, threads, TRUE, INFINITE);
    for (int i = 0; i < NUM_THREADS; i++)
    {
        CloseHandle(threads[i]);
    }
}