/**
 * @file MainWindow.h
 * @brief 主窗口头文件
 * @author Cashier System
 * @date 2026-03-19
 * 
 * 说明：主窗口界面，纯 View 层
 * 包含左侧导航栏和右侧内容区域
 */

#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QMenuBar>
#include <QToolBar>
#include <QStatusBar>
#include <QLabel>
#include <QPushButton>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QAction>
#include <QActionGroup>
#include <QStackedWidget>
#include <QFrame>
#include <QSplitter>

// 前向声明
class CashierViewModel;
class CustomerWidget;
class ProductWidget;
class OrderWidget;

/**
 * @class MainWindow
 * @brief 主窗口类
 * 
 * 该类实现系统主界面，包含：
 * - 菜单栏
 * - 工具栏
 * - 左侧导航栏
 * - 右侧内容区（订单管理、客户管理、商品管理）
 * - 状态栏
 */
class MainWindow : public QMainWindow {
    Q_OBJECT

public:
    /**
     * @brief 构造函数
     * @param parent 父窗口
     */
    explicit MainWindow(QWidget* parent = nullptr);
    
    /**
     * @brief 析构函数
     */
    ~MainWindow();
    
    /**
     * @brief 初始化数据
     */
    void initializeData();

private slots:
    /**
     * @brief 处理登出动作
     */
    void onLogoutTriggered();
    
    /**
     * @brief 处理关于动作
     */
    void onAboutTriggered();
    
    /**
     * @brief 处理订单导航点击
     */
    void onOrderNavClicked();
    
    /**
     * @brief 处理客户导航点击
     */
    void onCustomerNavClicked();
    
    /**
     * @brief 处理商品导航点击
     */
    void onProductNavClicked();
    
    /**
     * @brief 处理操作成功
     */
    void onOperationSuccess(const QString& message);
    
    /**
     * @brief 处理操作失败
     */
    void onOperationFailed(const QString& error);
    
    /**
     * @brief 处理数据库连接状态变化
     */
    void onDbConnectionChanged(bool connected);

private:
    /**
     * @brief 初始化界面
     */
    void setupUI();
    
    /**
     * @brief 初始化菜单栏
     */
    void setupMenuBar();
    
    /**
     * @brief 初始化工具栏
     */
    void setupToolBar();
    
    /**
     * @brief 初始化状态栏
     */
    void setupStatusBar();
    
    /**
     * @brief 初始化信号连接
     */
    void setupConnections();
    
    /**
     * @brief 设置样式
     */
    void setStyles();
    
    /**
     * @brief 更新状态栏信息
     */
    void updateStatusBar();
    
    /**
     * @brief 更新导航按钮状态
     */
    void updateNavButtons(int index);

    // UI 组件
    QSplitter* m_mainSplitter;          ///< 主分割器
    QWidget* m_navWidget;               ///< 导航栏容器
    QVBoxLayout* m_navLayout;           ///< 导航栏布局
    QPushButton* m_customerNavBtn;      ///< 客户导航按钮
    QPushButton* m_productNavBtn;       ///< 商品导航按钮
    QPushButton* m_orderNavBtn;         ///< 订单导航按钮
    QStackedWidget* m_contentStack;     ///< 内容堆栈窗口
    
    CustomerWidget* m_customerWidget;   ///< 客户管理页面
    ProductWidget* m_productWidget;     ///< 商品管理页面
    OrderWidget* m_orderWidget;         ///< 订单管理页面
    
    // 菜单动作
    QAction* m_logoutAction;        ///< 登出动作
    QAction* m_exitAction;          ///< 退出动作
    QAction* m_aboutAction;         ///< 关于动作
    QAction* m_aboutQtAction;       ///< 关于Qt动作
    
    // 状态栏组件
    QLabel* m_statusLabel;          ///< 状态标签
    QLabel* m_userLabel;            ///< 用户标签
    QLabel* m_dbLabel;              ///< 数据库状态标签
    
    // ViewModel 引用
    CashierViewModel* m_viewModel;  ///< ViewModel 引用
};

#endif // MAINWINDOW_H
