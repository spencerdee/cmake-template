#ifndef counting_semaphore_hpp
#define counting_semaphore_hpp

#include <mutex>
#include <semaphore>

class SemaphoredMultiplexer;

class CountingSemaphore {
    public:
        friend class SemaphoredMultiplexer;

        CountingSemaphore(int initialCount = 0);
        void Wait();
        void Signal();
    private:
        std::counting_semaphore<10000> cSemaphore;
        bool inSempahoreMultiplexer = false;
        SemaphoredMultiplexer* semaphoreMultiplexer = nullptr;
        std::mutex semMultAccMtx;
};

#endif