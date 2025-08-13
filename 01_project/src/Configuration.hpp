#ifndef __Configuration_H_
#define __Configuration_H_

#include <map>
#include <string>

using namespace std;

namespace wd
{
class Configuration
{
    // 在配置类的内部写一个实现资源自动释放的类
    // 利用静态对象的析构函数在程序结束时自动调用的特性
    // 确保单例对象在程序退出时被正确释放,避免了内存泄漏问题
    class AutoRelease
    {
    public:
        AutoRelease(){}
        ~AutoRelease()
        {
            if(_pInstance)
            {
                delete _pInstance;
                _pInstance = nullptr;
            }
        }

    };

public:
    static Configuration *getInstance();
    map<string, string> &getConfigMap();
    void display() const;

private:
    Configuration();
    ~Configuration();

    // 负责读取配置文件
    void readConfiguration();

private:
    map<string, string>   _configMap;
    static Configuration *_pInstance;
    static AutoRelease    _ar; // 自动释放类的静态对象

};

} // end of namesapce wd

#endif

