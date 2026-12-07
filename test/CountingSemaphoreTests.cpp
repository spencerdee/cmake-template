#include "gtest/gtest.h"
#include "CountingSemaphore.h"
#include "BaseClassThread.h"
#include <atomic>

TEST(CountingSemaphoreTests, WaitSignal)
{
    static std::atomic<bool> runningFlag(true);
    static std::atomic<int> counter{0};
    static CountingSemaphore semaphore(0);

    class TestThreadClass
    {
        public:
            TestThreadClass() {};
            ~TestThreadClass() {};
            void Run()
            {
                while (runningFlag)
                {
                    semaphore.Wait();
                    ++counter;
                }
                printf("Thread exiting\n");
            }
    };

    TestThreadClass testThreadObject;
    BaseClassThread thread(&testThreadObject);
    thread.Start();

    for (int i = 0; i < 100; ++i) {
        semaphore.Signal();
        std::this_thread::sleep_for(std::chrono::microseconds(100));
        EXPECT_EQ(counter.load(), i + 1);
    }

    runningFlag = false;
    semaphore.Signal();
    thread.End();
    EXPECT_EQ(counter.load(), 101);
}