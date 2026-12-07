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