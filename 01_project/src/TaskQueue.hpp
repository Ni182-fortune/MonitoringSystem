#ifndef __TaskQueue_H__
#define __TaskQueue_H__

#include "MutexLock.hpp"
#include "Condition.hpp"
#include "Task.hpp"

#include <iostream>
#include <queue>
namespace wd
{

// 设置一个元素类型(using Task = std::function<void()>)
using ElemType = wd::Task;

class TaskQueue
{
public:
    TaskQueue(size_t sz);

    bool empty() const;
    bool full() const;
    void push(ElemType e);
    ElemType pop();

    // 返回任务队列的大小
    int size() const
    {
        return _que.size();
    }

    void wakeup();

private:
    // 存放任务(一个个函数)
    std::queue<ElemType> _que;
    size_t _queSize; // 表示的是队列元素的最大个数
    MutexLock _mutex;
    Condition _notFull;
    Condition _notEmpty;
    bool _flag;

};




} // end of namespace wd

#endif

