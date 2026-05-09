#ifndef HONORWALLWIDGET_H
#define HONORWALLWIDGET_H

#include <QLabel>
#include <QWidget>
#include <QPixmap>

class QPushButton;
class QScrollArea;
class QGridLayout;

constexpr int imgW = 500;
constexpr int imgH = 300;

namespace Ui {
class HonorWallWidget;
}

class ClickableLabel : public QLabel
{
    Q_OBJECT

public:
    explicit ClickableLabel(QWidget *parent = nullptr) : QLabel(parent) {}

signals:
    void clicked();

private:
    void mousePressEvent(QMouseEvent* event) override {
        emit clicked();
        QLabel::mousePressEvent(event);
    }
};

class HonorWallWidget : public QWidget
{
    Q_OBJECT

public:
    explicit HonorWallWidget(QWidget *parent = nullptr);
    ~HonorWallWidget();

private:
    void setupUI();
    void loadImagesFromDatabase();
    void addImage();
    void modifyImage();
    void deleteImage();
    void onImageClicked();
    void addImageToWall(const QString& imagePath);
    void addImageToUI(const QPixmap& pixmap);
    void reorderImages();

    ClickableLabel* selectedLabel = nullptr;
    QPushButton* addButton;
    QPushButton* modifyButton;
    QPushButton* deleteButton;
    QScrollArea* scrollArea;
    QWidget* contentWidget;
    QGridLayout* gridLayout;

    Ui::HonorWallWidget *ui;
};

#endif // HONORWALLWIDGET_H
