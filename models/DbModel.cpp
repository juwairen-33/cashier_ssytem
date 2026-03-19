/**
 * @file DbModel.cpp
 * @brief 数据库操作模型类实现文件
 * @author Cashier System
 * @date 2026-03-19
 * 
 * 说明：实现所有数据库操作的底层逻辑
 */

#include "DbModel.h"
#include <QSqlRecord>
#include <QDebug>
#include <QDateTime>

// 静态成员初始化
DbModel* DbModel::m_instance = nullptr;

/**
 * @brief 获取单例实例
 */
DbModel* DbModel::instance() {
    if (m_instance == nullptr) {
        m_instance = new DbModel();
    }
    return m_instance;
}

/**
 * @brief 构造函数
 */
DbModel::DbModel(QObject* parent)
    : QObject(parent)
{
}

/**
 * @brief 析构函数
 */
DbModel::~DbModel() {
    disconnect();
}

// ==================== 数据库连接管理 ====================

/**
 * @brief 连接数据库
 */
bool DbModel::connect() {
    try {
        // 如果已连接，先断开
        if (m_db.isOpen()) {
            m_db.close();
        }
        
        // 检查是否已存在连接
        if (QSqlDatabase::contains(DbConfig::CONNECTION_NAME)) {
            m_db = QSqlDatabase::database(DbConfig::CONNECTION_NAME);
        } else {
            // 根据配置选择数据库类型
            if (DbConfig::USE_SQLITE) {
                // 使用 SQLite 数据库
                m_db = QSqlDatabase::addDatabase(DbConfig::SQLITE_TYPE, DbConfig::CONNECTION_NAME);
                m_db.setDatabaseName(DbConfig::SQLITE_DB_FILE);
                qDebug() << "使用 SQLite 数据库:" << DbConfig::SQLITE_DB_FILE;
            } else {
                // 使用 MySQL 数据库
                m_db = QSqlDatabase::addDatabase(DbConfig::DB_TYPE, DbConfig::CONNECTION_NAME);
                m_db.setHostName(DbConfig::HOST);
                m_db.setPort(DbConfig::PORT);
                m_db.setUserName(DbConfig::USERNAME);
                m_db.setPassword(DbConfig::PASSWORD);
                m_db.setDatabaseName(DbConfig::DATABASE_NAME);
                
                // 设置连接选项
                m_db.setConnectOptions(
                    QString("MYSQL_OPT_CONNECT_TIMEOUT=%1;MYSQL_OPT_RECONNECT=%2")
                    .arg(DbConfig::CONNECT_TIMEOUT / 1000)
                    .arg(DbConfig::AUTO_RECONNECT ? 1 : 0)
                );
                qDebug() << "使用 MySQL 数据库:" << DbConfig::DATABASE_NAME;
            }
        }
        
        // 尝试打开数据库
        if (!m_db.open()) {
            m_lastError = QString("数据库连接失败: %1").arg(m_db.lastError().text());
            qWarning() << m_lastError;
            emit errorOccurred(m_lastError);
            return false;
        }
        
        // SQLite 需要初始化表结构
        if (DbConfig::USE_SQLITE) {
            if (!initSqliteTables()) {
                m_lastError = "数据库表初始化失败";
                qWarning() << m_lastError;
                emit errorOccurred(m_lastError);
                return false;
            }
        }
        
        qDebug() << "数据库连接成功";
        emit connectionChanged(true);
        return true;
        
    } catch (const std::exception& e) {
        m_lastError = QString("数据库连接异常: %1").arg(e.what());
        qCritical() << m_lastError;
        emit errorOccurred(m_lastError);
        return false;
    }
}

/**
 * @brief 断开数据库连接
 */
void DbModel::disconnect() {
    if (m_db.isOpen()) {
        m_db.close();
        qDebug() << "数据库连接已断开";
        emit connectionChanged(false);
    }
}

/**
 * @brief 检查数据库是否已连接
 */
bool DbModel::isConnected() const {
    return m_db.isOpen() && m_db.isValid();
}

/**
 * @brief 获取最后的错误信息
 */
QString DbModel::lastError() const {
    return m_lastError;
}

// ==================== 管理员操作 ====================

/**
 * @brief 验证管理员登录
 */
Admin DbModel::validateAdmin(const QString& username, const QString& password) {
    if (!isConnected()) {
        m_lastError = "数据库未连接";
        emit errorOccurred(m_lastError);
        return Admin();
    }
    
    QSqlQuery query(m_db);
    query.prepare("SELECT id, username, password, create_time FROM admin WHERE username = ? AND password = ?");
    query.addBindValue(username);
    query.addBindValue(password);
    
    if (query.exec() && query.next()) {
        return parseAdmin(query);
    }
    
    m_lastError = "用户名或密码错误";
    return Admin();
}

/**
 * @brief 根据ID获取管理员
 */
Admin DbModel::getAdminById(int id) {
    if (!isConnected()) {
        m_lastError = "数据库未连接";
        emit errorOccurred(m_lastError);
        return Admin();
    }
    
    QSqlQuery query(m_db);
    query.prepare("SELECT id, username, password, create_time FROM admin WHERE id = ?");
    query.addBindValue(id);
    
    if (query.exec() && query.next()) {
        return parseAdmin(query);
    }
    
    return Admin();
}

/**
 * @brief 获取所有管理员
 */
QList<Admin> DbModel::getAllAdmins() {
    QList<Admin> admins;
    
    if (!isConnected()) {
        m_lastError = "数据库未连接";
        emit errorOccurred(m_lastError);
        return admins;
    }
    
    QSqlQuery query(m_db);
    if (query.exec("SELECT id, username, password, create_time FROM admin ORDER BY id")) {
        while (query.next()) {
            admins.append(parseAdmin(query));
        }
    }
    
    return admins;
}

// ==================== 客户操作 (CRUD) ====================

/**
 * @brief 添加客户
 */
bool DbModel::addCustomer(const Customer& customer) {
    if (!isConnected()) {
        m_lastError = "数据库未连接";
        emit errorOccurred(m_lastError);
        return false;
    }
    
    QSqlQuery query(m_db);
    // 检查表结构，如果没有 user_id 列则添加
    QSqlRecord record = m_db.record("customer");
    if (!record.contains("user_id")) {
        query.exec("ALTER TABLE customer ADD COLUMN user_id INTEGER");
    }
    
    query.prepare("INSERT INTO customer (user_id, name, phone) VALUES (?, ?, ?)");
    query.addBindValue(customer.userId());
    query.addBindValue(customer.name());
    query.addBindValue(customer.phone());
    
    if (query.exec()) {
        qDebug() << "客户添加成功:" << customer.name();
        return true;
    }
    
    m_lastError = QString("添加客户失败: %1").arg(query.lastError().text());
    qWarning() << m_lastError;
    emit errorOccurred(m_lastError);
    return false;
}

/**
 * @brief 更新客户信息
 */
bool DbModel::updateCustomer(const Customer& customer) {
    if (!isConnected()) {
        m_lastError = "数据库未连接";
        emit errorOccurred(m_lastError);
        return false;
    }
    
    if (!customer.isValid()) {
        m_lastError = "无效的客户ID";
        emit errorOccurred(m_lastError);
        return false;
    }
    
    QSqlQuery query(m_db);
    query.prepare("UPDATE customer SET user_id = ?, name = ?, phone = ? WHERE id = ?");
    query.addBindValue(customer.userId());
    query.addBindValue(customer.name());
    query.addBindValue(customer.phone());
    query.addBindValue(customer.id());
    
    if (query.exec()) {
        qDebug() << "客户更新成功: ID =" << customer.id();
        return true;
    }
    
    m_lastError = QString("更新客户失败: %1").arg(query.lastError().text());
    qWarning() << m_lastError;
    emit errorOccurred(m_lastError);
    return false;
}

/**
 * @brief 删除客户
 */
bool DbModel::deleteCustomer(int id) {
    if (!isConnected()) {
        m_lastError = "数据库未连接";
        emit errorOccurred(m_lastError);
        return false;
    }
    
    QSqlQuery query(m_db);
    query.prepare("DELETE FROM customer WHERE id = ?");
    query.addBindValue(id);
    
    if (query.exec()) {
        qDebug() << "客户删除成功: ID =" << id;
        return true;
    }
    
    m_lastError = QString("删除客户失败: %1").arg(query.lastError().text());
    qWarning() << m_lastError;
    emit errorOccurred(m_lastError);
    return false;
}

/**
 * @brief 根据ID获取客户
 */
Customer DbModel::getCustomerById(int id) {
    if (!isConnected()) {
        m_lastError = "数据库未连接";
        emit errorOccurred(m_lastError);
        return Customer();
    }
    
    QSqlQuery query(m_db);
    query.prepare("SELECT id, user_id, name, phone, create_time FROM customer WHERE id = ?");
    query.addBindValue(id);
    
    if (query.exec() && query.next()) {
        return parseCustomer(query);
    }
    
    return Customer();
}

/**
 * @brief 获取所有客户
 */
QList<Customer> DbModel::getAllCustomers() {
    QList<Customer> customers;
    
    if (!isConnected()) {
        m_lastError = "数据库未连接";
        emit errorOccurred(m_lastError);
        return customers;
    }
    
    QSqlQuery query(m_db);
    if (query.exec("SELECT id, user_id, name, phone, create_time FROM customer ORDER BY id DESC")) {
        while (query.next()) {
            customers.append(parseCustomer(query));
        }
    }
    
    return customers;
}

/**
 * @brief 搜索客户
 */
QList<Customer> DbModel::searchCustomers(const QString& keyword) {
    QList<Customer> customers;
    
    if (!isConnected()) {
        m_lastError = "数据库未连接";
        emit errorOccurred(m_lastError);
        return customers;
    }
    
    QSqlQuery query(m_db);
    query.prepare("SELECT id, user_id, name, phone, create_time FROM customer WHERE name LIKE ? OR phone LIKE ? OR user_id LIKE ? ORDER BY id DESC");
    QString pattern = QString("%%1%").arg(keyword);
    query.addBindValue(pattern);
    query.addBindValue(pattern);
    query.addBindValue(pattern);
    
    if (query.exec()) {
        while (query.next()) {
            customers.append(parseCustomer(query));
        }
    }
    
    return customers;
}

// ==================== 商品操作 (CRUD) ====================

/**
 * @brief 添加商品
 */
bool DbModel::addProduct(const Product& product) {
    if (!isConnected()) {
        m_lastError = "数据库未连接";
        emit errorOccurred(m_lastError);
        return false;
    }
    
    QSqlQuery query(m_db);
    // 检查表结构，如果没有 pinyin 列则添加
    QSqlRecord record = m_db.record("product");
    if (!record.contains("pinyin")) {
        query.exec("ALTER TABLE product ADD COLUMN pinyin TEXT");
    }
    
    query.prepare("INSERT INTO product (name, pinyin, price, stock) VALUES (?, ?, ?, ?)");
    query.addBindValue(product.name());
    query.addBindValue(product.pinyin());
    query.addBindValue(product.price());
    query.addBindValue(product.stock());
    
    if (query.exec()) {
        qDebug() << "商品添加成功:" << product.name();
        return true;
    }
    
    m_lastError = QString("添加商品失败: %1").arg(query.lastError().text());
    qWarning() << m_lastError;
    emit errorOccurred(m_lastError);
    return false;
}

/**
 * @brief 更新商品信息
 */
bool DbModel::updateProduct(const Product& product) {
    if (!isConnected()) {
        m_lastError = "数据库未连接";
        emit errorOccurred(m_lastError);
        return false;
    }
    
    if (!product.isValid()) {
        m_lastError = "无效的商品ID";
        emit errorOccurred(m_lastError);
        return false;
    }
    
    QSqlQuery query(m_db);
    query.prepare("UPDATE product SET name = ?, pinyin = ?, price = ?, stock = ? WHERE id = ?");
    query.addBindValue(product.name());
    query.addBindValue(product.pinyin());
    query.addBindValue(product.price());
    query.addBindValue(product.stock());
    query.addBindValue(product.id());
    
    if (query.exec()) {
        qDebug() << "商品更新成功: ID =" << product.id();
        return true;
    }
    
    m_lastError = QString("更新商品失败: %1").arg(query.lastError().text());
    qWarning() << m_lastError;
    emit errorOccurred(m_lastError);
    return false;
}

/**
 * @brief 删除商品
 */
bool DbModel::deleteProduct(int id) {
    if (!isConnected()) {
        m_lastError = "数据库未连接";
        emit errorOccurred(m_lastError);
        return false;
    }
    
    QSqlQuery query(m_db);
    query.prepare("DELETE FROM product WHERE id = ?");
    query.addBindValue(id);
    
    if (query.exec()) {
        qDebug() << "商品删除成功: ID =" << id;
        return true;
    }
    
    m_lastError = QString("删除商品失败: %1").arg(query.lastError().text());
    qWarning() << m_lastError;
    emit errorOccurred(m_lastError);
    return false;
}

/**
 * @brief 根据ID获取商品
 */
Product DbModel::getProductById(int id) {
    if (!isConnected()) {
        m_lastError = "数据库未连接";
        emit errorOccurred(m_lastError);
        return Product();
    }
    
    QSqlQuery query(m_db);
    query.prepare("SELECT id, name, pinyin, price, stock, create_time FROM product WHERE id = ?");
    query.addBindValue(id);
    
    if (query.exec() && query.next()) {
        return parseProduct(query);
    }
    
    return Product();
}

/**
 * @brief 获取所有商品
 */
QList<Product> DbModel::getAllProducts() {
    QList<Product> products;
    
    if (!isConnected()) {
        m_lastError = "数据库未连接";
        emit errorOccurred(m_lastError);
        return products;
    }
    
    QSqlQuery query(m_db);
    if (query.exec("SELECT id, name, pinyin, price, stock, create_time FROM product ORDER BY id DESC")) {
        while (query.next()) {
            products.append(parseProduct(query));
        }
    }
    
    return products;
}

/**
 * @brief 搜索商品（支持ID、名称、拼音）
 */
QList<Product> DbModel::searchProducts(const QString& keyword) {
    QList<Product> products;
    
    if (!isConnected()) {
        m_lastError = "数据库未连接";
        emit errorOccurred(m_lastError);
        return products;
    }
    
    QSqlQuery query(m_db);
    QString pattern = QString("%%1%").arg(keyword);
    
    // 检查是否是数字（按ID搜索）
    bool isNumber = false;
    int id = keyword.toInt(&isNumber);
    
    if (isNumber && id > 0) {
        // 按ID精确搜索
        query.prepare("SELECT id, name, pinyin, price, stock, create_time FROM product WHERE id = ? ORDER BY id DESC");
        query.addBindValue(id);
    } else {
        // 按名称或拼音模糊搜索
        query.prepare("SELECT id, name, pinyin, price, stock, create_time FROM product WHERE name LIKE ? OR pinyin LIKE ? ORDER BY id DESC");
        query.addBindValue(pattern);
        query.addBindValue(pattern);
    }
    
    if (query.exec()) {
        while (query.next()) {
            products.append(parseProduct(query));
        }
    }
    
    return products;
}

// ==================== 订单操作 (CRUD) ====================

/**
 * @brief 创建订单
 */
bool DbModel::createOrder(Order& order) {
    if (!isConnected()) {
        m_lastError = "数据库未连接";
        emit errorOccurred(m_lastError);
        return false;
    }
    
    // 开始事务
    if (!m_db.transaction()) {
        m_lastError = "开始事务失败";
        emit errorOccurred(m_lastError);
        return false;
    }
    
    QSqlQuery query(m_db);
    
    // 插入订单主表
    query.prepare("INSERT INTO orders (customer_id, customer_name, total_amount, status, remark) VALUES (?, ?, ?, ?, ?)");
    query.addBindValue(order.customerId());
    query.addBindValue(order.customerName());
    query.addBindValue(order.totalAmount());
    query.addBindValue(static_cast<int>(order.status()));
    query.addBindValue(order.remark());
    
    if (!query.exec()) {
        m_db.rollback();
        m_lastError = QString("创建订单失败: %1").arg(query.lastError().text());
        qWarning() << m_lastError;
        emit errorOccurred(m_lastError);
        return false;
    }
    
    // 获取订单ID
    int orderId = query.lastInsertId().toInt();
    order.setId(orderId);
    
    // 插入订单项并更新库存
    for (auto& item : order.items()) {
        item.setOrderId(orderId);
        
        query.prepare("INSERT INTO order_item (order_id, product_id, product_name, price, quantity) VALUES (?, ?, ?, ?, ?)");
        query.addBindValue(orderId);
        query.addBindValue(item.productId());
        query.addBindValue(item.productName());
        query.addBindValue(item.price());
        query.addBindValue(item.quantity());
        
        if (!query.exec()) {
            m_db.rollback();
            m_lastError = QString("添加订单项失败: %1").arg(query.lastError().text());
            qWarning() << m_lastError;
            emit errorOccurred(m_lastError);
            return false;
        }
        
        item.setId(query.lastInsertId().toInt());
        
        // 减少库存
        if (!updateProductStock(item.productId(), -item.quantity())) {
            m_db.rollback();
            return false;
        }
    }
    
    // 提交事务
    if (!m_db.commit()) {
        m_db.rollback();
        m_lastError = "提交事务失败";
        emit errorOccurred(m_lastError);
        return false;
    }
    
    qDebug() << "订单创建成功: ID =" << orderId;
    return true;
}

/**
 * @brief 更新订单状态
 */
bool DbModel::updateOrderStatus(int orderId, OrderStatus status) {
    if (!isConnected()) {
        m_lastError = "数据库未连接";
        emit errorOccurred(m_lastError);
        return false;
    }
    
    QSqlQuery query(m_db);
    query.prepare("UPDATE orders SET status = ? WHERE id = ?");
    query.addBindValue(static_cast<int>(status));
    query.addBindValue(orderId);
    
    if (query.exec()) {
        qDebug() << "订单状态更新成功: ID =" << orderId;
        return true;
    }
    
    m_lastError = QString("更新订单状态失败: %1").arg(query.lastError().text());
    qWarning() << m_lastError;
    emit errorOccurred(m_lastError);
    return false;
}

/**
 * @brief 取消订单
 */
bool DbModel::cancelOrder(int orderId) {
    if (!isConnected()) {
        m_lastError = "数据库未连接";
        emit errorOccurred(m_lastError);
        return false;
    }
    
    // 开始事务
    if (!m_db.transaction()) {
        m_lastError = "开始事务失败";
        emit errorOccurred(m_lastError);
        return false;
    }
    
    // 获取订单项以恢复库存
    QList<OrderItem> items = getOrderItems(orderId);
    
    // 恢复库存
    for (const auto& item : items) {
        if (!updateProductStock(item.productId(), item.quantity())) {
            m_db.rollback();
            return false;
        }
    }
    
    // 更新订单状态
    QSqlQuery query(m_db);
    query.prepare("UPDATE orders SET status = ? WHERE id = ?");
    query.addBindValue(static_cast<int>(OrderStatus::Cancelled));
    query.addBindValue(orderId);
    
    if (!query.exec()) {
        m_db.rollback();
        m_lastError = QString("取消订单失败: %1").arg(query.lastError().text());
        qWarning() << m_lastError;
        emit errorOccurred(m_lastError);
        return false;
    }
    
    // 提交事务
    if (!m_db.commit()) {
        m_db.rollback();
        m_lastError = "提交事务失败";
        emit errorOccurred(m_lastError);
        return false;
    }
    
    qDebug() << "订单取消成功: ID =" << orderId;
    return true;
}

/**
 * @brief 根据ID获取订单
 */
Order DbModel::getOrderById(int id) {
    Order order;
    
    if (!isConnected()) {
        m_lastError = "数据库未连接";
        emit errorOccurred(m_lastError);
        return order;
    }
    
    QSqlQuery query(m_db);
    query.prepare("SELECT id, customer_id, customer_name, total_amount, status, remark, create_time FROM orders WHERE id = ?");
    query.addBindValue(id);
    
    if (query.exec() && query.next()) {
        order = parseOrder(query);
        order.setItems(getOrderItems(id));
    }
    
    return order;
}

/**
 * @brief 获取所有订单
 */
QList<Order> DbModel::getAllOrders() {
    QList<Order> orders;
    
    if (!isConnected()) {
        m_lastError = "数据库未连接";
        emit errorOccurred(m_lastError);
        return orders;
    }
    
    QSqlQuery query(m_db);
    if (query.exec("SELECT id, customer_id, customer_name, total_amount, status, remark, create_time FROM orders ORDER BY id DESC")) {
        while (query.next()) {
            Order order = parseOrder(query);
            order.setItems(getOrderItems(order.id()));
            orders.append(order);
        }
    }
    
    return orders;
}

/**
 * @brief 根据客户ID获取订单
 */
QList<Order> DbModel::getOrdersByCustomerId(int customerId) {
    QList<Order> orders;
    
    if (!isConnected()) {
        m_lastError = "数据库未连接";
        emit errorOccurred(m_lastError);
        return orders;
    }
    
    QSqlQuery query(m_db);
    query.prepare("SELECT id, customer_id, customer_name, total_amount, status, remark, create_time FROM orders WHERE customer_id = ? ORDER BY id DESC");
    query.addBindValue(customerId);
    
    if (query.exec()) {
        while (query.next()) {
            Order order = parseOrder(query);
            order.setItems(getOrderItems(order.id()));
            orders.append(order);
        }
    }
    
    return orders;
}

/**
 * @brief 搜索订单
 */
QList<Order> DbModel::searchOrders(const QString& keyword) {
    QList<Order> orders;
    
    if (!isConnected()) {
        m_lastError = "数据库未连接";
        emit errorOccurred(m_lastError);
        return orders;
    }
    
    QSqlQuery query(m_db);
    query.prepare("SELECT id, customer_id, customer_name, total_amount, status, remark, create_time FROM orders WHERE customer_name LIKE ? ORDER BY id DESC");
    QString pattern = QString("%%1%").arg(keyword);
    query.addBindValue(pattern);
    
    if (query.exec()) {
        while (query.next()) {
            Order order = parseOrder(query);
            order.setItems(getOrderItems(order.id()));
            orders.append(order);
        }
    }
    
    return orders;
}

/**
 * @brief 获取订单项列表
 */
QList<OrderItem> DbModel::getOrderItems(int orderId) {
    QList<OrderItem> items;
    
    QSqlQuery query(m_db);
    query.prepare("SELECT id, order_id, product_id, product_name, price, quantity FROM order_item WHERE order_id = ?");
    query.addBindValue(orderId);
    
    if (query.exec()) {
        while (query.next()) {
            items.append(parseOrderItem(query));
        }
    }
    
    return items;
}

/**
 * @brief 更新商品库存
 */
bool DbModel::updateProductStock(int productId, int quantityChange) {
    QSqlQuery query(m_db);
    query.prepare("UPDATE product SET stock = stock + ? WHERE id = ?");
    query.addBindValue(quantityChange);
    query.addBindValue(productId);
    
    if (!query.exec()) {
        m_lastError = QString("更新库存失败: %1").arg(query.lastError().text());
        qWarning() << m_lastError;
        emit errorOccurred(m_lastError);
        return false;
    }
    
    return true;
}

// ==================== 私有辅助方法 ====================

/**
 * @brief 执行 SQL 查询
 */
bool DbModel::executeQuery(QSqlQuery& query) {
    if (!query.exec()) {
        m_lastError = QString("SQL执行失败: %1").arg(query.lastError().text());
        qWarning() << m_lastError;
        emit errorOccurred(m_lastError);
        return false;
    }
    return true;
}

/**
 * @brief 解析客户对象
 */
Customer DbModel::parseCustomer(QSqlQuery& query) {
    Customer customer;
    customer.setId(query.value("id").toInt());
    customer.setUserId(query.value("user_id").toInt());
    customer.setName(query.value("name").toString());
    customer.setPhone(query.value("phone").toString());
    customer.setCreateTime(query.value("create_time").toDateTime());
    return customer;
}

/**
 * @brief 解析商品对象
 */
Product DbModel::parseProduct(QSqlQuery& query) {
    Product product;
    product.setId(query.value("id").toInt());
    product.setName(query.value("name").toString());
    product.setPinyin(query.value("pinyin").toString());
    product.setPrice(query.value("price").toDouble());
    product.setStock(query.value("stock").toInt());
    product.setCreateTime(query.value("create_time").toDateTime());
    return product;
}

/**
 * @brief 解析管理员对象
 */
Admin DbModel::parseAdmin(QSqlQuery& query) {
    Admin admin;
    admin.setId(query.value("id").toInt());
    admin.setUsername(query.value("username").toString());
    admin.setPassword(query.value("password").toString());
    admin.setCreateTime(query.value("create_time").toDateTime());
    return admin;
}

/**
 * @brief 初始化 SQLite 数据库表结构
 */
bool DbModel::initSqliteTables() {
    QSqlQuery query(m_db);
    
    // 创建管理员表
    if (!query.exec(
        "CREATE TABLE IF NOT EXISTS admin ("
        "id INTEGER PRIMARY KEY AUTOINCREMENT, "
        "username TEXT UNIQUE NOT NULL, "
        "password TEXT NOT NULL, "
        "create_time DATETIME DEFAULT CURRENT_TIMESTAMP, "
        "update_time DATETIME DEFAULT CURRENT_TIMESTAMP"
        ")")) {
        m_lastError = QString("创建管理员表失败: %1").arg(query.lastError().text());
        qWarning() << m_lastError;
        return false;
    }
    
    // 插入默认管理员账号（如果不存在）
    query.prepare("INSERT OR IGNORE INTO admin (username, password) VALUES (?, ?)");
    query.addBindValue("admin");
    query.addBindValue("admin");
    if (!query.exec()) {
        qWarning() << "插入默认管理员失败:" << query.lastError().text();
    }
    
    // 创建客户表
    if (!query.exec(
        "CREATE TABLE IF NOT EXISTS customer ("
        "id INTEGER PRIMARY KEY AUTOINCREMENT, "
        "user_id INTEGER UNIQUE, "
        "name TEXT NOT NULL, "
        "phone TEXT, "
        "create_time DATETIME DEFAULT CURRENT_TIMESTAMP, "
        "update_time DATETIME DEFAULT CURRENT_TIMESTAMP"
        ")")) {
        m_lastError = QString("创建客户表失败: %1").arg(query.lastError().text());
        qWarning() << m_lastError;
        return false;
    }
    
    // 创建商品表
    if (!query.exec(
        "CREATE TABLE IF NOT EXISTS product ("
        "id INTEGER PRIMARY KEY AUTOINCREMENT, "
        "name TEXT NOT NULL, "
        "pinyin TEXT, "
        "price REAL NOT NULL DEFAULT 0, "
        "stock INTEGER NOT NULL DEFAULT 0, "
        "create_time DATETIME DEFAULT CURRENT_TIMESTAMP, "
        "update_time DATETIME DEFAULT CURRENT_TIMESTAMP"
        ")")) {
        m_lastError = QString("创建商品表失败: %1").arg(query.lastError().text());
        qWarning() << m_lastError;
        return false;
    }
    
    // 创建订单表
    if (!query.exec(
        "CREATE TABLE IF NOT EXISTS orders ("
        "id INTEGER PRIMARY KEY AUTOINCREMENT, "
        "customer_id INTEGER NOT NULL, "
        "customer_name TEXT NOT NULL, "
        "total_amount REAL NOT NULL DEFAULT 0, "
        "status INTEGER NOT NULL DEFAULT 0, "
        "remark TEXT, "
        "create_time DATETIME DEFAULT CURRENT_TIMESTAMP, "
        "update_time DATETIME DEFAULT CURRENT_TIMESTAMP"
        ")")) {
        m_lastError = QString("创建订单表失败: %1").arg(query.lastError().text());
        qWarning() << m_lastError;
        return false;
    }
    
    // 创建订单项表
    if (!query.exec(
        "CREATE TABLE IF NOT EXISTS order_item ("
        "id INTEGER PRIMARY KEY AUTOINCREMENT, "
        "order_id INTEGER NOT NULL, "
        "product_id INTEGER NOT NULL, "
        "product_name TEXT NOT NULL, "
        "price REAL NOT NULL, "
        "quantity INTEGER NOT NULL, "
        "create_time DATETIME DEFAULT CURRENT_TIMESTAMP, "
        "FOREIGN KEY(order_id) REFERENCES orders(id)"
        ")")) {
        m_lastError = QString("创建订单项表失败: %1").arg(query.lastError().text());
        qWarning() << m_lastError;
        return false;
    }
    
    qDebug() << "SQLite 数据库表初始化成功";
    return true;
}

/**
 * @brief 解析订单对象
 */
Order DbModel::parseOrder(QSqlQuery& query) {
    Order order;
    order.setId(query.value("id").toInt());
    order.setCustomerId(query.value("customer_id").toInt());
    order.setCustomerName(query.value("customer_name").toString());
    order.setTotalAmount(query.value("total_amount").toDouble());
    order.setStatus(static_cast<OrderStatus>(query.value("status").toInt()));
    order.setRemark(query.value("remark").toString());
    order.setCreateTime(query.value("create_time").toDateTime());
    return order;
}

/**
 * @brief 解析订单项对象
 */
OrderItem DbModel::parseOrderItem(QSqlQuery& query) {
    OrderItem item;
    item.setId(query.value("id").toInt());
    item.setOrderId(query.value("order_id").toInt());
    item.setProductId(query.value("product_id").toInt());
    item.setProductName(query.value("product_name").toString());
    item.setPrice(query.value("price").toDouble());
    item.setQuantity(query.value("quantity").toInt());
    return item;
}
