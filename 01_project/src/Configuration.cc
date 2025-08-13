#include "Configuration.hpp"
#include <iostream>
#include <fstream>
#include <sstream>

namespace wd
{
// 使用饿汉模式,在程序启动时就创建实例
Configuration *Configuration::_pInstance = getInstance();
Configuration::AutoRelease Configuration::_ar;

// 创建Configure类的实例对象
Configuration *Configuration::getInstance()
{
    if(_pInstance == nullptr)
    {
        _pInstance = new Configuration();
    }
    return _pInstance;
}

Configuration::Configuration()
{
    cout << "Configuration()" << endl;
    readConfiguration();
}

Configuration::~Configuration()
{
    cout << "~Configuration()" << endl;
}

void Configuration::readConfiguration()
{
    // 从指定路径读取配置文件
    string configfile("../configure/server.conf");
    // 打开并读取配置文件, ifs为输入文件流
    ifstream ifs(configfile);
    // 检查文件能否正常打开
    if(ifs.good())
    {
        string line;
        // 每次读取一行
        // 每行内容通过 istringstream拆解后存入 _configMap
        while(getline(ifs, line))
        {
            // 解析单行配置内容,将字符串按空格分隔为键值对
            istringstream iss(line);
            string key;
            string value;
            iss >> key >> value;
            // 配置文件内容被转换为 map<string, string>
            _configMap[key] = value;
        }
        // 重要的节点做个日志记录
        // 配置文件读取完毕
        cout << "reading config file " << configfile << " is over" << endl;
    }
    else
    {
        cout << "reading config file " << configfile << "error" << endl;
    }
}

//  获取配置项的map引用
map<string, string> &Configuration::getConfigMap()
{
    return _configMap;
}

// 打印所有配置项
void Configuration::display() const
{
    for(auto &elem: _configMap)
    {
        cout << elem.first << " ---> " << elem.second << endl;
    }
    cout << endl;
}

} // end of namespace wd
