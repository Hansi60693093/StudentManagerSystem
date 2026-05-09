#include "studentinfowidget.h"
#include "ui_studentinfowidget.h"
#include <QSqlQuery>
#include <QDialog>
#include <QGroupBox>
#include <QFormLayout>
#include <QLineEdit>
#include <QComboBox>
#include <QDateEdit>
#include <QLabel>
#include <QFileDialog>
#include <QStandardPaths>
#include <QBuffer>
#include <QMessageBox>
#include <QSqlError>
#include <QTableWidget>
#include <QTableWidgetItem>
#include "tableDelegates.h"

StudentInfoWidget::StudentInfoWidget(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::StudentInfoWidget)
{
    ui->setupUi(this);

    //将表头高度设为100（便于显示图片）
    ui->tableWidget->verticalHeader()->setDefaultSectionSize(100);
    //ui->tableWidget->setEditTriggers(QAbstractItemView::DoubleClicked);
    ui->tableWidget->setAlternatingRowColors(true);

    //性别列代理
    ComboBoxDelegate* genderDelegate = new ComboBoxDelegate(this);
    genderDelegate->setItems(QStringList() << "男" << "女");
    ui->tableWidget->setItemDelegateForColumn(2, genderDelegate);

    //进度列代理
    ComboBoxDelegate* progressDelegate = new ComboBoxDelegate(this);
    progressDelegate->setItems(QStringList() << "0%" << "20%" << "40%" << "60%" << "80%" << "100%");
    ui->tableWidget->setItemDelegateForColumn(6, progressDelegate);

    //日期列代理
    ui->tableWidget->setItemDelegateForColumn(3, new DateEditDelegate(this));
    ui->tableWidget->setItemDelegateForColumn(4, new DateEditDelegate(this));

    //照片列代理
    ui->tableWidget->setItemDelegateForColumn(7, new imageDelegate(this));

    //连接item修改信号
    connect(ui->tableWidget, &QTableWidget::itemChanged, this, &StudentInfoWidget::handleItemChanged);

    refreshTable();
}

StudentInfoWidget::~StudentInfoWidget()
{
    delete ui;
}

\
//从SQLite数据库的studentInfo加载数据，并将其显示在QTableWidget中
void StudentInfoWidget::refreshTable()
{
    ui->tableWidget->blockSignals(true);    //阻止表格发出itemChanged信号
    ui->tableWidget->setRowCount(0);    //清空表格

    QSqlQuery query("SELECT * FROM studentInfo");
    while(query.next()) {   //得到结果
        int row = ui->tableWidget->rowCount();      //得到当前空行行号（从零开始）
        ui->tableWidget->insertRow(row);

        for(int col = 0; col < ui->tableWidget->columnCount(); ++col) {     //遍历每一行的每列（指元素本身）
            QTableWidgetItem* item = new QTableWidgetItem();
            item->setTextAlignment(Qt::AlignCenter);    //居中对齐

            if(col == ui->tableWidget->columnCount() - 1) {     //最后一列为照片列，需要特殊处理
                QByteArray photoData = query.value(col).toByteArray();      //将图片的值转换成二进制值
                if(!photoData.isEmpty()) {      //转换成功
                    QPixmap photo;
                    photo.loadFromData(photoData);      //将数据格式转换至QPixmap中
                    item->setData(Qt::DecorationRole, photo.scaled(100, 100, Qt::KeepAspectRatio)); //缩放显示（100px， 100px, 固定）
                    item->setData(Qt::UserRole, photoData);     //将二进制数据存入UserRole，以便后续使用
                }

            }
            else {
                item->setText(query.value(col).toString());     //将查找到的值转换为字符串显示
            }
            ui->tableWidget->setItem(row, col, item);   //对象树管理内存
        }
    }
    ui->tableWidget->blockSignals(false);   //取消屏蔽信号
}

QGroupBox *StudentInfoWidget::createFormGroup()
{
    QGroupBox *formGroup = new QGroupBox("基本信息");
    QFormLayout *formLayout = new QFormLayout(formGroup);  //编译将信息通过表单的形式逐行添加

    //初始化控件
    QLineEdit* idEdit = new QLineEdit();
    idEdit->setObjectName("idEdit");    //设置控件名称

    QLineEdit* nameEdit = new QLineEdit();
    nameEdit->setObjectName("nameEdit");

    QComboBox* genderCombo = new QComboBox();
    genderCombo->setObjectName("genderCombo");

    QDateEdit* birthdayEdit = new QDateEdit(QDate::currentDate());
    birthdayEdit->setObjectName("birthdayEdit");

    QDateEdit* joinDateEdit = new QDateEdit(QDate::currentDate());
    joinDateEdit->setObjectName("joinDateEdit");

    QLineEdit* goalEdit = new QLineEdit();
    goalEdit->setObjectName("goalEdit");

    QComboBox* progressCombo = new QComboBox();
    progressCombo->setObjectName("progressCombo");

    //配置控件
    genderCombo->addItems({"男", "女"});
    progressCombo->addItems({"0%", "20%", "40%", "60%", "80%", "100%"});
    birthdayEdit->setDisplayFormat("yyyy-MM-dd");
    joinDateEdit->setDisplayFormat("yyyy-MM-dd");
    birthdayEdit->setCalendarPopup(true);
    joinDateEdit->setCalendarPopup(true);

    //添加控件到表单
    formLayout->addRow("编号：", idEdit);
    formLayout->addRow("姓名：", nameEdit);
    formLayout->addRow("性别：", genderCombo);
    formLayout->addRow("出生日期：", birthdayEdit);
    formLayout->addRow("入学日期：", joinDateEdit);
    formLayout->addRow("学习目标：", goalEdit);
    formLayout->addRow("当前进度：", progressCombo);

    return formGroup;
}

QGroupBox *StudentInfoWidget::CreatePhotoGroup()
{
    QGroupBox *photoGroup = new QGroupBox("照片上传");
    QVBoxLayout *photoLayout = new QVBoxLayout(photoGroup);     //将照片上传区域设为垂直布局

    //初始化控件
    QLabel* lblPhotoPreview = new QLabel();
    QPushButton* btnSelectPhoto = new QPushButton("选择照片");

    //配置控件
    lblPhotoPreview->setAlignment(Qt::AlignCenter);     //将标签垂直居中摆放
    lblPhotoPreview->setMinimumSize(200, 200);
    btnSelectPhoto->setFixedSize(100, 40);

    //添加控件到布局
    photoLayout->addWidget(lblPhotoPreview);
    photoLayout->addWidget(btnSelectPhoto, 0, Qt::AlignHCenter);

    //连接照片选择功能
    connect(btnSelectPhoto, &QPushButton::clicked, [this, lblPhotoPreview](){
        QString fileName = QFileDialog::getOpenFileName(    //点击“选择照片”，弹出对话框
            this, "选择学生图片",     //标题
            QStandardPaths::writableLocation(QStandardPaths::PicturesLocation),     //设置起始文件夹
            "图片文件（*.png *.jpg *.jpeg）");    //过滤：支持指定的后缀名文件
        if(!fileName.isEmpty()) {   //选择了一个文件
            QPixmap pixmap(fileName);
            if(!pixmap.isNull()) {
                pixmap = pixmap.scaled(     //缩放
                    lblPhotoPreview->width() - 30, lblPhotoPreview->height() - 30,
                    Qt::KeepAspectRatio);     //留出一定空间

                lblPhotoPreview->setPixmap(pixmap);     //预览
                QBuffer buffer(&photoData);     //转换为字节数组
                buffer.open(QIODevice::WriteOnly);
                pixmap.save(&buffer, "PNG");    //保存照片
            }
            else {
                QMessageBox::warning(this, "错误", "无法加载图片文件！");
            }

        }
    });

    return photoGroup;
}

// 点击确认即可将formGroup和photoGroup中的数据提交至数据库中
void StudentInfoWidget::handleDialogAccepted(QGroupBox *formGroup, QGroupBox *photoGroup)
{
    //获取表单数据
    QLineEdit* idEdit = formGroup->findChild<QLineEdit*>("idEdit");
    QLineEdit* nameEdit = formGroup->findChild<QLineEdit*>("nameEdit");
    QComboBox* genderCombo = formGroup->findChild<QComboBox*>("genderCombo");
    QDateEdit* birthdayEdit = formGroup->findChild<QDateEdit*>("birthdayEdit");
    QDateEdit* joinDateEdit = formGroup->findChild<QDateEdit*>("joinDateEdit");
    QLineEdit* goalEdit = formGroup->findChild<QLineEdit*>("goalEdit");
    QComboBox* progressCombo = formGroup->findChild<QComboBox*>("progressCombo");

    //数据校验
    if(idEdit->text().isEmpty() || nameEdit->text().isEmpty()) {    //主键不能为空
        QMessageBox::warning(this, "错误", "学号和姓名不能为空！");
        return ;
    }

    //检查学号唯一性
    QSqlQuery checkQuery;
    checkQuery.prepare("SELECT * FROM studentInfo WHERE id = ?");   //?为占位符
    checkQuery.addBindValue(idEdit->text());    //绑定一个值到占位符
    if(checkQuery.exec() && checkQuery.next()) {    //执行语句并找到了一条具有相同idEdit的元组
        QMessageBox::warning(this, "错误", QString("学号 %1 已存在").arg(idEdit->text()));
        return ;
    }

    //插入数据
    QSqlDatabase::database().transaction();
    QSqlQuery insertQuery;
    insertQuery.prepare(
        "INSERT INTO studentInfo "
        "(id, name, gender, birthday, join_date, study_goal, progress, photo)"
        "VALUES (?, ?, ?, ?, ?, ?, ?, ?)"
    );

    //绑定参数 （事务处理）
    insertQuery.addBindValue(idEdit->text());
    insertQuery.addBindValue(nameEdit->text());
    insertQuery.addBindValue(genderCombo->currentText());
    insertQuery.addBindValue(birthdayEdit->date().toString("yyyy-MM-dd"));
    insertQuery.addBindValue(joinDateEdit->date().toString("yyyy-MM-dd"));
    insertQuery.addBindValue(goalEdit->text());
    insertQuery.addBindValue(progressCombo->currentText());
    insertQuery.addBindValue(photoData.isEmpty() ? QVariant() : photoData);

    if(!insertQuery.exec()) {   //失败则回滚至之前状态
        QSqlDatabase::database().rollback();
        QMessageBox::critical(this, "错误", "添加失败" + insertQuery.lastError().text());
    }
    else {      //成功则提交
        QSqlDatabase::database().commit();
        refreshTable();     //更新界面上看到的内容
        QMessageBox::information(this, "成功", QString("已成功添加学生：%1").arg(nameEdit->text()));
    }
}

void StudentInfoWidget::handleItemChanged(QTableWidgetItem *item)
{
    const int row = item->row();
    const int col = item->column();

    //尝试修改“id”列时，直接恢复原始值并提醒用户
    if(col == 0) {
        QMessageBox::warning(this, "警告", "学号是主键，不能修改！");
        refreshTable();
        return ;
    }

    const QString originalId = ui->tableWidget->item(row, 0)->text();   //原始学号
    const QString columnName = QStringList{"id", "name", "gender", "birthday",
                                           "join_date", "study_goal","progress", "photo"}[col];

    //事务开始
    QSqlDatabase::database().transaction();
    try {
        //准备更新语句
        QSqlQuery updateQuery;
        updateQuery.prepare(QString("UPDATE studentInfo SET %1 = ? WHERE id = ?").arg(columnName));

        //绑定数据
        if(columnName == "photo") {      //处理图片列
            updateQuery.addBindValue(item->data(Qt::UserRole).toByteArray());   //使用角色取出二进制数据
        }
        else {
            updateQuery.addBindValue(item->text().trimmed());       //裁剪数据（去掉前后空格）
        }
        updateQuery.addBindValue(originalId);

        //执行更新
        if(!updateQuery.exec()) {       //查看失败原因
            throw std::runtime_error("更新失败：" + updateQuery.lastError().text().toStdString());
        }

        //提交事务
        QSqlDatabase::database().commit();
    }
    catch(const std::exception& e) {
        //回滚事务
        QSqlDatabase::database().rollback();
        //恢复显示数据
        refreshTable();
        //显示修改信息
        QMessageBox::critical(this, "操作失败", QString::fromUtf8(e.what()));
    }
}

void StudentInfoWidget::on_btnAdd_clicked()
{
    QDialog dlg(this);      //显示模态对话框
    dlg.setWindowTitle("添加学生信息");
    dlg.setMinimumSize(600, 400);

    //初始化对话框布局
    QVBoxLayout* mainLayout = new QVBoxLayout(&dlg);    //将对话框进行垂直布局
    QHBoxLayout* contentLayout = new QHBoxLayout();     //对其中元素进行水平布局
    mainLayout->addLayout(contentLayout);

    //添加表单和照片区域
    QGroupBox* formGroup = createFormGroup();
    QGroupBox* photoGroup = CreatePhotoGroup();
    contentLayout->addWidget(formGroup, 1);
    contentLayout->addWidget(photoGroup, 1);

    //添加按钮区域
    QHBoxLayout* btnLayout = new QHBoxLayout();     //将按钮水平布局
    QPushButton* btnConfirm = new QPushButton("确认");
    QPushButton* btnConcel = new QPushButton("取消");

    //配置按钮
    btnConfirm->setFixedWidth(150);
    btnConcel->setFixedWidth(150);

    //添加按钮到布局
    btnLayout->addStretch();
    btnLayout->addWidget(btnConfirm);
    btnLayout->addWidget(btnConcel);
    btnLayout->addStretch();

    //链接按钮信号
    connect(btnConfirm, &QPushButton::clicked, &dlg, &QDialog::accept);
    connect(btnConcel, &QPushButton::clicked, &dlg, &QDialog::reject);
    mainLayout->addLayout(btnLayout);

    //执行对话框
    if(dlg.exec() == QDialog::Accepted)
        handleDialogAccepted(formGroup, photoGroup);

}


void StudentInfoWidget::on_btnDeleteItem_clicked()
{
    auto selected = ui->tableWidget->selectedItems();   //返回装有单元格数据的容器
    if(selected.isEmpty()) {
        QMessageBox::warning(this, "警告", "请先选择要删除的单元格");
        return ;
    }
    QSqlDatabase::database().transaction();
    foreach (QTableWidgetItem* item, selected) {
        //找到元素的行号和列号
        int row = item->row();
        int col = item->column();
        QString id = ui->tableWidget->item(row, 0)->text();

        const QStringList columns = {"id", "name", "gender", "birthday", "join_date", "study_goal",
                                     "progress", "photo"};
        QSqlQuery query;
        query.prepare(QString("UPDATE studentInfo SET %1 = ? WHERE id = ?").arg(columns[col]));

        query.addBindValue("");
        query.addBindValue(id);

        if(!query.exec()) {
            QSqlDatabase::database().rollback();
            QMessageBox::warning(this, "警告", "更新失败" + query.lastError().text());
        }
    }
    QSqlDatabase::database().commit();
    refreshTable();
}


void StudentInfoWidget::on_btnDeleteLine_clicked()
{
    //在tableWidget中找到一行
    auto selected = ui->tableWidget->selectionModel()->selectedRows();
    if(selected.isEmpty()) {    //一行也未选中
        QMessageBox::warning(this, "警告", "请先选择要删除的行!");
        return ;
    }
    QSqlDatabase::database().transaction();     //事务（成功提交，失败回滚）
    foreach (const QModelIndex& index, selected) {      //将每一行分别讨论
        QString id = ui->tableWidget->item(index.row(), 0)->text();     //获取id
        QSqlQuery query;
        query.prepare("DELETE FROM studentInfo WHERE id = ?");
        query.addBindValue(id);
        if(!query.exec()) {
            QSqlDatabase::database().rollback();
            QMessageBox::critical(this, "错误", "删除失败：" + query.lastError().text());
            return ;
        }
    }
    QSqlDatabase::database().commit();
    refreshTable();
}

