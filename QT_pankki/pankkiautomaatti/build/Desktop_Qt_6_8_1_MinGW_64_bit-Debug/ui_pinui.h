/********************************************************************************
** Form generated from reading UI file 'pinui.ui'
**
** Created by: Qt User Interface Compiler version 6.8.1
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_PINUI_H
#define UI_PINUI_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QDialog>
#include <QtWidgets/QFormLayout>
#include <QtWidgets/QLabel>
#include <QtWidgets/QLineEdit>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_PinUi
{
public:
    QPushButton *numero9;
    QPushButton *numero8;
    QPushButton *numero6;
    QPushButton *numero4;
    QPushButton *numero3;
    QPushButton *numero1;
    QPushButton *numero2;
    QPushButton *numero0;
    QPushButton *Reset;
    QPushButton *numero5;
    QPushButton *numero7;
    QWidget *verticalLayoutWidget;
    QVBoxLayout *verticalLayout;
    QLabel *label;
    QFormLayout *formLayout;
    QPushButton *pushButton;
    QLineEdit *NumeroJono;

    void setupUi(QDialog *PinUi)
    {
        if (PinUi->objectName().isEmpty())
            PinUi->setObjectName("PinUi");
        PinUi->resize(322, 245);
        numero9 = new QPushButton(PinUi);
        numero9->setObjectName("numero9");
        numero9->setGeometry(QRect(220, 170, 75, 24));
        numero8 = new QPushButton(PinUi);
        numero8->setObjectName("numero8");
        numero8->setGeometry(QRect(120, 170, 75, 24));
        numero6 = new QPushButton(PinUi);
        numero6->setObjectName("numero6");
        numero6->setGeometry(QRect(220, 140, 75, 24));
        numero4 = new QPushButton(PinUi);
        numero4->setObjectName("numero4");
        numero4->setGeometry(QRect(10, 140, 75, 24));
        numero3 = new QPushButton(PinUi);
        numero3->setObjectName("numero3");
        numero3->setGeometry(QRect(220, 110, 75, 24));
        numero1 = new QPushButton(PinUi);
        numero1->setObjectName("numero1");
        numero1->setGeometry(QRect(10, 110, 75, 24));
        numero2 = new QPushButton(PinUi);
        numero2->setObjectName("numero2");
        numero2->setGeometry(QRect(120, 110, 75, 24));
        numero0 = new QPushButton(PinUi);
        numero0->setObjectName("numero0");
        numero0->setGeometry(QRect(10, 200, 75, 24));
        Reset = new QPushButton(PinUi);
        Reset->setObjectName("Reset");
        Reset->setGeometry(QRect(120, 200, 75, 24));
        numero5 = new QPushButton(PinUi);
        numero5->setObjectName("numero5");
        numero5->setGeometry(QRect(120, 140, 75, 24));
        numero7 = new QPushButton(PinUi);
        numero7->setObjectName("numero7");
        numero7->setGeometry(QRect(10, 170, 75, 24));
        verticalLayoutWidget = new QWidget(PinUi);
        verticalLayoutWidget->setObjectName("verticalLayoutWidget");
        verticalLayoutWidget->setGeometry(QRect(10, 20, 281, 83));
        verticalLayout = new QVBoxLayout(verticalLayoutWidget);
        verticalLayout->setObjectName("verticalLayout");
        verticalLayout->setContentsMargins(0, 0, 0, 0);
        label = new QLabel(verticalLayoutWidget);
        label->setObjectName("label");
        QFont font;
        font.setPointSize(28);
        label->setFont(font);
        label->setAlignment(Qt::AlignmentFlag::AlignCenter);

        verticalLayout->addWidget(label);

        formLayout = new QFormLayout();
        formLayout->setObjectName("formLayout");
        pushButton = new QPushButton(verticalLayoutWidget);
        pushButton->setObjectName("pushButton");

        formLayout->setWidget(0, QFormLayout::LabelRole, pushButton);

        NumeroJono = new QLineEdit(verticalLayoutWidget);
        NumeroJono->setObjectName("NumeroJono");

        formLayout->setWidget(0, QFormLayout::FieldRole, NumeroJono);


        verticalLayout->addLayout(formLayout);


        retranslateUi(PinUi);

        QMetaObject::connectSlotsByName(PinUi);
    } // setupUi

    void retranslateUi(QDialog *PinUi)
    {
        PinUi->setWindowTitle(QCoreApplication::translate("PinUi", "Dialog", nullptr));
        numero9->setText(QCoreApplication::translate("PinUi", "9", nullptr));
        numero8->setText(QCoreApplication::translate("PinUi", "8", nullptr));
        numero6->setText(QCoreApplication::translate("PinUi", "6", nullptr));
        numero4->setText(QCoreApplication::translate("PinUi", "4", nullptr));
        numero3->setText(QCoreApplication::translate("PinUi", "3", nullptr));
        numero1->setText(QCoreApplication::translate("PinUi", "1", nullptr));
        numero2->setText(QCoreApplication::translate("PinUi", "2", nullptr));
        numero0->setText(QCoreApplication::translate("PinUi", "0", nullptr));
        Reset->setText(QCoreApplication::translate("PinUi", "clear", nullptr));
        numero5->setText(QCoreApplication::translate("PinUi", "5", nullptr));
        numero7->setText(QCoreApplication::translate("PinUi", "7", nullptr));
        label->setText(QCoreApplication::translate("PinUi", "PinUI simulator", nullptr));
        pushButton->setText(QCoreApplication::translate("PinUi", "PushButton", nullptr));
    } // retranslateUi

};

namespace Ui {
    class PinUi: public Ui_PinUi {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_PINUI_H
