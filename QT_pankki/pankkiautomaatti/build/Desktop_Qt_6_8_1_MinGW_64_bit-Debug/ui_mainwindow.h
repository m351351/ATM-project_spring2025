/********************************************************************************
** Form generated from reading UI file 'mainwindow.ui'
**
** Created by: Qt User Interface Compiler version 6.8.1
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_MAINWINDOW_H
#define UI_MAINWINDOW_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QFormLayout>
#include <QtWidgets/QLabel>
#include <QtWidgets/QLineEdit>
#include <QtWidgets/QMainWindow>
#include <QtWidgets/QMenuBar>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QStatusBar>
#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_MainWindow
{
public:
    QWidget *centralwidget;
    QVBoxLayout *verticalLayout;
    QLabel *label;
    QFormLayout *formLayout;
    QPushButton *card;
    QLineEdit *cardNum;
    QPushButton *pin;
    QLineEdit *pinNum;
    QLineEdit *attemptsLeft;
    QLabel *yrityksia;
    QPushButton *btnLogin;
    QMenuBar *menubar;
    QStatusBar *statusbar;

    void setupUi(QMainWindow *MainWindow)
    {
        if (MainWindow->objectName().isEmpty())
            MainWindow->setObjectName("MainWindow");
        MainWindow->resize(539, 287);
        centralwidget = new QWidget(MainWindow);
        centralwidget->setObjectName("centralwidget");
        verticalLayout = new QVBoxLayout(centralwidget);
        verticalLayout->setObjectName("verticalLayout");
        label = new QLabel(centralwidget);
        label->setObjectName("label");
        QFont font;
        font.setPointSize(36);
        label->setFont(font);
        label->setAlignment(Qt::AlignmentFlag::AlignCenter);

        verticalLayout->addWidget(label);

        formLayout = new QFormLayout();
        formLayout->setObjectName("formLayout");
        card = new QPushButton(centralwidget);
        card->setObjectName("card");

        formLayout->setWidget(0, QFormLayout::LabelRole, card);

        cardNum = new QLineEdit(centralwidget);
        cardNum->setObjectName("cardNum");

        formLayout->setWidget(0, QFormLayout::FieldRole, cardNum);

        pin = new QPushButton(centralwidget);
        pin->setObjectName("pin");

        formLayout->setWidget(1, QFormLayout::LabelRole, pin);

        pinNum = new QLineEdit(centralwidget);
        pinNum->setObjectName("pinNum");

        formLayout->setWidget(1, QFormLayout::FieldRole, pinNum);

        attemptsLeft = new QLineEdit(centralwidget);
        attemptsLeft->setObjectName("attemptsLeft");

        formLayout->setWidget(2, QFormLayout::FieldRole, attemptsLeft);

        yrityksia = new QLabel(centralwidget);
        yrityksia->setObjectName("yrityksia");
        yrityksia->setFrameShape(QFrame::Shape::Box);

        formLayout->setWidget(2, QFormLayout::LabelRole, yrityksia);


        verticalLayout->addLayout(formLayout);

        btnLogin = new QPushButton(centralwidget);
        btnLogin->setObjectName("btnLogin");

        verticalLayout->addWidget(btnLogin);

        MainWindow->setCentralWidget(centralwidget);
        menubar = new QMenuBar(MainWindow);
        menubar->setObjectName("menubar");
        menubar->setGeometry(QRect(0, 0, 539, 24));
        MainWindow->setMenuBar(menubar);
        statusbar = new QStatusBar(MainWindow);
        statusbar->setObjectName("statusbar");
        MainWindow->setStatusBar(statusbar);

        retranslateUi(MainWindow);

        QMetaObject::connectSlotsByName(MainWindow);
    } // setupUi

    void retranslateUi(QMainWindow *MainWindow)
    {
        MainWindow->setWindowTitle(QCoreApplication::translate("MainWindow", "MainWindow", nullptr));
        label->setText(QCoreApplication::translate("MainWindow", "INSERT CARD", nullptr));
        card->setText(QCoreApplication::translate("MainWindow", "Current Card Number", nullptr));
        pin->setText(QCoreApplication::translate("MainWindow", "Current Pin Number", nullptr));
        yrityksia->setText(QCoreApplication::translate("MainWindow", "Attempts                 ", nullptr));
        btnLogin->setText(QCoreApplication::translate("MainWindow", "Login", nullptr));
    } // retranslateUi

};

namespace Ui {
    class MainWindow: public Ui_MainWindow {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_MAINWINDOW_H
