#ifndef __Condition_H__
#define __Condition_H__
#include "Noncopyable.hpp"
#include <pthread.h>

namespace wd
{
class MutexLock;

class Condition
    :private Noncopyable
{
public:
    Condition(MutexLock &m);
    ~Condition();

    void wait();
    void notify();
    void notifyAll();

private:
    pthread_cond_t _cond;
    MutexLock &_mutexObj;

};

} // end of namespace wd

#endif

