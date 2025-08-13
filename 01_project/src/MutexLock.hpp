#ifndef __MutexLock_H__
#define __MutexLock_H__
#include "Noncopyable.hpp"

#include <pthread.h>

namespace wd
{

class MutexLock
    :private Noncopyable
{
public:
    MutexLock();
    ~MutexLock();

    void lock();
    void unlock();

    // 外界获取互斥锁的接口函数
    pthread_mutex_t *getMutexPtr()
    {
        return &_mutex; // 用引用确保是同一把锁
    }


private:
    // 互斥锁
    pthread_mutex_t _mutex;

};

class MutexLockGuard
{
public:
    MutexLockGuard(MutexLock &m)
    :_mutexObj(m)
    {
        _mutexObj.lock();
    }

    ~MutexLockGuard()
    {
        _mutexObj.unlock();
    }

private:
    MutexLock &_mutexObj;

};


} // end of namespace wd

#endif

