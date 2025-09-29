#include <QApplication>
#include "WalletWindow.h"

/**
 * Qt GUI wallet main entry point.
 */
int main(int argc, char *argv[]) {
    QApplication a(argc, argv);
    WalletWindow w;
    w.setWindowTitle("Cyrian Coin Wallet");
    w.resize(900, 600);
    w.show();
    return a.exec();
}