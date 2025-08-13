#include "Thread.hpp"
#include <stdio.h>
#include <string.h>

namespace wd
{

Thread::Thread(ThreadCallback &&cb)
:_pthid(0)
,_isRunning(false)
,_cb(std::move(cb))
{}

void Thread::start()
{
    // 第四个参数直接传递Thread对象本身过去,交给线程入口函数的参数
    // 创建成功返回0
    int ret = pthread_create(&_pthid, nullptr, start_routine, this);
    if(ret != 0)
    {
        fprintf(stderr, "pthread_create: %s\n", strerror(ret));
        return;
    }

    _isRunning = true;
}

//参数arg是通过pthread_create的第四个参数传递过来的
void *Thread::start_routine(void *arg)
{
    Thread *pthread = static_cast<Thread*>(arg);
    if(pthread)
    {
        pthread->_cb();
    }
    return nullptr;
}

// 结束线程运行
void Thread::join()
{
    if(_isRunning)
    {
        pthread_join(_pthid, nullptr);
        _isRunning = false;
    }
}
} // end of namespace wd
