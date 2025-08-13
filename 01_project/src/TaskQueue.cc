#include "TaskQueue.hpp"
#include "MutexLock.hpp"

#include <iostream>

namespace wd
{

TaskQueue::TaskQueue(size_t sz)
:_queSize(sz)
,_mutex()
,_notFull(_mutex)
,_notEmpty(_mutex)
,_flag(true)
{
}

bool TaskQueue::empty() const
{
    return _que.size() == 0;
}

bool TaskQueue::full() const
{
    return _que.size() == _queSize;
}

// push函数运行在生产者线程
void TaskQueue::push(ElemType e)
{
    // 准备访问临界资源_que
    MutexLockGuard autolock(_mutex);
    // 使用while防止虚假唤醒
    while(full())
    {
        _notFull.wait();
    }
    // 往队列中存放数据
    _que.push(e);
    // 通知消费者线程取数据
    _notEmpty.notify();
}

// pop函数运行在消费者线程
ElemType TaskQueue::pop()
{
    MutexLockGuard autolock(_mutex);
    // 队列工作且为空时等待
    while(_flag && empty())
    {
        // 消费者线程阻塞
        _notEmpty.wait();
    }
    
    // _flag标志为true时表示还有任务可以执行
    if(_flag)
    {
        ElemType temp = _que.front(); // 从队头取数据
        _que.pop();

        // 再通知生产者线程放数据
        _notFull.notify();
        return temp;
    }
    else 
    {
        // 没有任务可以执行了
        return nullptr;
    }

}

// 设置标志位为false,停止队列工作
void TaskQueue::wakeup()
{
    // 没有任务可以执行了,直接设为false,防止工作线程阻塞在_notEmpty.wait()上
    _flag = false;
    _notEmpty.notifyAll(); // 唤醒所有等待的消费者线程
}


} // end of namespace wd
