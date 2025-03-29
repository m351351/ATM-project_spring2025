#ifndef MAINWINDOW_H
#define MAINWINDOW_H
#include "rfid_dll.h"
#include "rfidui.h"
#include <QMainWindow>
#include "pinui.h"

#include <QtNetwork>                // http
#include <QNetworkAccessManager>    // http
#include <QJsonDocument>            // http
#include <QMessageBox>              // Include QMessageBox

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void handleCardButton();
    void handlePinButton();
    void handleCardNum();//QString poistettu sulkujen sisältä
    void handlePinNum(QString);
    void handlePinuiTimeOut();
    void handleSignal(QString); //ehkä sama asia kuin cardnum

    void on_btnLogin_clicked();
    void loginSlot(QNetworkReply *reply); // http POST

private:
    Ui::MainWindow *ui;
    PinUi*pinui;

    QNetworkAccessManager *manager; // http POST
    QNetworkReply *reply;           // http POST
    QByteArray response_data;       // http POST

    QMessageBox objMessageBox;      // Login ErrorBox

    RFID_DLL * ptrRFID; //kirjasto
    rfidui * rfid;


};
#endif // MAINWINDOW_H
