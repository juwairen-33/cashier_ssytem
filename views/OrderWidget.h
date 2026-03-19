/**
 * @file OrderWidget.h
 * @brief 订单管理界面头文件
 * @author Cashier System
 * @date 2026-03-19
 * 
 * 说明：订单管理界面，纯 View 层
 * 实现订单的创建、查看、完成、取消等操作
 */

#ifndef ORDERWIDGET_H
#define ORDERWIDGET_H

#include <QWidget>
#include <QTableView>
#include <QPushButton>
#include <QLineEdit>
#include <QLabel>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QComboBox>
#include <QDialog>
#include <QStandardItemModel>
#include <QHeaderView>
#include <QMessageBox>
#include <QMenu>
#include <QSpinBox>
#include <QDoubleSpinBox>
#include <QListWidget>
#include <QGroupBox>
#include <QJsonArray>
#include <QJsonObject>
#include <QTableWidget>
#include "models/Product.h"

// 前向声明
class CashierViewModel;

/**
 * @class CreateOrderDialog
 * @brief 创建订单对话框（Excel表格格式）
 */
class CreateOrderDialog : public QDialog {
    Q_OBJECT

public:
    explicit CreateOrderDialog(QWidget* parent = nullptr);
    ~CreateOrderDialog();
    
    /**
     * @brief 加载客户列表
     */
    void loadCustomers();
    
    /**
     * @brief 加载商品列表
     */
    void loadProducts();
    
    /**
     * @brief 清空表单
     */
    void clearForm();

signals:
    /**
     * @brief 订单创建成功信号
     */
    void orderCreated();

private slots:
    void onCreateOrderClicked();
    void onAddProductClicked();
    void onRemoveProductClicked();
    void onSearchProductClicked();
    void onCustomerChanged(int index);
    void updateTotalAmount();
    void onProductSearchTextChanged(const QString& text);
    void onPriceChanged(int row, int column);

private:
    void setupUI();
    void setupConnections();
    void addProductToTable(const Product& product, int quantity = 1, double customPrice = -1);
    Product findProduct(const QString& keyword);
    
    QComboBox* m_customerCombo;         ///< 客户选择下拉框
    QLineEdit* m_productSearchEdit;     ///< 商品搜索输入框
    QPushButton* m_searchProductBtn;    ///< 搜索商品按钮
    QTableWidget* m_productTable;       ///< 商品表格（Excel格式）
    QPushButton* m_addProductBtn;       ///< 添加商品按钮
    QPushButton* m_removeProductBtn;    ///< 移除商品按钮
    QLineEdit* m_remarkEdit;            ///< 备注输入框
    QLabel* m_totalLabel;               ///< 总金额标签
    QPushButton* m_createBtn;           ///< 创建订单按钮
    QPushButton* m_clearBtn;            ///< 清空按钮
    QPushButton* m_closeBtn;            ///< 关闭按钮
    
    QList<Product> m_allProducts;       ///< 所有商品列表（用于搜索）
    CashierViewModel* m_viewModel;      ///< ViewModel引用
};

/**
 * @class OrderWidget
 * @brief 订单管理主界面
 */
class OrderWidget : public QWidget {
    Q_OBJECT

public:
    explicit OrderWidget(QWidget* parent = nullptr);
    ~OrderWidget();
    
    void refreshData();

private slots:
    void onCreateOrderClicked();
    void onCompleteOrderClicked();
    void onCancelOrderClicked();
    void onSearchClicked();
    void onRefreshClicked();
    void onSearchReturnPressed();
    void onTableDoubleClicked(const QModelIndex& index);
    void onTableContextMenu(const QPoint& pos);
    void onOperationSuccess(const QString& message);
    void onOperationFailed(const QString& error);
    void onOrdersUpdated();

private:
    void setupUI();
    void setupConnections();
    void setStyles();
    void updateTable();
    int getSelectedOrderId() const;
    bool hasSelection() const;
    void showOrderDetail(int orderId);

    QLabel* m_titleLabel;
    QLineEdit* m_searchEdit;
    QPushButton* m_searchBtn;
    QPushButton* m_refreshBtn;
    QPushButton* m_createBtn;
    QPushButton* m_completeBtn;
    QPushButton* m_cancelBtn;
    QTableView* m_tableView;
    QStandardItemModel* m_model;
    CashierViewModel* m_viewModel;
    CreateOrderDialog* m_createDialog;  ///< 创建订单对话框
};

#endif // ORDERWIDGET_H
