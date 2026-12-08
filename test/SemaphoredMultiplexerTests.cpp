#include "gtest/gtest.h"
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

    SemaphoredMultiplexer multiplexer(10);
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
    static RingQueue<int> ringQueue(100);
    static std::atomic<bool> running{true};
    static std::atomic<int> count{0};

    class Signaller
    {
        public:
            Signaller(uint n) : n(n) {}

            void Run()
            {
                while(running.load() && count < 100)
                {
                    this_thread::sleep_for(std::chrono::microseconds(n));
                    ringQueue.Push(n);
                }
                std::this_thread::sleep_for(std::chrono::milliseconds(100));
                ringQueue.Push(1000);
            }

            uint n = 0;
    };

    SemaphoredMultiplexer multiplexer(10);
    CountingSemaphore* ringQueueSemaphore = ringQueue.AddToMultiplexer(&multiplexer);

    Signaller signaller1(999);
    BaseClassThread<Signaller> signallerThread1 = BaseClassThread<Signaller>(&signaller1);
    
    Signaller signaller2(1000);
    BaseClassThread<Signaller> signallerThread2 = BaseClassThread<Signaller>(&signaller2);

    signallerThread1.Start();
    std::this_thread::sleep_for(std::chrono::microseconds(500));
    signallerThread2.Start();

    uint cycles = 0;
    uint lastRecv = 0;
    while (cycles < 100)
    {
        CountingSemaphore* recvSignal = multiplexer.WaitForAny();
        EXPECT_EQ(recvSignal, ringQueueSemaphore);
        std::optional<int> val = ringQueue.Pop();
        EXPECT_TRUE(val.has_value());
        if (lastRecv == 999)
        {
            EXPECT_EQ(val.value(), 1000) << "Cycles: " << cycles;
        }
        else
        {
            EXPECT_EQ(val.value(), 999) << "Cycles: " << cycles;
        }
        lastRecv = val.value();

        if (val.value() > lastRecv)
        {
            break;
        }

        cycles++;
    }

    EXPECT_EQ(cycles, 100);

    running.store(false);
    signallerThread1.End();
    signallerThread2.End();
}