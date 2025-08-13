#ifndef __Mylogger_H_
#define __Mylogger_H_

#include <iostream>
#include <log4cpp/Category.hh>

using std::cout;
using std::endl;

class Mylogger
{
    // 使用RAII技术确保程序退出时自动释放日志资源
    class AutoRelease
    {
    public:
        AutoRelease() {}
        ~AutoRelease() {
            if(_pInstance) {
                delete _pInstance;
            }
        }
    };

public:
    // 单例设计模式,确保整个程序只有一个日志实例
    static Mylogger *getInstance()
    {
        if(nullptr == _pInstance) {
            _pInstance = new Mylogger();
        }
        return _pInstance;
    }

    // 提供手动释放的方式
    static void destroy()
    {
        if(_pInstance) {
            delete _pInstance;
            _pInstance = nullptr;
        }
    }

    void error(const char *msg);

    template <class... Args>
    void error(const char *msg, Args... args)
    {
        _cat.error(msg, args...);
    }

    void warn(const char *msg);

    template <class... Args>
    void warn(const char *msg, Args... args)
    {
        _cat.warn(msg, args...);
    }

    void debug(const char *msg);

    template <class... Args>
    void debug(const char *msg, Args... args)
    {
        _cat.debug(msg, args...);
    }

    void info(const char *msg);

    template <class... Args>
    void info(const char *msg, Args... args)
    {
        _cat.info(msg, args...);
    }


private:
    Mylogger();
    ~Mylogger();

private:
    // 创建日志类的实例
    static Mylogger * _pInstance;
    // 创建日志记录器的引用对象
    log4cpp::Category & _cat;
    // 静态的自动释放类对象
    static AutoRelease _ar;
};


// 通过addprefix宏自动添加日志信息来源
// 格式类似: [文件名:函数名:行号]
#define addprefix(msg) string("[")\
    .append(__FILE__).append(":")\
    .append(__func__).append(":")\
    .append(std::to_string(__LINE__)).append("]")\
    .append(msg).c_str()

// 使用宏定义进行调用
#define LogInfo(msg, ...) Mylogger::getInstance()->info(addprefix(msg), ##__VA_ARGS__)
#define LogError(msg, ...) Mylogger::getInstance()->error(addprefix(msg), ##__VA_ARGS__)
#define LogWarn(msg, ...) Mylogger::getInstance()->warn(addprefix(msg), ##__VA_ARGS__)
#define LogDebug(msg, ...) Mylogger::getInstance()->debug(addprefix(msg), ##__VA_ARGS__)




#endif

