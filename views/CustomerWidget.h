/**
 * @file CustomerWidget.h
 * @brief 客户管理界面头文件
 * @author Cashier System
 * @date 2026-03-19
 * 
 * 说明：客户管理界面，纯 View 层
 * 实现客户的增删改查操作界面
 */

#ifndef CUSTOMERWIDGET_H
#define CUSTOMERWIDGET_H

#include <QWidget>
#include <QTableView>
#include <QPushButton>
#include <QLineEdit>
#include <QLabel>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QGroupBox>
#include <QDialog>
#include <QStandardItemModel>
#include <QHeaderView>
#include <QMessageBox>
#include <QMenu>
#include <QSpinBox>

// 前向声明
class CashierViewModel;

/**
 * @class CustomerDialog
 * @brief 客户编辑对话框
 * 
 * 用于新增和编辑客户信息
 */
class CustomerDialog : public QDialog {
    Q_OBJECT

public:
    /**
     * @brief 构造函数
     * @param parent 父窗口
     * @param isEdit 是否为编辑模式
     */
    explicit CustomerDialog(QWidget* parent = nullptr, bool isEdit = false);
    
    /**
     * @brief 析构函数
     */
    ~CustomerDialog();
    
    /**
     * @brief 设置客户数据（编辑模式）
     */
    void setCustomerData(int id, int userId, const QString& name, const QString& phone);
    
    /**
     * @brief 获取用户ID
     */
    int getUserId() const;
    
    /**
     * @brief 获取客户姓名
     */
    QString getName() const;
    
    /**
     * @brief 获取客户电话
     */
    QString getPhone() const;
    
    /**
     * @brief 获取客户ID
     */
    int getCustomerId() const;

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

    QLineEdit* m_nameEdit;      ///< 姓名输入框
    QLineEdit* m_phoneEdit;     ///< 电话输入框
    QSpinBox* m_userIdSpin;     ///< 用户ID输入框
    QPushButton* m_okBtn;       ///< 确定按钮
    QPushButton* m_cancelBtn;   ///< 取消按钮
    int m_customerId;           ///< 客户ID（编辑模式）
    bool m_isEdit;              ///< 是否为编辑模式
};

/**
 * @class CustomerWidget
 * @brief 客户管理主界面
 * 
 * 该类实现客户管理功能界面，包含：
 * - 客户列表展示（表格视图）
 * - 搜索功能
 * - 新增、编辑、删除客户
 * 
 * 通过信号槽与 ViewModel 通信
 */
class CustomerWidget : public QWidget {
    Q_OBJECT

public:
    /**
     * @brief 构造函数
     * @param parent 父窗口
     */
    explicit CustomerWidget(QWidget* parent = nullptr);
    
    /**
     * @brief 析构函数
     */
    ~CustomerWidget();
    
    /**
     * @brief 刷新客户列表
     */
    void refreshData();

private slots:
    /**
     * @brief 处理新增按钮点击
     */
    void onAddClicked();
    
    /**
     * @brief 处理编辑按钮点击
     */
    void onEditClicked();
    
    /**
     * @brief 处理删除按钮点击
     */
    void onDeleteClicked();
    
    /**
     * @brief 处理搜索按钮点击
     */
    void onSearchClicked();
    
    /**
     * @brief 处理刷新按钮点击
     */
    void onRefreshClicked();
    
    /**
     * @brief 处理搜索框回车
     */
    void onSearchReturnPressed();
    
    /**
     * @brief 处理表格双击
     */
    void onTableDoubleClicked(const QModelIndex& index);
    
    /**
     * @brief 处理表格右键菜单
     */
    void onTableContextMenu(const QPoint& pos);
    
    /**
     * @brief 处理操作成功
     */
    void onOperationSuccess(const QString& message);
    
    /**
     * @brief 处理操作失败
     */
    void onOperationFailed(const QString& error);
    
    /**
     * @brief 处理客户列表更新
     */
    void onCustomersUpdated();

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
     * @brief 更新表格数据
     */
    void updateTable();
    
    /**
     * @brief 获取选中的客户ID
     */
    int getSelectedCustomerId() const;
    
    /**
     * @brief 检查是否有选中行
     */
    bool hasSelection() const;

    // UI 组件
    QLabel* m_titleLabel;           ///< 标题标签
    QLineEdit* m_searchEdit;        ///< 搜索输入框
    QPushButton* m_searchBtn;       ///< 搜索按钮
    QPushButton* m_refreshBtn;      ///< 刷新按钮
    QPushButton* m_addBtn;          ///< 新增按钮
    QPushButton* m_editBtn;         ///< 编辑按钮
    QPushButton* m_deleteBtn;       ///< 删除按钮
    QTableView* m_tableView;        ///< 表格视图
    QStandardItemModel* m_model;    ///< 表格模型
    
    // ViewModel 引用
    CashierViewModel* m_viewModel;  ///< ViewModel 引用
};

#endif // CUSTOMERWIDGET_H
