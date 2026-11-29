#include "StackTracker.hpp"

#include <cstdint>

namespace StackTracker {
    size_t GetStackUsage() {
        pthread_attr_t attr;
        pthread_getattr_np(pthread_self(), &attr);

        void*   stackBase = NULL;
        size_t  stackSize = 0;
        pthread_attr_getstack(&attr, &stackBase, &stackSize);
        pthread_attr_destroy(&attr);

        uintptr_t stackTop = (uintptr_t)stackBase + stackSize;

        char localVar = 0;
        uintptr_t currentSp = (uintptr_t)&localVar;

        size_t usedBytes = (size_t)(stackTop - currentSp);

        return usedBytes;
    }
}
