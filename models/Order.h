/**
 * @file Order.h
 * @brief 订单数据模型类
 * @author Cashier System
 * @date 2026-03-19
 * 
 * 说明：定义订单的数据结构，包含订单基本信息和订单项列表
 */

#ifndef ORDER_H
#define ORDER_H

#include <QString>
#include <QDateTime>
#include <QJsonObject>
#include <QList>
#include <QVariant>
#include "OrderItem.h"

/**
 * @brief 订单状态枚举
 */
enum class OrderStatus {
    Pending = 0,    ///< 待处理
    Completed = 1,  ///< 已完成
    Cancelled = 2   ///< 已取消
};

/**
 * @class Order
 * @brief 订单实体类
 * 
 * 该类表示一个完整订单，包含客户信息和商品列表
 */
class Order {
public:
    /**
     * @brief 默认构造函数
     */
    Order() : m_id(0), m_customerId(0), m_totalAmount(0.0), m_status(OrderStatus::Pending) {}
    
    /**
     * @brief 参数构造函数
     */
    Order(int id, int customerId, const QString& customerName, double totalAmount, OrderStatus status)
        : m_id(id), m_customerId(customerId), m_customerName(customerName)
        , m_totalAmount(totalAmount), m_status(status) {}
    
    // ==================== Getter 方法 ====================
    
    int id() const { return m_id; }
    int customerId() const { return m_customerId; }
    QString customerName() const { return m_customerName; }
    double totalAmount() const { return m_totalAmount; }
    OrderStatus status() const { return m_status; }
    QString remark() const { return m_remark; }
    QDateTime createTime() const { return m_createTime; }
    QList<OrderItem> items() const { return m_items; }
    
    /**
     * @brief 获取状态文本
     */
    QString statusText() const {
        switch (m_status) {
        case OrderStatus::Pending: return "待处理";
        case OrderStatus::Completed: return "已完成";
        case OrderStatus::Cancelled: return "已取消";
        default: return "未知";
        }
    }
    
    /**
     * @brief 获取商品总数量
     */
    int totalQuantity() const {
        int total = 0;
        for (const auto& item : m_items) {
            total += item.quantity();
        }
        return total;
    }
    
    // ==================== Setter 方法 ====================
    
    void setId(int id) { m_id = id; }
    void setCustomerId(int customerId) { m_customerId = customerId; }
    void setCustomerName(const QString& name) { m_customerName = name; }
    void setTotalAmount(double amount) { m_totalAmount = amount; }
    void setStatus(OrderStatus status) { m_status = status; }
    void setRemark(const QString& remark) { m_remark = remark; }
    void setCreateTime(const QDateTime& time) { m_createTime = time; }
    void setItems(const QList<OrderItem>& items) { m_items = items; }
    
    /**
     * @brief 添加订单项
     */
    void addItem(const OrderItem& item) {
        m_items.append(item);
    }
    
    /**
     * @brief 计算总金额
     */
    void calculateTotal() {
        m_totalAmount = 0;
        for (const auto& item : m_items) {
            m_totalAmount += item.subtotal();
        }
    }
    
    // ==================== JSON 转换方法 ====================
    
    void fromJson(const QJsonObject& json) {
        m_id = json["id"].toInt();
        m_customerId = json["customer_id"].toInt();
        m_customerName = json["customer_name"].toString();
        m_totalAmount = json["total_amount"].toDouble();
        m_status = static_cast<OrderStatus>(json["status"].toInt());
        m_remark = json["remark"].toString();
        m_createTime = QDateTime::fromString(json["create_time"].toString(), Qt::ISODate);
    }
    
    QJsonObject toJson() const {
        QJsonObject json;
        json["id"] = m_id;
        json["customer_id"] = m_customerId;
        json["customer_name"] = m_customerName;
        json["total_amount"] = m_totalAmount;
        json["status"] = static_cast<int>(m_status);
        json["status_text"] = statusText();
        json["remark"] = m_remark;
        json["create_time"] = m_createTime.toString(Qt::ISODate);
        json["total_quantity"] = totalQuantity();
        return json;
    }
    
    bool isValid() const { return m_id > 0; }

private:
    int m_id;                   ///< 订单ID
    int m_customerId;           ///< 客户ID
    QString m_customerName;     ///< 客户名称（快照）
    double m_totalAmount;       ///< 总金额
    OrderStatus m_status;       ///< 订单状态
    QString m_remark;           ///< 备注
    QDateTime m_createTime;     ///< 创建时间
    QList<OrderItem> m_items;   ///< 订单项列表
};

Q_DECLARE_METATYPE(Order)

#endif // ORDER_H
