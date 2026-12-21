#include "SemaphoredMultiplexer.h"
#include "RingQueue.h"
#include "CountingSemaphore.h"

SemaphoredMultiplexer::SemaphoredMultiplexer(size_t maxCount) : maxCount(maxCount)
{
    eventQueue = new RingQueue<CountingSemaphore*>(maxCount);
    semaphores = new LinkedListPreallocated<CountingSemaphore*>(maxCount);
};

SemaphoredMultiplexer::~SemaphoredMultiplexer()
{
    LinkedListNode<CountingSemaphore*>* node = semaphores->first();
    while (node != nullptr)
    {
        node->data->semMultAccMtx.lock();
        node->data->inSempahoreMultiplexer = false;
        node->data->semaphoreMultiplexer = nullptr;
        node->data->semMultAccMtx.unlock();
        node = node->next;
    }

    delete semaphores;
    delete eventQueue;
};

int SemaphoredMultiplexer::AddSemaphore(CountingSemaphore* semaphore)
{
    bool result = false;
    rosterMtx.lock();
    if (semaphores->length() < maxCount)
    {
        result = semaphores->append(semaphore);
        if (result == 0)
        {
            semaphore->semMultAccMtx.lock();
            semaphore->inSempahoreMultiplexer = true;
            semaphore->semaphoreMultiplexer = this;
            semaphore->semMultAccMtx.unlock();
        }
    }
    rosterMtx.unlock();
    return result;
}

int SemaphoredMultiplexer::RemoveSemaphore(CountingSemaphore* semaphore)
{
    bool result = false;
    rosterMtx.lock();
    LinkedListNode<CountingSemaphore*>* node = semaphores->first();
    while (node != nullptr)
    {
        if (node->data == semaphore)
        {
            result = true;
            break;
        }
        node = node->next;
    }
    if (result)
    {
        semaphore->semMultAccMtx.lock();
        semaphore->inSempahoreMultiplexer = false;
        semaphore->semaphoreMultiplexer = nullptr;
        semaphore->semMultAccMtx.unlock();
    }
    rosterMtx.unlock();
    return result;
}

CountingSemaphore* SemaphoredMultiplexer::WaitForAny()
{
    std::unique_lock<std::mutex> lock(condMtx);
    cv.wait(lock, [this] { return eventAvailable.load(); });
    std::optional<CountingSemaphore*> event = eventQueue->Pop();
    CountingSemaphore* output = nullptr;
    if (event.has_value())
    {
        output = event.value();
    }
    return output;
}