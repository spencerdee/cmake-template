#include "gtest/gtest.h"
#include "RingQueue.h"
#include "BaseClassThread.h"
#include <atomic>

TEST(RingQueueTests, BasicFunctionality)
{
    RingQueue<int> queue(10);
    EXPECT_EQ(queue.Size(), 0);

    for (int i = 0; i < 10; ++i) {
        EXPECT_TRUE(queue.Push(i));
        EXPECT_EQ(queue.Size(), i + 1);
    }

    EXPECT_FALSE(queue.Push(10)); // Queue should be full

    for (int i = 0; i < 10; ++i) {
        auto item = queue.Pop();
        EXPECT_TRUE(item.has_value());
        EXPECT_EQ(item.value(), i);
        EXPECT_EQ(queue.Size(), 9 - i);
    }

    EXPECT_EQ(queue.Size(), 0); // Queue should be empty
}

TEST(RingQueueTests, ThreadedTest)
{
    static std::atomic<bool> running{true};
    static RingQueue<int> queue(1000);
    static std::atomic<int> consumedCount{0};

    class Consumer
    {
        public:
            Consumer() {}

            void Run()
            {
                while(running)
                {
                    std::optional<int> item = queue.Pop();
                    if (item.has_value())
                    {
                        consumedCount++;
                    }
                }
            }
    };

    Consumer consumer;
    BaseClassThread<Consumer> consumerThread(&consumer);
    consumerThread.Start();

    EXPECT_EQ(queue.Size(), 0);
    EXPECT_EQ(consumedCount.load(), 0);
    
    for (int i = 0; i < 1000; ++i) {
        EXPECT_TRUE(queue.Push(i));
    }

    while(queue.Size() > 0)
    {
        std::this_thread::sleep_for(std::chrono::milliseconds(10));
    }
    EXPECT_EQ(queue.Size(), 0);
    EXPECT_EQ(consumedCount.load(), 1000);

    running = false;
    queue.Push(0); // Push a dummy item to unblock the consumer thread
    consumerThread.End();
}

TEST(RingQueueTests, MultipleThreadsTest)
{
    static std::atomic<bool> running{true};
    static RingQueue<int> queue(1000);
    static std::atomic<int> pushCount{0};

    class Producer
    {
        public:
            Producer() {}

            void Run()
            {
                while(running && pushCount.load() < 1000)
                {
                    queue.Push(pushCount++);
                    std::this_thread::sleep_for(std::chrono::microseconds(pushCount.load()));
                }
            }
    };

    EXPECT_EQ(queue.Size(), 0);

    Producer producer[10];
    BaseClassThread<Producer>* producerThreads[10];
    for (int i = 0; i < 10; ++i) {
        producerThreads[i] = new BaseClassThread<Producer>(&producer[i]);
        producerThreads[i]->Start();
    }

    for (int i = 0; i < 1000; ++i) {
        EXPECT_TRUE(queue.Pop().has_value());
    }

    EXPECT_EQ(queue.Size(), 0);
    EXPECT_EQ(pushCount.load(), 1000);

    running = false;
    for (int i = 0; i < 10; ++i) {
        producerThreads[i]->End();
        delete producerThreads[i];
    }
}