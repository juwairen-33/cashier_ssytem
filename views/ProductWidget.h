/**
 * @file ProductWidget.h
 * @brief 商品管理界面头文件
 * @author Cashier System
 * @date 2026-03-19
 * 
 * 说明：商品管理界面，纯 View 层
 * 实现商品的增删改查操作界面
 */

#ifndef PRODUCTWIDGET_H
#define PRODUCTWIDGET_H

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
#include <QDoubleSpinBox>
#include <QSpinBox>

// 前向声明
class CashierViewModel;

/**
 * @class ProductDialog
 * @brief 商品编辑对话框
 * 
 * 用于新增和编辑商品信息
 */
class ProductDialog : public QDialog {
    Q_OBJECT

public:
    /**
     * @brief 构造函数
     * @param parent 父窗口
     * @param isEdit 是否为编辑模式
     */
    explicit ProductDialog(QWidget* parent = nullptr, bool isEdit = false);
    
    /**
     * @brief 析构函数
     */
    ~ProductDialog();
    
    /**
     * @brief 设置商品数据（编辑模式）
     */
    void setProductData(int id, const QString& name, const QString& pinyin, double price, int stock);
    
    /**
     * @brief 获取商品名称
     */
    QString getName() const;
    
    /**
     * @brief 获取商品拼音
     */
    QString getPinyin() const;
    
    /**
     * @brief 获取商品价格
     */
    double getPrice() const;
    
    /**
     * @brief 获取商品库存
     */
    int getStock() const;
    
    /**
     * @brief 获取商品ID
     */
    int getProductId() const;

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

    QLineEdit* m_nameEdit;          ///< 名称输入框
    QLineEdit* m_pinyinEdit;        ///< 拼音输入框
    QDoubleSpinBox* m_priceSpinBox; ///< 价格输入框
    QSpinBox* m_stockSpinBox;       ///< 库存输入框
    QPushButton* m_okBtn;           ///< 确定按钮
    QPushButton* m_cancelBtn;       ///< 取消按钮
    int m_productId;                ///< 商品ID（编辑模式）
    bool m_isEdit;                  ///< 是否为编辑模式
};

/**
 * @class ProductWidget
 * @brief 商品管理主界面
 * 
 * 该类实现商品管理功能界面，包含：
 * - 商品列表展示（表格视图）
 * - 搜索功能
 * - 新增、编辑、删除商品
 * 
 * 通过信号槽与 ViewModel 通信
 */
class ProductWidget : public QWidget {
    Q_OBJECT

public:
    /**
     * @brief 构造函数
     * @param parent 父窗口
     */
    explicit ProductWidget(QWidget* parent = nullptr);
    
    /**
     * @brief 析构函数
     */
    ~ProductWidget();
    
    /**
     * @brief 刷新商品列表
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
     * @brief 处理商品列表更新
     */
    void onProductsUpdated();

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
     * @brief 获取选中的商品ID
     */
    int getSelectedProductId() const;
    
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

#endif // PRODUCTWIDGET_H
