-- =====================================================
-- 收银管理系统数据库初始化脚本
-- 数据库名称: cashier_system
-- 创建时间: 2026-03-19
-- 说明: 包含管理员表、客户表、商品表的创建及初始数据
-- =====================================================

-- 创建数据库
CREATE DATABASE IF NOT EXISTS cashier_system 
DEFAULT CHARACTER SET utf8mb4 
COLLATE utf8mb4_unicode_ci;

-- 使用数据库
USE cashier_system;

-- =====================================================
-- 1. 管理员表 (admin)
-- 存储系统管理员账号信息
-- =====================================================
DROP TABLE IF EXISTS `admin`;
CREATE TABLE `admin` (
    `id` INT NOT NULL AUTO_INCREMENT COMMENT '管理员ID，主键自增',
    `username` VARCHAR(50) NOT NULL COMMENT '用户名，唯一',
    `password` VARCHAR(100) NOT NULL COMMENT '密码（建议加密存储）',
    `create_time` DATETIME DEFAULT CURRENT_TIMESTAMP COMMENT '创建时间',
    `update_time` DATETIME DEFAULT CURRENT_TIMESTAMP ON UPDATE CURRENT_TIMESTAMP COMMENT '更新时间',
    PRIMARY KEY (`id`),
    UNIQUE KEY `uk_username` (`username`)
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_unicode_ci COMMENT='管理员表';

-- 插入默认管理员账号
-- 用户名: admin, 密码: admin
INSERT INTO `admin` (`username`, `password`) VALUES ('admin', 'admin');

-- =====================================================
-- 2. 客户表 (customer)
-- 存储客户基本信息
-- =====================================================
DROP TABLE IF EXISTS `customer`;
CREATE TABLE `customer` (
    `id` INT NOT NULL AUTO_INCREMENT COMMENT '客户ID，主键自增',
    `name` VARCHAR(100) NOT NULL COMMENT '客户姓名',
    `phone` VARCHAR(20) DEFAULT NULL COMMENT '联系电话',
    `address` VARCHAR(255) DEFAULT NULL COMMENT '客户地址',
    `create_time` DATETIME DEFAULT CURRENT_TIMESTAMP COMMENT '创建时间',
    `update_time` DATETIME DEFAULT CURRENT_TIMESTAMP ON UPDATE CURRENT_TIMESTAMP COMMENT '更新时间',
    PRIMARY KEY (`id`),
    KEY `idx_name` (`name`),
    KEY `idx_phone` (`phone`)
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_unicode_ci COMMENT='客户表';

-- 插入示例客户数据
INSERT INTO `customer` (`name`, `phone`, `address`) VALUES 
('张三', '13800138001', '北京市朝阳区xxx街道'),
('李四', '13800138002', '上海市浦东新区xxx路'),
('王五', '13800138003', '广州市天河区xxx大道');

-- =====================================================
-- 3. 商品表 (product)
-- 存储商品基本信息及库存
-- =====================================================
DROP TABLE IF EXISTS `product`;
CREATE TABLE `product` (
    `id` INT NOT NULL AUTO_INCREMENT COMMENT '商品ID，主键自增',
    `name` VARCHAR(100) NOT NULL COMMENT '商品名称',
    `price` DECIMAL(10, 2) NOT NULL DEFAULT 0.00 COMMENT '商品价格',
    `stock` INT NOT NULL DEFAULT 0 COMMENT '库存数量',
    `create_time` DATETIME DEFAULT CURRENT_TIMESTAMP COMMENT '创建时间',
    `update_time` DATETIME DEFAULT CURRENT_TIMESTAMP ON UPDATE CURRENT_TIMESTAMP COMMENT '更新时间',
    PRIMARY KEY (`id`),
    KEY `idx_name` (`name`)
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_unicode_ci COMMENT='商品表';

-- 插入示例商品数据
INSERT INTO `product` (`name`, `price`, `stock`) VALUES 
('苹果', 5.50, 100),
('香蕉', 3.00, 150),
('橙子', 4.00, 80),
('牛奶', 6.50, 50),
('面包', 8.00, 30);

-- =====================================================
-- 查询验证
-- =====================================================
SELECT '数据库初始化完成!' AS message;
SELECT * FROM `admin`;
SELECT * FROM `customer`;
SELECT * FROM `product`;
