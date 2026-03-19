/**
 * @file LoginDialog.cpp
 * @brief 登录对话框实现文件
 * @author Cashier System
 * @date 2026-03-19
 * 
 * 说明：实现登录界面的所有交互逻辑
 */

#include "LoginDialog.h"
#include "viewmodels/CashierViewModel.h"
#include <QDebug>

/**
 * @brief 构造函数
 */
LoginDialog::LoginDialog(QWidget* parent)
    : QDialog(parent)
    , m_titleLabel(nullptr)
    , m_usernameLabel(nullptr)
    , m_passwordLabel(nullptr)
    , m_usernameEdit(nullptr)
    , m_passwordEdit(nullptr)
    , m_loginBtn(nullptr)
    , m_cancelBtn(nullptr)
    , m_statusLabel(nullptr)
    , m_viewModel(nullptr)
{
    // 获取 ViewModel 实例
    m_viewModel = CashierViewModel::instance();
    
    // 初始化界面
    setupUI();
    setupConnections();
    setStyles();
    
    // 设置窗口属性
    setWindowTitle("收银管理系统 - 登录");
    setFixedSize(400, 300);
    setWindowFlags(windowFlags() & ~Qt::WindowContextHelpButtonHint);
}

/**
 * @brief 析构函数
 */
LoginDialog::~LoginDialog() {
}

/**
 * @brief 初始化界面
 */
void LoginDialog::setupUI() {
    // 创建主布局
    QVBoxLayout* mainLayout = new QVBoxLayout(this);
    mainLayout->setSpacing(20);
    mainLayout->setContentsMargins(30, 30, 30, 30);
    
    // 标题
    m_titleLabel = new QLabel("收银管理系统", this);
    m_titleLabel->setAlignment(Qt::AlignCenter);
    QFont titleFont = m_titleLabel->font();
    titleFont.setPointSize(18);
    titleFont.setBold(true);
    m_titleLabel->setFont(titleFont);
    mainLayout->addWidget(m_titleLabel);
    
    // 添加弹性空间
    mainLayout->addStretch();
    
    // 表单区域
    QGridLayout* formLayout = new QGridLayout();
    formLayout->setSpacing(15);
    
    // 用户名
    m_usernameLabel = new QLabel("用户名:", this);
    m_usernameEdit = new QLineEdit(this);
    m_usernameEdit->setPlaceholderText("请输入用户名");
    m_usernameEdit->setMaxLength(50);
    m_usernameEdit->setMinimumHeight(35);
    formLayout->addWidget(m_usernameLabel, 0, 0);
    formLayout->addWidget(m_usernameEdit, 0, 1);
    
    // 密码
    m_passwordLabel = new QLabel("密码:", this);
    m_passwordEdit = new QLineEdit(this);
    m_passwordEdit->setPlaceholderText("请输入密码");
    m_passwordEdit->setEchoMode(QLineEdit::Password);
    m_passwordEdit->setMaxLength(50);
    m_passwordEdit->setMinimumHeight(35);
    formLayout->addWidget(m_passwordLabel, 1, 0);
    formLayout->addWidget(m_passwordEdit, 1, 1);
    
    mainLayout->addLayout(formLayout);
    
    // 状态标签
    m_statusLabel = new QLabel("", this);
    m_statusLabel->setAlignment(Qt::AlignCenter);
    m_statusLabel->setWordWrap(true);
    mainLayout->addWidget(m_statusLabel);
    
    // 添加弹性空间
    mainLayout->addStretch();
    
    // 按钮区域
    QHBoxLayout* buttonLayout = new QHBoxLayout();
    buttonLayout->setSpacing(20);
    
    m_loginBtn = new QPushButton("登录", this);
    m_loginBtn->setMinimumHeight(40);
    m_loginBtn->setCursor(Qt::PointingHandCursor);
    
    m_cancelBtn = new QPushButton("退出", this);
    m_cancelBtn->setMinimumHeight(40);
    m_cancelBtn->setCursor(Qt::PointingHandCursor);
    
    buttonLayout->addStretch();
    buttonLayout->addWidget(m_loginBtn);
    buttonLayout->addWidget(m_cancelBtn);
    buttonLayout->addStretch();
    
    mainLayout->addLayout(buttonLayout);
    
    // 设置默认焦点
    m_usernameEdit->setFocus();
}

/**
 * @brief 初始化信号连接
 */
void LoginDialog::setupConnections() {
    // 按钮点击信号
    connect(m_loginBtn, &QPushButton::clicked, this, &LoginDialog::onLoginClicked);
    connect(m_cancelBtn, &QPushButton::clicked, this, &LoginDialog::onCancelClicked);
    
    // 输入框回车信号
    connect(m_usernameEdit, &QLineEdit::returnPressed, this, &LoginDialog::onLoginClicked);
    connect(m_passwordEdit, &QLineEdit::returnPressed, this, &LoginDialog::onLoginClicked);
    
    // 输入框文本变化
    connect(m_usernameEdit, &QLineEdit::textChanged, this, &LoginDialog::onTextChanged);
    connect(m_passwordEdit, &QLineEdit::textChanged, this, &LoginDialog::onTextChanged);
    
    // ViewModel 信号
    connect(m_viewModel, &CashierViewModel::operationSuccess, this, &LoginDialog::onLoginSuccess);
    connect(m_viewModel, &CashierViewModel::operationFailed, this, &LoginDialog::onLoginFailed);
}

/**
 * @brief 设置样式
 */
void LoginDialog::setStyles() {
    // 设置整体样式
    setStyleSheet(R"(
        QDialog {
            background-color: #f5f5f5;
        }
        
        QLabel {
            color: #333333;
            font-size: 14px;
        }
        
        QLineEdit {
            padding: 5px 10px;
            border: 1px solid #cccccc;
            border-radius: 4px;
            background-color: white;
            font-size: 14px;
        }
        
        QLineEdit:focus {
            border: 2px solid #4a90d9;
        }
        
        QPushButton {
            padding: 8px 30px;
            border: none;
            border-radius: 4px;
            font-size: 14px;
            font-weight: bold;
        }
        
        QPushButton#loginBtn, QPushButton:first-child {
            background-color: #4a90d9;
            color: white;
        }
        
        QPushButton#loginBtn:hover, QPushButton:first-child:hover {
            background-color: #357abd;
        }
        
        QPushButton#cancelBtn, QPushButton:last-child {
            background-color: #e0e0e0;
            color: #333333;
        }
        
        QPushButton#cancelBtn:hover, QPushButton:last-child:hover {
            background-color: #d0d0d0;
        }
    )");
    
    m_titleLabel->setStyleSheet("color: #4a90d9; font-size: 22px; font-weight: bold;");
    m_statusLabel->setStyleSheet("color: #e74c3c; font-size: 12px;");
}

/**
 * @brief 处理登录按钮点击
 */
void LoginDialog::onLoginClicked() {
    if (!validateInput()) {
        return;
    }
    
    // 禁用按钮，显示加载状态
    m_loginBtn->setEnabled(false);
    m_loginBtn->setText("登录中...");
    m_statusLabel->setText("");
    
    // 调用 ViewModel 登录
    QString username = m_usernameEdit->text().trimmed();
    QString password = m_passwordEdit->text();
    
    if (!m_viewModel->login(username, password)) {
        // 登录失败，恢复按钮状态
        m_loginBtn->setEnabled(true);
        m_loginBtn->setText("登录");
    }
}

/**
 * @brief 处理取消按钮点击
 */
void LoginDialog::onCancelClicked() {
    reject();
}

/**
 * @brief 处理登录成功
 */
void LoginDialog::onLoginSuccess(const QString& message) {
    Q_UNUSED(message)
    
    // 恢复按钮状态
    m_loginBtn->setEnabled(true);
    m_loginBtn->setText("登录");
    
    // 关闭对话框，返回 Accepted
    accept();
}

/**
 * @brief 处理登录失败
 */
void LoginDialog::onLoginFailed(const QString& error) {
    // 恢复按钮状态
    m_loginBtn->setEnabled(true);
    m_loginBtn->setText("登录");
    
    // 显示错误信息
    m_statusLabel->setText(error);
    m_passwordEdit->clear();
    m_passwordEdit->setFocus();
}

/**
 * @brief 处理输入框文本变化
 */
void LoginDialog::onTextChanged() {
    // 清除错误提示
    m_statusLabel->setText("");
}

/**
 * @brief 验证输入
 */
bool LoginDialog::validateInput() {
    QString username = m_usernameEdit->text().trimmed();
    QString password = m_passwordEdit->text();
    
    if (username.isEmpty()) {
        m_statusLabel->setText("请输入用户名");
        m_usernameEdit->setFocus();
        return false;
    }
    
    if (password.isEmpty()) {
        m_statusLabel->setText("请输入密码");
        m_passwordEdit->setFocus();
        return false;
    }
    
    return true;
}
