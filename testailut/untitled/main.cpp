#include "vieritys.h"

#include <QApplication>

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);
    vieritys w;
    w.show();
    return a.exec();
}
