/**
 * @file DbConfig.h
 * @brief 数据库配置文件
 * @author Cashier System
 * @date 2026-03-19
 * 
 * 说明：包含数据库连接所需的所有配置参数
 * 使用前请根据实际环境修改配置信息
 * 
 * 数据库类型选择：
 * - USE_SQLITE = true: 使用 SQLite（默认，无需额外驱动）
 * - USE_SQLITE = false: 使用 MySQL（需要安装 MySQL 驱动）
 */

#ifndef DBCONFIG_H
#define DBCONFIG_H

#include <QString>

/**
 * @class DbConfig
 * @brief 数据库配置类，存储数据库连接参数
 * 
 * 该类提供数据库连接所需的静态配置参数，
 * 包括主机地址、端口、用户名、密码、数据库名等
 */
class DbConfig {
public:
    // ==================== 数据库类型选择 ====================
    
    /// 是否使用 SQLite（true=SQLite, false=MySQL）
    /// SQLite 无需额外驱动，开箱即用
    /// MySQL 需要安装 Qt MySQL 驱动
    static constexpr bool USE_SQLITE = true;
    
    // ==================== SQLite 配置 ====================
    
    /// SQLite 数据库文件名
    static constexpr const char* SQLITE_DB_FILE = "cashier_system.db";
    
    // ==================== MySQL 配置 ====================
    
    /// 数据库主机地址（本地开发使用 localhost，生产环境请修改为实际IP）
    static constexpr const char* HOST = "localhost";
    
    /// MySQL 默认端口
    static constexpr int PORT = 3306;
    
    /// 数据库用户名（请根据实际情况修改）
    static constexpr const char* USERNAME = "root";
    
    /// 数据库密码（请根据实际情况修改）
    static constexpr const char* PASSWORD = "123456";
    
    /// 数据库名称
    static constexpr const char* DATABASE_NAME = "cashier_system";
    
    /// 数据库类型
    static constexpr const char* DB_TYPE = "QMYSQL";
    
    /// SQLite 数据库类型
    static constexpr const char* SQLITE_TYPE = "QSQLITE";
    
    /// 连接名称（用于区分多个连接）
    static constexpr const char* CONNECTION_NAME = "cashier_connection";
    
    // ==================== 连接选项 ====================
    
    /// 连接超时时间（毫秒）
    static constexpr int CONNECT_TIMEOUT = 5000;
    
    /// 是否启用自动重连
    static constexpr bool AUTO_RECONNECT = true;
    
    /// 字符集设置
    static constexpr const char* CHARSET = "utf8mb4";
};

#endif // DBCONFIG_H
