#ifndef basethreadh
#define basethreadh

#include <thread>

template <class BaseClass>
class BaseClassThread {
    public:
        BaseClassThread(BaseClass* baseClass);
        ~BaseClassThread();
        int End();
        void Start();
        bool IsJoinable();
        
    private:
        std::thread thread;
        BaseClass* baseClass = nullptr;
};

#include "BaseClassThread.tpp"

#endif // basethreadh