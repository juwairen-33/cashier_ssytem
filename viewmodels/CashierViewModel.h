/**
 * @file CashierViewModel.h
 * @brief 收银系统视图模型类头文件
 * @author Cashier System
 * @date 2026-03-19
 * 
 * 说明：MVVM 架构中的 ViewModel 层
 * 负责业务逻辑处理，连接 View 层和 Model 层
 * 通过信号槽机制与 View 层通信
 */

#ifndef CASHIERVIEWMODEL_H
#define CASHIERVIEWMODEL_H

#include <QObject>
#include <QAbstractListModel>
#include <QList>
#include "models/DbModel.h"
#include "models/Admin.h"
#include "models/Customer.h"
#include "models/Product.h"
#include "models/Order.h"
#include "models/OrderItem.h"

/**
 * @class CustomerListModel
 * @brief 客户列表模型，用于 QML/Widgets 数据绑定
 */
class CustomerListModel : public QAbstractListModel {
    Q_OBJECT

public:
    /**
     * @brief 自定义角色枚举
     */
    enum Roles {
        IdRole = Qt::UserRole + 1,  ///< ID 角色
        UserIdRole,                  ///< 用户ID角色
        NameRole,                    ///< 姓名角色
        PhoneRole,                   ///< 电话角色
        CreateTimeRole               ///< 创建时间角色
    };

    /**
     * @brief 构造函数
     */
    explicit CustomerListModel(QObject* parent = nullptr);

    /**
     * @brief 重写 rowCount 方法
     */
    int rowCount(const QModelIndex& parent = QModelIndex()) const override;

    /**
     * @brief 重写 data 方法
     */
    QVariant data(const QModelIndex& index, int role = Qt::DisplayRole) const override;

    /**
     * @brief 重写 roleNames 方法
     */
    QHash<int, QByteArray> roleNames() const override;

    /**
     * @brief 设置客户列表
     */
    void setCustomers(const QList<Customer>& customers);

    /**
     * @brief 获取指定索引的客户
     */
    Customer getCustomerAt(int index) const;

private:
    QList<Customer> m_customers;  ///< 客户列表
};

/**
 * @class ProductListModel
 * @brief 商品列表模型，用于 QML/Widgets 数据绑定
 */
class ProductListModel : public QAbstractListModel {
    Q_OBJECT

public:
    /**
     * @brief 自定义角色枚举
     */
    enum Roles {
        IdRole = Qt::UserRole + 1,  ///< ID 角色
        NameRole,                    ///< 名称角色
        PinyinRole,                  ///< 拼音角色
        PriceRole,                   ///< 价格角色
        StockRole,                   ///< 库存角色
        CreateTimeRole               ///< 创建时间角色
    };

    /**
     * @brief 构造函数
     */
    explicit ProductListModel(QObject* parent = nullptr);

    /**
     * @brief 重写 rowCount 方法
     */
    int rowCount(const QModelIndex& parent = QModelIndex()) const override;

    /**
     * @brief 重写 data 方法
     */
    QVariant data(const QModelIndex& index, int role = Qt::DisplayRole) const override;

    /**
     * @brief 重写 roleNames 方法
     */
    QHash<int, QByteArray> roleNames() const override;

    /**
     * @brief 设置商品列表
     */
    void setProducts(const QList<Product>& products);

    /**
     * @brief 获取指定索引的商品
     */
    Product getProductAt(int index) const;

private:
    QList<Product> m_products;  ///< 商品列表
};

/**
 * @class OrderListModel
 * @brief 订单列表模型，用于 QML/Widgets 数据绑定
 */
class OrderListModel : public QAbstractListModel {
    Q_OBJECT

public:
    /**
     * @brief 自定义角色枚举
     */
    enum Roles {
        IdRole = Qt::UserRole + 1,  ///< ID 角色
        CustomerIdRole,              ///< 客户ID角色
        CustomerNameRole,            ///< 客户名称角色
        TotalAmountRole,             ///< 总金额角色
        StatusRole,                  ///< 状态角色
        StatusTextRole,              ///< 状态文本角色
        RemarkRole,                  ///< 备注角色
        CreateTimeRole               ///< 创建时间角色
    };

    /**
     * @brief 构造函数
     */
    explicit OrderListModel(QObject* parent = nullptr);

    /**
     * @brief 重写 rowCount 方法
     */
    int rowCount(const QModelIndex& parent = QModelIndex()) const override;

    /**
     * @brief 重写 data 方法
     */
    QVariant data(const QModelIndex& index, int role = Qt::DisplayRole) const override;

    /**
     * @brief 重写 roleNames 方法
     */
    QHash<int, QByteArray> roleNames() const override;

    /**
     * @brief 设置订单列表
     */
    void setOrders(const QList<Order>& orders);

    /**
     * @brief 获取指定索引的订单
     */
    Order getOrderAt(int index) const;

private:
    QList<Order> m_orders;  ///< 订单列表
};

/**
 * @class CashierViewModel
 * @brief 收银系统视图模型主类
 * 
 * 该类是 MVVM 架构的核心，负责：
 * 1. 处理业务逻辑
 * 2. 调用 Model 层进行数据操作
 * 3. 通过信号通知 View 层更新
 * 4. 管理应用状态
 */
class CashierViewModel : public QObject {
    Q_OBJECT
    
    // 属性声明，用于数据绑定
    Q_PROPERTY(bool isLoggedIn READ isLoggedIn NOTIFY loginStatusChanged)
    Q_PROPERTY(QString currentAdminName READ currentAdminName NOTIFY adminChanged)
    Q_PROPERTY(bool dbConnected READ dbConnected NOTIFY dbConnectionChanged)
    Q_PROPERTY(CustomerListModel* customerModel READ customerModel CONSTANT)
    Q_PROPERTY(ProductListModel* productModel READ productModel CONSTANT)
    Q_PROPERTY(OrderListModel* orderModel READ orderModel CONSTANT)

public:
    /**
     * @brief 获取单例实例
     */
    static CashierViewModel* instance();
    
    /**
     * @brief 析构函数
     */
    ~CashierViewModel();

    // ==================== 属性访问器 ====================
    
    /**
     * @brief 是否已登录
     */
    bool isLoggedIn() const { return m_isLoggedIn; }
    
    /**
     * @brief 当前管理员名称
     */
    QString currentAdminName() const { return m_currentAdmin.username(); }
    
    /**
     * @brief 数据库是否已连接
     */
    bool dbConnected() const { return m_dbConnected; }
    
    /**
     * @brief 获取客户列表模型
     */
    CustomerListModel* customerModel() { return m_customerModel; }
    
    /**
     * @brief 获取商品列表模型
     */
    ProductListModel* productModel() { return m_productModel; }
    
    /**
     * @brief 获取订单列表模型
     */
    OrderListModel* orderModel() { return m_orderModel; }

    // ==================== 公共接口方法 ====================
    
    /**
     * @brief 初始化系统（连接数据库）
     */
    Q_INVOKABLE bool initialize();
    
    // ==================== 登录相关 ====================
    
    /**
     * @brief 管理员登录
     * @param username 用户名
     * @param password 密码
     * @return true 登录成功，false 登录失败
     */
    Q_INVOKABLE bool login(const QString& username, const QString& password);
    
    /**
     * @brief 管理员登出
     */
    Q_INVOKABLE void logout();

    // ==================== 客户管理 ====================
    
    /**
     * @brief 添加客户
     */
    Q_INVOKABLE bool addCustomer(int userId, const QString& name, const QString& phone);
    
    /**
     * @brief 更新客户
     */
    Q_INVOKABLE bool updateCustomer(int id, int userId, const QString& name, const QString& phone);
    
    /**
     * @brief 删除客户
     */
    Q_INVOKABLE bool deleteCustomer(int id);
    
    /**
     * @brief 刷新客户列表
     */
    Q_INVOKABLE void refreshCustomers();
    
    /**
     * @brief 搜索客户
     */
    Q_INVOKABLE void searchCustomers(const QString& keyword);

    // ==================== 商品管理 ====================
    
    /**
     * @brief 添加商品
     */
    Q_INVOKABLE bool addProduct(const QString& name, const QString& pinyin, double price, int stock);
    
    /**
     * @brief 更新商品
     */
    Q_INVOKABLE bool updateProduct(int id, const QString& name, const QString& pinyin, double price, int stock);
    
    /**
     * @brief 删除商品
     */
    Q_INVOKABLE bool deleteProduct(int id);
    
    /**
     * @brief 刷新商品列表
     */
    Q_INVOKABLE void refreshProducts();
    
    /**
     * @brief 搜索商品（支持ID、名称、拼音）
     */
    Q_INVOKABLE void searchProducts(const QString& keyword);
    
    // ==================== 订单管理 ====================
    
    /**
     * @brief 创建订单
     * @param customerId 客户ID
     * @param customerName 客户名称
     * @param itemsJson 订单项JSON数组
     * @param remark 备注
     * @return true 创建成功，false 创建失败
     */
    Q_INVOKABLE bool createOrder(int customerId, const QString& customerName, const QString& itemsJson, const QString& remark);
    
    /**
     * @brief 完成订单
     */
    Q_INVOKABLE bool completeOrder(int orderId);
    
    /**
     * @brief 取消订单
     */
    Q_INVOKABLE bool cancelOrder(int orderId);
    
    /**
     * @brief 刷新订单列表
     */
    Q_INVOKABLE void refreshOrders();
    
    /**
     * @brief 搜索订单
     */
    Q_INVOKABLE void searchOrders(const QString& keyword);
    
    /**
     * @brief 获取订单详情
     */
    Q_INVOKABLE QVariant getOrderDetail(int orderId) const;
    
    /**
     * @brief 获取最后的错误信息
     */
    Q_INVOKABLE QString lastError() const;

signals:
    /**
     * @brief 登录状态变化信号
     */
    void loginStatusChanged(bool loggedIn);
    
    /**
     * @brief 管理员信息变化信号
     */
    void adminChanged();
    
    /**
     * @brief 数据库连接状态变化信号
     */
    void dbConnectionChanged(bool connected);
    
    /**
     * @brief 操作成功信号
     */
    void operationSuccess(const QString& message);
    
    /**
     * @brief 操作失败信号
     */
    void operationFailed(const QString& error);
    
    /**
     * @brief 客户列表更新信号
     */
    void customersUpdated();
    
    /**
     * @brief 商品列表更新信号
     */
    void productsUpdated();
    
    /**
     * @brief 订单列表更新信号
     */
    void ordersUpdated();

private:
    /**
     * @brief 私有构造函数（单例模式）
     */
    explicit CashierViewModel(QObject* parent = nullptr);
    
    // 禁止拷贝
    Q_DISABLE_COPY(CashierViewModel)
    
    /**
     * @brief 初始化信号连接
     */
    void setupConnections();

    // 成员变量
    static CashierViewModel* m_instance;     ///< 单例实例
    DbModel* m_dbModel;                       ///< 数据库模型
    Admin m_currentAdmin;                     ///< 当前登录的管理员
    bool m_isLoggedIn;                        ///< 登录状态
    bool m_dbConnected;                       ///< 数据库连接状态
    CustomerListModel* m_customerModel;       ///< 客户列表模型
    ProductListModel* m_productModel;         ///< 商品列表模型
    OrderListModel* m_orderModel;             ///< 订单列表模型
};

#endif // CASHIERVIEWMODEL_H
