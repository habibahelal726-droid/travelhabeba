#include "habeba.h"
#include <QApplication>
#include <QSqlDatabase>
#include <QSqlQuery>
#include <QSqlError>
#include <QDebug>

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);
    app.setLayoutDirection(Qt::RightToLeft);

    QSqlDatabase db = QSqlDatabase::addDatabase("QMYSQL");
    db.setHostName("127.0.0.1");
    db.setPort(3306);
    db.setDatabaseName("travelhabeba");
    db.setUserName("root");
    db.setPassword("root");

    if (db.open()) {
        qDebug() << "Connected to travelhabeba successfully!";

        QSqlQuery query("SELECT title, price, category FROM packages");
        while (query.next()) {
            qDebug() << query.value(0).toString()
            << query.value(1).toDouble()
            << query.value(2).toString();
        }
    } else {
        qDebug() << "Database error:" << db.lastError().text();
    }

    Widget w;
    w.show();

    return app.exec();
}