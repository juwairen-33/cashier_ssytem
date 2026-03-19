/**
 * @file MainWindow.cpp
 * @brief 主窗口实现文件
 * @author Cashier System
 * @date 2026-03-19
 * 
 * 说明：实现主窗口的所有交互逻辑
 */

#include "MainWindow.h"
#include "CustomerWidget.h"
#include "ProductWidget.h"
#include "OrderWidget.h"
#include "viewmodels/CashierViewModel.h"
#include <QDebug>
#include <QMessageBox>
#include <QApplication>

/**
 * @brief 构造函数
 */
MainWindow::MainWindow(QWidget* parent)
    : QMainWindow(parent)
    , m_mainSplitter(nullptr)
    , m_navWidget(nullptr)
    , m_navLayout(nullptr)
    , m_customerNavBtn(nullptr)
    , m_productNavBtn(nullptr)
    , m_orderNavBtn(nullptr)
    , m_contentStack(nullptr)
    , m_customerWidget(nullptr)
    , m_productWidget(nullptr)
    , m_orderWidget(nullptr)
    , m_logoutAction(nullptr)
    , m_exitAction(nullptr)
    , m_aboutAction(nullptr)
    , m_aboutQtAction(nullptr)
    , m_statusLabel(nullptr)
    , m_userLabel(nullptr)
    , m_dbLabel(nullptr)
    , m_viewModel(nullptr)
{
    m_viewModel = CashierViewModel::instance();
    
    setupUI();
    setupMenuBar();
    setupToolBar();
    setupStatusBar();
    setupConnections();
    setStyles();
    
    // 设置窗口属性
    setWindowTitle("收银管理系统");
    setMinimumSize(1200, 800);
    resize(1400, 900);
}

/**
 * @brief 析构函数
 */
MainWindow::~MainWindow() {
}

/**
 * @brief 初始化界面
 */
void MainWindow::setupUI() {
    // 创建中央部件
    QWidget* centralWidget = new QWidget(this);
    QHBoxLayout* mainLayout = new QHBoxLayout(centralWidget);
    mainLayout->setSpacing(0);
    mainLayout->setContentsMargins(0, 0, 0, 0);
    
    // 创建分割器
    m_mainSplitter = new QSplitter(Qt::Horizontal, this);
    m_mainSplitter->setHandleWidth(1);
    m_mainSplitter->setChildrenCollapsible(false);
    
    // 创建左侧导航栏
    m_navWidget = new QWidget(this);
    m_navWidget->setFixedWidth(200);
    m_navWidget->setObjectName("navWidget");
    
    m_navLayout = new QVBoxLayout(m_navWidget);
    m_navLayout->setSpacing(5);
    m_navLayout->setContentsMargins(10, 20, 10, 20);
    
    // 导航标题
    QLabel* navTitle = new QLabel("功能导航", m_navWidget);
    navTitle->setObjectName("navTitle");
    navTitle->setAlignment(Qt::AlignCenter);
    m_navLayout->addWidget(navTitle);
    
    m_navLayout->addSpacing(20);
    
    // 导航按钮
    m_orderNavBtn = new QPushButton("订单管理", m_navWidget);
    m_orderNavBtn->setObjectName("navBtn");
    m_orderNavBtn->setCheckable(true);
    m_orderNavBtn->setChecked(true);
    m_orderNavBtn->setFixedHeight(45);
    m_navLayout->addWidget(m_orderNavBtn);
    
    m_customerNavBtn = new QPushButton("客户管理", m_navWidget);
    m_customerNavBtn->setObjectName("navBtn");
    m_customerNavBtn->setCheckable(true);
    m_customerNavBtn->setFixedHeight(45);
    m_navLayout->addWidget(m_customerNavBtn);
    
    m_productNavBtn = new QPushButton("商品管理", m_navWidget);
    m_productNavBtn->setObjectName("navBtn");
    m_productNavBtn->setCheckable(true);
    m_productNavBtn->setFixedHeight(45);
    m_navLayout->addWidget(m_productNavBtn);
    
    m_navLayout->addStretch();
    
    // 创建右侧内容区
    m_contentStack = new QStackedWidget(this);
    
    // 创建订单管理页面（主要内容）
    m_orderWidget = new OrderWidget(this);
    m_contentStack->addWidget(m_orderWidget);
    
    // 创建客户管理页面
    m_customerWidget = new CustomerWidget(this);
    m_contentStack->addWidget(m_customerWidget);
    
    // 创建商品管理页面
    m_productWidget = new ProductWidget(this);
    m_contentStack->addWidget(m_productWidget);
    
    // 默认显示订单管理
    m_contentStack->setCurrentIndex(0);
    
    // 添加到分割器
    m_mainSplitter->addWidget(m_navWidget);
    m_mainSplitter->addWidget(m_contentStack);
    
    // 设置分割器比例
    m_mainSplitter->setStretchFactor(0, 0);  // 导航栏不拉伸
    m_mainSplitter->setStretchFactor(1, 1);  // 内容区拉伸
    
    mainLayout->addWidget(m_mainSplitter);
    setCentralWidget(centralWidget);
}

/**
 * @brief 初始化菜单栏
 */
void MainWindow::setupMenuBar() {
    // 文件菜单
    QMenu* fileMenu = menuBar()->addMenu("文件(&F)");
    
    m_logoutAction = new QAction("注销(&L)", this);
    m_logoutAction->setShortcut(QKeySequence::Quit);
    fileMenu->addAction(m_logoutAction);
    
    fileMenu->addSeparator();
    
    m_exitAction = new QAction("退出(&X)", this);
    m_exitAction->setShortcut(QKeySequence(Qt::CTRL | Qt::Key_Q));
    fileMenu->addAction(m_exitAction);
    
    // 帮助菜单
    QMenu* helpMenu = menuBar()->addMenu("帮助(&H)");
    
    m_aboutAction = new QAction("关于(&A)", this);
    helpMenu->addAction(m_aboutAction);
    
    m_aboutQtAction = new QAction("关于Qt(&Q)", this);
    helpMenu->addAction(m_aboutQtAction);
}

/**
 * @brief 初始化工具栏
 */
void MainWindow::setupToolBar() {
    QToolBar* toolbar = addToolBar("主工具栏");
    toolbar->setMovable(false);
    toolbar->setIconSize(QSize(24, 24));
    
    // 添加登出按钮
    toolbar->addAction(m_logoutAction);
    
    // 添加分隔符
    toolbar->addSeparator();
    
    // 添加用户信息标签
    QWidget* spacer = new QWidget(this);
    spacer->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Preferred);
    toolbar->addWidget(spacer);
    
    QLabel* welcomeLabel = new QLabel(this);
    welcomeLabel->setText(QString("欢迎，%1").arg(m_viewModel->currentAdminName()));
    toolbar->addWidget(welcomeLabel);
}

/**
 * @brief 初始化状态栏
 */
void MainWindow::setupStatusBar() {
    QStatusBar* status = statusBar();
    
    // 状态标签
    m_statusLabel = new QLabel("就绪", this);
    status->addWidget(m_statusLabel, 1);
    
    // 数据库状态标签
    m_dbLabel = new QLabel("数据库: 已连接", this);
    status->addPermanentWidget(m_dbLabel);
    
    // 用户标签
    m_userLabel = new QLabel(QString("当前用户: %1").arg(m_viewModel->currentAdminName()), this);
    status->addPermanentWidget(m_userLabel);
}

/**
 * @brief 初始化信号连接
 */
void MainWindow::setupConnections() {
    // 菜单动作
    connect(m_logoutAction, &QAction::triggered, this, &MainWindow::onLogoutTriggered);
    connect(m_exitAction, &QAction::triggered, this, &QMainWindow::close);
    connect(m_aboutAction, &QAction::triggered, this, &MainWindow::onAboutTriggered);
    connect(m_aboutQtAction, &QAction::triggered, qApp, &QApplication::aboutQt);
    
    // 导航按钮点击
    connect(m_orderNavBtn, &QPushButton::clicked, this, &MainWindow::onOrderNavClicked);
    connect(m_customerNavBtn, &QPushButton::clicked, this, &MainWindow::onCustomerNavClicked);
    connect(m_productNavBtn, &QPushButton::clicked, this, &MainWindow::onProductNavClicked);
    
    // ViewModel 信号
    connect(m_viewModel, &CashierViewModel::operationSuccess, this, &MainWindow::onOperationSuccess);
    connect(m_viewModel, &CashierViewModel::operationFailed, this, &MainWindow::onOperationFailed);
    connect(m_viewModel, &CashierViewModel::dbConnectionChanged, this, &MainWindow::onDbConnectionChanged);
    connect(m_viewModel, &CashierViewModel::adminChanged, this, &MainWindow::updateStatusBar);
}

/**
 * @brief 设置样式
 */
void MainWindow::setStyles() {
    setStyleSheet(R"(
        QMainWindow {
            background-color: #f0f0f0;
        }
        
        QMenuBar {
            background-color: #ffffff;
            border-bottom: 1px solid #e0e0e0;
            padding: 2px;
        }
        
        QMenuBar::item {
            padding: 5px 10px;
            background-color: transparent;
        }
        
        QMenuBar::item:selected {
            background-color: #e0e0e0;
        }
        
        QMenu {
            background-color: #ffffff;
            border: 1px solid #e0e0e0;
        }
        
        QMenu::item {
            padding: 5px 30px 5px 20px;
        }
        
        QMenu::item:selected {
            background-color: #4a90d9;
            color: white;
        }
        
        QToolBar {
            background-color: #ffffff;
            border-bottom: 1px solid #e0e0e0;
            padding: 5px;
            spacing: 5px;
        }
        
        #navWidget {
            background-color: #2c3e50;
        }
        
        #navTitle {
            color: #ecf0f1;
            font-size: 16px;
            font-weight: bold;
            padding: 10px;
        }
        
        #navBtn {
            background-color: transparent;
            color: #bdc3c7;
            border: none;
            border-radius: 8px;
            font-size: 14px;
            text-align: left;
            padding-left: 20px;
        }
        
        #navBtn:hover {
            background-color: #34495e;
            color: #ecf0f1;
        }
        
        #navBtn:checked {
            background-color: #3498db;
            color: white;
        }
        
        QStatusBar {
            background-color: #ffffff;
            border-top: 1px solid #e0e0e0;
            padding: 3px;
        }
        
        QStatusBar QLabel {
            color: #666666;
            font-size: 12px;
        }
        
        QLabel {
            color: #333333;
        }
        
        QSplitter::handle {
            background-color: #e0e0e0;
        }
    )");
}

/**
 * @brief 初始化数据
 */
void MainWindow::initializeData() {
    // 刷新客户列表
    m_customerWidget->refreshData();
    
    // 刷新商品列表
    m_productWidget->refreshData();
    
    // 刷新订单列表
    m_orderWidget->refreshData();
    
    // 更新状态栏
    updateStatusBar();
    
    qDebug() << "主窗口数据初始化完成";
}

/**
 * @brief 处理订单导航点击
 */
void MainWindow::onOrderNavClicked() {
    m_contentStack->setCurrentIndex(0);
    updateNavButtons(0);
}

/**
 * @brief 处理客户导航点击
 */
void MainWindow::onCustomerNavClicked() {
    m_contentStack->setCurrentIndex(1);
    updateNavButtons(1);
}

/**
 * @brief 处理商品导航点击
 */
void MainWindow::onProductNavClicked() {
    m_contentStack->setCurrentIndex(2);
    updateNavButtons(2);
}

/**
 * @brief 更新导航按钮状态
 */
void MainWindow::updateNavButtons(int index) {
    m_orderNavBtn->setChecked(index == 0);
    m_customerNavBtn->setChecked(index == 1);
    m_productNavBtn->setChecked(index == 2);
}

/**
 * @brief 处理登出动作
 */
void MainWindow::onLogoutTriggered() {
    QMessageBox::StandardButton reply = QMessageBox::question(
        this, "确认注销",
        "确定要注销当前账号吗？",
        QMessageBox::Yes | QMessageBox::No
    );
    
    if (reply == QMessageBox::Yes) {
        m_viewModel->logout();
        close();
    }
}

/**
 * @brief 处理关于动作
 */
void MainWindow::onAboutTriggered() {
    QMessageBox::about(this, "关于收银管理系统",
        "<h3>收银管理系统 v1.0</h3>"
        "<p>基于 Qt 6 和 SQLite/MySQL 开发的收银管理系统</p>"
        "<p>功能特点：</p>"
        "<ul>"
        "<li>管理员登录验证</li>"
        "<li>客户信息管理（增删改查）</li>"
        "<li>商品信息管理（增删改查）</li>"
        "<li>订单管理（创建、完成、取消）</li>"
        "</ul>"
        "<p>架构：MVVM 设计模式</p>"
        "<p>开发环境：Qt 6.5+ / C++17 / SQLite</p>"
        "<hr>"
        "<p>© 2026 Cashier System. All rights reserved.</p>"
    );
}

/**
 * @brief 处理操作成功
 */
void MainWindow::onOperationSuccess(const QString& message) {
    m_statusLabel->setText(message);
    statusBar()->showMessage(message, 3000);
}

/**
 * @brief 处理操作失败
 */
void MainWindow::onOperationFailed(const QString& error) {
    m_statusLabel->setText("错误: " + error);
    statusBar()->showMessage("错误: " + error, 5000);
}

/**
 * @brief 处理数据库连接状态变化
 */
void MainWindow::onDbConnectionChanged(bool connected) {
    if (connected) {
        m_dbLabel->setText("数据库: 已连接");
        m_dbLabel->setStyleSheet("color: green;");
    } else {
        m_dbLabel->setText("数据库: 未连接");
        m_dbLabel->setStyleSheet("color: red;");
    }
}

/**
 * @brief 更新状态栏信息
 */
void MainWindow::updateStatusBar() {
    QString username = m_viewModel->currentAdminName();
    if (username.isEmpty()) {
        username = "未知用户";
    }
    m_userLabel->setText(QString("当前用户: %1").arg(username));
    m_statusLabel->setText("就绪");
}
