#include "rfidui.h"
#include "ui_rfidui.h"
#include <QDebug>

rfidui::rfidui(QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::rfidui)
{
    ui->setupUi(this);
    port = new QSerialPort(this);
    connect(port,&QSerialPort::readyRead,
            this, &rfidui::handleReader);
    show();
}

rfidui::~rfidui()
{
    delete ui;
    delete info;
}

bool rfidui::openPort()
{
    qDebug()<<"openPort funktiossa";

    const auto serialPortInfos = QSerialPortInfo::availablePorts();

    port->setPortName("");

    for (const QSerialPortInfo &portInfo : serialPortInfos) {


        qDebug() << "poopoo";
                 /*<< "Port:" << portInfo.portName() << "\n"
                 << "Location:" << portInfo.systemLocation() << "\n"
                 << "Description:" << portInfo.description() << "\n"
                 << "Manufacturer:" << portInfo.manufacturer() << "\n"
                 << "Serial number:" << portInfo.serialNumber() << "\n"
                 << "Vendor Identifier:"
                 << (portInfo.hasVendorIdentifier()
                         ? QByteArray::number(portInfo.vendorIdentifier(), 16)
                         : QByteArray()) << "\n"
                 << "Product Identifier:"
                 << (portInfo.hasProductIdentifier()
                         ? QByteArray::number(portInfo.productIdentifier(), 16)
                         : QByteArray());
        lastSerialNumber = portInfo.serialNumber();
    qDebug()<<"openPort funktiossa"; */
        if(portInfo.manufacturer() == "Olimex Ltd.") {
        port->setPortName(portInfo.portName());
}
}
    if(port->portName() == "") {
    qDebug()<<"RFID kortinlukijaa ei löydy";
        return false;
    } if(port->open(QIODeviceBase::ReadOnly)==false) {
        qDebug()<<"Portti aukea poopoo";
        return false;
    }
    qDebug()<<"PORTIT AUKEAVAT";
    return true;
}

void rfidui::closePort()
{
    qDebug()<<"closePort funktiossa";
    port->close();
}

void rfidui::handleReader()
{
    qDebug()<<"Kortti lukijassa luetaan numero: poopoo";
    emit sendSignalToExe("1223345pppp");
}
