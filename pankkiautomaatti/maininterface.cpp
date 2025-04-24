#include "maininterface.h"
#include "mainwindow.h"
#include "ui_maininterface.h"
#include "environment.h"
#include "pinui.h"
#include <QDialog>
#include <QInputDialog>
#include <QMessageBox>
#include <QJsonObject>
#include <QJsonDocument>
#include <QDebug>

MainInterface::MainInterface(QWidget *parent)
    : QDialog(parent), ui(new Ui::MainInterface) // soundManager(new sound(this))
{
    qDebug() << "MainInterface aukaistu!!!";
    ui->setupUi(this);
    // soundManager->playBackgroundMusic();

    manager = new QNetworkAccessManager(this);

    connect(ui->balanceBtn, &QPushButton::clicked,
            this, &MainInterface::handleBalanceBtn);
    connect(ui->transactionsBtn, &QPushButton::clicked,
            this, &MainInterface::handleTransactionsBtn);
    connect(ui->depositBtn, &QPushButton::clicked,
            this, &MainInterface::handleDepositBtn);
    connect(ui->withdrawBtn, &QPushButton::clicked,
            this, &MainInterface::handleWithdrawBtn);
    connect(ui->transferBtn, &QPushButton::clicked,
            this, &MainInterface::handleTransferBtn);
    connect(ui->logOutBtn, &QPushButton::clicked,
            this, &MainInterface::handleLogOutBtn);



    // ComboBox
    ui->typeBox->addItem("Debit");
    ui->typeBox->addItem("Credit");

    connect(ui->typeBox, &QComboBox::activated,
            this, &MainInterface::handleTypeBox);
}

MainInterface::~MainInterface()
{
    qDebug()<<"MainInterFace TUHOTTU!!!";
    delete ui;
    // delete soundManager;
}


void MainInterface::setWebToken(const QByteArray &newWebtoken)
{
    webToken = newWebtoken;
    qDebug() << webToken;
}

void MainInterface::setCardNum(const QString &newCardNum)
{
    cardNum = newCardNum;
    ui->cardNumLabel->setText(cardNum);
}


void MainInterface::setOwnerName(const QString &newOwnerName)
{
    ownerName = newOwnerName;
    qDebug() << "Owner name set: " << ownerName;
    ui->nameLabel->setText(ownerName);
}

// handle depit button ja handle credit button
// sisälle bool jos painettu = true / false
// creditille ja debitille omat boolit "credit valittu" tai "depit valittu"


void MainInterface::getOwnerName()
{
    qDebug() << "Getting owner's name.";

    QString site_url = "http://localhost:3000/customer/name/"+cardNum;
    QNetworkRequest request((site_url));

    QByteArray myToken=webToken;
    qDebug() << "Using token: " << myToken;
    request.setRawHeader("Authorization",(myToken));

    manager = new QNetworkAccessManager(this);

    connect(manager, &QNetworkAccessManager::finished, this, &MainInterface::handleName);

    reply = manager->get(request);
}

void MainInterface::getCardType()
{
    qDebug() << "Fetching card type for: " << cardNum;
    QString site_url = "http://localhost:3000/card/type/"+cardNum;
    QNetworkRequest request((site_url));

    QByteArray myToken=webToken;
    qDebug() << "Using token****: " << myToken;
    request.setRawHeader("Authorization",(myToken));


    manager = new QNetworkAccessManager(this);
    connect(manager, &QNetworkAccessManager::finished,
            this, &MainInterface::handleCardType);

    reply = manager->get(request);
}

void MainInterface::setCardType(const QString &type)
{
    if (type == "debit") {
        ui->typeBox->setCurrentText("Debit");
        ui->typeBox->setEnabled(false); // Disable selection if only debit
    } else if (type == "credit") {
        ui->typeBox->setCurrentText("Credit");
        ui->typeBox->setEnabled(false); // Disable selection if only credit
    }
}



void MainInterface::handleBalanceBtn()
{
    qDebug() << "Balance button clicked.";


    QString site_url="http://localhost:3000/balance/"+cardNum+"/"+accountType;
    QNetworkRequest request(site_url);

    QByteArray myToken=webToken;
    request.setRawHeader(QByteArray("Authorization"),(myToken));

    manager = new QNetworkAccessManager(this);

    connect(manager, &QNetworkAccessManager::finished,
            this, &MainInterface::getBalanceSlot);

    reply = manager->get(request);

}

void MainInterface::getBalanceSlot(QNetworkReply *reply)
{
    QByteArray response_data=reply->readAll();
    qDebug() << "DATA: " << response_data;

    QJsonDocument json_doc = QJsonDocument::fromJson(response_data);

    if(!json_doc.isNull() && json_doc.isObject()){
        QJsonObject json_obj = json_doc.object();
        QString balance = json_obj.value("balance").toString();

        QMessageBox msgBox;
        msgBox.setText("Your balance is: "+balance+" euros");
        msgBox.exec();
    }
    reply->deleteLater();
    manager->deleteLater();
}


void MainInterface::handleTransactionsBtn()
{
    qDebug() << "Transactions button clicked.";

    QString site_url="http://localhost:3000/transaction/"+cardNum;
    QNetworkRequest request(site_url);

    QByteArray myToken=webToken;
    request.setRawHeader(QByteArray("Authorization"),(myToken));

    manager = new QNetworkAccessManager(this);

    connect(manager, &QNetworkAccessManager::finished,
            this, &MainInterface::getTransactions);

    reply = manager->get(request);
}

/*void MainInterface::getTransactions(QNetworkReply *reply)
{
    //QByteArray response_data=reply->readAll();
    qDebug() << "DATA: " << response_data;
    qDebug() << "Meri debug 6";

    QJsonDocument json_doc = QJsonDocument::fromJson(response_data);

    if (!json_doc.isNull() && json_doc.isArray()) {
        QJsonArray json_array = json_doc.array();
        QString transactions;

        for (int i = 0; i < json_array.size(); ++i) {
            QJsonObject obj = json_array.at(i).toObject();

            QString rawDate = obj.value("date").toString();
            QDateTime dateTime = QDateTime::fromString(rawDate, Qt::ISODate);
            QString formattedDate = dateTime.toString("dd/MM/yyyy - hh:mm");

            QString transaction = QString("Date: %1 \n Type: %2 \n Summa: %3 euros \n")
                                      // .arg(obj.value("transaction_id").toInt())
                                      .arg(formattedDate)
                                      .arg(obj.value("transaction_type").toString())
                                      .arg(obj.value("summa").toString());
            transactions += transaction + "\n";
        }

        QMessageBox msgBox;
        msgBox.setText("Your 10 latest transactions are: "+transactions);
        msgBox.exec();
    }
    //reply->deleteLater();
    manager->deleteLater();
}*/

void MainInterface::getTransactions(QNetworkReply *reply)
{
    qDebug() << "Meri debug 6";

    QByteArray response_data = reply->readAll();
    qDebug() << "Meri debug 7";

    qDebug() << "DATA: " << response_data;
    qDebug() << "Meri debug 8";



    QJsonDocument json_doc = QJsonDocument::fromJson(response_data);
    //meri SOURCE: https://doc.qt.io/qt-6/qjsondocument.html#fromJson

    /* qDebug() << "Meri debug umphteenth";
    qDebug() << "Parsed JSON is array:" << json_doc.isArray();
    qDebug() << "Parsed JSON is object:" << json_doc.isObject();
    qDebug().noquote() << "JSON string:" << QString(response_data);*/


    if (!json_doc.isNull() && json_doc.isArray()) {
        QJsonArray json_array = json_doc.array();
        int total = json_array.size();
        int index = 0; // Start from the beginning

            auto printTenTransactions = [&](int startIndex) -> QString {
                QString transactions;
                int endIndex = qMin(startIndex + 10, total);

                for (int i = startIndex; i < endIndex; i++){
                    QJsonObject obj = json_array.at(i).toObject();
                    qDebug() << "Meri debug ruletti pyorii 10";
                    QString rawDate = obj.value("date").toString();
                    QDateTime dateTime = QDateTime::fromString(rawDate, Qt::ISODate);
                    QString formattedDate = dateTime.toString("dd/MM/yyyy - hh:mm");

                    QString transaction = QString("Date: %1 \n Type: %2 \n Summa: %3 euros \n")
                                              .arg(formattedDate)
                                              .arg(obj.value("transaction_type").toString())
                                              .arg(obj.value("summa").toString());
                    transactions += transaction + "\n";
                }
                return transactions;
            };

            while (index < total) {
                QMessageBox msgBox;
                msgBox.setWindowTitle("Transactions");
                msgBox.setText("Your transactions:\n\n" + printTenTransactions(index));

                QPushButton *btnMoreTransactions = nullptr;
                if (index + 10 < total) {
                    btnMoreTransactions = msgBox.addButton("Previous transactions", QMessageBox::ActionRole);
                }
                msgBox.addButton(QMessageBox::Ok);

                msgBox.exec();

                if(btnMoreTransactions && msgBox.clickedButton() == btnMoreTransactions) {
                    index += 10;
                }
                else {
                    break;
                }
        }

        /* qDebug() << "Meri debug 9";

        void printTenTransactions();

        void printTenTransactions {
            for (int i = 0; i < 10; ++i) {
                QJsonObject obj = json_array.at(i).toObject();
                qDebug() << "Meri debug ruletti pyorii 10";
                QString rawDate = obj.value("date").toString();
                QDateTime dateTime = QDateTime::fromString(rawDate, Qt::ISODate);
                QString formattedDate = dateTime.toString("dd/MM/yyyy - hh:mm");

                QString transaction = QString("Date: %1 \n Type: %2 \n Summa: %3 euros \n")
                                          .arg(formattedDate)
                                          .arg(obj.value("transaction_type").toString())
                                          .arg(obj.value("summa").toString());
                transactions += transaction + "\n";
            }
        }


        QMessageBox msgBox;
        qDebug() << "Meri debug 11";
        msgBox.setText("Your 10 latest transactions are:\n" + transactions);
        QPushButton *btnMoreTransactions = msgBox.addButton("Previous transactions", QMessageBox::ActionRole);

        msgBox.exec();

        if (msgBox.clickedButton() == btnMoreTransactions)*/
    }
    else {
        // If the result is not an array, show the message (most likely no transactions)
        QJsonObject obj = json_doc.object();
        QString message = obj.value("message").toString();
        qDebug() << "Meri debug 12";
        QMessageBox::information(this, "Transactions", message.isEmpty() ? "No transactions found (QT)." : message);
    }

    reply->deleteLater();
    manager->deleteLater();
}


void MainInterface::handleDepositBtn()
{
    qDebug() << "Deposit button clicked.";

    // Ask user to enter deposit amount
    bool ok;
    double amount = QInputDialog::getDouble(
        this,
        "Enter Deposit Amount",
        "Amount (€):",
        0,     // default value
        0,     // min value
        10000, // max value
        2,     // decimals
        &ok
        );

    // If user pressed OK
    if (ok)
    {

        QJsonObject jsonObj;
        jsonObj.insert("rfid_code", cardNum);
        jsonObj.insert("account_type", accountType);
        jsonObj.insert("amount", amount);

        QString site_url = "http://localhost:3000/deposit";
        QNetworkRequest request(site_url);
        request.setHeader(QNetworkRequest::ContentTypeHeader, "application/json");

        QByteArray myToken = webToken;
        request.setRawHeader("Authorization", myToken);

        manager = new QNetworkAccessManager(this);
        connect(manager, &QNetworkAccessManager::finished,
                this, &MainInterface::addDeposit);

        reply = manager->post(request, QJsonDocument(jsonObj).toJson());
    }
    else
    {
        qDebug() << "User canceled deposit input.";
    }
}

void MainInterface::addDeposit(QNetworkReply *reply)
{

    response_data = reply->readAll();
    qDebug() << response_data;

    QJsonDocument doc = QJsonDocument::fromJson(response_data);
    QString message = doc.object().value("message").toString();

    QMessageBox::information(this, "Deposit Status", message);

    reply->deleteLater();
    manager->deleteLater();
}

void MainInterface::handleWithdrawBtn()
{
    qDebug() << "Withdraw button clicked.";

    double amount = 0;
    QMessageBox msgBox;
    msgBox.setWindowTitle("Select Withdraw Amount");
    msgBox.setText("Choose an amount to withdraw:");

    QPushButton *btn10 = msgBox.addButton("10 €", QMessageBox::ActionRole);
    QPushButton *btn20 = msgBox.addButton("20 €", QMessageBox::ActionRole);
    QPushButton *btn50 = msgBox.addButton("50 €", QMessageBox::ActionRole);
    QPushButton *btn100 = msgBox.addButton("100 €", QMessageBox::ActionRole);
    QPushButton *btn200 = msgBox.addButton("200 €", QMessageBox::ActionRole);
    QPushButton *btnOther = msgBox.addButton("Other", QMessageBox::ActionRole);
    //QPushButton *btnCancel = msgBox.addButton(QMessageBox::Cancel);

    msgBox.exec();

    if (msgBox.clickedButton() == btn10) amount = 10;
    else if (msgBox.clickedButton() == btn20) amount = 20;
    else if (msgBox.clickedButton() == btn50) amount = 50;
    else if (msgBox.clickedButton() == btn100) amount = 100;
    else if (msgBox.clickedButton() == btn200) amount = 200;
    else if (msgBox.clickedButton() == btnOther)
    {
        bool ok;
        amount = QInputDialog::getDouble(this, "Enter Amount", "Amount (€):", 0, 0, 10000, 2, &ok);
        if (!ok || fmod(amount, 10) != 0)
        {
            QMessageBox::warning(this, "Invalid Amount", "Please enter an amount that is a multiple of 10 (10, 20, 50, 100, 200, etc.).");
            return;
        }
    }
    else
    {
        qDebug() << "User canceled withdraw input.";
        return;
    }

    QJsonObject jsonObj;
    jsonObj.insert("rfid_code", cardNum);
    jsonObj.insert("account_type", accountType);
    jsonObj.insert("amount", amount);

    QString site_url = "http://localhost:3000/withdraw";
    QNetworkRequest request(site_url);
    request.setHeader(QNetworkRequest::ContentTypeHeader, "application/json");

    QByteArray myToken = webToken;
    request.setRawHeader("Authorization", myToken);

    manager = new QNetworkAccessManager(this);
    connect(manager, &QNetworkAccessManager::finished, this, &MainInterface::addWithdraw);

    reply = manager->post(request, QJsonDocument(jsonObj).toJson());
}

void MainInterface::addWithdraw(QNetworkReply *reply)
{
    response_data = reply->readAll();
    qDebug() << response_data;

    QJsonDocument doc = QJsonDocument::fromJson(response_data);
    QString message = doc.object().value("message").toString();

    QMessageBox::information(this, "Withdraw Status", message);

    reply->deleteLater();
    manager->deleteLater();
}


void MainInterface::handleTransferBtn()
{
    qDebug()<<"transfer button clicked";

    bool ok;
    int fromAccount  = QInputDialog::getInt(
        this,
        tr("Send from accout:"),
        tr("Account number:"), 0, 0, 100, 1, &ok);

    qDebug()<<"asks account number";

    int toAccount  = QInputDialog::getInt(
        this,
        tr("Send to account: "),
        tr("Account number:"), 0, 0, 100, 1, &ok);

    qDebug()<<"asks account number";


    //Meri SOURCE: https://doc.qt.io/qt-6/qinputdialog.html#getInt

    double amount = QInputDialog::getDouble(
        this,
        "Enter Deposit Amount",
        "Amount (€):",
        0,     // default value
        0,     // min value
        10000, // max value
        2,     // decimals
        &ok
        );
    qDebug()<<"asks transfer sum";


    // If user pressed OK
    if (ok)
    {

        QJsonObject jsonObj;
        jsonObj.insert("rfid_code", cardNum);
        jsonObj.insert("from_account_id", fromAccount);
        jsonObj.insert("to_account_id", toAccount);
        jsonObj.insert("amount", amount);

        QString site_url = "http://localhost:3000/transfer";
        /*
----------------------------------------
yläpuolella olevalle riville pitää tehdä backendiin tarvittavat routesit ja modelit jossa varsinainen taika tapahtuu. Edit: done.
________________________________________
*/
        QNetworkRequest request(site_url);
        request.setHeader(QNetworkRequest::ContentTypeHeader, "application/json");

        QByteArray myToken = webToken;
        request.setRawHeader("Authorization", myToken);

        manager = new QNetworkAccessManager(this);
        connect(manager, &QNetworkAccessManager::finished,
                this, &MainInterface::addTransfer);
        /*
----------------------------------------
yläpuolella olevalle riville pitää addDeopsit tilalle laittaa jotain transferiin liittyvää. edit: done.
________________________________________
*/
        reply = manager->post(request, QJsonDocument(jsonObj).toJson());
    }
    else
    {
        qDebug() << "User canceled transfer.";
    }
}

/*
----------------------------------------
seuraava on vielä vähän vaiheessa...
________________________________________
*/

void MainInterface::addTransfer(QNetworkReply *reply)
{
    response_data = reply->readAll();
    qDebug() << response_data;

    QJsonDocument doc = QJsonDocument::fromJson(response_data);
    QString message = doc.object().value("message").toString();

    QMessageBox::information(this, "Transfer Status", message);

    reply->deleteLater();
    manager->deleteLater();
}


void MainInterface::handleLogOutBtn()
{
    qDebug() << "Log out button clicked";

    close();
}


void MainInterface::handleTypeBox(int luku)
{
    accountType = ui->typeBox->itemText(luku).toLower(); // debit or credit
    qDebug() << "Type Box works, Debit = 0 and Credit = 1. User chose: " << luku;
    qDebug() << "Selected account type: " << accountType;
}

void MainInterface::handleName(QNetworkReply *reply)
{
    response_data = reply->readAll();
    qDebug() << "Owner name response: " << response_data;

    QJsonDocument json_doc = QJsonDocument::fromJson(response_data);
    QJsonObject obj = json_doc.object();
    QString name = obj.value("Owner").toString();
    qDebug()<<"Fetched name:" << name;

    setOwnerName(name);

    reply->deleteLater();
    manager->deleteLater();
}

void MainInterface::handleCardType(QNetworkReply *reply)
{
    response_data = reply->readAll();
    qDebug() << "Card Type DATA: " << response_data;

    QJsonDocument json_doc = QJsonDocument::fromJson(response_data);
    QJsonObject obj = json_doc.object();

    QStringList typeList;
    QJsonValue typeValue = obj.value("type");

    if (typeValue.isArray()){
        QJsonArray typeArray = typeValue.toArray();
        for (const QJsonValue &value : typeArray) {
                typeList.append(value.toString());
            }
    }
    else {
        typeList.append(typeValue.toString());
    }

    //QString cardType = obj.value("type").toString();
    qDebug() << "Card type received: " << typeList;

    if (typeList.contains("credit") && typeList.contains("debit")) {
        ui->typeBox->setEnabled(true); // Allow user to choose
        ui->typeBox->setCurrentText("Debit"); // Default debit
        accountType = "debit";
    }
    else if (typeList.contains("credit")){
        ui->typeBox->setCurrentText("Credit");
        ui->typeBox->setEnabled(false);
        accountType = "credit";
    }
    else if (typeList.contains("debit")){
        ui->typeBox->setCurrentText("Debit");
        ui->typeBox->setEnabled(false);
        accountType = "debit";
    }
    else {
        qDebug() << "Unknown card type received.";
    }

    //setCardType(cardType);

    reply->deleteLater();
    manager->deleteLater();
}




