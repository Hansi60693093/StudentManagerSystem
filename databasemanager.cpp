#include "databasemanager.h"
#include <QDebug>
#include <QSqlError>

DataBaseManager &DataBaseManager::instance()    //创建单例
{
    static DataBaseManager instance;
    return instance;
}

bool DataBaseManager::openDatabase(const QString &path)
{
    db.setDatabaseName(path);
    if(!db.open()) {
        qDebug() << "无法打开数据库：" << db.lastError().text();
        return false;
    }
    return true;
}

void DataBaseManager::closeDatabase()
{
    if(db.isOpen()) {
        db.close();
    }
}

QString DataBaseManager::getDatabase() const
{
    return dbPath;
}

void DataBaseManager::setDatabasePath(const QString &path)
{
    if(path != dbPath) {
        dbPath = path;
        closeDatabase();
        openDatabase(path);
    }
}

DataBaseManager::~DataBaseManager()
{
    if(db.isOpen()) {
        db.close();
    }
}

DataBaseManager::DataBaseManager(QObject *parent)
    : QObject{parent}
{
    db = QSqlDatabase::addDatabase("QSQLITE");
    openDatabase(dbPath);
}
