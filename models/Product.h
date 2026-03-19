/**
 * @file Product.h
 * @brief 商品数据模型类
 * @author Cashier System
 * @date 2026-03-19
 * 
 * 说明：定义商品实体的数据结构，对应数据库 product 表
 */

#ifndef PRODUCT_H
#define PRODUCT_H

#include <QString>
#include <QDateTime>
#include <QJsonObject>
#include <QVariant>

/**
 * @class Product
 * @brief 商品实体类
 * 
 * 该类表示商品实体，包含商品的完整信息
 * 支持与 JSON 数据的相互转换
 */
class Product {
public:
    /**
     * @brief 默认构造函数
     */
    Product() : m_id(0), m_price(0.0), m_stock(0) {}
    
    /**
     * @brief 参数构造函数
     * @param id 商品ID
     * @param name 商品名称
     * @param pinyin 商品拼音（用于搜索）
     * @param price 商品价格
     * @param stock 库存数量
     */
    Product(int id, const QString& name, const QString& pinyin, double price, int stock)
        : m_id(id), m_name(name), m_pinyin(pinyin), m_price(price), m_stock(stock) {}
    
    // ==================== Getter 方法 ====================
    
    /**
     * @brief 获取商品ID
     */
    int id() const { return m_id; }
    
    /**
     * @brief 获取商品名称
     */
    QString name() const { return m_name; }
    
    /**
     * @brief 获取商品拼音
     */
    QString pinyin() const { return m_pinyin; }
    
    /**
     * @brief 获取商品价格
     */
    double price() const { return m_price; }
    
    /**
     * @brief 获取库存数量
     */
    int stock() const { return m_stock; }
    
    /**
     * @brief 获取创建时间
     */
    QDateTime createTime() const { return m_createTime; }
    
    // ==================== Setter 方法 ====================
    
    /**
     * @brief 设置商品ID
     */
    void setId(int id) { m_id = id; }
    
    /**
     * @brief 设置商品名称
     */
    void setName(const QString& name) { m_name = name; }
    
    /**
     * @brief 设置商品拼音
     */
    void setPinyin(const QString& pinyin) { m_pinyin = pinyin; }
    
    /**
     * @brief 设置商品价格
     */
    void setPrice(double price) { m_price = price; }
    
    /**
     * @brief 设置库存数量
     */
    void setStock(int stock) { m_stock = stock; }
    
    /**
     * @brief 设置创建时间
     */
    void setCreateTime(const QDateTime& createTime) { m_createTime = createTime; }
    
    // ==================== JSON 转换方法 ====================
    
    void fromJson(const QJsonObject& json) {
        m_id = json["id"].toInt();
        m_name = json["name"].toString();
        m_pinyin = json["pinyin"].toString();
        m_price = json["price"].toDouble();
        m_stock = json["stock"].toInt();
        m_createTime = QDateTime::fromString(json["create_time"].toString(), Qt::ISODate);
    }
    
    QJsonObject toJson() const {
        QJsonObject json;
        json["id"] = m_id;
        json["name"] = m_name;
        json["pinyin"] = m_pinyin;
        json["price"] = m_price;
        json["stock"] = m_stock;
        json["create_time"] = m_createTime.toString(Qt::ISODate);
        return json;
    }
    
    /**
     * @brief 判断商品是否有效（ID > 0）
     */
    bool isValid() const { return m_id > 0; }

private:
    int m_id;                   ///< 商品ID
    QString m_name;             ///< 商品名称
    QString m_pinyin;           ///< 商品拼音（用于搜索）
    double m_price;             ///< 商品价格
    int m_stock;                ///< 库存数量
    QDateTime m_createTime;     ///< 创建时间
};

// 声明 Product 类型，用于 QVariant
Q_DECLARE_METATYPE(Product)

#endif // PRODUCT_H
