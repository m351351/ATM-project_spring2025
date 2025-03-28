#include "mainwindow.h"
#include "ui_mainwindow.h"
#include <QDebug>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    //connect(lähettäjänosoite, lähettäjänsignaalifunktionosoite,
    // vastaanottajanosoite, vastaanottajansignaaliFunktiosoite
    connect(ui->card, &QPushButton::clicked,
            this, &MainWindow::handleCardButton);

    connect(ui->pin, &QPushButton::clicked,
            this, &MainWindow::handlePinButton);


    qDebug()<<"Olemme juuri ja juuri meri DLL kutsumisen edellä!";
    ptrDLLmeri = new DLL_meri;
    qDebug()<<"kutsutaan DLL_merissä olevia funktioita";
    huuhaa();




}

MainWindow::~MainWindow()
{
    delete ui;
    delete ptrDLLmeri;
//   delete reader; //jos tämä on käytössä ohjelma crashaa suljettaessa, MIKSI? -meri



}

void MainWindow::handleCardButton()
{
    reader = new Reader(this);
    connect(reader,&Reader::sendCardNum,
            this,&MainWindow::handleCardNum);
    //sitte kun RFID muuta osoite

    qDebug() <<"Card Button is pressed";
    //show() mahdollistaa ohjelman suorittamisen muilla funktioilla
    reader->open(); //ohjelma jatkaa suorittamista
    //reader-> exec mahdollistaa pysäyttää ohjelmien suorittamisen siihen asti kunnes on jotain tehty
    qDebug()<<"aukesiko reader";


}

void MainWindow::handlePinButton()
{
    pinui = new PinUi(this); // muista alustaa pointteri
    connect(pinui,&PinUi::sendPinNum,
            this,&MainWindow::handlePinNum);
    connect(pinui,&PinUi::PinuiTimeOut,
            this, &MainWindow::handlePinuiTimeOut);

    qDebug() <<"Pin Button is pressed";
    pinui->open();
     qDebug()<<"aukesiko pinui"; //tehään kaikesta DYNAAMINEN (alustus -> destruktori -> CONNECT MUISTA CONNECT9
}

void MainWindow::handleCardNum(QString s)
{
    qDebug()<<"Vastaanotettiin kortin numero";
    ui->cardNum->setText(s);
    reader->close();
    delete reader;
}

void MainWindow::handlePinNum(QString s)
{
    qDebug()<<"Vastaanotettiin pin numero";
    ui->pinNum->setText(s);
    pinui->close();
    delete pinui;
}

void MainWindow::handlePinuiTimeOut()
{
    qDebug()<<"Vastaanotettiin pinUI TIMEOUT ";
    pinui->close();
    delete pinui;
}
