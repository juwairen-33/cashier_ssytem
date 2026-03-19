/**
 * @file main.cpp
 * @brief 收银管理系统入口文件
 * @author Cashier System
 * @date 2026-03-19
 * 
 * 说明：程序入口，初始化应用程序并启动登录界面
 * 
 * MVVM 架构说明：
 * - Model 层：DbModel 类，负责数据库操作
 * - ViewModel 层：CashierViewModel 类，负责业务逻辑
 * - View 层：LoginDialog、MainWindow 等界面类
 */

#include <QApplication>
#include <QMessageBox>
#include <QDebug>
#include <QSqlDatabase>
#include <QStyleFactory>

#include "views/LoginDialog.h"
#include "views/MainWindow.h"
#include "viewmodels/CashierViewModel.h"

/**
 * @brief 主函数
 * @param argc 参数个数
 * @param argv 参数数组
 * @return 应用程序退出码
 */
int main(int argc, char* argv[]) {
    // 创建应用程序实例
    QApplication app(argc, argv);
    
    // 设置应用程序信息
    app.setApplicationName("Cashier System");
    app.setApplicationVersion("1.0.0");
    app.setOrganizationName("Cashier");
    
    // 设置应用程序样式（Windows 上使用 Fusion 样式更美观）
    app.setStyle(QStyleFactory::create("Fusion"));
    
    qDebug() << "========================================";
    qDebug() << "收银管理系统 v1.0 启动中...";
    qDebug() << "Qt 版本:" << qVersion();
    qDebug() << "========================================";
    
    // 初始化 ViewModel（连接数据库）
    CashierViewModel* viewModel = CashierViewModel::instance();
    
    if (!viewModel->initialize()) {
        QMessageBox::critical(nullptr, "启动失败",
            "无法连接数据库，请检查数据库配置！\n\n"
            "请确保：\n"
            "1. MySQL 服务已启动\n"
            "2. 数据库已创建（运行 init_database.sql）\n"
            "3. 数据库连接配置正确（utils/DbConfig.h）\n\n"
            "错误信息：" + viewModel->lastError());
        return -1;
    }
    
    qDebug() << "数据库连接成功";
    
    // 创建并显示登录对话框
    LoginDialog loginDialog;
    
    // 显示登录对话框
    int result = loginDialog.exec();
    
    if (result != QDialog::Accepted) {
        // 用户取消登录，退出程序
        qDebug() << "用户取消登录，程序退出";
        return 0;
    }
    
    qDebug() << "登录成功，创建主窗口";
    
    // 创建并显示主窗口
    MainWindow mainWindow;
    mainWindow.show();
    
    // 初始化主窗口数据
    mainWindow.initializeData();
    
    qDebug() << "系统启动完成";
    
    // 进入事件循环
    return app.exec();
}
