
template <typename BaseClass>
BaseClassThread<BaseClass>::BaseClassThread(BaseClass* baseClass) : baseClass(baseClass) {};

template <typename BaseClass>
BaseClassThread<BaseClass>::~BaseClassThread() {};

template <typename BaseClass>
int BaseClassThread<BaseClass>::End() {
    thread.join();
    return 0;
};

template <typename BaseClass>
void BaseClassThread<BaseClass>::Start() {
    thread = std::thread(&BaseClass::Run, baseClass);
};

template <typename BaseClass>
bool BaseClassThread<BaseClass>::IsJoinable() {
    return thread.joinable();
};