#include "ThreadPool.hpp"
#include <unistd.h>
#include <iostream>

using std::cout;
using std::endl;

namespace wd
{
ThreadPool::ThreadPool(int n, int sz)
:_threadNum(n)
,_queSize(sz)
,_threads()
,_taskQue(_queSize)
{
    // 提前开辟vector空间
    _threads.reserve(_threadNum);
}   

void ThreadPool::start()
{
    for(int i = 0; i <_threadNum; ++i)
    {
        // 将线程池中的doTask方法打包成一个函数对象,注册给子线程对象
        // 这里使用std::bind
        unique_ptr<Thread> up(new Thread(std::bind(&ThreadPool::doTask, this)));
        // 添加工作线程
        _threads.push_back(std::move(up));
    }

    for(auto &thread: _threads)
    {
        // 把每一个工作线程启动起来
        thread->start();
    }
}

void ThreadPool::addTask(Task &&task)
{
    if(task)
    {
        _taskQue.push(std::move(task));
    }

}

// 每个工作线程要做的事
void ThreadPool::doTask()
{
    while(!_isExit)
    {
        // 从任务队列中获取任务
        Task ftask = _taskQue.pop();
        if(ftask)
        {
            // 执行任务
            ftask();
        }
    }

}

// 停止线程池的执行
void ThreadPool::stop()
{
    // 当所有任务都执行完毕后再退出
    while(!_taskQue.empty())
    {
        // 需要等一等
        usleep(100);
    }

    // 正常回收每一个工作线程
    if(!_isExit)
    {
        _isExit = true;
        //唤醒所有可能阻塞在 pop操作上的线程
        _taskQue.wakeup();
        for(auto &thread: _threads)
        {
            thread->join();
        }
    }
}
    

}// end of namespace wd
