#include "CountingSemaphore.h"
#include "RingQueue.h"
#include "SemaphoredMultiplexer.h"

CountingSemaphore::CountingSemaphore(int initialCount) : cSemaphore(initialCount) {}

void CountingSemaphore::Wait() {
    cSemaphore.acquire();
};

void CountingSemaphore::Signal() {
    cSemaphore.release();
    semMultAccMtx.lock();
    if (inSempahoreMultiplexer && semaphoreMultiplexer != nullptr) {
        semaphoreMultiplexer->eventQueue->Push(this);
        {
            std::lock_guard<std::mutex> lock(semaphoreMultiplexer->condMtx);
            semaphoreMultiplexer->eventAvailable.store(true);
        }
        semaphoreMultiplexer->cv.notify_one();
    }
    semMultAccMtx.unlock();
};