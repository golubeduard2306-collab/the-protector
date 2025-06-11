#include "managedatabase.h"

manageDatabase::manageDatabase() {
    // Chemin cible : AppDataLocation
    QString dataPath = QStandardPaths::writableLocation(QStandardPaths::AppDataLocation);
    QDir().mkpath(dataPath); // Crée le dossier s'il n'existe pas

    QString dbFilePath = dataPath + "/saveData.sqlite";

    // Si la base n'existe pas encore, on la copie depuis les ressources
    if (!QFile::exists(dbFilePath)) {
        QFile resDb(":/bdd/saveData.sqlite");
        if (!resDb.exists()) {
            qDebug() << "La base embarquée n'existe pas !";
            return;
        }
        if (!resDb.copy(dbFilePath)) {
            qDebug() << "Erreur lors de la copie de la base dans AppDataLocation";
            return;
        }
        // Important : rendre le fichier modifiable
        QFile::setPermissions(dbFilePath, QFileDevice::ReadOwner | QFileDevice::WriteOwner);
    }

    // Connexion à la base copiée
    db = QSqlDatabase::addDatabase("QSQLITE", "saveConnection");
    db.setDatabaseName(dbFilePath);

    if (!db.open()) {
        qDebug() << "Échec de l'ouverture de la base :" << db.lastError().text();
        return;
    }

    qDebug() << "Base de données ouverte avec succès depuis :" << dbFilePath;
}

dataSave manageDatabase::getIsData(QVariant index)
{
    if (!db.open())
    {
        db.open();
    }
    QSqlQuery query(QSqlDatabase::database("saveConnection"));
    query.prepare("SELECT itsWorld, itsLevel FROM saveData WHERE \"index\" = :id");
    query.bindValue(":id", index);

    dataSave tempData;

    if (query.exec()) {
        if (query.next()) {
            tempData.itsWorld = query.value("itsWorld").toInt();
            tempData.itsLevel = query.value("itsLevel").toInt();

            qDebug() << "itsWorld :" << tempData.itsWorld;
            qDebug() << "itsLevel :" << tempData.itsLevel;
        } else {
            qDebug() << "Aucun base trouvée avec cet ID.";
        }
    } else {
        qDebug() << "Erreur SQL :" << query.lastError().text();
    }

    return tempData;
}

void manageDatabase::saveGame(int index, int world, int level)
{
    qDebug() << "Base utilisée :" << db.databaseName();
    qDebug() << level;
    QSqlQuery query(QSqlDatabase::database("saveConnection"));
    query.prepare("UPDATE saveData SET itsWorld = :world, itsLevel = :level WHERE \"index\" = :id");
    query.bindValue(":world", world);
    query.bindValue(":level", level);
    query.bindValue(":id", index);

    if (!query.exec()) {
        qDebug() << "Erreur lors de la mise à jour :" << query.lastError().text();
    } else {
        qDebug() << "Mise à jour réussie.";
    }
}

void manageDatabase::closeDb()
{
    if (db.isOpen()) {
        db.close();
        qDebug() << "Base de données fermée proprement.";
    }
}
