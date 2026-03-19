/**
 * @file DbModel.h
 * @brief 数据库操作模型类头文件
 * @author Cashier System
 * @date 2026-03-19
 * 
 * 说明：提供所有数据库操作的底层接口，包括连接管理、CRUD 操作
 * 纯数据层，不包含任何界面逻辑
 */

#ifndef DBMODEL_H
#define DBMODEL_H

#include <QObject>
#include <QSqlDatabase>
#include <QSqlQuery>
#include <QSqlError>
#include <QVariant>
#include <QList>
#include "models/Admin.h"
#include "models/Customer.h"
#include "models/Product.h"
#include "models/Order.h"
#include "models/OrderItem.h"
#include "utils/DbConfig.h"

/**
 * @class DbModel
 * @brief 数据库操作模型类
 * 
 * 该类负责所有与数据库交互的底层操作
 * 提供管理员、客户、商品的增删改查功能
 * 遵循单一职责原则，仅处理数据持久化
 */
class DbModel : public QObject {
    Q_OBJECT

public:
    /**
     * @brief 获取 DbModel 单例实例
     * @return DbModel 单例指针
     */
    static DbModel* instance();
    
    /**
     * @brief 析构函数
     */
    ~DbModel();

    // ==================== 数据库连接管理 ====================
    
    /**
     * @brief 连接数据库
     * @return true 连接成功，false 连接失败
     */
    bool connect();
    
    /**
     * @brief 断开数据库连接
     */
    void disconnect();
    
    /**
     * @brief 检查数据库是否已连接
     * @return true 已连接，false 未连接
     */
    bool isConnected() const;
    
    /**
     * @brief 获取最后的错误信息
     * @return 错误信息字符串
     */
    QString lastError() const;

    // ==================== 管理员操作 ====================
    
    /**
     * @brief 验证管理员登录
     * @param username 用户名
     * @param password 密码
     * @return Admin 验证成功返回管理员对象，失败返回无效对象
     */
    Admin validateAdmin(const QString& username, const QString& password);
    
    /**
     * @brief 根据ID获取管理员
     * @param id 管理员ID
     * @return Admin 管理员对象
     */
    Admin getAdminById(int id);
    
    /**
     * @brief 获取所有管理员
     * @return QList<Admin> 管理员列表
     */
    QList<Admin> getAllAdmins();

    // ==================== 客户操作 (CRUD) ====================
    
    /**
     * @brief 添加客户
     * @param customer 客户对象
     * @return true 添加成功，false 添加失败
     */
    bool addCustomer(const Customer& customer);
    
    /**
     * @brief 更新客户信息
     * @param customer 客户对象
     * @return true 更新成功，false 更新失败
     */
    bool updateCustomer(const Customer& customer);
    
    /**
     * @brief 删除客户
     * @param id 客户ID
     * @return true 删除成功，false 删除失败
     */
    bool deleteCustomer(int id);
    
    /**
     * @brief 根据ID获取客户
     * @param id 客户ID
     * @return Customer 客户对象
     */
    Customer getCustomerById(int id);
    
    /**
     * @brief 获取所有客户
     * @return QList<Customer> 客户列表
     */
    QList<Customer> getAllCustomers();
    
    /**
     * @brief 搜索客户（按姓名或电话）
     * @param keyword 搜索关键词
     * @return QList<Customer> 匹配的客户列表
     */
    QList<Customer> searchCustomers(const QString& keyword);

    // ==================== 商品操作 (CRUD) ====================
    
    /**
     * @brief 添加商品
     * @param product 商品对象
     * @return true 添加成功，false 添加失败
     */
    bool addProduct(const Product& product);
    
    /**
     * @brief 更新商品信息
     * @param product 商品对象
     * @return true 更新成功，false 更新失败
     */
    bool updateProduct(const Product& product);
    
    /**
     * @brief 删除商品
     * @param id 商品ID
     * @return true 删除成功，false 删除失败
     */
    bool deleteProduct(int id);
    
    /**
     * @brief 根据ID获取商品
     * @param id 商品ID
     * @return Product 商品对象
     */
    Product getProductById(int id);
    
    /**
     * @brief 获取所有商品
     * @return QList<Product> 商品列表
     */
    QList<Product> getAllProducts();
    
    /**
     * @brief 搜索商品（按名称）
     * @param keyword 搜索关键词
     * @return QList<Product> 匹配的商品列表
     */
    QList<Product> searchProducts(const QString& keyword);

    // ==================== 订单操作 (CRUD) ====================
    
    /**
     * @brief 创建订单
     * @param order 订单对象（包含订单项）
     * @return true 创建成功，false 创建失败
     */
    bool createOrder(Order& order);
    
    /**
     * @brief 更新订单状态
     * @param orderId 订单ID
     * @param status 新状态
     * @return true 更新成功，false 更新失败
     */
    bool updateOrderStatus(int orderId, OrderStatus status);
    
    /**
     * @brief 取消订单
     * @param orderId 订单ID
     * @return true 取消成功，false 取消失败
     */
    bool cancelOrder(int orderId);
    
    /**
     * @brief 根据ID获取订单（包含订单项）
     * @param id 订单ID
     * @return Order 订单对象
     */
    Order getOrderById(int id);
    
    /**
     * @brief 获取所有订单
     * @return QList<Order> 订单列表
     */
    QList<Order> getAllOrders();
    
    /**
     * @brief 根据客户ID获取订单
     * @param customerId 客户ID
     * @return QList<Order> 订单列表
     */
    QList<Order> getOrdersByCustomerId(int customerId);
    
    /**
     * @brief 搜索订单
     * @param keyword 搜索关键词（客户名称）
     * @return QList<Order> 匹配的订单列表
     */
    QList<Order> searchOrders(const QString& keyword);
    
    /**
     * @brief 获取订单项列表
     * @param orderId 订单ID
     * @return QList<OrderItem> 订单项列表
     */
    QList<OrderItem> getOrderItems(int orderId);
    
    /**
     * @brief 更新商品库存
     * @param productId 商品ID
     * @param quantityChange 库存变化量（正数增加，负数减少）
     * @return true 更新成功，false 更新失败
     */
    bool updateProductStock(int productId, int quantityChange);

signals:
    /**
     * @brief 数据库连接状态变化信号
     * @param connected 是否已连接
     */
    void connectionChanged(bool connected);
    
    /**
     * @brief 数据库错误信号
     * @param error 错误信息
     */
    void errorOccurred(const QString& error);

private:
    /**
     * @brief 私有构造函数（单例模式）
     * @param parent 父对象
     */
    explicit DbModel(QObject* parent = nullptr);
    
    // 禁止拷贝
    Q_DISABLE_COPY(DbModel)
    
    /**
     * @brief 执行 SQL 查询并返回结果
     * @param query SQL 查询对象
     * @return bool 执行是否成功
     */
    bool executeQuery(QSqlQuery& query);
    
    /**
     * @brief 从查询结果解析客户对象
     * @param query SQL 查询对象
     * @return Customer 客户对象
     */
    Customer parseCustomer(QSqlQuery& query);
    
    /**
     * @brief 从查询结果解析商品对象
     * @param query SQL 查询对象
     * @return Product 商品对象
     */
    Product parseProduct(QSqlQuery& query);
    
    /**
     * @brief 从查询结果解析管理员对象
     * @param query SQL 查询对象
     * @return Admin 管理员对象
     */
    Admin parseAdmin(QSqlQuery& query);
    
    /**
     * @brief 从查询结果解析订单对象
     * @param query SQL 查询对象
     * @return Order 订单对象
     */
    Order parseOrder(QSqlQuery& query);
    
    /**
     * @brief 从查询结果解析订单项对象
     * @param query SQL 查询对象
     * @return OrderItem 订单项对象
     */
    OrderItem parseOrderItem(QSqlQuery& query);
    
    /**
     * @brief 初始化 SQLite 数据库表结构
     * @return bool 初始化是否成功
     */
    bool initSqliteTables();

    QSqlDatabase m_db;          ///< 数据库连接对象
    QString m_lastError;        ///< 最后的错误信息
    static DbModel* m_instance; ///< 单例实例
};

#endif // DBMODEL_H
