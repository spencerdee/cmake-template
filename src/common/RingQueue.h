#ifndef ringqueue_hpp
#define ringqueue_hpp

#include <optional>
#include <memory>
#include <linux/memfd.h>
#include <sys/mman.h>

class CountingSemaphore;

template <typename T>
class RingQueue
{
    public:
        RingQueue(uint capacity);
        ~RingQueue();

        bool Push(const T& item);
        std::optional<T> Pop();

        uint Size() const
        {
            std::lock_guard<std::mutex> lock(mutex);
            return size;
        }

        CountingSemaphore* AddToMultiplexer(SemaphoredMultiplexer* multiplexer);

        RingQueue(const RingQueue&) = delete;
        RingQueue& operator=(const RingQueue&) = delete;

    private:
        uint size = 0;
        uint capacity = 0;
        uint head = 0;
        uint tail = 0;
        T* buffer = nullptr;
        size_t allocSize = 0;
        mutable std::mutex mutex;
        CountingSemaphore* semaphore = nullptr;
};

#include "RingQueue.tpp"

#endif