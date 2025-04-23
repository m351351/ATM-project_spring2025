#ifndef MAININTERFACE_H
#define MAININTERFACE_H
#include <QDialog>
#include "barbiesong.h"
#include <QNetworkAccessManager>
#include <QMessageBox>

namespace Ui {
class MainInterface;
}

class MainInterface : public QDialog
{
    Q_OBJECT

public:
    explicit MainInterface(QWidget *parent = nullptr);
    ~MainInterface();

    void setWebToken(const QByteArray &newWebtoken);
    void setCardNum(const QString &newCardNum);
    void setOwnerName(const QString &newOwnerName);
    void getOwnerName();

    // void getCardType();
    // void setCardType(const QString &type);

private slots:
    void handleBalanceBtn();
    void getBalanceSlot(QNetworkReply *reply);

    void handleTransactionsBtn();
    void getTransactions(QNetworkReply *reply);

    void handleDepositBtn();
    void addDeposit(QNetworkReply *reply);


    void handleWithdrawBtn();
    void addWithdraw(QNetworkReply *reply);

    void handleTransferBtn();
    void addTransfer(QNetworkReply *reply);

    void handleLogOutBtn();

    void handleTypeBox(int luku);

    void handleName(QNetworkReply *reply);

    // void handleCardType (QNetworkReply *reply);



private:
    Ui::MainInterface *ui;
    QByteArray webToken;

    QString cardNum;
    QString pinNum;
    QString ownerName;

    QNetworkAccessManager *manager;
    QNetworkReply *reply;
    QByteArray response_data;
    QMessageBox objMessageBox;

    QString selectedAccountType = "debit"; // default
    };

#endif // MAININTERFACE_H
