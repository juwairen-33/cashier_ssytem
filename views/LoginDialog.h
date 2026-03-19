/**
 * @file LoginDialog.h
 * @brief 登录对话框头文件
 * @author Cashier System
 * @date 2026-03-19
 * 
 * 说明：管理员登录界面，纯 View 层
 * 仅负责界面展示和用户交互，业务逻辑由 ViewModel 处理
 */

#ifndef LOGINDIALOG_H
#define LOGINDIALOG_H

#include <QDialog>
#include <QLineEdit>
#include <QPushButton>
#include <QLabel>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QGridLayout>
#include <QMessageBox>
#include <QSpacerItem>

// 前向声明
class CashierViewModel;

/**
 * @class LoginDialog
 * @brief 登录对话框类
 * 
 * 该类实现管理员登录界面，包含：
 * - 用户名输入框
 * - 密码输入框
 * - 登录按钮
 * - 取消按钮
 * 
 * 通过信号槽与 ViewModel 通信
 */
class LoginDialog : public QDialog {
    Q_OBJECT

public:
    /**
     * @brief 构造函数
     * @param parent 父窗口
     */
    explicit LoginDialog(QWidget* parent = nullptr);
    
    /**
     * @brief 析构函数
     */
    ~LoginDialog();

private slots:
    /**
     * @brief 处理登录按钮点击
     */
    void onLoginClicked();
    
    /**
     * @brief 处理取消按钮点击
     */
    void onCancelClicked();
    
    /**
     * @brief 处理登录成功
     */
    void onLoginSuccess(const QString& message);
    
    /**
     * @brief 处理登录失败
     */
    void onLoginFailed(const QString& error);
    
    /**
     * @brief 处理输入框文本变化
     */
    void onTextChanged();

private:
    /**
     * @brief 初始化界面
     */
    void setupUI();
    
    /**
     * @brief 初始化信号连接
     */
    void setupConnections();
    
    /**
     * @brief 设置样式
     */
    void setStyles();
    
    /**
     * @brief 验证输入
     */
    bool validateInput();

    // UI 组件
    QLabel* m_titleLabel;           ///< 标题标签
    QLabel* m_usernameLabel;        ///< 用户名标签
    QLabel* m_passwordLabel;        ///< 密码标签
    QLineEdit* m_usernameEdit;      ///< 用户名输入框
    QLineEdit* m_passwordEdit;      ///< 密码输入框
    QPushButton* m_loginBtn;        ///< 登录按钮
    QPushButton* m_cancelBtn;       ///< 取消按钮
    QLabel* m_statusLabel;          ///< 状态标签
    
    // ViewModel 引用
    CashierViewModel* m_viewModel;  ///< ViewModel 引用
};

#endif // LOGINDIALOG_H
