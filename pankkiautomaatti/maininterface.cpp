#include "maininterface.h"
#include "ui_maininterface.h"

MainInterface::MainInterface(QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::MainInterface)
{
    qDebug()<<"MainInterFace aukaistu!!!";
    ui->setupUi(this);
}

MainInterface::~MainInterface()
{
    qDebug()<<"MainInterFace TUHOTTU!!!";
    delete ui;
}

void MainInterface::on_dataBtn_clicked()
{
qDebug()<<"onDataButtonia klikkailtu";
}

void MainInterface::setWebToken(const QByteArray &token)
{
    webToken = token;
}

