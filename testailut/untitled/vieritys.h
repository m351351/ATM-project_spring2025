#ifndef VIERITYS_H
#define VIERITYS_H

#include <QMainWindow>

QT_BEGIN_NAMESPACE
namespace Ui {
class vieritys;
}
QT_END_NAMESPACE

class vieritys : public QMainWindow
{
    Q_OBJECT

public:
    vieritys(QWidget *parent = nullptr);
    ~vieritys();

private slots:
    void handleVieritys(int);
private:
    Ui::vieritys *ui;
};
#endif // VIERITYS_H
