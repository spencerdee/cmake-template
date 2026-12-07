#include "gtest/gtest.h"
#include "BaseClassThread.h"
#include <atomic>

TEST(BaseClassThreadTests, StartStop)
{
    static std::atomic<bool> runningFlag(true);
    static std::atomic<int> counter{0};

    class TestThreadClass
    {
        public:
            TestThreadClass() {};
            ~TestThreadClass() {};
            void Run()
            {
                while (runningFlag)
                {
                    std::this_thread::sleep_for(std::chrono::milliseconds(10));
                    ++counter;
                }
            }
    };

    TestThreadClass testThreadObject;
    BaseClassThread thread(&testThreadObject);
    thread.Start();

    std::this_thread::sleep_for(std::chrono::seconds(1));
    runningFlag = false;

    EXPECT_GE(counter.load(), 99);

    thread.End();
}