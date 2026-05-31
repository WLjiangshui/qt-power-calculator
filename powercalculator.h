/**
 * @file powercalculator.h
 * @brief 电力功率计算器 - 头文件
 * @version 1.0.0
 * 
 * 提供三相交流电路功率计算功能
 * P = √3 × U × I × cosφ    (有功功率)
 * Q = √3 × U × I × sinφ    (无功功率)  
 * S = √3 × U × I           (视在功率)
 */

#ifndef POWERCALCULATOR_H
#define POWERCALCULATOR_H

#include <QWidget>
#include <QLineEdit>
#include <QLabel>
#include <QPushButton>
#include <QComboBox>

class PowerCalculator : public QWidget
{
    Q_OBJECT

public:
    explicit PowerCalculator(QWidget *parent = nullptr);
    ~PowerCalculator();

private slots:
    void calculate();
    void clearAll();

private:
    void setupUI();
    void applyStyles();

    // 输入控件
    QLineEdit *m_voltageInput;     // 线电压 (V)
    QLineEdit *m_currentInput;     // 线电流 (A)
    QLineEdit *m_powerFactorInput; // 功率因数
    QComboBox *m_loadTypeCombo;    // 负载类型

    // 输出标签
    QLabel *m_activePowerLabel;    // 有功功率 P
    QLabel *m_reactivePowerLabel;  // 无功功率 Q
    QLabel *m_apparentPowerLabel;  // 视在功率 S
};

#endif // POWERCALCULATOR_H
