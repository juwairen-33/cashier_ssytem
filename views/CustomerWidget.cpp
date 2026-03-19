/**
 * @file CustomerWidget.cpp
 * @brief 客户管理界面实现文件
 * @author Cashier System
 * @date 2026-03-19
 * 
 * 说明：实现客户管理界面的所有交互逻辑
 */

#include "CustomerWidget.h"
#include "viewmodels/CashierViewModel.h"
#include <QDebug>

// ==================== CustomerDialog 实现 ====================

/**
 * @brief 构造函数
 */
CustomerDialog::CustomerDialog(QWidget* parent, bool isEdit)
    : QDialog(parent)
    , m_nameEdit(nullptr)
    , m_phoneEdit(nullptr)
    , m_userIdSpin(nullptr)
    , m_okBtn(nullptr)
    , m_cancelBtn(nullptr)
    , m_customerId(0)
    , m_isEdit(isEdit)
{
    setupUI();
    setupConnections();
    setStyles();
    
    setWindowTitle(isEdit ? "编辑客户" : "新增客户");
    setFixedSize(400, 220);
    setWindowFlags(windowFlags() & ~Qt::WindowContextHelpButtonHint);
}

/**
 * @brief 析构函数
 */
CustomerDialog::~CustomerDialog() {
}

/**
 * @brief 初始化界面
 */
void CustomerDialog::setupUI() {
    QVBoxLayout* mainLayout = new QVBoxLayout(this);
    mainLayout->setSpacing(15);
    mainLayout->setContentsMargins(20, 20, 20, 20);
    
    // 表单区域
    QGridLayout* formLayout = new QGridLayout();
    formLayout->setSpacing(10);
    
    // 用户ID
    QLabel* userIdLabel = new QLabel("用户ID:", this);
    m_userIdSpin = new QSpinBox(this);
    m_userIdSpin->setRange(0, 999999999);
    m_userIdSpin->setValue(0);
    m_userIdSpin->setSpecialValueText("自动生成");
    formLayout->addWidget(userIdLabel, 0, 0);
    formLayout->addWidget(m_userIdSpin, 0, 1);
    
    // 姓名
    QLabel* nameLabel = new QLabel("姓名:", this);
    m_nameEdit = new QLineEdit(this);
    m_nameEdit->setPlaceholderText("请输入客户姓名");
    m_nameEdit->setMaxLength(100);
    formLayout->addWidget(nameLabel, 1, 0);
    formLayout->addWidget(m_nameEdit, 1, 1);
    
    // 电话
    QLabel* phoneLabel = new QLabel("电话:", this);
    m_phoneEdit = new QLineEdit(this);
    m_phoneEdit->setPlaceholderText("请输入联系电话");
    m_phoneEdit->setMaxLength(20);
    formLayout->addWidget(phoneLabel, 2, 0);
    formLayout->addWidget(m_phoneEdit, 2, 1);
    
    mainLayout->addLayout(formLayout);
    
    // 按钮区域
    QHBoxLayout* buttonLayout = new QHBoxLayout();
    buttonLayout->setSpacing(15);
    
    m_okBtn = new QPushButton("确定", this);
    m_okBtn->setMinimumHeight(35);
    m_okBtn->setCursor(Qt::PointingHandCursor);
    
    m_cancelBtn = new QPushButton("取消", this);
    m_cancelBtn->setMinimumHeight(35);
    m_cancelBtn->setCursor(Qt::PointingHandCursor);
    
    buttonLayout->addStretch();
    buttonLayout->addWidget(m_okBtn);
    buttonLayout->addWidget(m_cancelBtn);
    buttonLayout->addStretch();
    
    mainLayout->addStretch();
    mainLayout->addLayout(buttonLayout);
    
    m_nameEdit->setFocus();
}

/**
 * @brief 初始化信号连接
 */
void CustomerDialog::setupConnections() {
    connect(m_okBtn, &QPushButton::clicked, this, &QDialog::accept);
    connect(m_cancelBtn, &QPushButton::clicked, this, &QDialog::reject);
    connect(m_nameEdit, &QLineEdit::returnPressed, this, &QDialog::accept);
}

/**
 * @brief 设置样式
 */
void CustomerDialog::setStyles() {
    setStyleSheet(R"(
        QDialog {
            background-color: #f5f5f5;
        }
        
        QLabel {
            font-size: 14px;
            color: #333333;
        }
        
        QLineEdit {
            padding: 5px 10px;
            border: 1px solid #cccccc;
            border-radius: 4px;
            background-color: white;
            font-size: 14px;
            min-height: 25px;
        }
        
        QLineEdit:focus {
            border: 2px solid #4a90d9;
        }
        
        QSpinBox {
            padding: 5px 10px;
            border: 1px solid #cccccc;
            border-radius: 4px;
            background-color: white;
            font-size: 14px;
            min-height: 25px;
        }
        
        QSpinBox:focus {
            border: 2px solid #4a90d9;
        }
        
        QPushButton {
            padding: 8px 25px;
            border: none;
            border-radius: 4px;
            font-size: 14px;
        }
        
        QPushButton:first-child {
            background-color: #4a90d9;
            color: white;
        }
        
        QPushButton:first-child:hover {
            background-color: #357abd;
        }
        
        QPushButton:last-child {
            background-color: #e0e0e0;
            color: #333333;
        }
        
        QPushButton:last-child:hover {
            background-color: #d0d0d0;
        }
    )");
}

/**
 * @brief 设置客户数据
 */
void CustomerDialog::setCustomerData(int id, int userId, const QString& name, const QString& phone) {
    m_customerId = id;
    m_userIdSpin->setValue(userId);
    m_nameEdit->setText(name);
    m_phoneEdit->setText(phone);
}

/**
 * @brief 获取用户ID
 */
int CustomerDialog::getUserId() const {
    return m_userIdSpin->value();
}

/**
 * @brief 获取客户姓名
 */
QString CustomerDialog::getName() const {
    return m_nameEdit->text().trimmed();
}

/**
 * @brief 获取客户电话
 */
QString CustomerDialog::getPhone() const {
    return m_phoneEdit->text().trimmed();
}

/**
 * @brief 获取客户ID
 */
int CustomerDialog::getCustomerId() const {
    return m_customerId;
}

// ==================== CustomerWidget 实现 ====================

/**
 * @brief 构造函数
 */
CustomerWidget::CustomerWidget(QWidget* parent)
    : QWidget(parent)
    , m_titleLabel(nullptr)
    , m_searchEdit(nullptr)
    , m_searchBtn(nullptr)
    , m_refreshBtn(nullptr)
    , m_addBtn(nullptr)
    , m_editBtn(nullptr)
    , m_deleteBtn(nullptr)
    , m_tableView(nullptr)
    , m_model(nullptr)
    , m_viewModel(nullptr)
{
    m_viewModel = CashierViewModel::instance();
    
    setupUI();
    setupConnections();
    setStyles();
}

/**
 * @brief 析构函数
 */
CustomerWidget::~CustomerWidget() {
}

/**
 * @brief 初始化界面
 */
void CustomerWidget::setupUI() {
    QVBoxLayout* mainLayout = new QVBoxLayout(this);
    mainLayout->setSpacing(15);
    mainLayout->setContentsMargins(15, 15, 15, 15);
    
    // 标题
    m_titleLabel = new QLabel("客户管理", this);
    QFont titleFont = m_titleLabel->font();
    titleFont.setPointSize(16);
    titleFont.setBold(true);
    m_titleLabel->setFont(titleFont);
    mainLayout->addWidget(m_titleLabel);
    
    // 工具栏
    QHBoxLayout* toolbarLayout = new QHBoxLayout();
    toolbarLayout->setSpacing(10);
    
    m_searchEdit = new QLineEdit(this);
    m_searchEdit->setPlaceholderText("搜索客户（用户ID/姓名/电话）");
    m_searchEdit->setMaxLength(50);
    m_searchEdit->setMinimumWidth(220);
    
    m_searchBtn = new QPushButton("搜索", this);
    m_searchBtn->setFixedWidth(80);
    m_searchBtn->setCursor(Qt::PointingHandCursor);
    
    m_refreshBtn = new QPushButton("刷新", this);
    m_refreshBtn->setFixedWidth(80);
    m_refreshBtn->setCursor(Qt::PointingHandCursor);
    
    toolbarLayout->addWidget(m_searchEdit);
    toolbarLayout->addWidget(m_searchBtn);
    toolbarLayout->addWidget(m_refreshBtn);
    toolbarLayout->addStretch();
    
    mainLayout->addLayout(toolbarLayout);
    
    // 操作按钮
    QHBoxLayout* actionLayout = new QHBoxLayout();
    actionLayout->setSpacing(10);
    
    m_addBtn = new QPushButton("新增客户", this);
    m_addBtn->setFixedWidth(100);
    m_addBtn->setCursor(Qt::PointingHandCursor);
    
    m_editBtn = new QPushButton("编辑", this);
    m_editBtn->setFixedWidth(80);
    m_editBtn->setCursor(Qt::PointingHandCursor);
    
    m_deleteBtn = new QPushButton("删除", this);
    m_deleteBtn->setFixedWidth(80);
    m_deleteBtn->setCursor(Qt::PointingHandCursor);
    
    actionLayout->addWidget(m_addBtn);
    actionLayout->addWidget(m_editBtn);
    actionLayout->addWidget(m_deleteBtn);
    actionLayout->addStretch();
    
    mainLayout->addLayout(actionLayout);
    
    // 表格
    m_tableView = new QTableView(this);
    m_tableView->setSelectionBehavior(QAbstractItemView::SelectRows);
    m_tableView->setSelectionMode(QAbstractItemView::SingleSelection);
    m_tableView->setAlternatingRowColors(true);
    m_tableView->setEditTriggers(QAbstractItemView::NoEditTriggers);
    m_tableView->verticalHeader()->setVisible(false);
    m_tableView->setContextMenuPolicy(Qt::CustomContextMenu);
    
    // 创建表格模型
    m_model = new QStandardItemModel(this);
    m_model->setHorizontalHeaderLabels({"ID", "用户ID", "姓名", "电话", "创建时间"});
    m_tableView->setModel(m_model);
    
    // 设置列宽
    m_tableView->setColumnWidth(0, 60);
    m_tableView->setColumnWidth(1, 80);
    m_tableView->setColumnWidth(2, 120);
    m_tableView->setColumnWidth(3, 120);
    m_tableView->horizontalHeader()->setStretchLastSection(true);
    
    mainLayout->addWidget(m_tableView);
}

/**
 * @brief 初始化信号连接
 */
void CustomerWidget::setupConnections() {
    // 按钮点击
    connect(m_addBtn, &QPushButton::clicked, this, &CustomerWidget::onAddClicked);
    connect(m_editBtn, &QPushButton::clicked, this, &CustomerWidget::onEditClicked);
    connect(m_deleteBtn, &QPushButton::clicked, this, &CustomerWidget::onDeleteClicked);
    connect(m_searchBtn, &QPushButton::clicked, this, &CustomerWidget::onSearchClicked);
    connect(m_refreshBtn, &QPushButton::clicked, this, &CustomerWidget::onRefreshClicked);
    
    // 搜索框回车
    connect(m_searchEdit, &QLineEdit::returnPressed, this, &CustomerWidget::onSearchReturnPressed);
    
    // 表格双击
    connect(m_tableView, &QTableView::doubleClicked, this, &CustomerWidget::onTableDoubleClicked);
    
    // 右键菜单
    connect(m_tableView, &QTableView::customContextMenuRequested, this, &CustomerWidget::onTableContextMenu);
    
    // ViewModel 信号
    connect(m_viewModel, &CashierViewModel::operationSuccess, this, &CustomerWidget::onOperationSuccess);
    connect(m_viewModel, &CashierViewModel::operationFailed, this, &CustomerWidget::onOperationFailed);
    connect(m_viewModel, &CashierViewModel::customersUpdated, this, &CustomerWidget::onCustomersUpdated);
}

/**
 * @brief 设置样式
 */
void CustomerWidget::setStyles() {
    setStyleSheet(R"(
        QWidget {
            background-color: #ffffff;
        }
        
        QLabel {
            color: #333333;
        }
        
        QLineEdit {
            padding: 6px 10px;
            border: 1px solid #cccccc;
            border-radius: 4px;
            background-color: white;
            font-size: 13px;
        }
        
        QLineEdit:focus {
            border: 2px solid #4a90d9;
        }
        
        QPushButton {
            padding: 6px 12px;
            border: none;
            border-radius: 4px;
            font-size: 13px;
            background-color: #4a90d9;
            color: white;
        }
        
        QPushButton:hover {
            background-color: #357abd;
        }
        
        QPushButton:pressed {
            background-color: #2a5f8f;
        }
        
        QTableView {
            border: 1px solid #dddddd;
            border-radius: 4px;
            background-color: white;
            gridline-color: #e0e0e0;
            font-size: 13px;
        }
        
        QTableView::item {
            padding: 5px;
        }
        
        QTableView::item:selected {
            background-color: #4a90d9;
            color: white;
        }
        
        QHeaderView::section {
            background-color: #f5f5f5;
            padding: 8px;
            border: none;
            border-bottom: 1px solid #dddddd;
            font-weight: bold;
            color: #333333;
        }
    )");
}

/**
 * @brief 刷新数据
 */
void CustomerWidget::refreshData() {
    m_viewModel->refreshCustomers();
}

/**
 * @brief 更新表格数据
 */
void CustomerWidget::updateTable() {
    m_model->removeRows(0, m_model->rowCount());
    
    CustomerListModel* model = m_viewModel->customerModel();
    for (int i = 0; i < model->rowCount(); ++i) {
        Customer customer = model->getCustomerAt(i);
        
        QList<QStandardItem*> row;
        row << new QStandardItem(QString::number(customer.id()));
        row << new QStandardItem(customer.userId() > 0 ? QString::number(customer.userId()) : "-");
        row << new QStandardItem(customer.name());
        row << new QStandardItem(customer.phone());
        row << new QStandardItem(customer.createTime().toString("yyyy-MM-dd hh:mm:ss"));
        
        // 设置文本居中
        for (QStandardItem* item : row) {
            item->setTextAlignment(Qt::AlignCenter);
        }
        
        m_model->appendRow(row);
    }
}

/**
 * @brief 获取选中的客户ID
 */
int CustomerWidget::getSelectedCustomerId() const {
    QModelIndex index = m_tableView->currentIndex();
    if (index.isValid()) {
        return m_model->item(index.row(), 0)->text().toInt();
    }
    return -1;
}

/**
 * @brief 检查是否有选中行
 */
bool CustomerWidget::hasSelection() const {
    return m_tableView->currentIndex().isValid();
}

/**
 * @brief 处理新增按钮点击
 */
void CustomerWidget::onAddClicked() {
    CustomerDialog dialog(this, false);
    if (dialog.exec() == QDialog::Accepted) {
        QString name = dialog.getName();
        QString phone = dialog.getPhone();
        int userId = dialog.getUserId();
        
        if (name.isEmpty()) {
            QMessageBox::warning(this, "提示", "客户姓名不能为空");
            return;
        }
        
        m_viewModel->addCustomer(userId, name, phone);
    }
}

/**
 * @brief 处理编辑按钮点击
 */
void CustomerWidget::onEditClicked() {
    if (!hasSelection()) {
        QMessageBox::warning(this, "提示", "请先选择要编辑的客户");
        return;
    }
    
    int row = m_tableView->currentIndex().row();
    int id = m_model->item(row, 0)->text().toInt();
    QString userIdText = m_model->item(row, 1)->text();
    int userId = userIdText == "-" ? 0 : userIdText.toInt();
    QString name = m_model->item(row, 2)->text();
    QString phone = m_model->item(row, 3)->text();
    
    CustomerDialog dialog(this, true);
    dialog.setCustomerData(id, userId, name, phone);
    
    if (dialog.exec() == QDialog::Accepted) {
        m_viewModel->updateCustomer(id, dialog.getUserId(), dialog.getName(), dialog.getPhone());
    }
}

/**
 * @brief 处理删除按钮点击
 */
void CustomerWidget::onDeleteClicked() {
    if (!hasSelection()) {
        QMessageBox::warning(this, "提示", "请先选择要删除的客户");
        return;
    }
    
    int id = getSelectedCustomerId();
    QString name = m_model->item(m_tableView->currentIndex().row(), 2)->text();
    
    QMessageBox::StandardButton reply = QMessageBox::question(
        this, "确认删除",
        QString("确定要删除客户 \"%1\" 吗？").arg(name),
        QMessageBox::Yes | QMessageBox::No
    );
    
    if (reply == QMessageBox::Yes) {
        m_viewModel->deleteCustomer(id);
    }
}

/**
 * @brief 处理搜索按钮点击
 */
void CustomerWidget::onSearchClicked() {
    QString keyword = m_searchEdit->text().trimmed();
    m_viewModel->searchCustomers(keyword);
}

/**
 * @brief 处理刷新按钮点击
 */
void CustomerWidget::onRefreshClicked() {
    m_searchEdit->clear();
    refreshData();
}

/**
 * @brief 处理搜索框回车
 */
void CustomerWidget::onSearchReturnPressed() {
    onSearchClicked();
}

/**
 * @brief 处理表格双击
 */
void CustomerWidget::onTableDoubleClicked(const QModelIndex& index) {
    Q_UNUSED(index)
    onEditClicked();
}

/**
 * @brief 处理表格右键菜单
 */
void CustomerWidget::onTableContextMenu(const QPoint& pos) {
    QModelIndex index = m_tableView->indexAt(pos);
    if (!index.isValid()) {
        return;
    }
    
    m_tableView->selectRow(index.row());
    
    QMenu menu(this);
    QAction* editAction = menu.addAction("编辑");
    QAction* deleteAction = menu.addAction("删除");
    
    QAction* action = menu.exec(m_tableView->viewport()->mapToGlobal(pos));
    
    if (action == editAction) {
        onEditClicked();
    } else if (action == deleteAction) {
        onDeleteClicked();
    }
}

/**
 * @brief 处理操作成功
 */
void CustomerWidget::onOperationSuccess(const QString& message) {
    Q_UNUSED(message)
    // 操作成功时不显示消息框，避免干扰用户操作
}

/**
 * @brief 处理操作失败
 */
void CustomerWidget::onOperationFailed(const QString& error) {
    QMessageBox::warning(this, "操作失败", error);
}

/**
 * @brief 处理客户列表更新
 */
void CustomerWidget::onCustomersUpdated() {
    updateTable();
}
