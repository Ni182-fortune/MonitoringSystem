#ifndef __ThreadPool_H__
#define __ThreadPool_H__
#include "Thread.hpp"
#include "TaskQueue.hpp"
#include <vector>
#include <memory>

using std::vector;
using std::unique_ptr;

namespace wd
{

class ThreadPool
{

public:
    ThreadPool(int n, int sz);
    void start();
    void stop();
    void addTask(Task &&task);

private:
    void doTask();

private:
    int _threadNum;
    int _queSize;
    bool _isExit;
    // 存储线程
    vector<unique_ptr<Thread>> _threads;
    TaskQueue _taskQue;

};

} // end of namespace wd

#endif

