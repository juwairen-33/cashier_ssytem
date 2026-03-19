/**
 * @file Customer.h
 * @brief 客户数据模型类
 * @author Cashier System
 * @date 2026-03-19
 * 
 * 说明：定义客户实体的数据结构，对应数据库 customer 表
 */

#ifndef CUSTOMER_H
#define CUSTOMER_H

#include <QString>
#include <QDateTime>
#include <QJsonObject>

/**
 * @class Customer
 * @brief 客户实体类
 * 
 * 该类表示客户实体，包含客户的完整信息
 * 支持与 JSON 数据的相互转换
 */
class Customer {
public:
    /**
     * @brief 默认构造函数
     */
    Customer() : m_id(0), m_userId(0) {}
    
    /**
     * @brief 参数构造函数
     * @param id 客户ID（数据库自增ID）
     * @param userId 用户ID（用户自定义编号）
     * @param name 客户姓名
     * @param phone 联系电话
     */
    Customer(int id, int userId, const QString& name, const QString& phone)
        : m_id(id), m_userId(userId), m_name(name), m_phone(phone) {}
    
    // ==================== Getter 方法 ====================
    
    /**
     * @brief 获取客户ID（数据库自增ID）
     */
    int id() const { return m_id; }
    
    /**
     * @brief 获取用户ID（用户自定义编号）
     */
    int userId() const { return m_userId; }
    
    /**
     * @brief 获取客户姓名
     */
    QString name() const { return m_name; }
    
    /**
     * @brief 获取联系电话
     */
    QString phone() const { return m_phone; }
    
    /**
     * @brief 获取创建时间
     */
    QDateTime createTime() const { return m_createTime; }
    
    // ==================== Setter 方法 ====================
    
    /**
     * @brief 设置客户ID
     */
    void setId(int id) { m_id = id; }
    
    /**
     * @brief 设置用户ID
     */
    void setUserId(int userId) { m_userId = userId; }
    
    /**
     * @brief 设置客户姓名
     */
    void setName(const QString& name) { m_name = name; }
    
    /**
     * @brief 设置联系电话
     */
    void setPhone(const QString& phone) { m_phone = phone; }
    
    /**
     * @brief 设置创建时间
     */
    void setCreateTime(const QDateTime& createTime) { m_createTime = createTime; }
    
    // ==================== JSON 转换方法 ====================
    
    void fromJson(const QJsonObject& json) {
        m_id = json["id"].toInt();
        m_userId = json["user_id"].toInt();
        m_name = json["name"].toString();
        m_phone = json["phone"].toString();
        m_createTime = QDateTime::fromString(json["create_time"].toString(), Qt::ISODate);
    }
    
    QJsonObject toJson() const {
        QJsonObject json;
        json["id"] = m_id;
        json["user_id"] = m_userId;
        json["name"] = m_name;
        json["phone"] = m_phone;
        json["create_time"] = m_createTime.toString(Qt::ISODate);
        return json;
    }
    
    bool isValid() const { return m_id > 0; }

private:
    int m_id;                   ///< 客户ID（数据库自增）
    int m_userId;               ///< 用户ID（用户自定义编号）
    QString m_name;             ///< 客户姓名
    QString m_phone;            ///< 联系电话
    QDateTime m_createTime;     ///< 创建时间
};

#endif // CUSTOMER_H
