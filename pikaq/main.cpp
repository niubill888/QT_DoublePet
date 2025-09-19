#include "pikachumainwindow.h"
#include <QApplication>
#include <QStyleFactory>

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);

    // 设置应用风格
    QApplication::setStyle(QStyleFactory::create("Fusion"));

    // 设置全局字体，确保中文显示正常
    QFont font("SimHei", 10);
    a.setFont(font);

    PikachuMainWindow w;
    w.show();

    return a.exec();
}
