#include "Mylogger.hpp"
#include "Configuration.hpp"
#include <iostream>

// 日志布局器
#include <log4cpp/PatternLayout.hh>
// 输出到屏幕的终端(日志输出器)
#include <log4cpp/OstreamAppender.hh>
// 输出到文件(日志输出器)
#include <log4cpp/FileAppender.hh>
// 过滤器(依靠优先级)
#include <log4cpp/Priority.hh>

using std::cout;
using std::endl;
using std::string;
using namespace log4cpp;

// 在类外通过类名+作用域限定符初始化静态的Mylogger实例
Mylogger *Mylogger::_pInstance = nullptr;
// 静态数据成员默认初始化
Mylogger::AutoRelease Mylogger::_ar;

Mylogger::Mylogger()
:_cat(log4cpp::Category::getInstance("wd")) // 初始化叶子过滤器
{
    cout << "Mylogger()" << endl;
    // 1.创建日志布局对象
    PatternLayout *ptn1 = new PatternLayout();
    // 设置输出格式
    ptn1->setConversionPattern("%d %c [%p] %m%n");

    PatternLayout *ptn2 = new PatternLayout();
    ptn2->setConversionPattern("%d %c [%p] %m%n");

    // 2.创建日志目的地Appender对象(一个屏幕终端,一个日志文件)
    OstreamAppender *pOsAppender = new OstreamAppender("console", &cout);
    pOsAppender->setLayout(ptn1);
    // 从配置文件中获取日志存放路径
    string logfile = wd::Configuration::getInstance()->getConfigMap()["log_file"];
    cout << "set log file: " << logfile << endl;
    FileAppender *pFileAppender = new FileAppender("fileAppender", logfile);
    pFileAppender->setLayout(ptn2); // 设置输出格式
                                    
    // 3.设置Category对象(日志记录器)
    _cat.setPriority(Priority::DEBUG);
    _cat.addAppender(pOsAppender); // 设置两个输出器
    _cat.addAppender(pFileAppender);

}      
    
Mylogger::~Mylogger()
{
    cout << "~Mylogger()" << endl;
    // shutdown函数会回收日志布局,目的地的堆对象
    Category::shutdown();

}

// 错误信息
void Mylogger::error(const char *msg)
{
    _cat.error(msg);
}

// 警告信息
void Mylogger::warn(const char *msg)
{
    _cat.warn(msg);
}

// 调试信息
void Mylogger::debug(const char *msg)
{
    _cat.debug(msg);
}

// 普通信息
void Mylogger::info(const char *msg)
{
    _cat.info(msg);
}
