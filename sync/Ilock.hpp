#pragma once
#include <string>

struct ILock {
    virtual ~ILock() = default;
    virtual void lock() = 0;
    virtual void unlock() = 0;
    virtual const char* name() const = 0;
};

struct Guard {
    ILock& l;
    explicit Guard(ILock& lock) : l(lock) { l.lock(); }
    ~Guard() { l.unlock(); }
    Guard(const Guard&) = delete;
    Guard& operator=(const Guard&) = delete;
};
