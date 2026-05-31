/**
 * @file powercalculator.cpp
 * @brief 电力功率计算器 - 实现文件
 * @version 1.0.0
 */

#include "powercalculator.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QGridLayout>
#include <QGroupBox>
#include <QMessageBox>
#include <QFont>

#include <cmath>
#include <numbers>

PowerCalculator::PowerCalculator(QWidget *parent)
    : QWidget(parent)
{
    setupUI();
    applyStyles();
    setWindowTitle(tr("电力系统功率计算器 v1.0"));
    setMinimumSize(520, 420);
}

PowerCalculator::~PowerCalculator() = default;

void PowerCalculator::setupUI()
{
    auto *mainLayout = new QVBoxLayout(this);
    mainLayout->setSpacing(14);
    mainLayout->setContentsMargins(24, 20, 24, 20);

    // ========== 输入区域 ==========
    auto *inputGroup = new QGroupBox(tr("输入参数"));
    auto *inputGrid = new QGridLayout(inputGroup);
    inputGrid->setSpacing(10);

    // 线电压
    auto *voltageLabel = new QLabel(tr("线电压 U (V):"));
    m_voltageInput = new QLineEdit;
    m_voltageInput->setPlaceholderText(tr("如 380"));
    inputGrid->addWidget(voltageLabel, 0, 0);
    inputGrid->addWidget(m_voltageInput, 0, 1);

    // 线电流
    auto *currentLabel = new QLabel(tr("线电流 I (A):"));
    m_currentInput = new QLineEdit;
    m_currentInput->setPlaceholderText(tr("如 50"));
    inputGrid->addWidget(currentLabel, 1, 0);
    inputGrid->addWidget(m_currentInput, 1, 1);

    // 功率因数
    auto *pfLabel = new QLabel(tr("功率因数 cosφ:"));
    m_powerFactorInput = new QLineEdit;
    m_powerFactorInput->setPlaceholderText(tr("0~1 如 0.85"));
    inputGrid->addWidget(pfLabel, 2, 0);
    inputGrid->addWidget(m_powerFactorInput, 2, 1);

    // 负载类型
    auto *loadLabel = new QLabel(tr("负载类型:"));
    m_loadTypeCombo = new QComboBox;
    m_loadTypeCombo->addItems({ tr("阻性负载"), tr("感性负载"), tr("容性负载") });
    inputGrid->addWidget(loadLabel, 3, 0);
    inputGrid->addWidget(m_loadTypeCombo, 3, 1);

    mainLayout->addWidget(inputGroup);

    // ========== 按钮 ==========
    auto *btnLayout = new QHBoxLayout;
    auto *calcBtn = new QPushButton(tr("计算功率"));
    auto *clearBtn = new QPushButton(tr("清空"));
    calcBtn->setFixedHeight(38);
    clearBtn->setFixedHeight(38);
    btnLayout->addWidget(calcBtn);
    btnLayout->addWidget(clearBtn);
    mainLayout->addLayout(btnLayout);

    connect(calcBtn, &QPushButton::clicked, this, &PowerCalculator::calculate);
    connect(clearBtn, &QPushButton::clicked, this, &PowerCalculator::clearAll);

    // ========== 输出区域 ==========
    auto *outputGroup = new QGroupBox(tr("计算结果"));
    auto *outputGrid = new QGridLayout(outputGroup);
    outputGrid->setSpacing(10);

    // 有功功率 P
    outputGrid->addWidget(new QLabel(tr("有功功率 P:")), 0, 0);
    m_activePowerLabel = new QLabel(tr("-- W"));
    m_activePowerLabel->setStyleSheet("font-size: 15px; font-weight: bold; color: #2E7D32;");
    outputGrid->addWidget(m_activePowerLabel, 0, 1);

    // 无功功率 Q
    outputGrid->addWidget(new QLabel(tr("无功功率 Q:")), 1, 0);
    m_reactivePowerLabel = new QLabel(tr("-- Var"));
    m_reactivePowerLabel->setStyleSheet("font-size: 15px; font-weight: bold; color: #1565C0;");
    outputGrid->addWidget(m_reactivePowerLabel, 1, 1);

    // 视在功率 S
    outputGrid->addWidget(new QLabel(tr("视在功率 S:")), 2, 0);
    m_apparentPowerLabel = new QLabel(tr("-- VA"));
    m_apparentPowerLabel->setStyleSheet("font-size: 15px; font-weight: bold; color: #E65100;");
    outputGrid->addWidget(m_apparentPowerLabel, 2, 1);

    mainLayout->addWidget(outputGroup);
    mainLayout->addStretch();
}

void PowerCalculator::calculate()
{
    bool ok;
    double U = m_voltageInput->text().toDouble(&ok);
    if (!ok || U <= 0) {
        QMessageBox::warning(this, tr("输入错误"), tr("请输入有效的线电压值 (> 0)"));
        return;
    }

    double I = m_currentInput->text().toDouble(&ok);
    if (!ok || I <= 0) {
        QMessageBox::warning(this, tr("输入错误"), tr("请输入有效的线电流值 (> 0)"));
        return;
    }

    double cosPhi = m_powerFactorInput->text().toDouble(&ok);
    if (!ok || cosPhi < 0 || cosPhi > 1) {
        QMessageBox::warning(this, tr("输入错误"), tr("功率因数应在 0~1 之间"));
        return;
    }

    const double sqrt3 = std::sqrt(3.0);
    double sinPhi = std::sqrt(1.0 - cosPhi * cosPhi);

    // 有功功率 P = √3 × U × I × cosφ
    double P = sqrt3 * U * I * cosPhi;

    // 无功功率 Q = √3 × U × I × sinφ
    double Q = sqrt3 * U * I * sinPhi;

    // 视在功率 S = √3 × U × I
    double S = sqrt3 * U * I;

    // 根据负载类型调整无功符号
    int loadType = m_loadTypeCombo->currentIndex();
    QString qSign = "";
    if (loadType == 1) qSign = "+j";  // 感性
    else if (loadType == 2) qSign = "-j"; // 容性

    auto fmt = [](double val) -> QString {
        if (val >= 1000.0)
            return QString::number(val / 1000.0, 'f', 2) + " k";
        else
            return QString::number(val, 'f', 1);
    };

    m_activePowerLabel->setText(fmt(P) + " W");
    m_reactivePowerLabel->setText(qSign + fmt(Q) + " Var");
    m_apparentPowerLabel->setText(fmt(S) + " VA");
}

void PowerCalculator::clearAll()
{
    m_voltageInput->clear();
    m_currentInput->clear();
    m_powerFactorInput->clear();
    m_loadTypeCombo->setCurrentIndex(0);
    m_activePowerLabel->setText(tr("-- W"));
    m_reactivePowerLabel->setText(tr("-- Var"));
    m_apparentPowerLabel->setText(tr("-- VA"));
}

void PowerCalculator::applyStyles()
{
    setStyleSheet(R"(
        QWidget {
            background-color: #FAFAFA;
            font-family: "Microsoft YaHei", "SimHei";
            font-size: 13px;
        }
        QGroupBox {
            font-weight: bold;
            border: 1px solid #BDBDBD;
            border-radius: 6px;
            margin-top: 10px;
            padding-top: 16px;
        }
        QGroupBox::title {
            subcontrol-origin: margin;
            left: 12px;
            padding: 0 6px;
        }
        QLineEdit {
            padding: 6px 8px;
            border: 1px solid #BDBDBD;
            border-radius: 4px;
            background: white;
        }
        QLineEdit:focus {
            border-color: #1565C0;
        }
        QPushButton {
            padding: 6px 20px;
            border-radius: 4px;
            font-weight: bold;
            font-size: 13px;
        }
        QPushButton:hover {
            opacity: 0.9;
        }
        QComboBox {
            padding: 6px;
            border: 1px solid #BDBDBD;
            border-radius: 4px;
            background: white;
        }
    )");

    // 动态设置按钮颜色
    QList<QPushButton*> btns = findChildren<QPushButton*>();
    if (btns.size() >= 2) {
        btns[0]->setStyleSheet(btns[0]->styleSheet() +
            "background-color: #1565C0; color: white;");
        btns[1]->setStyleSheet(btns[1]->styleSheet() +
            "background-color: #E0E0E0; color: #424242;");
    }
}
