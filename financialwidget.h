#ifndef FINANCIALWIDGET_H
#define FINANCIALWIDGET_H

#include <QWidget>

class QChartView;
class QComboBox;
class QPushButton;
class QDateEdit;
class QTableWidget;

namespace Ui {
class FinancialWidget;
}

class FinancialWidget : public QWidget
{
    Q_OBJECT

public:
    explicit FinancialWidget(QWidget *parent = nullptr);
    ~FinancialWidget();

private:

    void setupUI();
    void loadFinancialRecords();
    void populateStudentComboBox();     //填充学生下拉菜单
    void addRecord();
    void editRecord();
    void updatePieChart();
    void updateChart();
    void deleteRecord();

    QChartView* pieChartView;
    QTableWidget* tableWidget;
    QComboBox* studentComboBox;
    QPushButton* addButton;
    QPushButton* editButton;
    QPushButton* deleteButton;
    QChartView* chartView;
    QDateEdit* startDateEdit;
    QDateEdit* endDateEdit;

    Ui::FinancialWidget *ui;
};

#endif // FINANCIALWIDGET_H
