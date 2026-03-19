# 收银管理系统 - 部署与运行说明

## 一、系统概述

本系统是一个基于 MVVM 架构的收银管理系统，采用 Qt 6 + MySQL 技术栈开发。

### 技术栈
- **前端框架**: Qt 6.5+ (Qt Widgets)
- **开发语言**: C++17
- **数据库**: MySQL 8.0+
- **架构模式**: MVVM (Model-ViewModel-View)
- **构建系统**: CMake 3.30+

### 功能特性
- 管理员登录验证
- 客户管理（增删改查）
- 商品管理（增删改查）
- 数据实时同步

---

## 二、环境准备

### 2.1 安装 MySQL 数据库

1. 下载并安装 MySQL 8.0+
   - 官网: https://dev.mysql.com/downloads/mysql/
   - 安装时记住设置的 root 密码

2. 确保 MySQL 服务已启动
   - Windows: 服务管理器中检查 MySQL 服务状态
   - 命令行: `net start mysql` 或 `net start mysql80`

### 2.2 安装 Qt 6.5+

1. 下载 Qt 在线安装器
   - 官网: https://www.qt.io/download

2. 安装时选择组件:
   - Qt 6.5+ (MSVC 2019 64-bit 或 MinGW)
   - Qt Creator
   - CMake
   - Qt Sql 模块

### 2.3 配置 MySQL 驱动

Qt 需要 MySQL 驱动才能连接数据库：

1. 方式一：使用预编译驱动
   - 检查 Qt 安装目录: `Qt/6.x.x/msvc2019_64/plugins/sqldrivers/`
   - 确保存在 `qsqlmysql.dll`

2. 方式二：自行编译驱动
   ```bash
   cd Qt/6.x.x/Src/qtbase/src/plugins/sqldrivers
   mkdir build && cd build
   cmake .. -DCMAKE_INSTALL_PREFIX=<Qt安装路径>/6.x.x/msvc2019_64
   cmake --build .
   cmake --install .
   ```

---

## 三、数据库初始化

### 3.1 执行 SQL 脚本

使用 MySQL 命令行或图形工具（如 Navicat、MySQL Workbench）执行：

```bash
mysql -u root -p < database/init_database.sql
```

或者在 MySQL 命令行中：

```sql
source D:/file/code/test2/database/init_database.sql
```

### 3.2 验证数据库

```sql
USE cashier_system;
SHOW TABLES;
SELECT * FROM admin;
SELECT * FROM customer;
SELECT * FROM product;
```

---

## 四、配置修改

### 4.1 数据库连接配置

编辑文件: `utils/DbConfig.h`

```cpp
// 数据库主机地址
static constexpr const char* HOST = "localhost";

// MySQL 端口
static constexpr int PORT = 3306;

// 数据库用户名
static constexpr const char* USERNAME = "root";

// 数据库密码（请修改为您的实际密码）
static constexpr const char* PASSWORD = "您的MySQL密码";

// 数据库名称
static constexpr const char* DATABASE_NAME = "cashier_system";
```

### 4.2 Qt 路径配置

编辑文件: `CMakeLists.txt`

```cmake
# 修改为您的 Qt 安装路径
set(CMAKE_PREFIX_PATH "D:/application/QT/6.5.0/msvc2019_64")
```

---

## 五、编译与运行

### 5.1 使用 Qt Creator

1. 打开 Qt Creator
2. 文件 -> 打开文件或项目
3. 选择 `CMakeLists.txt`
4. 配置项目（选择 Qt Kit）
5. 点击"构建" -> "构建项目"
6. 点击"运行"按钮

### 5.2 使用命令行

```bash
# 进入项目目录
cd D:\file\code\test2

# 创建构建目录
mkdir build
cd build

# 生成构建文件
cmake .. -G "Ninja" -DCMAKE_BUILD_TYPE=Release

# 编译
cmake --build . --config Release

# 运行
./cashier_system.exe
```

### 5.3 使用 CLion

1. 打开 CLion
2. 文件 -> 打开
3. 选择项目目录
4. 等待 CMake 配置完成
5. 点击运行按钮

---

## 六、默认登录信息

- **用户名**: admin
- **密码**: admin

---

## 七、项目结构

```
test2/
├── CMakeLists.txt          # CMake 构建配置
├── main.cpp                # 程序入口
├── database/
│   └── init_database.sql   # 数据库初始化脚本
├── models/                 # Model 层
│   ├── Admin.h             # 管理员模型
│   ├── Customer.h          # 客户模型
│   ├── Product.h           # 商品模型
│   ├── DbModel.h           # 数据库操作头文件
│   └── DbModel.cpp         # 数据库操作实现
├── viewmodels/             # ViewModel 层
│   ├── CashierViewModel.h  # 视图模型头文件
│   └── CashierViewModel.cpp# 视图模型实现
├── views/                  # View 层
│   ├── LoginDialog.h/cpp   # 登录界面
│   ├── MainWindow.h/cpp    # 主窗口
│   ├── CustomerWidget.h/cpp# 客户管理界面
│   └── ProductWidget.h/cpp # 商品管理界面
└── utils/
    └── DbConfig.h          # 数据库配置
```

---

## 八、常见问题

### Q1: 无法连接数据库

**解决方案**:
1. 检查 MySQL 服务是否启动
2. 确认数据库连接配置正确
3. 检查防火墙设置
4. 确认 MySQL 驱动已安装

### Q2: 编译错误 "Qt6Sql not found"

**解决方案**:
1. 确认安装了 Qt Sql 模块
2. 检查 CMAKE_PREFIX_PATH 设置

### Q3: 运行时缺少 DLL

**解决方案**:
1. 使用 windeployqt 工具:
   ```bash
   windeployqt cashier_system.exe
   ```
2. 或手动复制 Qt DLL 到程序目录

### Q4: 中文乱码

**解决方案**:
1. 确保源文件使用 UTF-8 编码
2. 数据库字符集设置为 utf8mb4

---

## 九、扩展开发

### 添加新功能模块

1. **Model 层**: 在 `models/` 目录添加数据模型和数据库操作
2. **ViewModel 层**: 在 `CashierViewModel` 中添加业务逻辑接口
3. **View 层**: 在 `views/` 目录添加界面组件

### 示例：添加订单管理

1. 创建 `models/Order.h` 定义订单数据结构
2. 在 `DbModel` 中添加订单 CRUD 方法
3. 在 `CashierViewModel` 中添加订单管理接口
4. 创建 `views/OrderWidget.h/cpp` 实现订单界面

---

## 十、许可证

本项目仅供学习和研究使用。

---

**作者**: Cashier System Team  
**版本**: v1.0.0  
**日期**: 2026-03-19
