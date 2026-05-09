#include "schedulewidget.h"
#include "ui_schedulewidget.h"
#include <QDate>
#include <QTableWidget>
#include <QComboBox>
#include <QHeaderView>
#include <QPushButton>
#include <QLabel>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QFormLayout>
#include <QTimeEdit>
#include <QSqlError>
#include <QSqlQuery>
#include <QMessageBox>

int customWeekNumber(const QDate& date) {
    QDate startOfYear(date.year(), 1, 1);
    int dayOfWeek = startOfYear.dayOfWeek();
    int days = startOfYear.daysTo(date);
    int week = (days + dayOfWeek - 1)/ 7 + 1;
    return week;
}

QPair<QDate, QDate> ScheduleWidget::getWeekRange(int year, int week)
{
    QDate startDate(year, 1, 1);    //从一月一日计算
    int daysToSubstract = startDate.dayOfWeek() - Qt::Monday;  //星期的计算

    //如果不是周一，回到周一
    if(daysToSubstract > 0) startDate = startDate.addDays(-daysToSubstract);

    //计算一周的开始和结束（以1月1日为基准加过去的周数）
    QDate weekStart = startDate.addDays((week - 1) * 7);
    QDate weekEnd = weekStart.addDays(6);
    return qMakePair(weekStart, weekEnd);
}



ScheduleWidget::ScheduleWidget(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::ScheduleWidget)
{
    ui->setupUi(this);
    setupUI();

    int currentYear = QDate::currentDate().year();
    int currentWeek = customWeekNumber(QDate::currentDate());   //根据日期判断周数

    yearComboBox->setCurrentText(QString::number(currentYear));
    weekComboBox->setCurrentText(QString("第 %1 周").arg(currentWeek));

    loadSchedule();
}

ScheduleWidget::~ScheduleWidget()
{
    delete ui;
}

void ScheduleWidget::loadSchedule()
{
    tableWidget->blockSignals(true);    //防止加载数据触发ItemChanged信号
    tableWidget->clearContents();       //清空表

    int year = yearComboBox->currentData().toInt();
    int week = weekComboBox->currentData().toInt();

    QPair<QDate, QDate> weekRange = getWeekRange(year, week);   //根据选择的年和周进行更新
    QDate startDate = weekRange.first;
    QDate endDate = weekRange.second;
    dateRangeLabel->setText("   " + startDate.toString("yyyy-MM-dd") + " 到 " + endDate.toString("yyyy-MM-dd"));

    QVector<QVector<QString>> courses(7, QVector<QString>(times.count(), ""));  //7天共6时段待添加课程

    QSqlQuery query;
    query.prepare("SELECT date, time, course_name FROM schedule WHERE date BETWEEN ? AND ?");
    query.addBindValue(startDate.toString("yyyy-MM-dd"));
    query.addBindValue(endDate.toString("yyyy-MM-dd"));

    if(query.exec()) {
        while(query.next()) {
            QDate date = QDate::fromString(query.value(0).toString(), "yyyy-MM-dd");    //获取日期并转换为QDate
            QString time = query.value(1).toString();
            int dayIndex = startDate.daysTo(date);      //日期索引：距离周一的天数
            int timeIndex = times.indexOf(time);        //时段索引：距离上午1的时段间隔
            if(dayIndex >= 0 && dayIndex < 7 && timeIndex != -1) {
                courses[dayIndex][timeIndex] = query.value(2).toString();
            }
        }
    }

    //填充
    for(int day = 0; day < 7; ++day) {
        for(int time = 0; time < times.count(); ++time) {
            QTableWidgetItem* item = new QTableWidgetItem(courses[day][time]);
            item->setTextAlignment(Qt::AlignCenter);
            tableWidget->setItem(day, time, item);
        }
    }

    tableWidget->blockSignals(false);
}

void ScheduleWidget::addCourse()
{
    //选择单元格
    int dayIndex = tableWidget->currentRow();
    int timeIndex = tableWidget->currentColumn();

    //判断选择的课时是否有效
    if(dayIndex == -1 || timeIndex == -1) {
        QMessageBox::warning(this, "错误", "请先选择一个时间段！");
        return;
    }

    if(!tableWidget->item(dayIndex, timeIndex)->text().isEmpty()) {
        QMessageBox::warning(this, "错误", "该课时已有课程！");
        return;
    }

    QDialog dialog(this);   //创建自定义对话框
    dialog.setWindowTitle("添加课程");
    QFormLayout layout(&dialog);
    QComboBox nameCombo;    //学生姓名下拉框
    QSqlQuery nameQuery("SELECT name FROM studentInfo");
    while(nameQuery.next())
        nameCombo.addItem(nameQuery.value(0).toString());

    //将对应时段转换为固定课程时间
    QMap<int, QTime> timePresets = {
        {0, QTime(8, 0)}, {1, QTime(10, 0)}, {2, QTime(14, 30)},
        {3, QTime(16, 40)}, {4, QTime(19, 0)}, {5, QTime(21, 0)}
    };

    QTimeEdit timeEdit;    //时间选择控件
    timeEdit.setDisplayFormat("HH:mm");     //设置展示样式
    timeEdit.setTime(timePresets.value(timeIndex));     //设置列对应默认时间
    layout.addRow("学生姓名：", &nameCombo);
    layout.addRow("课程时间：", &timeEdit);
    QDialogButtonBox buttons(QDialogButtonBox::Ok | QDialogButtonBox::Cancel);
    buttons.button(QDialogButtonBox::Ok)->setText("确认");
    buttons.button(QDialogButtonBox::Cancel)->setText("取消");

    layout.addRow(&buttons);    //点击按钮触发事件
    connect(&buttons, &QDialogButtonBox::accepted, &dialog, &QDialog::accept);
    connect(&buttons, &QDialogButtonBox::rejected, &dialog, &QDialog::reject);
    if(dialog.exec() != QDialog::Accepted)  return;

    //生成组合字符串
    QString courseName = QString("%1, %2").arg(nameCombo.currentText()).arg(timeEdit.time().toString("HH:mm"));

    //获取日期信息
    int year = yearComboBox->currentData().toInt();
    int week = weekComboBox->currentData().toInt();
    QPair<QDate, QDate> weekRange = getWeekRange(year, week);
    QDate currentDate = weekRange.first.addDays(dayIndex);
    QString timeSlot = times[timeIndex];    //原始时间段标识（如：“上午1”）

    //数据库操作
    QSqlQuery query;
    query.prepare("INSERT INTO schedule (date, time, course_name) VALUES (?, ?, ?)");
    query.addBindValue(currentDate.toString("yyyy-MM-dd"));
    query.addBindValue(timeSlot);   //存储原始时间段标识
    query.addBindValue(courseName);     //存储“姓名，HH:mm”格式
    if(!query.exec())
        QMessageBox::critical(this, "错误", "添加失败：" + query.lastError().text());
    else
        loadSchedule();

}

void ScheduleWidget::handleItemChanged(QTableWidgetItem* item)
{
    //获取需改变的单元格的行和列
    int day = item->row();
    int timeSlot = item->column();

    //获取新课程
    QString newCourse = item->text().trimmed();

    //获取当前修改课程的时间范围
    int year = yearComboBox->currentData().toInt();
    int week = weekComboBox->currentData().toInt();
    QPair<QDate, QDate> weekRange = getWeekRange(year, week);
    QDate date = weekRange.first.addDays(day);
    QString time = times[timeSlot];

    QSqlQuery query;
    if(newCourse.isEmpty()) {
        //删除课程
        query.prepare("DELETE FROM schedule WHERE date = ? AND time = ?");
        query.addBindValue(date.toString("yyyy-MM-dd"));
        query.addBindValue(time);
    }
    else {
       //更新课程
        query.prepare("INSERT OR REPLACE INTO schedule (date, time, course_name) VALUES (?, ?, ?)");
        query.addBindValue(date.toString("yyyy-MM-dd"));
        query.addBindValue(time);
        query.addBindValue(newCourse);
    }

    if(!query.exec()) {
        QMessageBox::warning(this, "错误", "操作失败：" + query.lastError().text());
        loadSchedule();     //恢复数据
    }
}

void ScheduleWidget::deleteCourse()
{
    //创建确认操作对话框
    QMessageBox confirmBox(this);
    confirmBox.setWindowTitle("确认删除");
    confirmBox.setText("确定要删除该记录吗？");

    //设置按钮为中文
    QPushButton* yesButton = confirmBox.addButton("确定", QMessageBox::YesRole);
    QPushButton* noButton = confirmBox.addButton("取消", QMessageBox::NoRole);

    //设置默认按钮
    confirmBox.setDefaultButton(noButton);

    //显示对话框并等待用户选择
    confirmBox.exec();

    if(confirmBox.clickedButton() == yesButton) {

        //获取行和列的索引
        int dayIndex = tableWidget->currentRow();
        int timeIndex = tableWidget->currentColumn();

        if(dayIndex == -1 || timeIndex == -1) {
            QMessageBox::warning(this, "错误", "请先选择一个时间段！");
            return;
        }

        QTableWidgetItem* item = tableWidget->item(dayIndex, timeIndex);
        if(!item || item->text().isEmpty()) {
            QMessageBox::warning(this, "错误", "该时段无课程！");
            return;
        }

        int year = yearComboBox->currentData().toInt();
        int week = weekComboBox->currentData().toInt();
        QPair<QDate, QDate> weekRange = getWeekRange(year, week);
        QDate currentDate = weekRange.first.addDays(dayIndex);
        QString time = times[timeIndex];

        QSqlQuery query;
        query.prepare("DELETE FROM schedule WHERE date = ? AND time = ?");
        query.addBindValue(currentDate.toString("yyyy-MM-dd"));
        query.addBindValue(time);

        if(!query.exec()) {
            QMessageBox::warning(this, "错误", "删除失败" + query.lastError().text());
            return;
        }
        else {
            loadSchedule();
        }
    }


}

void ScheduleWidget::showPreviousWeek()
{
    int currentWeek = weekComboBox->currentIndex();
    int currentYear = yearComboBox->currentIndex();

    if(currentWeek > 0) {
        weekComboBox->setCurrentIndex(currentWeek - 1);
    }
    else {
        //现在是今年的第一周
        if(yearComboBox->currentIndex() > 0) {
            yearComboBox->setCurrentIndex(currentYear - 1);
            weekComboBox->setCurrentIndex(51);
        }
    }
}

void ScheduleWidget::showNextWeek()
{
    int currentWeek = weekComboBox->currentIndex();
    int currentYear = yearComboBox->currentIndex();

    if(currentWeek < 51) {
        weekComboBox->setCurrentIndex(currentWeek + 1);
    }
    else {
        //现在是今年的最后一周
        if(yearComboBox->currentIndex() < yearComboBox->count() - 1) {
            yearComboBox->setCurrentIndex(currentYear + 1);;
            weekComboBox->setCurrentIndex(0);
        }
    }
}

void ScheduleWidget::setupUI()
{
/*
    初始化用户界面，包括年份和周数选择框、课程表显示区域、添加、删除、导航等按钮，通过信号槽机制
    将用户操作与对应的处理函数进行连接。
*/
    QVBoxLayout* mainLayout = new QVBoxLayout(this);
    QHBoxLayout* dateLayout = new QHBoxLayout();
    yearComboBox = new QComboBox(this);
    weekComboBox = new QComboBox(this);

    yearComboBox->setFixedWidth(150);
    weekComboBox->setFixedWidth(150);

    int currentYear = QDate::currentDate().year();
    for(int year = 2026; year <= currentYear + 5; ++year) {     //添加更多年份
        yearComboBox->addItem(QString::number(year), year);
    }

    for(int week = 1; week <= 52; ++week) {
        weekComboBox->addItem(QString("第 %1 周").arg(week), week);
    }

    dateRangeLabel = new QLabel(this);  //起始时间

    //添加周导航按钮
    QPushButton* prevWeekButton = new QPushButton("上一周", this);
    QPushButton* nextWeekButton = new QPushButton("下一周", this);

    prevWeekButton->setFixedWidth(200);
    nextWeekButton->setFixedWidth(200);

    dateLayout->addWidget(new QLabel("年份：", this));
    dateLayout->addWidget(yearComboBox);
    dateLayout->addWidget(new QLabel("周数", this));
    dateLayout->addWidget(weekComboBox);
    dateLayout->addWidget(dateRangeLabel);
    dateLayout->addStretch();



    tableWidget = new QTableWidget(this);
    tableWidget->setAlternatingRowColors(true);     //交替颜色
    tableWidget->setSelectionMode(QAbstractItemView::SingleSelection);      //选择一格
    setupTable();

    addButton = new QPushButton("添加课程", this);
    deleteButton = new QPushButton("删除课程", this);
    addButton->setFixedWidth(200);
    deleteButton->setFixedWidth(200);

    //各种控件的作用
    connect(yearComboBox, QOverload<int>::of(&QComboBox::currentIndexChanged), this, &ScheduleWidget::loadSchedule);    //年变化引起索引变化
    connect(weekComboBox, QOverload<int>::of(&QComboBox::currentIndexChanged), this, &ScheduleWidget::loadSchedule);    //周变化引起索引变化
    connect(prevWeekButton, &QPushButton::clicked, this, &ScheduleWidget::showPreviousWeek);
    connect(nextWeekButton, &QPushButton::clicked, this, &ScheduleWidget::showNextWeek);
    connect(addButton, &QPushButton::clicked, this, &ScheduleWidget::addCourse);
    connect(deleteButton, &QPushButton::clicked, this, &ScheduleWidget::deleteCourse);
    connect(tableWidget, &QTableWidget::itemChanged, this, &ScheduleWidget::handleItemChanged);

    QHBoxLayout* buttonLayout = new QHBoxLayout();

    buttonLayout->addStretch();
    buttonLayout->addWidget(prevWeekButton);
    buttonLayout->addWidget(nextWeekButton);
    buttonLayout->addWidget(addButton);
    buttonLayout->addWidget(deleteButton);
    buttonLayout->addStretch();

    mainLayout->addLayout(dateLayout);
    mainLayout->addWidget(tableWidget);
    mainLayout->addLayout(buttonLayout);
}

void ScheduleWidget::setupTable()
{
    QStringList days = {"星期一", "星期二", "星期三", "星期四", "星期五", "星期六", "星期日"};
    times = {"上午1", "上午2", "下午1", "下午2", "晚上1", "晚上2"};

    //列为时段，行为星期。
    tableWidget->setRowCount(days.count());
    tableWidget->setColumnCount(times.count());

    //获取年和周
    int year = yearComboBox->currentData().toInt();
    int week = weekComboBox->currentData().toInt();

    //得到一周的日期范围
    QPair<QDate, QDate> weekRange = getWeekRange(year, week);

    QDate startDate = weekRange.first;
    QStringList verticalHeaders;

    //给星期配上具体时间
    for(int i = 0; i < days.count(); ++i) {
        QDate currentDate = startDate.addDays(i);
        verticalHeaders.append(QString("%1\n%2").arg(days[i]).arg(currentDate.toString("MM/dd")));
    }

    //设计表头
    tableWidget->setVerticalHeaderLabels(verticalHeaders);
    tableWidget->setHorizontalHeaderLabels(times);
    tableWidget->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    tableWidget->verticalHeader()->setSectionResizeMode(QHeaderView::Stretch);

    //双击或F2编辑
    tableWidget->setEditTriggers(QAbstractItemView::DoubleClicked | QAbstractItemView::EditKeyPressed);
}

