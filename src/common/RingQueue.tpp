#include "CountingSemaphore.h"
#include <unistd.h>
#include "RingQueue.h"
#include "SemaphoredMultiplexer.h"

template <typename T>
RingQueue<T>::RingQueue(uint capacity)
{
    this->capacity = capacity;
    semaphore = new CountingSemaphore(0); // Initialize semaphore with 0, indicating the queue is empty

    // allocate memory and virtual memory
    size_t pageSize = sysconf(_SC_PAGESIZE);
    allocSize = ((capacity * sizeof(T) + pageSize - 1) / pageSize) * pageSize;
    int fd = memfd_create("RingQueue", MFD_CLOEXEC);
    if (fd == -1) {
        throw std::runtime_error("Failed to create memfd");
    }

    if (ftruncate(fd, allocSize) == -1) {
        close(fd);
        throw std::runtime_error("Failed to set size of memfd");
    }

    void* base = mmap(nullptr, 2 * allocSize, PROT_NONE, MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);

    if (base == MAP_FAILED) {
        close(fd);
        throw std::runtime_error("Failed to allocate virtual memory");
    }

    void* firstHalf = mmap(base, allocSize, PROT_READ | PROT_WRITE, MAP_SHARED | MAP_FIXED, fd, 0);
    void* secondHalf = mmap(static_cast<char*>(base) + allocSize, allocSize, PROT_READ | PROT_WRITE, MAP_SHARED | MAP_FIXED, fd, 0);

    close(fd);

    if (firstHalf == MAP_FAILED || secondHalf == MAP_FAILED) {
        munmap(base, 2 * allocSize);
        throw std::runtime_error("Failed to map memory");
    }

    buffer = static_cast<T*>(base);
};

template <typename T>
RingQueue<T>::~RingQueue()
{
    if (buffer) {
        munmap(buffer, 2 * allocSize);
    }
    if (semaphore) {
        delete semaphore;
    }
}

template <typename T>
bool RingQueue<T>::Push(const T& item)
{
    std::lock_guard<std::mutex> lock(mutex);
    if (size == capacity) {
        return false; // Queue is full
    }

    buffer[tail] = item;
    tail = (tail + 1) % capacity;
    ++size;
    semaphore->Signal(); // Signal that an item has been added
    return true;
};

template <typename T>
std::optional<T> RingQueue<T>::Pop()
{
    semaphore->Wait(); // Wait for an item to be available
    mutex.lock();
    if (size == 0) {
        return std::nullopt; // Queue is empty
    }

    T item = buffer[head];
    head = (head + 1) % capacity;
    --size;
    mutex.unlock();
    return item;
};
template <typename T>
inline CountingSemaphore* RingQueue<T>::AddToMultiplexer(SemaphoredMultiplexer *multiplexer)
{
    CountingSemaphore* insSem = nullptr;
    if(multiplexer->AddSemaphore(semaphore) == 0)
    {
        insSem = semaphore;
    }
    return insSem;
}