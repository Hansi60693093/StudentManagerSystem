#ifndef TABLEDELEGATES_H
#define TABLEDELEGATES_H

#include <QComboBox>
#include <QDateEdit>
#include <QStyledItemDelegate>
#include <QLabel>
#include <QPainter>
#include <QEvent>
#include <QMouseEvent>
#include <QBuffer>
#include <QFileDialog>

class ComboBoxDelegate : public QStyledItemDelegate {
    Q_OBJECT
public:
    ComboBoxDelegate(QObject* parent = nullptr) : QStyledItemDelegate(parent) {}
    //设置下拉菜单的选项
    void setItems(const QStringList& items) {
        m_items = items;
    }

    //创建编辑器
    QWidget* createEditor(QWidget *parent, const QStyleOptionViewItem &option,
                          const QModelIndex &index) const override {
        Q_UNUSED(option);
        Q_UNUSED(index);

        QComboBox* editor = new QComboBox(parent);
        //添加选项到下拉菜单
        editor->addItems(m_items);
        return editor;
    }

    //设置模型数据
    void setModelData(QWidget *editor, QAbstractItemModel* model,
                      const QModelIndex &index) const override {
        QComboBox* comboBox = static_cast<QComboBox*>(editor);
        QString value = comboBox->currentText();
        model->setData(index, value, Qt::EditRole);
    }

private:
    QStringList m_items;
};


class DateEditDelegate : public QStyledItemDelegate {
    Q_OBJECT
public:
    explicit DateEditDelegate(QObject* parent = nullptr) : QStyledItemDelegate(parent) {}
    QWidget* createEditor(QWidget *parent, const QStyleOptionViewItem &option,
                          const QModelIndex &index) const override {
        QDateEdit* editor = new QDateEdit(parent);
        editor->setDisplayFormat("yyyy-MM-dd");     //设置日历格式
        editor->setCalendarPopup(true);     //启动日历弹出
        return editor;
    }

    void setModelData(QWidget *editor, QAbstractItemModel* model,
                      const QModelIndex &index) const override {
        QDateEdit* dateEdit = qobject_cast<QDateEdit*>(editor);
        if(dateEdit) {
            model->setData(index, dateEdit->date().toString("yyyy-MM-dd"), Qt::EditRole);
        }
    }
};

class imageDelegate : public QStyledItemDelegate {
    Q_OBJECT
public:
    imageDelegate(QObject* parent = nullptr) : QStyledItemDelegate(parent) {}
    QWidget* createEditor(QWidget *parent, const QStyleOptionViewItem &option,
                          const QModelIndex &index) const override {
        Q_UNUSED(option);
        Q_UNUSED(index);
        QLabel* editor = new QLabel(parent);
        return editor;
    }

    void setModelData(QWidget *editor, QAbstractItemModel* model,
                      const QModelIndex &index) const override {
        QLabel* label = qobject_cast<QLabel*>(editor);
        if(label) {
            QByteArray imageData;
            QPixmap pixmap = label->pixmap();       //直接获取pixmap对象
            if(!pixmap.isNull()) {
                QBuffer buffer(&imageData);
                buffer.open(QIODevice::WriteOnly);
                pixmap.save(&buffer, "PNG");    //将照片保存为PNG格式的二进制数据
            }
            model->setData(index, imageData, Qt::UserRole);     //将二进制数据直接保存到模型中
        }
    }

    //用于自定义项的绘制
    void paint(QPainter *painter, const QStyleOptionViewItem &option,
               const QModelIndex &index) const override {
        QByteArray imageData = index.data(Qt::UserRole).toByteArray();      //图片转换为二进制数据
        if(imageData.isEmpty()) {
            QStyledItemDelegate::paint(painter, option, index);
            return ;
        }
        QPixmap pixmap;     //将二进制数据转换为QPixmap
        pixmap.loadFromData(imageData);
        if(pixmap.isNull()) {
            QStyledItemDelegate::paint(painter, option, index);
            return ;
        }

        //绘制图片
        QRect rect = option.rect;
        QPixmap scaledPixmap = pixmap.scaled(100, 100, Qt::KeepAspectRatio);    //缩放图片
        painter->drawPixmap(rect, scaledPixmap);
    }

    //用于处理与编辑器相关的事件
    bool editorEvent(QEvent *event, QAbstractItemModel *model, const QStyleOptionViewItem &option,
                     const QModelIndex &index) override {
        if(event->type() == QEvent::MouseButtonDblClick) {      //如果事件是鼠标双击
            QMouseEvent* mouseEvent = static_cast<QMouseEvent*>(event);
            if(mouseEvent->button() == Qt::LeftButton) {
                //弹出文件对话框选择新图片
                QString imagePath = QFileDialog::getOpenFileName(
                    nullptr, "选择图片", "", "图片文件（*.png *.jpg *.bmp）" );
                if(!imagePath.isEmpty()) {      //如果用户选择了有效的图片路径
                    //将图片文件加载为二进制数据
                    QFile file(imagePath);
                    if(file.open(QIODevice::ReadOnly)) {
                        QByteArray imageData = file.readAll();
                        file.close();
                        model->setData(index, imageData, Qt::UserRole);     //将二进制数据保存到模型中
                    }
                }
                //如果用户取消选择，保留原来的图片。
                return  true;   //事件已处理
            }
        }
        return QStyledItemDelegate::editorEvent(event, model, option, index);   //点击中键和右键均不做处理
    }
};


#endif // TABLEDELEGATES_H
