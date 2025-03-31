#include "mainwindow.h"
#include "ui_mainwindow.h"
#include "maininterface.h"
#include "pinui.h"
#include <QDebug>



MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    qDebug()<<"MainWindow aukaistu!!";

    ui->setupUi(this);

    //connect(lähettäjänosoite, lähettäjänsignaalifunktionosoite,
    // vastaanottajanosoite, vastaanottajansignaaliFunktiosoite

   /* connect(ui->card, &QPushButton::clicked,
            this, &MainWindow::handleCardButton);*/ //TÄMÄ NYT 2104

    connect(ui->pin, &QPushButton::clicked,
            this, &MainWindow::handlePinButton);

    ptrRFID = new RFID_DLL;
    rfid = new rfidui(this);

    /*connect(ptrRFID,&RFID_DLL::sendSignalToExe,
            this,&MainWindow::handleCardNum); //Tämä lennättää signaalin lukulaitteesta*/ //TÄMÄ NYT 290325-2104 meri otti pois käytöstä. Katotaanko tarviiko enää tulevaisuudessa vai heitetäänkö pois

    connect(rfid,&rfidui::sendSignalToExe,
            this, &MainWindow::handleSignal); // handlaa kortin numeron lineEdittiin

}

MainWindow::~MainWindow()
{
    delete ui;
    delete ptrRFID;
    delete rfid;
}

/*void MainWindow::handleCardButton()
{

    ptrRFID->test();
    //rfid->test();


    //sitte kun RFID muuta osoite

    qDebug() <<"Card Button is pressed";

    //reader->open(); //ohjelma jatkaa suorittamista
    //reader->show() mahdollistaa ohjelman suorittamisen muilla funktioilla
    //reader-> exec() mahdollistaa pysäyttää ohjelmien suorittamisen siihen asti kunnes on jotain tehty

}*/ // TURHA!!! -meri 290325-2200


void MainWindow::handlePinButton()
{
    pinui = new PinUi(this); // muista alustaa pointteri
    connect(pinui,&PinUi::sendPinNum,
            this,&MainWindow::handlePinNum);
    connect(pinui,&PinUi::PinuiTimeOut,
            this, &MainWindow::handlePinuiTimeOut);

    qDebug() <<"Pin Button is pressed";
    pinui->open();
    qDebug()<<"aukesiko pinui"; //tehään kaikesta DYNAAMINEN (alustus -> destruktori -> CONNECT MUISTA CONNECT
}

/*void MainWindow::handleCardNum()//QString s poistettu suluista
{
    qDebug()<<"Vastaanotettiin RFIDkortinlukijan numeroDDDDDDDDDDDDDDDDDDDDDDDD";
    rfid->openPort();
    //ui->cardNum->setText(s); laitettu kommentiksi kun qstring poistettiin
    // tämä hakee lukijan numeron
}*/ // TÄMÄ 2157

void MainWindow::handlePinNum(QString s)
{
    qDebug()<<"Vastaanotettiin pin numero";
    ui->pinNum->setText(s);
    void setEchoMode(QLineEdit::EchoMode);
    ui->pinNum->setEchoMode(QLineEdit::PasswordEchoOnEdit);
    pinui->close();
    delete pinui;
}

void MainWindow::handlePinuiTimeOut()
{
    qDebug()<<"Vastaanotettiin pinUI TIMEOUT ";
    pinui->close();
    delete pinui;
}

void MainWindow::handleSignal(QString st)
{


    connect(rfid,&rfidui::sendSignalToExe,
            this, &MainWindow::handleSignal); // handlaa kortin numeron lineEdittiin

    qDebug()<<"sain viestin rfid";
    ui->cardNum->setText(st);
    qDebug()<<"Suljen RFID";
    rfid->closePort();
    rfid->close();

    //tämä hakee kortin numeron ((LUKIJASSA))
}







// tässä vaan hulluna väliä jotta meri osaa lukea... Rullaa vain alas päin
























void MainWindow::on_btnLogin_clicked()
{
    qDebug()<<"Login clicked";

    QJsonObject jsonObj;
    jsonObj.insert("rfid_code", ui->cardNum->text());
    jsonObj.insert("pin_code",ui->pinNum->text());

    QString site_url="http://localhost:3000/login";
    QNetworkRequest request(site_url);
    request.setHeader(QNetworkRequest::ContentTypeHeader, "application/json");

    manager = new QNetworkAccessManager(this);
    connect(manager, &QNetworkAccessManager::finished, this, &MainWindow::loginSlot);

    reply = manager->post(request, QJsonDocument(jsonObj).toJson());
}

void MainWindow::loginSlot(QNetworkReply *reply)
{
    response_data = reply->readAll();
    qDebug()<<response_data;

    if(response_data.length()<2 || response_data == "db_error"){
        qDebug()<<"Virhe yhteydessä, Connection Error.";

        objMessageBox.setText("Virhe tietoliikenne yhteydessä. Error in communication");
        objMessageBox.exec();
    }
    else {
        if (response_data == "false") {
            qDebug()<<"RFID or PIN incorrect.";
            objMessageBox.setText("RFID and PIN are not correct.");
            objMessageBox.exec();
        }
        else{
            qDebug()<< response_data;
            QByteArray token = "Bearer " + response_data;
            MainInterface * objMainInterface = new MainInterface(this);
            //objMainInterface->setUsername(ui->textUsername->text());
            objMainInterface->setWebToken(token);

            objMainInterface->open();
        }
    }
}

void MainWindow::on_changeCard_clicked()
{
    rfid->openPort();
    rfid->show();

}

