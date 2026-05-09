#ifndef LOGINDIALOG_H
#define LOGINDIALOG_H

#include <QDialog>

class QLineEdit;
class QPushButton;

namespace Ui {
class LoginDialog;
}

class LoginDialog : public QDialog
{
    Q_OBJECT

public:
    explicit LoginDialog(QWidget *parent = nullptr);
    ~LoginDialog();

private:

    void checkAndCreateInitialUser();
    void on_loginButton_clicked();
    void saveCredentials(const QString& username, const QString& password);
    bool validateUser(const QString& username, const QString& password);
    QString hashPassword(const QString& password);
    QString encryptPassword(const QString& password);
    bool loadCredentials(QString& username, QString& password);
    QString decryptPassword(const QString& encryptedPassword);

    QLineEdit* usernameLineEdit;
    QLineEdit* passwordLineEdit;
    QPushButton* loginButton;
    QPushButton* cancelButton;

    Ui::LoginDialog *ui;
};

#endif // LOGINDIALOG_H
