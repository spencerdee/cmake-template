#include <gtest/gtest.h>
#include <gmock/gmock.h>
#include "SemaphoredMultiplexer.h"
#include "RingQueue.h"
#include "BaseClassThread.h"

TEST(SemaphoredMultiplexerTests, BasicFunctionality)
{
    static RingQueue<int> ringQueue(100);
    static std::atomic<bool> running{true};
    static std::atomic<int> count{0};

    class Signaller
    {
        public:
            void Run()
            {
                while(running.load() && count < 100)
                {
                     ringQueue.Push(count++);
                    this_thread::sleep_for(std::chrono::microseconds(count));
                }
                std::this_thread::sleep_for(std::chrono::milliseconds(100));
                ringQueue.Push(1000);
            }
    };

    SemaphoredMultiplexer multiplexer(1000);
    CountingSemaphore* ringQueueSemaphore = ringQueue.AddToMultiplexer(&multiplexer);

    Signaller signaller;
    BaseClassThread<Signaller> signallerThread = BaseClassThread<Signaller>(&signaller);
    signallerThread.Start();

    uint cycles = 0;
    uint recvCount = 0;
    while (cycles < 100 && recvCount < 100)
    {
        CountingSemaphore* recvSignal = multiplexer.WaitForAny();
        EXPECT_EQ(recvSignal, ringQueueSemaphore);
        std::optional<int> val = ringQueue.Pop();
        EXPECT_TRUE(val.has_value());
        EXPECT_EQ(recvCount++, val.value());

        if (val.value() > recvCount)
        {
            break;
        }

        cycles++;
    }

    EXPECT_EQ(cycles, recvCount);

    running.store(false);
    signallerThread.End();
}

TEST(SemaphoredMultiplexerTests, MultipleSignallers)
{
    static RingQueue<int> ringQueue1(100);
    static RingQueue<int> ringQueue2(100);
    static std::atomic<bool> running{true};
    static std::atomic<bool> hold{false};

    class Signaller
    {
        public:
            Signaller(uint n, RingQueue<int>* ringQueue) : n(n), ringQueue(ringQueue) {}

            void Run()
            {
                while(hold.load()){};

                while(running.load() && n < 100)
                {
                    this_thread::sleep_for(std::chrono::microseconds(100));
                    ringQueue->Push(n++);
                }
            }

            uint n = 0;
            RingQueue<int>* ringQueue;
    };

    SemaphoredMultiplexer multiplexer(1000);
    CountingSemaphore* ringQueue1Semaphore = ringQueue1.AddToMultiplexer(&multiplexer);
    CountingSemaphore* ringQueue2Semaphore = ringQueue2.AddToMultiplexer(&multiplexer);

    Signaller signaller1(0, &ringQueue1);
    BaseClassThread<Signaller> signallerThread1 = BaseClassThread<Signaller>(&signaller1);
    
    Signaller signaller2(0, &ringQueue2);
    BaseClassThread<Signaller> signallerThread2 = BaseClassThread<Signaller>(&signaller2);

    signallerThread1.Start();
    signallerThread2.Start();
    std::this_thread::sleep_for(std::chrono::milliseconds(100));
    hold.store(true);

    uint cycles = 0;
    uint lastRecv1 = 0;
    uint lastRecv2 = 0;
    uint repeatCount = 0;
    CountingSemaphore* lastSignal = nullptr;
    while (cycles < 200)
    {
        CountingSemaphore* recvSignal = multiplexer.WaitForAny();
        EXPECT_THAT(recvSignal, ::testing::AnyOf(ringQueue1Semaphore, ringQueue2Semaphore));
        if (lastSignal == recvSignal)
        {
            repeatCount++;
        }
        lastSignal = recvSignal;
        if (recvSignal == ringQueue1Semaphore)
        {
            std::optional<int> value = ringQueue1.Pop();
            EXPECT_TRUE(value.has_value());
            EXPECT_EQ(lastRecv1++, value.value());
        }
        else
        {
            std::optional<int> value = ringQueue2.Pop();
            EXPECT_TRUE(value.has_value());
            EXPECT_EQ(lastRecv2++, value.value());
        }
        cycles++;
    }

    printf("%d", repeatCount);

    EXPECT_EQ(cycles, 200);

    running.store(false);
    signallerThread1.End();
    signallerThread2.End();
}