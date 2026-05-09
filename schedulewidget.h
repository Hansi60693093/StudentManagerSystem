#ifndef SCHEDULEWIDGET_H
#define SCHEDULEWIDGET_H

#include <QWidget>
#include <QDate>

class QTableWidget;
class QComboBox;
class QLabel;
class QPushButton;
class QTableWidgetItem;

namespace Ui {
class ScheduleWidget;
}

class ScheduleWidget : public QWidget
{
    Q_OBJECT

public:
    explicit ScheduleWidget(QWidget *parent = nullptr);
    ~ScheduleWidget();

private:
    void setupUI();     //设置UI
    void setupTable();  //设置表格
    void loadSchedule();
    void addCourse();
    void handleItemChanged(QTableWidgetItem* item);
    void deleteCourse();
    void showPreviousWeek();
    void showNextWeek();

    QPair<QDate, QDate> getWeekRange(int year, int week);

    QTableWidget* tableWidget;
    QComboBox* yearComboBox;
    QComboBox* weekComboBox;
    QLabel* dateRangeLabel;     //显示日期范围的标签
    QPushButton* addButton;
    QPushButton* deleteButton;
    QPushButton* prevWeekButton;
    QPushButton* nextWeekButton;

    //课程索引存储结构，键值分别为（year, week）、课程表数据
    QMap<QPair<int, int>, QVector<QVector<QString>>> scheduleData;
    QStringList times;      //上午1，上午2

    Ui::ScheduleWidget *ui;
};

#endif // SCHEDULEWIDGET_H
