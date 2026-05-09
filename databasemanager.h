#ifndef DATABASEMANAGER_H
#define DATABASEMANAGER_H

#include <QObject>
#include <QSqlDatabase>

class DataBaseManager : public QObject
{
    Q_OBJECT
public:
    static DataBaseManager& instance();

    bool openDatabase(const QString& path);

    void closeDatabase();

    QString getDatabase() const;

    void setDatabasePath(const QString& path);

    ~DataBaseManager();

private:
    explicit DataBaseManager(QObject *parent = nullptr);
    QSqlDatabase db;
    QString dbPath = "D:/Qt6Book/Samples/project1_StudentManagerSystem/sqlite/hansiTechManSys.db";
    // 为解决项目迁移后程序找不到数据库的情况，采用相对路径（数据库我会放在.exe的同级目录下，请不要更改）
    // QString dbPath = "./hansiTechManSys.db";
signals:
};

#endif // DATABASEMANAGER_H
