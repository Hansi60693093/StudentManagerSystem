#include "financialwidget.h"
#include "ui_financialwidget.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QChartView>
#include <QDate>
#include <QDateEdit>
#include <QLabel>
#include <QComboBox>
#include <QPushButton>
#include <QTableWidget>
#include <QSqlQuery>
#include <QSqlError>
#include <QTableWidgetItem>
#include <QHeaderView>
#include <QDialog>
#include <QFormLayout>
#include <QDialogButtonBox>
#include <QMessageBox>
#include <QLineEdit>
#include <QPieSeries>
#include <QPieSlice>
#include <QLineSeries>
#include <QDateTimeAxis>
#include <QValueAxis>

FinancialWidget::FinancialWidget(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::FinancialWidget)
{
    ui->setupUi(this);
    setupUI();
    populateStudentComboBox();

}

FinancialWidget::~FinancialWidget()
{
    delete ui;
}

void FinancialWidget::setupUI()
{
    QVBoxLayout* mainLayout = new QVBoxLayout(this);
    QHBoxLayout* topLayout = new QHBoxLayout();
    QHBoxLayout* middleLayout = new QHBoxLayout();
    chartView = new QChartView();
    mainLayout->addLayout(topLayout);   //不拉伸
    mainLayout->addLayout(middleLayout, 60);    //占60高度
    mainLayout->addWidget(chartView, 40);   //占40高度

    //上层布局
    topLayout->addWidget(new QLabel("学生姓名", this));
    studentComboBox = new QComboBox(this);
    topLayout->addWidget(studentComboBox);

    topLayout->addWidget(new QLabel("起始日期", this));
    startDateEdit = new QDateEdit(QDate::currentDate().addMonths(-1));
    startDateEdit->setCalendarPopup(true);
    topLayout->addWidget(startDateEdit);

    topLayout->addWidget(new QLabel("结束日期", this));
    endDateEdit = new QDateEdit(QDate::currentDate());
    endDateEdit->setCalendarPopup(true);
    topLayout->addWidget(endDateEdit);

    addButton = new QPushButton("添加");
    deleteButton = new QPushButton("删除");
    editButton = new QPushButton("修改");
    topLayout->addWidget(addButton);
    topLayout->addWidget(deleteButton);
    topLayout->addWidget(editButton);
    topLayout->addStretch();

    //中层布局
    tableWidget = new QTableWidget();
    tableWidget->setFixedWidth(550);
    tableWidget->setEditTriggers(QAbstractItemView::NoEditTriggers);    //不允许编辑表格
    tableWidget->setAlternatingRowColors(true);
    QStringList header = QStringList() << "ID" << "学生姓名" << "缴费日期" << "金额" << "支付类型"
                                       << "备注";     //表头
    tableWidget->setColumnCount(header.count());
    tableWidget->setHorizontalHeaderLabels(header);
    tableWidget->setColumnHidden(0, true);      //隐藏第0列（ID）
    pieChartView = new QChartView();
    middleLayout->addWidget(tableWidget);
    middleLayout->addWidget(pieChartView);
    chartView->setRenderHint(QPainter::Antialiasing);   //抗锯齿
    chartView->setMinimumHeight(200);   //饼状图表最小高度

    //连接
    connect(addButton, &QPushButton::clicked, this, &FinancialWidget::addRecord);
    connect(deleteButton, &QPushButton::clicked, this, &FinancialWidget::deleteRecord);
    connect(editButton, &QPushButton::clicked, this, &FinancialWidget::editRecord);
    connect(studentComboBox, QOverload<int>::of(&QComboBox::currentIndexChanged), this, &FinancialWidget::loadFinancialRecords);
    connect(startDateEdit, &QDateEdit::dateChanged, this, &FinancialWidget::loadFinancialRecords);
    connect(endDateEdit, &QDateEdit::dateChanged, this, &FinancialWidget::loadFinancialRecords);

}

void FinancialWidget::loadFinancialRecords()
{
/*根据用户在studentComboBox中选择的学生以及startDateEdit和endDateEdit中设置的日期范围，
 * 从数据库中加载相应的财务记录，并将这些记录显示在tableWidget表格中，最后更新折线图和饼图。
*/
    tableWidget->setRowCount(0);

    //获取基本信息
    QString studentId = studentComboBox->currentData().toString();
    QDate startDate = startDateEdit->date();
    QDate endDate = endDateEdit->date();

    //查询指定时间段内的（单个/所有）学生缴费记录
    QString queryStr = QString(
        "SELECT fr.id, s.name, fr.payment_date, fr.amount, fr.payment_type, fr.notes "
        "FROM financialRecords fr "
        "JOIN studentInfo s ON fr.student_id = s.id "
        "WHERE fr.payment_date BETWEEN '%1' and '%2' %3"
                           ).arg(startDate.toString("yyyy-MM-dd"), endDate.toString("yyyy-MM-dd"), (studentId != "-1") ? QString("AND fr.student_id = '%1'").arg(studentId) : "");

    QSqlQuery query(queryStr);

    while(query.next()) {

        //空表，插入空行
        int row = tableWidget->rowCount();
        tableWidget->insertRow(row);

        //每行按列依次插入
        for(int col = 0; col < 6; ++col) {
            QTableWidgetItem *item = new QTableWidgetItem(query.value(col).toString());
            item->setTextAlignment(Qt::AlignCenter);
            tableWidget->setItem(row, col, item);
        }
    }

    //水平表头居中对齐
    tableWidget->horizontalHeader()->setDefaultAlignment(Qt::AlignCenter);
    updateChart();      //更新折线图
    updatePieChart();   //更新饼状图
}

void FinancialWidget::populateStudentComboBox()
{
    studentComboBox->clear();
    studentComboBox->addItem("所有学生", QVariant("-1"));   //"-1"表示所有学生

    QSqlQuery query("SELECT id, name FROM studentInfo");
    while(query.next()) {
        QString id = query.value(0).toString();
        QString name = query.value(1).toString();
        studentComboBox->addItem(name, QVariant(id));
    }
}

void FinancialWidget::addRecord()
{
/*
 * 弹出一个对话框，让用户输入新的财务记录信息，然后将这些信息插入到数据库的financialRecords
 * 表中。插入成功则再刷新表格后显示新的财务记录
*/
    QDialog dialog(this);
    dialog.setWindowTitle("添加缴费记录");
    QFormLayout form(&dialog);      //表单布局

    //学生名称下拉菜单
    QComboBox *studentNameComboBox = new QComboBox(&dialog);
    QSqlQuery query("SELECT id, name FROM studentInfo");
    while(query.next()) {
        QString id = query.value(0).toString();
        QString name = query.value(1).toString();
        studentNameComboBox->addItem(name, QVariant(id));   //关联学生ID和名称
    }

    QDateEdit* paymentDateEdit = new QDateEdit(&dialog);
    paymentDateEdit->setDate(QDate::currentDate());
    paymentDateEdit->setCalendarPopup(true);

    //其他信息
    QLineEdit* amountEdit = new QLineEdit(&dialog);
    QLineEdit* feeTypeEdit = new QLineEdit(&dialog);
    QLineEdit* remarkEdit = new QLineEdit(&dialog);

    form.addRow("学生名称：", studentNameComboBox);
    form.addRow("缴费日期：", paymentDateEdit);
    form.addRow("金额：", amountEdit);
    form.addRow("支付类型：", feeTypeEdit);
    form.addRow("备注：", remarkEdit);

    QDialogButtonBox buttonBox(QDialogButtonBox::Ok | QDialogButtonBox::Cancel, Qt::Horizontal, &dialog);
    buttonBox.button(QDialogButtonBox::Ok)->setText("确认");
    buttonBox.button(QDialogButtonBox::Cancel)->setText("取消");

    form.addRow(&buttonBox);
    connect(&buttonBox, &QDialogButtonBox::accepted, &dialog, &QDialog::accept);
    connect(&buttonBox, &QDialogButtonBox::rejected, &dialog, &QDialog::reject);

    if(dialog.exec() == QDialog::Accepted) {
        bool judge;     //判断金额的数据类型
        QString studentId = studentNameComboBox->currentData().toString();
        QString paymentDate = paymentDateEdit->date().toString("yyyy-MM-dd");
        double amount = amountEdit->text().toDouble(&judge);
        if(!judge) {
            QMessageBox::warning(this, "错误", "金额应为数字。");
            return;
        }
        QString feeType = feeTypeEdit->text();
        QString remark = remarkEdit->text();

        //进行查询
        QSqlQuery query;
        query.prepare("INSERT INTO financialRecords (student_id, payment_date, amount, payment_type, notes)"
                      "VALUES (:student_id, :payment_date, :amount, :payment_type, :notes)");
        query.bindValue(":student_id", studentId);
        query.bindValue(":payment_date", paymentDate);
        query.bindValue(":amount", amount);
        query.bindValue(":payment_type", feeType);
        query.bindValue(":notes", remark);

        if(query.exec()) {
            // QDebug() << "记录加载成功！";
            QMessageBox::information(this, "提示", "添加成功!");
            loadFinancialRecords();     //刷新表格
        }
        else
            // QDebug() << "添加记录失败！" + query.lastError().text();
            QMessageBox::warning(this, "警告", "添加失败" + query.lastError().text());
    }
}

void FinancialWidget::editRecord()
{
/*
 * 允许用户修改financialRecords表中的财务记录。通过弹出的对话框，显示当前记录的信息。
 * 用户可对这些信息进行修改，修改完成后将新的信息更新到数据库中，并刷新表格以显示最新的数值
 */
    int currentRow = tableWidget->currentRow();
    if(currentRow < 0) {
        QMessageBox::warning(this, "错误", "请选择要修改的记录！");
        return;
    }
    //获取当前行的数据
    QString id = tableWidget->item(currentRow, 0)->text();      //ID是字符串类型
    QString studentName = tableWidget->item(currentRow, 1)->text();     //学生名称
    QString paymentDate = tableWidget->item(currentRow, 2)->text();
    QString amount = tableWidget->item(currentRow, 3)->text();
    QString feeType = tableWidget->item(currentRow, 4)->text();
    QString remark = tableWidget->item(currentRow, 5)->text();

    //创建对话框
    QDialog dialog(this);
    dialog.setWindowTitle("修改缴费记录");
    QFormLayout form(&dialog);      //以表单形式呈现对话框中内容

    //学生名称下拉菜单
    QComboBox* studentNameComboBox = new QComboBox(&dialog);
    QSqlQuery query("SELECT id, name FROM studentInfo");
    while(query.next()) {
        QString id = query.value(0).toString();
        QString name = query.value(1).toString();
        studentNameComboBox->addItem(name, QVariant(id));
    }
    studentNameComboBox->setCurrentText(studentName);       //设置当前学生名称
    QLineEdit* paymentDateEdit = new QLineEdit(paymentDate, &dialog);
    QLineEdit* amountEdit = new QLineEdit(amount, &dialog);
    QLineEdit* feeTypeEdit = new QLineEdit(feeType, &dialog);
    QLineEdit* remarkEdit = new QLineEdit(remark, &dialog);

    form.addRow("学生名称", studentNameComboBox);
    form.addRow("缴费日期：", paymentDateEdit);
    form.addRow("金额：", amountEdit);
    form.addRow("支付类型：", feeTypeEdit);
    form.addRow("备注", remarkEdit);

    QDialogButtonBox buttonBox(QDialogButtonBox::Ok | QDialogButtonBox::Cancel, Qt::Horizontal, &dialog);
    buttonBox.button(QDialogButtonBox::Ok)->setText("确认");
    buttonBox.button(QDialogButtonBox::Cancel)->setText("取消");

    form.addRow(&buttonBox);
    connect(&buttonBox, &QDialogButtonBox::accepted, &dialog, &QDialog::accept);
    connect(&buttonBox, &QDialogButtonBox::rejected, &dialog, &QDialog::reject);

    if(dialog.exec() == QDialog::Accepted) {
        QString studentId = studentNameComboBox->currentData().toString();
        QString paymentDate = paymentDateEdit->text();
        double amount = amountEdit->text().toDouble();
        QString feeType = feeTypeEdit->text();
        QString remark = remarkEdit->text();

        //准备SQL查询
        QSqlQuery query;
        query.prepare("UPDATE financialRecords SET student_id = :student_id, payment_date = :payment_date, amount = :amount, "
                      "payment_type = :payment_type, notes = :notes WHERE id = :id");
        query.bindValue(":student_id", studentId);
        query.bindValue(":payment_date", paymentDate);
        query.bindValue(":amount", amount);
        query.bindValue(":payment_type", feeType);
        query.bindValue(":notes", remark);
        query.bindValue(":id", id);

        //执行SQL查询
        if(query.exec()) {
            QMessageBox::information(this, "提示", "数据修改成功！");
            loadFinancialRecords();     //刷新表格
        }
        else
            QMessageBox::warning(this, "警告", "数据修改失败：" + query.lastError().text());
    }
}

void FinancialWidget::updatePieChart()
{
/*
 * 根据用户选择的学生和日期范围，从数据库中查询不同支付类型的缴费金额总和，并将这些数据以饼图的形式展示在界面上。
 */
    QString studentId = studentComboBox->currentData().toString();
    QDate startDate = startDateEdit->date();
    QDate endDate = endDateEdit->date();

    //将相同支付方式的缴费金额进行累加并展示
    QString queryStr = QString (
        "SELECT payment_type, SUM(amount) "
        "FROM financialRecords "
        "WHERE payment_date BETWEEN '%1' AND '%2' %3 "
        "GROUP BY payment_type").arg(startDate.toString("yyyy-MM-dd"))
                            .arg(endDate.toString("yyyy-MM-dd"))
                           .arg(studentId != "-1" ? QString("AND student_id = '%1'").arg(studentId) : "");

    QSqlQuery query(queryStr);

    //创建饼状图数据
    QPieSeries* series = new QPieSeries();
    // qreal totalAmount = 0;      //总额

    while(query.next()) {
        QString type = query.value(0).toString();
        qreal value = query.value(1).toDouble();
        // totalAmount += value;

        if(value > 0) {
            QString legendLabel = QString("%1<br>%2元").arg(type).arg(value);
            QPieSlice* slice = new QPieSlice(legendLabel, value);
            slice->setLabelVisible(false);      //无法在饼图中看到标签
            series->append(slice);  //将切片加入饼图中
        }
    }

    //创建饼状图
    QChart* chart = new QChart();
    chart->addSeries(series);
    chart->setTitle("支付类型分布");

    //图例设置
    chart->legend()->setVisible(true);  //图例是否可见
    chart->legend()->setAlignment(Qt::AlignBottom);     //图例沉底
    chart->legend()->setBackgroundVisible(true);
    chart->legend()->setBrush(Qt::white);
    chart->legend()->setLabelBrush(Qt::black);
    chart->legend()->setContentsMargins(10, 10, 10, 10);    //留出一定空间

    //饼状图尺寸
    series->setPieSize(0.75);

    if(pieChartView->chart()) {     //取消之前的关联
        delete pieChartView->chart();
    }
    pieChartView->setChart(chart);      //重新关联

    //强制重绘
    pieChartView->repaint();

}

void FinancialWidget::updateChart()
{
/*
 * 根据用户选择的学生和日期范围，从数据库中查询每日的缴费金额总和，并将这些数据以折线图的形式展示在界面上。
 */
    QDate startDate = startDateEdit->date();
    QDate endDate = endDateEdit->date();
    if(startDate > endDate) {   //避免错误
        std::swap(startDate, endDate);
        startDateEdit->setDate(startDate);
        endDateEdit->setDate(endDate);
    }

    QString studentId = studentComboBox->currentData().toString();
    QString queryStr = QString(
        "SELECT DATE(payment_date) AS day, SUM(amount) AS total "
        "FROM financialRecords "
        "WHERE payment_date BETWEEN :startDate AND :endDate "
        "%1 GROUP BY day ORDER BY day"
        ).arg(studentId != "-1" ? "AND student_id = :studentId" : "");

    QSqlQuery query;
    query.prepare(queryStr);

    query.bindValue(":startDate", startDate.toString("yyyy-MM-dd"));
    query.bindValue(":endDate", endDate.toString("yyyy-MM-dd"));

    if(studentId != "-1")
        query.bindValue(":studentId", studentId);
    if(!query.exec()) {
        QMessageBox::warning(this, "错误", "SQL错误" + query.lastError().text());
        return;
    }

    //处理查询数据
    QMap<QDate, qreal> dayData;
    qreal maxAmount = 0;
    while(query.next()) {
        QDate day = QDate::fromString(query.value(0).toString(), "yyyy-MM-dd");
        if(!day.isValid())      //日期无效
            continue;
        qreal amount = query.value(1).toDouble();
        dayData[day] = amount;
        if(amount > maxAmount)      //更新金额最大值
            maxAmount = amount;
    }

    //创建折线图数据
    QLineSeries* series = new QLineSeries();
    series->setName("本周期时段已交付金额");
    QPen pen(Qt::blue);
    series->setPen(pen);    //折线形态
    QDate currentDate = startDate;
    while(currentDate <= endDate) {
        qreal value = dayData.value(currentDate, 0.0);      //若该天无进账，显示0.0元
        series->append(currentDate.startOfDay().toMSecsSinceEpoch(), value);    //x为时间，y为金额
        currentDate = currentDate.addDays(1);       //绘制下一天
    }

    //配置坐标轴
    QChart* chart = new QChart();
    chart->addSeries(series);
    QDateTimeAxis* axisX = new QDateTimeAxis();
    axisX->setFormat("yyyy-MM-dd");
    axisX->setTitleText("日期");  //x轴的标签
    axisX->setRange(startDate.startOfDay(), endDate.startOfDay());  //设置时期范围
    chart->addAxis(axisX, Qt::AlignBottom);     //沉底放置
    series->attachAxis(axisX);

    QValueAxis* axisY = new QValueAxis();
    axisY->setTitleText("金额（元）");   //y轴的标签
    axisY->setLabelFormat("%.0f");      //保留整数金额
    axisY->setTickInterval(100);     //以100元为一格
    axisY->setRange(0, std::ceil(maxAmount / 10) * 10 + 100);    //上扩100元
    chart->addAxis(axisY, Qt::AlignLeft);
    series->attachAxis(axisY);

    //应用折线图
    if(chartView->chart())
        delete chartView->chart();
    chartView->setChart(chart);

    chartView->setChart(chart);
    chartView->setRenderHint(QPainter::Antialiasing);   //抗锯齿
    chart->legend()->setVisible(false);


}

void FinancialWidget::deleteRecord()
{
/*
 * 允许用户删除financialRecords的财务记录：弹出对话框询问是否执行删除，删除完成后刷新表格以显示最新数据。
 */
    int currentRow = tableWidget->currentRow();
    if(currentRow < 0) {
        QMessageBox::warning(this, "警告", "请选择要删除的记录！");
        return;
    }

    //获取ID列的信息
    int id = tableWidget->item(currentRow, 0)->text().toInt();

    //确认删除操作
    QMessageBox confirmBox(this);
    confirmBox.setWindowTitle("确认删除");
    confirmBox.setText("确认要删除这条记录吗？");

    //设置按钮
    QPushButton* yesButton = confirmBox.addButton("确认", QMessageBox::YesRole);
    QPushButton* noButton = confirmBox.addButton("取消", QMessageBox::NoRole);

    //设置默认按钮
    confirmBox.setDefaultButton(noButton);

    //等待用户选择
    confirmBox.exec();

    if(confirmBox.clickedButton() == yesButton) {
        //用户点击了“确定”
        QSqlQuery query;
        query.prepare("DELETE FROM financialRecords WHERE id = :id");
        query.bindValue(":id", id);

        if(query.exec()) {
            QMessageBox::information(this, "提示", "该条记录已被删除。");
            loadFinancialRecords();     //刷新表格
        }
        else {
            QMessageBox::warning(this, "警告", "记录删除失败。");
        }
    }
}
