#include "honorwallwidget.h"
#include "ui_honorwallwidget.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QPushButton>
#include <QScrollArea>
#include <QGridLayout>
#include <QLayoutItem>
#include <QMessageBox>
#include <QSqlQuery>
#include <QSqlError>
#include <QFileDialog>
#include <QBuffer>



HonorWallWidget::HonorWallWidget(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::HonorWallWidget)
{
    ui->setupUi(this);
    setupUI();
    loadImagesFromDatabase();
}

HonorWallWidget::~HonorWallWidget()
{
    delete ui;
}

void HonorWallWidget::setupUI()
{
/*
 * 荣誉墙界面：通过构建和布局各种UI元素，构建出一个完整的荣誉墙界面
 */

    //主布局
    QVBoxLayout* mainLayout = new QVBoxLayout(this);

    //按钮布局
    QHBoxLayout* buttonLayout = new QHBoxLayout;

    //添加按钮
    addButton = new QPushButton("添加图片", this);
    connect(addButton, &QPushButton::clicked, this, &HonorWallWidget::addImage);
    buttonLayout->addWidget(addButton);

    //修改按钮
    modifyButton = new QPushButton("修改图片", this);
    connect(modifyButton, &QPushButton::clicked, this, &HonorWallWidget::modifyImage);
    buttonLayout->addWidget(modifyButton);

    //删除按钮
    deleteButton = new QPushButton("删除图片", this);
    connect(deleteButton, &QPushButton::clicked, this, &HonorWallWidget::deleteImage);
    buttonLayout->addWidget(deleteButton);

    mainLayout->addLayout(buttonLayout);

    //滚动区域
    scrollArea = new QScrollArea(this);
    scrollArea->setWidgetResizable(true);    //允许内容区域调整大小

    //内容区域
    contentWidget = new QWidget(scrollArea);
    gridLayout = new QGridLayout(contentWidget);     //网格布局
    contentWidget->setLayout(gridLayout);

    //设置滚动区域的内容
    scrollArea->setWidget(contentWidget);
    mainLayout->addWidget(scrollArea);

    //设置主布局
    setLayout(mainLayout);

}

void HonorWallWidget::loadImagesFromDatabase()
{
/*
 * 清空当前界面上的图片布局，然后从数据库中查询图片信息，将其转换为QPixmap并添加到网格布局中。
 */

    //清空布局中的所有内容
    QLayoutItem* item;
    while((item = gridLayout->takeAt(0)) != nullptr) {
        if(item->widget())
            delete item->widget();
        delete item;    //删除布局观
    }

    //从数据库中加载图片
    QSqlQuery query("SELECT id, image_data FROM honorWall");
    while(query.next()) {
        int id = query.value(0).toInt();
        QByteArray imageData = query.value(1).toByteArray();

        //将二进制数转换为QPixmap
        QPixmap pixmap;
        pixmap.loadFromData(imageData);

        if(!pixmap.isNull()) {
            //将图片显示在界面上
            ClickableLabel* imageLabel = new ClickableLabel(contentWidget);
            QPixmap scalePixmap = pixmap.scaled(imgW, imgH, Qt::KeepAspectRatio, Qt::SmoothTransformation);     //设置宽高并设置缩放，平滑显示
            imageLabel->setPixmap(scalePixmap);
            imageLabel->setAlignment(Qt::AlignCenter);
            imageLabel->setStyleSheet("border: 1px solid #ccc; padding: 5px;");      //样式表
            imageLabel->setProperty("id", id);      //设置id属性

            connect(imageLabel, &ClickableLabel::clicked, this, &HonorWallWidget::onImageClicked);

            //动态添加到网格布局
            int row = gridLayout->count() / 3;      //每行3张图片
            int col = gridLayout->count() % 3;
            gridLayout->addWidget(imageLabel, row, col);
        }
        else {
            QMessageBox::warning(this, "警告", "无法加载图片数据");
        }
    }
}

/*
 * 打开文件对话框，让用户选择要添加到荣誉墙的图片文件。如果用户选择了有效的图片文件，将调用
 * addImageToWall函数进一步处理该文件。
*/

void HonorWallWidget::addImage()
{
    //打开文件对话框选择图片
    QString imagePath = QFileDialog::getOpenFileName(this, "选择图片", "", "图片文件（*.jpg *.jpeg *.png *.bmp）");
    if(!imagePath.isEmpty()) {
        addImageToWall(imagePath);
    }

}

void HonorWallWidget::modifyImage()
{
/* 修改选中的图片*/
    if(!selectedLabel) {
        QMessageBox::warning(this, "警告", "请先选择一张图片！");
        return;
    }

    //打开文件对话框选择新图片
    QString imagePath = QFileDialog::getOpenFileName(this, "选择图片", "", "图片文件（*.png *.jpeg *.jpg *,bmp）");
    if(imagePath.isEmpty())
        return;
    //加载新图片
    QPixmap pixmap(imagePath);
    if(pixmap.isNull()) {
        QMessageBox::warning(this, "错误", "无法加载图片！");
        return;
    }

    //将图片转换为二进制数据
    QByteArray imageData;
    QBuffer buffer(&imageData);
    buffer.open(QIODevice::WriteOnly);
    pixmap.save(&buffer, "PNG");    //保存为PNG格式
    //获取当前选中图片对应的数据库ID
    int id = selectedLabel->property("id").toInt();

    //更新数据库
    QSqlQuery query;
    query.prepare("UPDATE honorWall SET image_data = :image_data WHERE id = :id");
    query.bindValue(":image_data", imageData);
    query.bindValue(":id", id);
    if(!query.exec()) {
        QMessageBox::warning(this, "错误", "更新数据失败：" + query.lastError().text());
        return;
    }

    //更新界面上的操作
    QPixmap scaledPixmap = pixmap.scaled(imgW, imgH, Qt::KeepAspectRatio, Qt::SmoothTransformation);
    selectedLabel->setPixmap(scaledPixmap);
}

void HonorWallWidget::deleteImage()
{
/*
 * 删除选中的图片，包括从数据库中删除对应的记录和从界面上移除该图片，并重新排列剩余图片
 */
    if(!selectedLabel) {
        QMessageBox::warning(this, "错误", "请先选择一张图片！");
        return;
    }

    //确认删除
    if(QMessageBox::question(this, "确认删除", "确定要删除这张图片吗？") != QMessageBox::Yes)
        return;
    //获取当前选中图片对应的数据库ID
    int id = selectedLabel->property("id").toInt();
    QSqlQuery query;
    query.prepare("DELETE FROM honorWall WHERE id = :id");
    query.bindValue(":id", id);
    if(!query.exec()) {
        QMessageBox::warning(this, "错误", "数据删除失败：" + query.lastError().text());
        return;
    }
    //从界面上删除图片
    gridLayout->removeWidget(selectedLabel);
    delete selectedLabel;
    selectedLabel = nullptr;
    reorderImages();    //重新排列剩余图片
}

void HonorWallWidget::onImageClicked()
{
/*
 * 处理图片点击事件，实现图片选中状态的切换。当用户点击图片时，该函数会取消之前选中图片的
 * 样式，将当前点击的图片设置为选中状态，并为其设置应用选中样式。
 */
    if(selectedLabel) {     //取消之前选中的图片样式
        selectedLabel->setStyleSheet("border: 1px solid #ccc; padding: 5px;");
    }
    selectedLabel = qobject_cast<ClickableLabel*>(sender());
    if(selectedLabel) {     //更新选中的图片
        selectedLabel->setStyleSheet("border: 2px solid red; padding: 5px;");
    }

}


void HonorWallWidget::addImageToWall(const QString& imagePath)
{
    //加载图片
    QPixmap pixmap(imagePath);
    if(pixmap.isNull()) {
        QMessageBox::warning(this, "错误", "无法加载图片！");
        return;
    }

    //将图片转换为二进制数据
    QByteArray imageData;
    QBuffer buffer(&imageData);     //存储数据
    buffer.open(QIODevice::WriteOnly);
    pixmap.save(&buffer, "PNG");    //保存为PNG格式

    //将图片信息插入数据库
    QSqlQuery query;
    query.prepare("INSERT INTO honorWall (image_data, description, add_date) VALUES (:image_data, :description, :add_date)");
    query.bindValue(":image_data", imageData);
    query.bindValue(":description", "未填写描述");   //默认描述
    query.bindValue(":add_date", QDate::currentDate().toString());    //默认描述

    if(!query.exec()) {
        // qWarning << "插入数据失败：" + query.lastError().text();
        QMessageBox::warning(this, "错误", "插入数据失败：" + query.lastError().text());
        return;
    }

    //将图片显示在界面上
    addImageToUI(pixmap);
}

void HonorWallWidget::addImageToUI(const QPixmap &pixmap)
{
    if(pixmap.isNull()) {
        QMessageBox::warning(this, "错误", "图片无效！");
        return;
    }

    QPixmap scaledPixmap = pixmap.scaled(imgW, imgH, Qt::KeepAspectRatio, Qt::SmoothTransformation);
    //创建可点击的QLabel显示图片
    ClickableLabel* imageLabel = new ClickableLabel(contentWidget);
    if(!imageLabel) {
        QMessageBox::warning(this, "错误", "无法创建QLabel！");
        return;
    }
    imageLabel->setPixmap(scaledPixmap);
    imageLabel->setAlignment(Qt::AlignCenter);
    imageLabel->setStyleSheet("border: 1px solid #ccc; padding: 6px; ");

    connect(imageLabel, &ClickableLabel::clicked, this, &HonorWallWidget::onImageClicked);

    //动态添加到网格布局
    int row = gridLayout->count() / 3;
    int col = gridLayout->count() % 3;
    gridLayout->addWidget(imageLabel, row, col);
}

void HonorWallWidget::reorderImages()
{
    //清空布局中的所有内容
    QLayoutItem* item;
    while((item = gridLayout->takeAt(0)) != nullptr) {
        if(item->widget()) {
            item->widget()->setParent(nullptr);     //移除Widget
            delete item->widget();
        }
        delete item;    //移除布局项
    }
    loadImagesFromDatabase();   //重新加载图片
}






