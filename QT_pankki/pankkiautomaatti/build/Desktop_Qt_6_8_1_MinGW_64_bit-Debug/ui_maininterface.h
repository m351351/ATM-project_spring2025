/********************************************************************************
** Form generated from reading UI file 'maininterface.ui'
**
** Created by: Qt User Interface Compiler version 6.8.1
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_MAININTERFACE_H
#define UI_MAININTERFACE_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QDialog>
#include <QtWidgets/QFormLayout>
#include <QtWidgets/QLabel>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QVBoxLayout>

QT_BEGIN_NAMESPACE

class Ui_MainInterface
{
public:
    QVBoxLayout *verticalLayout;
    QFormLayout *formLayout;
    QPushButton *depositBtn;
    QPushButton *transferBtn;
    QPushButton *withdrawBtn;
    QPushButton *logOutBtn;
    QPushButton *transactionsBtn;
    QPushButton *balanceBtn;
    QLabel *maininterfacetext;
    QPushButton *dataBtn;

    void setupUi(QDialog *MainInterface)
    {
        if (MainInterface->objectName().isEmpty())
            MainInterface->setObjectName("MainInterface");
        MainInterface->resize(423, 315);
        verticalLayout = new QVBoxLayout(MainInterface);
        verticalLayout->setObjectName("verticalLayout");
        formLayout = new QFormLayout();
        formLayout->setObjectName("formLayout");
        depositBtn = new QPushButton(MainInterface);
        depositBtn->setObjectName("depositBtn");

        formLayout->setWidget(5, QFormLayout::FieldRole, depositBtn);

        transferBtn = new QPushButton(MainInterface);
        transferBtn->setObjectName("transferBtn");

        formLayout->setWidget(7, QFormLayout::FieldRole, transferBtn);

        withdrawBtn = new QPushButton(MainInterface);
        withdrawBtn->setObjectName("withdrawBtn");

        formLayout->setWidget(6, QFormLayout::FieldRole, withdrawBtn);

        logOutBtn = new QPushButton(MainInterface);
        logOutBtn->setObjectName("logOutBtn");

        formLayout->setWidget(8, QFormLayout::FieldRole, logOutBtn);

        transactionsBtn = new QPushButton(MainInterface);
        transactionsBtn->setObjectName("transactionsBtn");

        formLayout->setWidget(4, QFormLayout::FieldRole, transactionsBtn);

        balanceBtn = new QPushButton(MainInterface);
        balanceBtn->setObjectName("balanceBtn");

        formLayout->setWidget(3, QFormLayout::FieldRole, balanceBtn);

        maininterfacetext = new QLabel(MainInterface);
        maininterfacetext->setObjectName("maininterfacetext");
        QFont font;
        font.setBold(true);
        maininterfacetext->setFont(font);
        maininterfacetext->setFrameShape(QFrame::Shape::NoFrame);
        maininterfacetext->setAlignment(Qt::AlignmentFlag::AlignCenter);

        formLayout->setWidget(1, QFormLayout::FieldRole, maininterfacetext);

        dataBtn = new QPushButton(MainInterface);
        dataBtn->setObjectName("dataBtn");

        formLayout->setWidget(2, QFormLayout::FieldRole, dataBtn);


        verticalLayout->addLayout(formLayout);


        retranslateUi(MainInterface);

        QMetaObject::connectSlotsByName(MainInterface);
    } // setupUi

    void retranslateUi(QDialog *MainInterface)
    {
        MainInterface->setWindowTitle(QCoreApplication::translate("MainInterface", "Dialog", nullptr));
        depositBtn->setText(QCoreApplication::translate("MainInterface", "Deposit", nullptr));
        transferBtn->setText(QCoreApplication::translate("MainInterface", "Transfer", nullptr));
        withdrawBtn->setText(QCoreApplication::translate("MainInterface", "Withdraw", nullptr));
        logOutBtn->setText(QCoreApplication::translate("MainInterface", "Log out", nullptr));
        transactionsBtn->setText(QCoreApplication::translate("MainInterface", "Transactions", nullptr));
        balanceBtn->setText(QCoreApplication::translate("MainInterface", "Balance", nullptr));
        maininterfacetext->setText(QCoreApplication::translate("MainInterface", "Main Interface - Barbie ATM - Change this", nullptr));
        dataBtn->setText(QCoreApplication::translate("MainInterface", "My data", nullptr));
    } // retranslateUi

};

namespace Ui {
    class MainInterface: public Ui_MainInterface {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_MAININTERFACE_H
