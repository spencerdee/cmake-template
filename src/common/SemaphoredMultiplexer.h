#ifndef semaphored_multiplexer_hpp
#define semaphored_multiplexer_hpp

#include "LinkedList.hpp"
#include <condition_variable>

template <typename T> class RingQueue;
class CountingSemaphore;

class SemaphoredMultiplexer
{
    public:
        friend class CountingSemaphore;

        SemaphoredMultiplexer(size_t maxCount);
        ~SemaphoredMultiplexer();
        bool AddSemaphore(CountingSemaphore* semaphore);
        bool RemoveSemaphore(CountingSemaphore* semaphore);
        CountingSemaphore* WaitForAny();

    private:
        uint maxCount = 0;

        std::mutex rosterMtx;
        LinkedListPreallocated<CountingSemaphore*>* semaphores;

        RingQueue<CountingSemaphore*>* eventQueue;

        std::condition_variable cv;
        std::mutex condMtx;
        std::atomic<bool> eventAvailable{false};
};

#endif