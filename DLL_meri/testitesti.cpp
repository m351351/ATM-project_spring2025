#include "testitesti.h"
#include "dll_meri.h"
#include "ui_testitesti.h"

testitesti::testitesti(QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::testitesti)
{
    ui->setupUi(this);
}

testitesti::~testitesti()
{
    delete ui;
}

void testitesti::on_pushButton_clicked()
{
    testitesti = new testitesti(this);
}

