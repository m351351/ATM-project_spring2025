#include "vieritys.h"
#include "ui_vieritys.h"
#include <QDebug>

vieritys::vieritys(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::vieritys)
{
    ui->setupUi(this);
    ui->comboBox->addItem("hihi");
    ui->comboBox->addItem("hoho");

    connect(ui->comboBox, &QComboBox::activated,
this, &vieritys::handleVieritys);
}

vieritys::~vieritys()
{
    delete ui;
}

void vieritys::handleVieritys(int luku)
{
    qDebug()<<"vieritys toimii??"<<luku;

}



