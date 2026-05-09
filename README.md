# 学生管理系统
基于 Qt6 C++ 开发的桌面端学生信息管理系统，采用单例设计模式，使用 SQLite 数据库存储数据，支持对学生信息进行基本的CURD、照片管理、表格编辑。

## 1.学员信息模块

显示学员信息，并提供修改、查询等CURD功能。

- 主要功能：

- ui设计：使用图形化界面进行编辑
    
    * [项目截图1](./ico/example1.png)

## 2.课程安排模块

显示学年所在日期、学年课程安排并提供学生课程表查询服务。

- 主要功能：

    * 显示功能：按周显示课程表，支持年份和周数的选择。
    ```
    void ScheduleWidget::loadSchedule();
    ```
    * 添加课程：在选定的时间段内添加课程。
    ```
    void ScheduleWidget::addCourse();
    ```
    * 编辑课程：修改已有课程的名称。
    ```
    void ScheduleWidget::handleItemChanged();
    ```
    * 删除课程：删除选定的课程。
    ```
    void ScheduleWidget::deleteCourse();
    ```
    * 周导航：支持上一周和下一周的切换。
    ```
    void ScheduleWidget::showPreviousWeek();
    void ScheduleWidget::showNextWeek();
    ```
    
- ui设计：使用纯代码的方式设计用户界面
```
tableWidget->setVerticalHeaderLabels(verticalHeaders);
tableWidget->setHorizontalHeaderLabels(times);
yearComboBox->setCurrentText(QString::number(currentYear));
weekComboBox->setCurrentText(QString("第 %1 周").arg(currentWeek));
QLabel* dateRangeLabel;
QPushButton* addButton;
QPushButton* deleteButton;
QPushButton* prevWeekButton;
QPushButton* nextWeekButton;
```

- 存储结构：键值对
```
QMap<QPair<int, int>, QVector<QVector<String>>> scheduleData;
QStringList times;
```

## 3.财务模块
对数据库中的财务数据进行CURD，再用图表将其完整显示。

- 主要功能：

    * 显示财务记录：以表格形式展示学生的缴费记录。
    ```
    void financialWidget::loadFinancialRecords();
    ```
    * 筛选功能：支持按学生排名、日期范围筛选记录。
    * 饼图：显示支付类型的分析。
    ```
    void financialWidget::updatePieChart();
    ```
    * 折线图：显示每日缴费金额趋势。
    ```
    void finacialWidget::updateChart();
    ```
    * 其他：添加、修改、删除财务记录。
    ```
    void finanialWidget::addRecord();
    void financialWidget::editRecord();
    void financialWidget::deleteRecord();
    ```
    
- ui设计：
```
mainLayout->addLayout(topLayout);
mainLayout->addLayout(middleLayout, 60);
mainLayout->addWidget(chartView, 40);
topLayout->addWidget(studentComboBox);
topLayout->addWidget(startDateEdit);
topLayout->addWidget(endDateEdit);
topLayout->addWidget(addButton);
topLayout->addWidget(deleteButton);
topLayout->addWidget(editButton);
middleLayout->addWidget(tableWidget);
middleLayout->addWidget(pieChartView);
```

## 4.荣誉墙设置
实现一个荣誉墙的功能，可在界面上展示图片，并支持添加、修改、删除图片。

- 主要功能：
    * 展示、添加、修改、删除图片。
    ```
    void HonorWallWidget::addImage();
    void HonorWallWidget::modifyImage();
    void HonorWallWidget::deleteImage();
    ```
    
- ui设计：
```
QVBoxLayout* mainLayout = new QVBoxLayout(this);
QHBoxLayout* buttonLayout = new QHBoxLayout;
buttonLayout->addWidget(addButton);
buttonLayout->addWidget(modifyButton);
buttonLayout->addWidget(deleteButton);
scrollArea->setWidget(contentWidget);
contentWidget->setLayout(gridLayout);
mainLayout->addWidget(scrollArea);
```

## 5.配置文件
实现了一个单例模式的Settings类，用于管理应用程序的配置信息。该类使用QSettings读取和写入config.ini
配置文件。提供了获取和设置数据库路径、登录缓存启用状态和最后登录用户等配置选项。

- 配置信息：
    * 【General】: 通用内容（如用户名、密码）
    * 【Database】: 数据库
    * 【Login】: 登录
    
## 6.登录
基于QDialog创建一个登录对话框类，用于实现用户登录过程，并对登录信息进行加密存储和验证。

- ui设计：
```
QLineEdit* usernameLineEdit;
QLineEdit* passwordLineEdit;
QPushButton* loginButton;
QPushButton* cancelButton;
```

## 7.系统设置模块
提供一个设置密码、查看存储路径、版本信息的界面，便于对项目进行管理。

- 主要功能
    * 界面初始化：负责创建系统设置窗口，设定窗口大小，创建各类控件（如输入框、按钮、复选框等），
并使用布局管理器将控件合理排列，同时连接按钮的点击信号到对应的槽函数。
    * 设置加载：从Settings单例对象获取数据库路径和登录信息缓存状态，显示在对应控件上，让用户能看到系统设置。
    ```
    void SystemSettingWidget::loadSettings();
    ```
    * 设置保存：将用户在界面上设置的数据库路径和缓存状态保存，处理密码更新，对数据库路径修改给出重启生效提示。
    ```
    void SystemSettingWidget::browseDatabasePath();
    void SystemSettingWidget::updatePassword();
    ```

---
[登录到Github](https://github.com/Hansi60693093/StudentManagerSystem)
