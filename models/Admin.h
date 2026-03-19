/**
 * @file Admin.h
 * @brief 管理员数据模型类
 * @author Cashier System
 * @date 2026-03-19
 * 
 * 说明：定义管理员实体的数据结构，对应数据库 admin 表
 */

#ifndef ADMIN_H
#define ADMIN_H

#include <QString>
#include <QDateTime>
#include <QJsonObject>

/**
 * @class Admin
 * @brief 管理员实体类
 * 
 * 该类表示系统管理员实体，包含管理员的完整信息
 * 支持与 JSON 数据的相互转换
 */
class Admin {
public:
    /**
     * @brief 默认构造函数
     */
    Admin() : m_id(0) {}
    
    /**
     * @brief 参数构造函数
     * @param id 管理员ID
     * @param username 用户名
     * @param password 密码
     */
    Admin(int id, const QString& username, const QString& password)
        : m_id(id), m_username(username), m_password(password) {}
    
    // ==================== Getter 方法 ====================
    
    /**
     * @brief 获取管理员ID
     * @return 管理员ID
     */
    int id() const { return m_id; }
    
    /**
     * @brief 获取用户名
     * @return 用户名
     */
    QString username() const { return m_username; }
    
    /**
     * @brief 获取密码
     * @return 密码
     */
    QString password() const { return m_password; }
    
    /**
     * @brief 获取创建时间
     * @return 创建时间
     */
    QDateTime createTime() const { return m_createTime; }
    
    // ==================== Setter 方法 ====================
    
    /**
     * @brief 设置管理员ID
     * @param id 管理员ID
     */
    void setId(int id) { m_id = id; }
    
    /**
     * @brief 设置用户名
     * @param username 用户名
     */
    void setUsername(const QString& username) { m_username = username; }
    
    /**
     * @brief 设置密码
     * @param password 密码
     */
    void setPassword(const QString& password) { m_password = password; }
    
    /**
     * @brief 设置创建时间
     * @param createTime 创建时间
     */
    void setCreateTime(const QDateTime& createTime) { m_createTime = createTime; }
    
    // ==================== JSON 转换方法 ====================
    
    /**
     * @brief 从 JSON 对象解析管理员数据
     * @param json JSON 对象
     */
    void fromJson(const QJsonObject& json) {
        m_id = json["id"].toInt();
        m_username = json["username"].toString();
        m_password = json["password"].toString();
        m_createTime = QDateTime::fromString(json["create_time"].toString(), Qt::ISODate);
    }
    
    /**
     * @brief 转换为 JSON 对象
     * @return JSON 对象
     */
    QJsonObject toJson() const {
        QJsonObject json;
        json["id"] = m_id;
        json["username"] = m_username;
        json["password"] = m_password;
        json["create_time"] = m_createTime.toString(Qt::ISODate);
        return json;
    }
    
    /**
     * @brief 判断管理员是否有效（ID > 0）
     * @return true 有效，false 无效
     */
    bool isValid() const { return m_id > 0; }

private:
    int m_id;                   ///< 管理员ID
    QString m_username;         ///< 用户名
    QString m_password;         ///< 密码
    QDateTime m_createTime;     ///< 创建时间
};

#endif // ADMIN_H
