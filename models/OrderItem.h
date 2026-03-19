/**
 * @file OrderItem.h
 * @brief 订单项数据模型类
 * @author Cashier System
 * @date 2026-03-19
 * 
 * 说明：定义订单项的数据结构，表示订单中的单个商品
 */

#ifndef ORDERITEM_H
#define ORDERITEM_H

#include <QString>
#include <QJsonObject>
#include <QVariant>

/**
 * @class OrderItem
 * @brief 订单项实体类
 * 
 * 该类表示订单中的单个商品项，包含商品信息和数量
 */
class OrderItem {
public:
    /**
     * @brief 默认构造函数
     */
    OrderItem() : m_id(0), m_orderId(0), m_productId(0), m_price(0.0), m_quantity(0) {}
    
    /**
     * @brief 参数构造函数
     */
    OrderItem(int id, int orderId, int productId, const QString& productName, 
              double price, int quantity)
        : m_id(id), m_orderId(orderId), m_productId(productId)
        , m_productName(productName), m_price(price), m_quantity(quantity) {}
    
    // ==================== Getter 方法 ====================
    
    int id() const { return m_id; }
    int orderId() const { return m_orderId; }
    int productId() const { return m_productId; }
    QString productName() const { return m_productName; }
    double price() const { return m_price; }
    int quantity() const { return m_quantity; }
    
    /**
     * @brief 获取小计金额
     */
    double subtotal() const { return m_price * m_quantity; }
    
    // ==================== Setter 方法 ====================
    
    void setId(int id) { m_id = id; }
    void setOrderId(int orderId) { m_orderId = orderId; }
    void setProductId(int productId) { m_productId = productId; }
    void setProductName(const QString& name) { m_productName = name; }
    void setPrice(double price) { m_price = price; }
    void setQuantity(int quantity) { m_quantity = quantity; }
    
    // ==================== JSON 转换方法 ====================
    
    void fromJson(const QJsonObject& json) {
        m_id = json["id"].toInt();
        m_orderId = json["order_id"].toInt();
        m_productId = json["product_id"].toInt();
        m_productName = json["product_name"].toString();
        m_price = json["price"].toDouble();
        m_quantity = json["quantity"].toInt();
    }
    
    QJsonObject toJson() const {
        QJsonObject json;
        json["id"] = m_id;
        json["order_id"] = m_orderId;
        json["product_id"] = m_productId;
        json["product_name"] = m_productName;
        json["price"] = m_price;
        json["quantity"] = m_quantity;
        json["subtotal"] = subtotal();
        return json;
    }
    
    bool isValid() const { return m_id > 0; }

private:
    int m_id;               ///< 订单项ID
    int m_orderId;          ///< 订单ID
    int m_productId;        ///< 商品ID
    QString m_productName;  ///< 商品名称（快照）
    double m_price;         ///< 商品单价（快照）
    int m_quantity;         ///< 购买数量
};

Q_DECLARE_METATYPE(OrderItem)

#endif // ORDERITEM_H
