#ifndef basethreadh
#define basethreadh

#include <thread>

template <class BaseClass>
class BaseClassThread {
    public:
        BaseClassThread(BaseClass* baseClass) : baseClass(baseClass) {};
        ~BaseClassThread() {};

        int End() {
            thread.join();
            return 0;
        };

        void Start() {
            thread = std::thread(&BaseClass::Run, baseClass);
        };
        
    private:
        std::thread thread;

        BaseClass* baseClass = nullptr;
};
#endif // basethreadh