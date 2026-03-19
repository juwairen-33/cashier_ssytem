/**
 * @file CashierViewModel.cpp
 * @brief 收银系统视图模型类实现文件
 * @author Cashier System
 * @date 2026-03-19
 * 
 * 说明：实现 ViewModel 层的所有业务逻辑
 */

#include "CashierViewModel.h"
#include <QDebug>
#include <QJsonDocument>
#include <QJsonArray>

// ==================== CustomerListModel 实现 ====================

/**
 * @brief 构造函数
 */
CustomerListModel::CustomerListModel(QObject* parent)
    : QAbstractListModel(parent)
{
}

/**
 * @brief 获取行数
 */
int CustomerListModel::rowCount(const QModelIndex& parent) const {
    Q_UNUSED(parent)
    return m_customers.count();
}

/**
 * @brief 获取数据
 */
QVariant CustomerListModel::data(const QModelIndex& index, int role) const {
    if (!index.isValid() || index.row() >= m_customers.count()) {
        return QVariant();
    }
    
    const Customer& customer = m_customers[index.row()];
    
    switch (role) {
    case IdRole:
        return customer.id();
    case UserIdRole:
        return customer.userId();
    case NameRole:
        return customer.name();
    case PhoneRole:
        return customer.phone();
    case CreateTimeRole:
        return customer.createTime().toString("yyyy-MM-dd hh:mm:ss");
    default:
        return QVariant();
    }
}

/**
 * @brief 获取角色名称
 */
QHash<int, QByteArray> CustomerListModel::roleNames() const {
    QHash<int, QByteArray> roles;
    roles[IdRole] = "customerId";
    roles[UserIdRole] = "customerUserId";
    roles[NameRole] = "customerName";
    roles[PhoneRole] = "customerPhone";
    roles[CreateTimeRole] = "customerCreateTime";
    return roles;
}

/**
 * @brief 设置客户列表
 */
void CustomerListModel::setCustomers(const QList<Customer>& customers) {
    beginResetModel();
    m_customers = customers;
    endResetModel();
}

/**
 * @brief 获取指定索引的客户
 */
Customer CustomerListModel::getCustomerAt(int index) const {
    if (index >= 0 && index < m_customers.count()) {
        return m_customers[index];
    }
    return Customer();
}

// ==================== ProductListModel 实现 ====================

/**
 * @brief 构造函数
 */
ProductListModel::ProductListModel(QObject* parent)
    : QAbstractListModel(parent)
{
}

/**
 * @brief 获取行数
 */
int ProductListModel::rowCount(const QModelIndex& parent) const {
    Q_UNUSED(parent)
    return m_products.count();
}

/**
 * @brief 获取数据
 */
QVariant ProductListModel::data(const QModelIndex& index, int role) const {
    if (!index.isValid() || index.row() >= m_products.count()) {
        return QVariant();
    }
    
    const Product& product = m_products[index.row()];
    
    switch (role) {
    case IdRole:
        return product.id();
    case NameRole:
        return product.name();
    case PinyinRole:
        return product.pinyin();
    case PriceRole:
        return QString::number(product.price(), 'f', 2);
    case StockRole:
        return product.stock();
    case CreateTimeRole:
        return product.createTime().toString("yyyy-MM-dd hh:mm:ss");
    default:
        return QVariant();
    }
}

/**
 * @brief 获取角色名称
 */
QHash<int, QByteArray> ProductListModel::roleNames() const {
    QHash<int, QByteArray> roles;
    roles[IdRole] = "productId";
    roles[NameRole] = "productName";
    roles[PinyinRole] = "productPinyin";
    roles[PriceRole] = "productPrice";
    roles[StockRole] = "productStock";
    roles[CreateTimeRole] = "productCreateTime";
    return roles;
}

/**
 * @brief 设置商品列表
 */
void ProductListModel::setProducts(const QList<Product>& products) {
    beginResetModel();
    m_products = products;
    endResetModel();
}

/**
 * @brief 获取指定索引的商品
 */
Product ProductListModel::getProductAt(int index) const {
    if (index >= 0 && index < m_products.count()) {
        return m_products[index];
    }
    return Product();
}

// ==================== OrderListModel 实现 ====================

/**
 * @brief 构造函数
 */
OrderListModel::OrderListModel(QObject* parent)
    : QAbstractListModel(parent)
{
}

/**
 * @brief 获取行数
 */
int OrderListModel::rowCount(const QModelIndex& parent) const {
    Q_UNUSED(parent)
    return m_orders.count();
}

/**
 * @brief 获取数据
 */
QVariant OrderListModel::data(const QModelIndex& index, int role) const {
    if (!index.isValid() || index.row() >= m_orders.count()) {
        return QVariant();
    }
    
    const Order& order = m_orders[index.row()];
    
    switch (role) {
    case IdRole:
        return order.id();
    case CustomerIdRole:
        return order.customerId();
    case CustomerNameRole:
        return order.customerName();
    case TotalAmountRole:
        return QString::number(order.totalAmount(), 'f', 2);
    case StatusRole:
        return static_cast<int>(order.status());
    case StatusTextRole:
        return order.statusText();
    case RemarkRole:
        return order.remark();
    case CreateTimeRole:
        return order.createTime().toString("yyyy-MM-dd hh:mm:ss");
    default:
        return QVariant();
    }
}

/**
 * @brief 获取角色名称
 */
QHash<int, QByteArray> OrderListModel::roleNames() const {
    QHash<int, QByteArray> roles;
    roles[IdRole] = "orderId";
    roles[CustomerIdRole] = "orderCustomerId";
    roles[CustomerNameRole] = "orderCustomerName";
    roles[TotalAmountRole] = "orderTotalAmount";
    roles[StatusRole] = "orderStatus";
    roles[StatusTextRole] = "orderStatusText";
    roles[RemarkRole] = "orderRemark";
    roles[CreateTimeRole] = "orderCreateTime";
    return roles;
}

/**
 * @brief 设置订单列表
 */
void OrderListModel::setOrders(const QList<Order>& orders) {
    beginResetModel();
    m_orders = orders;
    endResetModel();
}

/**
 * @brief 获取指定索引的订单
 */
Order OrderListModel::getOrderAt(int index) const {
    if (index >= 0 && index < m_orders.count()) {
        return m_orders[index];
    }
    return Order();
}

// ==================== CashierViewModel 实现 ====================

// 静态成员初始化
CashierViewModel* CashierViewModel::m_instance = nullptr;

/**
 * @brief 获取单例实例
 */
CashierViewModel* CashierViewModel::instance() {
    if (m_instance == nullptr) {
        m_instance = new CashierViewModel();
    }
    return m_instance;
}

/**
 * @brief 构造函数
 */
CashierViewModel::CashierViewModel(QObject* parent)
    : QObject(parent)
    , m_dbModel(nullptr)
    , m_isLoggedIn(false)
    , m_dbConnected(false)
    , m_customerModel(new CustomerListModel(this))
    , m_productModel(new ProductListModel(this))
    , m_orderModel(new OrderListModel(this))
{
    m_dbModel = DbModel::instance();
    setupConnections();
}

/**
 * @brief 析构函数
 */
CashierViewModel::~CashierViewModel() {
}

/**
 * @brief 初始化信号连接
 */
void CashierViewModel::setupConnections() {
    // 连接数据库模型的信号
    connect(m_dbModel, &DbModel::connectionChanged, this, [this](bool connected) {
        m_dbConnected = connected;
        emit dbConnectionChanged(connected);
        
        if (connected) {
            emit operationSuccess("数据库连接成功");
        } else {
            emit operationFailed("数据库连接断开");
        }
    });
    
    connect(m_dbModel, &DbModel::errorOccurred, this, [this](const QString& error) {
        emit operationFailed(error);
    });
}

// ==================== 公共接口实现 ====================

/**
 * @brief 初始化系统
 */
bool CashierViewModel::initialize() {
    qDebug() << "正在初始化收银系统...";
    
    // 连接数据库
    if (!m_dbModel->connect()) {
        emit operationFailed("数据库连接失败: " + m_dbModel->lastError());
        return false;
    }
    
    m_dbConnected = true;
    qDebug() << "系统初始化完成";
    return true;
}

// ==================== 登录相关实现 ====================

/**
 * @brief 管理员登录
 */
bool CashierViewModel::login(const QString& username, const QString& password) {
    // 参数验证
    if (username.isEmpty()) {
        emit operationFailed("用户名不能为空");
        return false;
    }
    
    if (password.isEmpty()) {
        emit operationFailed("密码不能为空");
        return false;
    }
    
    // 检查数据库连接
    if (!m_dbConnected) {
        emit operationFailed("数据库未连接");
        return false;
    }
    
    // 调用 Model 层验证
    Admin admin = m_dbModel->validateAdmin(username, password);
    
    if (admin.isValid()) {
        m_currentAdmin = admin;
        m_isLoggedIn = true;
        
        emit loginStatusChanged(true);
        emit adminChanged();
        emit operationSuccess("登录成功，欢迎 " + username);
        
        qDebug() << "管理员登录成功:" << username;
        return true;
    }
    
    emit operationFailed("登录失败: 用户名或密码错误");
    return false;
}

/**
 * @brief 管理员登出
 */
void CashierViewModel::logout() {
    m_currentAdmin = Admin();
    m_isLoggedIn = false;
    
    emit loginStatusChanged(false);
    emit adminChanged();
    emit operationSuccess("已成功登出");
    
    qDebug() << "管理员已登出";
}

// ==================== 客户管理实现 ====================

/**
 * @brief 添加客户
 */
bool CashierViewModel::addCustomer(int userId, const QString& name, const QString& phone) {
    // 参数验证
    if (name.isEmpty()) {
        emit operationFailed("客户姓名不能为空");
        return false;
    }
    
    // 创建客户对象
    Customer customer;
    customer.setUserId(userId);
    customer.setName(name);
    customer.setPhone(phone);
    
    // 调用 Model 层添加
    if (m_dbModel->addCustomer(customer)) {
        emit operationSuccess("客户添加成功");
        refreshCustomers();
        return true;
    }
    
    emit operationFailed("客户添加失败: " + m_dbModel->lastError());
    return false;
}

/**
 * @brief 更新客户
 */
bool CashierViewModel::updateCustomer(int id, int userId, const QString& name, const QString& phone) {
    // 参数验证
    if (id <= 0) {
        emit operationFailed("无效的客户ID");
        return false;
    }
    
    if (name.isEmpty()) {
        emit operationFailed("客户姓名不能为空");
        return false;
    }
    
    // 创建客户对象
    Customer customer;
    customer.setId(id);
    customer.setUserId(userId);
    customer.setName(name);
    customer.setPhone(phone);
    
    // 调用 Model 层更新
    if (m_dbModel->updateCustomer(customer)) {
        emit operationSuccess("客户信息更新成功");
        refreshCustomers();
        return true;
    }
    
    emit operationFailed("客户更新失败: " + m_dbModel->lastError());
    return false;
}

/**
 * @brief 删除客户
 */
bool CashierViewModel::deleteCustomer(int id) {
    if (id <= 0) {
        emit operationFailed("无效的客户ID");
        return false;
    }
    
    if (m_dbModel->deleteCustomer(id)) {
        emit operationSuccess("客户删除成功");
        refreshCustomers();
        return true;
    }
    
    emit operationFailed("客户删除失败: " + m_dbModel->lastError());
    return false;
}

/**
 * @brief 刷新客户列表
 */
void CashierViewModel::refreshCustomers() {
    QList<Customer> customers = m_dbModel->getAllCustomers();
    m_customerModel->setCustomers(customers);
    emit customersUpdated();
    qDebug() << "客户列表已刷新，共" << customers.count() << "条记录";
}

/**
 * @brief 搜索客户
 */
void CashierViewModel::searchCustomers(const QString& keyword) {
    if (keyword.isEmpty()) {
        refreshCustomers();
        return;
    }
    
    QList<Customer> customers = m_dbModel->searchCustomers(keyword);
    m_customerModel->setCustomers(customers);
    emit customersUpdated();
    qDebug() << "客户搜索完成，找到" << customers.count() << "条记录";
}

// ==================== 商品管理实现 ====================

/**
 * @brief 添加商品
 */
bool CashierViewModel::addProduct(const QString& name, const QString& pinyin, double price, int stock) {
    // 参数验证
    if (name.isEmpty()) {
        emit operationFailed("商品名称不能为空");
        return false;
    }
    
    if (price < 0) {
        emit operationFailed("商品价格不能为负数");
        return false;
    }
    
    if (stock < 0) {
        emit operationFailed("库存数量不能为负数");
        return false;
    }
    
    // 创建商品对象
    Product product;
    product.setName(name);
    product.setPinyin(pinyin);
    product.setPrice(price);
    product.setStock(stock);
    
    // 调用 Model 层添加
    if (m_dbModel->addProduct(product)) {
        emit operationSuccess("商品添加成功");
        refreshProducts();
        return true;
    }
    
    emit operationFailed("商品添加失败: " + m_dbModel->lastError());
    return false;
}

/**
 * @brief 更新商品
 */
bool CashierViewModel::updateProduct(int id, const QString& name, const QString& pinyin, double price, int stock) {
    // 参数验证
    if (id <= 0) {
        emit operationFailed("无效的商品ID");
        return false;
    }
    
    if (name.isEmpty()) {
        emit operationFailed("商品名称不能为空");
        return false;
    }
    
    if (price < 0) {
        emit operationFailed("商品价格不能为负数");
        return false;
    }
    
    if (stock < 0) {
        emit operationFailed("库存数量不能为负数");
        return false;
    }
    
    // 创建商品对象
    Product product;
    product.setId(id);
    product.setName(name);
    product.setPinyin(pinyin);
    product.setPrice(price);
    product.setStock(stock);
    
    // 调用 Model 层更新
    if (m_dbModel->updateProduct(product)) {
        emit operationSuccess("商品信息更新成功");
        refreshProducts();
        return true;
    }
    
    emit operationFailed("商品更新失败: " + m_dbModel->lastError());
    return false;
}

/**
 * @brief 删除商品
 */
bool CashierViewModel::deleteProduct(int id) {
    if (id <= 0) {
        emit operationFailed("无效的商品ID");
        return false;
    }
    
    if (m_dbModel->deleteProduct(id)) {
        emit operationSuccess("商品删除成功");
        refreshProducts();
        return true;
    }
    
    emit operationFailed("商品删除失败: " + m_dbModel->lastError());
    return false;
}

/**
 * @brief 刷新商品列表
 */
void CashierViewModel::refreshProducts() {
    QList<Product> products = m_dbModel->getAllProducts();
    m_productModel->setProducts(products);
    emit productsUpdated();
    qDebug() << "商品列表已刷新，共" << products.count() << "条记录";
}

/**
 * @brief 搜索商品
 */
void CashierViewModel::searchProducts(const QString& keyword) {
    if (keyword.isEmpty()) {
        refreshProducts();
        return;
    }
    
    QList<Product> products = m_dbModel->searchProducts(keyword);
    m_productModel->setProducts(products);
    emit productsUpdated();
    qDebug() << "商品搜索完成，找到" << products.count() << "条记录";
}

// ==================== 订单管理实现 ====================

/**
 * @brief 创建订单
 */
bool CashierViewModel::createOrder(int customerId, const QString& customerName, const QString& itemsJson, const QString& remark) {
    // 参数验证
    if (customerId <= 0) {
        emit operationFailed("请选择客户");
        return false;
    }
    
    if (itemsJson.isEmpty()) {
        emit operationFailed("请添加商品");
        return false;
    }
    
    // 解析订单项 JSON
    QJsonDocument doc = QJsonDocument::fromJson(itemsJson.toUtf8());
    if (!doc.isArray()) {
        emit operationFailed("订单数据格式错误");
        return false;
    }
    
    QJsonArray itemsArray = doc.array();
    if (itemsArray.isEmpty()) {
        emit operationFailed("请添加商品");
        return false;
    }
    
    // 创建订单对象
    Order order;
    order.setCustomerId(customerId);
    order.setCustomerName(customerName);
    order.setRemark(remark);
    order.setStatus(OrderStatus::Pending);
    
    // 添加订单项
    for (const QJsonValue& val : itemsArray) {
        QJsonObject obj = val.toObject();
        OrderItem item;
        item.setProductId(obj["productId"].toInt());
        item.setProductName(obj["productName"].toString());
        item.setPrice(obj["price"].toDouble());
        item.setQuantity(obj["quantity"].toInt());
        order.addItem(item);
    }
    
    // 计算总金额
    order.calculateTotal();
    
    // 调用 Model 层创建订单
    if (m_dbModel->createOrder(order)) {
        emit operationSuccess("订单创建成功");
        refreshOrders();
        refreshProducts(); // 刷新商品列表更新库存显示
        return true;
    }
    
    emit operationFailed("订单创建失败: " + m_dbModel->lastError());
    return false;
}

/**
 * @brief 完成订单
 */
bool CashierViewModel::completeOrder(int orderId) {
    if (orderId <= 0) {
        emit operationFailed("无效的订单ID");
        return false;
    }
    
    if (m_dbModel->updateOrderStatus(orderId, OrderStatus::Completed)) {
        emit operationSuccess("订单已完成");
        refreshOrders();
        return true;
    }
    
    emit operationFailed("完成订单失败: " + m_dbModel->lastError());
    return false;
}

/**
 * @brief 取消订单
 */
bool CashierViewModel::cancelOrder(int orderId) {
    if (orderId <= 0) {
        emit operationFailed("无效的订单ID");
        return false;
    }
    
    if (m_dbModel->cancelOrder(orderId)) {
        emit operationSuccess("订单已取消，库存已恢复");
        refreshOrders();
        refreshProducts(); // 刷新商品列表更新库存显示
        return true;
    }
    
    emit operationFailed("取消订单失败: " + m_dbModel->lastError());
    return false;
}

/**
 * @brief 刷新订单列表
 */
void CashierViewModel::refreshOrders() {
    QList<Order> orders = m_dbModel->getAllOrders();
    m_orderModel->setOrders(orders);
    emit ordersUpdated();
    qDebug() << "订单列表已刷新，共" << orders.count() << "条记录";
}

/**
 * @brief 搜索订单
 */
void CashierViewModel::searchOrders(const QString& keyword) {
    if (keyword.isEmpty()) {
        refreshOrders();
        return;
    }
    
    QList<Order> orders = m_dbModel->searchOrders(keyword);
    m_orderModel->setOrders(orders);
    emit ordersUpdated();
    qDebug() << "订单搜索完成，找到" << orders.count() << "条记录";
}

/**
 * @brief 获取订单详情
 */
QVariant CashierViewModel::getOrderDetail(int orderId) const {
    Order order = m_dbModel->getOrderById(orderId);
    return QVariant::fromValue(order.toJson());
}

/**
 * @brief 获取最后的错误信息
 */
QString CashierViewModel::lastError() const {
    return m_dbModel->lastError();
}
