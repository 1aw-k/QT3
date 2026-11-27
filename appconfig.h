#ifndef APPCONFIG_H
#define APPCONFIG_H

#include <QString>

namespace AppConfig
{
inline QString studentNumber()
{
    return QString::fromUtf8(u8"2024414290120");
}

inline QString studentName()
{
    return QString::fromUtf8(u8"廖宇晖");
}

inline QString applicationTitle()
{
    return QString::fromUtf8(u8"医院患者信息管理系统");
}
}

#endif // APPCONFIG_H
