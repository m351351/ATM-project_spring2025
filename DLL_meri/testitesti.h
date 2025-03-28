#ifndef TESTITESTI_H
#define TESTITESTI_H

#include <QDialog>
#include <testitesti.h>

namespace Ui {
class testitesti;
}

class testitesti : public QDialog
{
    Q_OBJECT

public:
    explicit testitesti(QWidget *parent = nullptr);
    ~testitesti();

private slots:
    void on_pushButton_clicked();

private:
    Ui::testitesti *ui;
};

#endif // TESTITESTI_H
