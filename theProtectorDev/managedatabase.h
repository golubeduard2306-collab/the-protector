#ifndef MANAGEDATABASE_H
#define MANAGEDATABASE_H
#include <QtSql/QSqlDatabase>
#include <QtSql/QSqlError>
#include <QtSql/QSqlQuery>
#include <QDebug>
#include <QFile>
#include <QStandardPaths>
#include <QDir>
#include "typeDef.h"

class manageDatabase
{
private:
    QSqlDatabase db;
public:
    manageDatabase();
    dataSave getIsData(QVariant index);

};

#endif // MANAGEDATABASE_H
