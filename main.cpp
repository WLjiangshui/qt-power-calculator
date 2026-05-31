/**
 * @file main.cpp
 * @brief 电力功率计算器 - 主入口
 * @version 1.0.0
 * 
 * 基于 Qt6 的电力系统功率参数计算工具
 * 支持：有功功率 P、无功功率 Q、视在功率 S 计算
 */

#include <QApplication>
#include <QLocale>
#include "powercalculator.h"

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);
    QLocale::setDefault(QLocale(QLocale::Chinese));

    PowerCalculator calc;
    calc.show();

    return app.exec();
}
