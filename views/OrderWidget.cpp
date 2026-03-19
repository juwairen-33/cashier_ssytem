/**
 * @file OrderWidget.cpp
 * @brief 订单管理界面实现文件
 * @author Cashier System
 * @date 2026-03-19
 */

#include "OrderWidget.h"
#include "viewmodels/CashierViewModel.h"
#include <QDebug>
#include <QJsonDocument>

// ==================== CreateOrderDialog 实现 ====================

CreateOrderDialog::CreateOrderDialog(QWidget* parent)
    : QDialog(parent)
    , m_customerCombo(nullptr)
    , m_productSearchEdit(nullptr)
    , m_searchProductBtn(nullptr)
    , m_productTable(nullptr)
    , m_addProductBtn(nullptr)
    , m_removeProductBtn(nullptr)
    , m_remarkEdit(nullptr)
    , m_totalLabel(nullptr)
    , m_createBtn(nullptr)
    , m_clearBtn(nullptr)
    , m_closeBtn(nullptr)
    , m_viewModel(nullptr)
{
    m_viewModel = CashierViewModel::instance();
    setupUI();
    setupConnections();
    loadCustomers();
    loadProducts();
    
    setWindowTitle("创建订单");
    setFixedSize(900, 700);
    setWindowFlags(windowFlags() & ~Qt::WindowContextHelpButtonHint);
}

CreateOrderDialog::~CreateOrderDialog() {
}

void CreateOrderDialog::setupUI() {
    QVBoxLayout* mainLayout = new QVBoxLayout(this);
    mainLayout->setSpacing(15);
    mainLayout->setContentsMargins(20, 20, 20, 20);
    
    // 客户选择
    QHBoxLayout* customerLayout = new QHBoxLayout();
    QLabel* customerLabel = new QLabel("客户:", this);
    m_customerCombo = new QComboBox(this);
    m_customerCombo->setMinimumHeight(30);
    m_customerCombo->setMinimumWidth(300);
    customerLayout->addWidget(customerLabel);
    customerLayout->addWidget(m_customerCombo);
    customerLayout->addStretch();
    mainLayout->addLayout(customerLayout);
    
    // 商品搜索区域
    QHBoxLayout* searchLayout = new QHBoxLayout();
    QLabel* searchLabel = new QLabel("搜索商品:", this);
    m_productSearchEdit = new QLineEdit(this);
    m_productSearchEdit->setPlaceholderText("输入商品ID、名称或拼音搜索...");
    m_productSearchEdit->setMinimumWidth(300);
    
    m_searchProductBtn = new QPushButton("搜索", this);
    m_searchProductBtn->setFixedWidth(80);
    
    m_addProductBtn = new QPushButton("添加商品", this);
    m_addProductBtn->setFixedWidth(100);
    m_addProductBtn->setStyleSheet("background-color: #27ae60;");
    
    m_removeProductBtn = new QPushButton("移除选中", this);
    m_removeProductBtn->setFixedWidth(100);
    m_removeProductBtn->setStyleSheet("background-color: #e74c3c;");
    
    searchLayout->addWidget(searchLabel);
    searchLayout->addWidget(m_productSearchEdit);
    searchLayout->addWidget(m_searchProductBtn);
    searchLayout->addWidget(m_addProductBtn);
    searchLayout->addWidget(m_removeProductBtn);
    searchLayout->addStretch();
    mainLayout->addLayout(searchLayout);
    
    // 商品表格（Excel格式）
    QGroupBox* tableGroup = new QGroupBox("商品列表（双击价格可修改）", this);
    QVBoxLayout* tableLayout = new QVBoxLayout(tableGroup);
    
    m_productTable = new QTableWidget(this);
    m_productTable->setColumnCount(6);
    m_productTable->setHorizontalHeaderLabels({"商品ID", "商品名称", "拼音", "单价", "数量", "小计"});
    m_productTable->setSelectionBehavior(QAbstractItemView::SelectRows);
    m_productTable->setSelectionMode(QAbstractItemView::SingleSelection);
    m_productTable->setAlternatingRowColors(true);
    m_productTable->verticalHeader()->setVisible(false);
    m_productTable->setMinimumHeight(350);
    
    // 设置列宽
    m_productTable->setColumnWidth(0, 80);
    m_productTable->setColumnWidth(1, 200);
    m_productTable->setColumnWidth(2, 100);
    m_productTable->setColumnWidth(3, 100);
    m_productTable->setColumnWidth(4, 80);
    m_productTable->setColumnWidth(5, 100);
    m_productTable->horizontalHeader()->setStretchLastSection(true);
    
    tableLayout->addWidget(m_productTable);
    mainLayout->addWidget(tableGroup);
    
    // 备注
    QHBoxLayout* remarkLayout = new QHBoxLayout();
    QLabel* remarkLabel = new QLabel("备注:", this);
    m_remarkEdit = new QLineEdit(this);
    m_remarkEdit->setPlaceholderText("请输入订单备注（可选）");
    remarkLayout->addWidget(remarkLabel);
    remarkLayout->addWidget(m_remarkEdit);
    mainLayout->addLayout(remarkLayout);
    
    // 总金额
    m_totalLabel = new QLabel("总金额: ¥ 0.00", this);
    QFont totalFont = m_totalLabel->font();
    totalFont.setPointSize(16);
    totalFont.setBold(true);
    m_totalLabel->setFont(totalFont);
    m_totalLabel->setAlignment(Qt::AlignRight);
    m_totalLabel->setStyleSheet("color: #e74c3c;");
    mainLayout->addWidget(m_totalLabel);
    
    // 按钮
    QHBoxLayout* buttonLayout = new QHBoxLayout();
    buttonLayout->setSpacing(15);
    
    m_createBtn = new QPushButton("创建订单", this);
    m_createBtn->setMinimumHeight(40);
    m_createBtn->setMinimumWidth(120);
    m_createBtn->setCursor(Qt::PointingHandCursor);
    m_createBtn->setStyleSheet("background-color: #27ae60; font-size: 14px; font-weight: bold;");
    
    m_clearBtn = new QPushButton("清空", this);
    m_clearBtn->setMinimumHeight(40);
    m_clearBtn->setFixedWidth(80);
    m_clearBtn->setCursor(Qt::PointingHandCursor);
    m_clearBtn->setStyleSheet("background-color: #f39c12; font-size: 14px;");
    
    m_closeBtn = new QPushButton("关闭", this);
    m_closeBtn->setMinimumHeight(40);
    m_closeBtn->setFixedWidth(80);
    m_closeBtn->setCursor(Qt::PointingHandCursor);
    m_closeBtn->setStyleSheet("background-color: #95a5a6; font-size: 14px;");
    
    buttonLayout->addStretch();
    buttonLayout->addWidget(m_createBtn);
    buttonLayout->addWidget(m_clearBtn);
    buttonLayout->addWidget(m_closeBtn);
    mainLayout->addLayout(buttonLayout);
}

void CreateOrderDialog::setupConnections() {
    connect(m_createBtn, &QPushButton::clicked, this, &CreateOrderDialog::onCreateOrderClicked);
    connect(m_clearBtn, &QPushButton::clicked, this, &CreateOrderDialog::clearForm);
    connect(m_closeBtn, &QPushButton::clicked, this, &QDialog::reject);
    connect(m_addProductBtn, &QPushButton::clicked, this, &CreateOrderDialog::onAddProductClicked);
    connect(m_removeProductBtn, &QPushButton::clicked, this, &CreateOrderDialog::onRemoveProductClicked);
    connect(m_searchProductBtn, &QPushButton::clicked, this, &CreateOrderDialog::onSearchProductClicked);
    connect(m_customerCombo, QOverload<int>::of(&QComboBox::currentIndexChanged), this, &CreateOrderDialog::onCustomerChanged);
    connect(m_productSearchEdit, &QLineEdit::returnPressed, this, &CreateOrderDialog::onSearchProductClicked);
    connect(m_productTable, &QTableWidget::cellChanged, this, &CreateOrderDialog::onPriceChanged);
}

void CreateOrderDialog::loadCustomers() {
    m_customerCombo->clear();
    m_customerCombo->addItem("-- 请选择客户 --", -1);
    
    m_viewModel->refreshCustomers();
    CustomerListModel* model = m_viewModel->customerModel();
    
    for (int i = 0; i < model->rowCount(); ++i) {
        Customer customer = model->getCustomerAt(i);
        QString displayText = customer.name();
        if (customer.userId() > 0) {
            displayText = QString("[%1] %2").arg(customer.userId()).arg(customer.name());
        }
        m_customerCombo->addItem(displayText, customer.id());
    }
}

void CreateOrderDialog::loadProducts() {
    m_viewModel->refreshProducts();
    ProductListModel* model = m_viewModel->productModel();
    
    m_allProducts.clear();
    for (int i = 0; i < model->rowCount(); ++i) {
        m_allProducts.append(model->getProductAt(i));
    }
}

Product CreateOrderDialog::findProduct(const QString& keyword) {
    if (keyword.isEmpty()) {
        return Product();
    }
    
    // 先尝试按ID搜索
    bool isNumber = false;
    int id = keyword.toInt(&isNumber);
    
    for (const Product& product : m_allProducts) {
        if (isNumber && product.id() == id) {
            return product;
        }
        // 按名称或拼音匹配
        if (product.name().contains(keyword, Qt::CaseInsensitive) ||
            product.pinyin().contains(keyword, Qt::CaseInsensitive)) {
            return product;
        }
    }
    
    return Product();
}

void CreateOrderDialog::addProductToTable(const Product& product, int quantity, double customPrice) {
    // 检查是否已存在
    for (int row = 0; row < m_productTable->rowCount(); ++row) {
        int existingId = m_productTable->item(row, 0)->text().toInt();
        if (existingId == product.id()) {
            // 更新数量
            QSpinBox* qtySpin = qobject_cast<QSpinBox*>(m_productTable->cellWidget(row, 4));
            if (qtySpin) {
                int newQty = qtySpin->value() + quantity;
                if (newQty > product.stock()) {
                    QMessageBox::warning(this, "提示", "库存不足");
                    return;
                }
                qtySpin->setValue(newQty);
            }
            updateTotalAmount();
            return;
        }
    }
    
    // 检查库存
    if (quantity > product.stock()) {
        QMessageBox::warning(this, "提示", "库存不足");
        return;
    }
    
    // 断开cellChanged信号，避免添加行时触发
    m_productTable->blockSignals(true);
    
    int row = m_productTable->rowCount();
    m_productTable->insertRow(row);
    
    // 商品ID（不可编辑）
    QTableWidgetItem* idItem = new QTableWidgetItem(QString::number(product.id()));
    idItem->setFlags(idItem->flags() & ~Qt::ItemIsEditable);
    idItem->setTextAlignment(Qt::AlignCenter);
    m_productTable->setItem(row, 0, idItem);
    
    // 商品名称（不可编辑）
    QTableWidgetItem* nameItem = new QTableWidgetItem(product.name());
    nameItem->setFlags(nameItem->flags() & ~Qt::ItemIsEditable);
    nameItem->setTextAlignment(Qt::AlignCenter);
    m_productTable->setItem(row, 1, nameItem);
    
    // 拼音（不可编辑）
    QTableWidgetItem* pinyinItem = new QTableWidgetItem(product.pinyin().isEmpty() ? "-" : product.pinyin());
    pinyinItem->setFlags(pinyinItem->flags() & ~Qt::ItemIsEditable);
    pinyinItem->setTextAlignment(Qt::AlignCenter);
    m_productTable->setItem(row, 2, pinyinItem);
    
    // 单价（可编辑）
    double price = customPrice > 0 ? customPrice : product.price();
    QTableWidgetItem* priceItem = new QTableWidgetItem(QString::number(price, 'f', 2));
    priceItem->setTextAlignment(Qt::AlignCenter);
    m_productTable->setItem(row, 3, priceItem);
    
    // 数量（使用SpinBox）
    QSpinBox* qtySpinBox = new QSpinBox(this);
    qtySpinBox->setRange(1, product.stock());
    qtySpinBox->setValue(quantity);
    qtySpinBox->setAlignment(Qt::AlignCenter);
    connect(qtySpinBox, QOverload<int>::of(&QSpinBox::valueChanged), this, &CreateOrderDialog::updateTotalAmount);
    m_productTable->setCellWidget(row, 4, qtySpinBox);
    
    // 小计（不可编辑）
    double subtotal = price * quantity;
    QTableWidgetItem* subtotalItem = new QTableWidgetItem(QString::number(subtotal, 'f', 2));
    subtotalItem->setFlags(subtotalItem->flags() & ~Qt::ItemIsEditable);
    subtotalItem->setTextAlignment(Qt::AlignCenter);
    subtotalItem->setBackground(QColor(240, 240, 240));
    m_productTable->setItem(row, 5, subtotalItem);
    
    // 恢复信号
    m_productTable->blockSignals(false);
    
    updateTotalAmount();
}

void CreateOrderDialog::onAddProductClicked() {
    QString keyword = m_productSearchEdit->text().trimmed();
    if (keyword.isEmpty()) {
        QMessageBox::information(this, "提示", "请输入商品ID、名称或拼音进行搜索");
        return;
    }
    
    Product product = findProduct(keyword);
    if (!product.isValid()) {
        QMessageBox::warning(this, "提示", "未找到匹配的商品");
        return;
    }
    
    addProductToTable(product);
    m_productSearchEdit->clear();
}

void CreateOrderDialog::onSearchProductClicked() {
    onAddProductClicked();
}

void CreateOrderDialog::onRemoveProductClicked() {
    int row = m_productTable->currentRow();
    if (row >= 0) {
        m_productTable->removeRow(row);
        updateTotalAmount();
    }
}

void CreateOrderDialog::onCustomerChanged(int index) {
    Q_UNUSED(index)
}

void CreateOrderDialog::onProductSearchTextChanged(const QString& text) {
    Q_UNUSED(text)
    // 可以在这里实现实时搜索提示功能
}

void CreateOrderDialog::onPriceChanged(int row, int column) {
    // 只处理价格列（第3列）
    if (column != 3) return;
    
    QTableWidgetItem* priceItem = m_productTable->item(row, 3);
    if (!priceItem) return;
    
    bool ok = false;
    double price = priceItem->text().toDouble(&ok);
    if (!ok || price < 0) {
        price = 0;
        priceItem->setText("0.00");
    }
    
    // 更新小计
    QSpinBox* qtySpin = qobject_cast<QSpinBox*>(m_productTable->cellWidget(row, 4));
    int qty = qtySpin ? qtySpin->value() : 1;
    double subtotal = price * qty;
    
    QTableWidgetItem* subtotalItem = m_productTable->item(row, 5);
    if (subtotalItem) {
        subtotalItem->setText(QString::number(subtotal, 'f', 2));
    }
    
    updateTotalAmount();
}

void CreateOrderDialog::updateTotalAmount() {
    double total = 0;
    
    for (int row = 0; row < m_productTable->rowCount(); ++row) {
        QTableWidgetItem* priceItem = m_productTable->item(row, 3);
        QSpinBox* qtySpin = qobject_cast<QSpinBox*>(m_productTable->cellWidget(row, 4));
        
        if (priceItem && qtySpin) {
            double price = priceItem->text().toDouble();
            int qty = qtySpin->value();
            double subtotal = price * qty;
            total += subtotal;
            
            // 更新小计
            QTableWidgetItem* subtotalItem = m_productTable->item(row, 5);
            if (subtotalItem) {
                subtotalItem->setText(QString::number(subtotal, 'f', 2));
            }
        }
    }
    
    m_totalLabel->setText(QString("总金额: ¥ %1").arg(total, 0, 'f', 2));
}

void CreateOrderDialog::clearForm() {
    m_customerCombo->setCurrentIndex(0);
    m_productTable->setRowCount(0);
    m_remarkEdit->clear();
    m_productSearchEdit->clear();
    updateTotalAmount();
}

void CreateOrderDialog::onCreateOrderClicked() {
    int customerId = m_customerCombo->currentData().toInt();
    QString customerName = m_customerCombo->currentText();
    QString remark = m_remarkEdit->text().trimmed();
    
    if (customerId <= 0) {
        QMessageBox::warning(this, "提示", "请选择客户");
        return;
    }
    
    if (m_productTable->rowCount() == 0) {
        QMessageBox::warning(this, "提示", "请添加商品");
        return;
    }
    
    // 构建订单项JSON
    QJsonArray itemsArray;
    for (int row = 0; row < m_productTable->rowCount(); ++row) {
        QJsonObject obj;
        obj["productId"] = m_productTable->item(row, 0)->text().toInt();
        obj["productName"] = m_productTable->item(row, 1)->text();
        obj["price"] = m_productTable->item(row, 3)->text().toDouble();
        
        QSpinBox* qtySpin = qobject_cast<QSpinBox*>(m_productTable->cellWidget(row, 4));
        obj["quantity"] = qtySpin ? qtySpin->value() : 1;
        
        itemsArray.append(obj);
    }
    
    QJsonDocument doc(itemsArray);
    QString itemsJson = QString::fromUtf8(doc.toJson());
    
    // 创建订单
    if (m_viewModel->createOrder(customerId, customerName, itemsJson, remark)) {
        QMessageBox::information(this, "成功", "订单创建成功！");
        emit orderCreated();
        clearForm();
    } else {
        QMessageBox::warning(this, "失败", "订单创建失败：" + m_viewModel->lastError());
    }
}

// ==================== OrderWidget 实现 ====================

OrderWidget::OrderWidget(QWidget* parent)
    : QWidget(parent)
    , m_titleLabel(nullptr)
    , m_searchEdit(nullptr)
    , m_searchBtn(nullptr)
    , m_refreshBtn(nullptr)
    , m_createBtn(nullptr)
    , m_completeBtn(nullptr)
    , m_cancelBtn(nullptr)
    , m_tableView(nullptr)
    , m_model(nullptr)
    , m_viewModel(nullptr)
    , m_createDialog(nullptr)
{
    m_viewModel = CashierViewModel::instance();
    setupUI();
    setupConnections();
    setStyles();
}

OrderWidget::~OrderWidget() {
}

void OrderWidget::setupUI() {
    QVBoxLayout* mainLayout = new QVBoxLayout(this);
    mainLayout->setSpacing(15);
    mainLayout->setContentsMargins(15, 15, 15, 15);
    
    m_titleLabel = new QLabel("订单管理", this);
    QFont titleFont = m_titleLabel->font();
    titleFont.setPointSize(18);
    titleFont.setBold(true);
    m_titleLabel->setFont(titleFont);
    mainLayout->addWidget(m_titleLabel);
    
    QHBoxLayout* toolbarLayout = new QHBoxLayout();
    toolbarLayout->setSpacing(10);
    
    m_searchEdit = new QLineEdit(this);
    m_searchEdit->setPlaceholderText("搜索订单（客户名称）");
    m_searchEdit->setMaxLength(50);
    m_searchEdit->setMinimumWidth(250);
    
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
    
    QHBoxLayout* actionLayout = new QHBoxLayout();
    actionLayout->setSpacing(10);
    
    m_createBtn = new QPushButton("创建订单", this);
    m_createBtn->setFixedWidth(100);
    m_createBtn->setCursor(Qt::PointingHandCursor);
    m_createBtn->setStyleSheet("background-color: #27ae60;");
    
    m_completeBtn = new QPushButton("完成", this);
    m_completeBtn->setFixedWidth(80);
    m_completeBtn->setCursor(Qt::PointingHandCursor);
    m_completeBtn->setStyleSheet("background-color: #3498db;");
    
    m_cancelBtn = new QPushButton("取消", this);
    m_cancelBtn->setFixedWidth(80);
    m_cancelBtn->setCursor(Qt::PointingHandCursor);
    m_cancelBtn->setStyleSheet("background-color: #e74c3c;");
    
    actionLayout->addWidget(m_createBtn);
    actionLayout->addWidget(m_completeBtn);
    actionLayout->addWidget(m_cancelBtn);
    actionLayout->addStretch();
    mainLayout->addLayout(actionLayout);
    
    m_tableView = new QTableView(this);
    m_tableView->setSelectionBehavior(QAbstractItemView::SelectRows);
    m_tableView->setSelectionMode(QAbstractItemView::SingleSelection);
    m_tableView->setAlternatingRowColors(true);
    m_tableView->setEditTriggers(QAbstractItemView::NoEditTriggers);
    m_tableView->verticalHeader()->setVisible(false);
    m_tableView->setContextMenuPolicy(Qt::CustomContextMenu);
    
    m_model = new QStandardItemModel(this);
    m_model->setHorizontalHeaderLabels({"ID", "客户", "总金额", "状态", "备注", "创建时间"});
    m_tableView->setModel(m_model);
    
    m_tableView->setColumnWidth(0, 60);
    m_tableView->setColumnWidth(1, 150);
    m_tableView->setColumnWidth(2, 120);
    m_tableView->setColumnWidth(3, 100);
    m_tableView->setColumnWidth(4, 200);
    m_tableView->horizontalHeader()->setStretchLastSection(true);
    
    mainLayout->addWidget(m_tableView);
}

void OrderWidget::setupConnections() {
    connect(m_createBtn, &QPushButton::clicked, this, &OrderWidget::onCreateOrderClicked);
    connect(m_completeBtn, &QPushButton::clicked, this, &OrderWidget::onCompleteOrderClicked);
    connect(m_cancelBtn, &QPushButton::clicked, this, &OrderWidget::onCancelOrderClicked);
    connect(m_searchBtn, &QPushButton::clicked, this, &OrderWidget::onSearchClicked);
    connect(m_refreshBtn, &QPushButton::clicked, this, &OrderWidget::onRefreshClicked);
    connect(m_searchEdit, &QLineEdit::returnPressed, this, &OrderWidget::onSearchReturnPressed);
    connect(m_tableView, &QTableView::doubleClicked, this, &OrderWidget::onTableDoubleClicked);
    connect(m_tableView, &QTableView::customContextMenuRequested, this, &OrderWidget::onTableContextMenu);
    
    connect(m_viewModel, &CashierViewModel::operationSuccess, this, &OrderWidget::onOperationSuccess);
    connect(m_viewModel, &CashierViewModel::operationFailed, this, &OrderWidget::onOperationFailed);
    connect(m_viewModel, &CashierViewModel::ordersUpdated, this, &OrderWidget::onOrdersUpdated);
}

void OrderWidget::setStyles() {
    setStyleSheet(R"(
        QWidget { background-color: #ffffff; }
        QLabel { color: #333333; }
        QLineEdit {
            padding: 6px 10px;
            border: 1px solid #cccccc;
            border-radius: 4px;
            background-color: white;
            font-size: 13px;
        }
        QLineEdit:focus { border: 2px solid #4a90d9; }
        QPushButton {
            padding: 6px 12px;
            border: none;
            border-radius: 4px;
            font-size: 13px;
            background-color: #4a90d9;
            color: white;
        }
        QPushButton:hover { background-color: #357abd; }
        QPushButton:pressed { background-color: #2a5f8f; }
        QTableView {
            border: 1px solid #dddddd;
            border-radius: 4px;
            background-color: white;
            gridline-color: #e0e0e0;
            font-size: 13px;
        }
        QTableView::item { padding: 5px; }
        QTableView::item:selected { background-color: #4a90d9; color: white; }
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

void OrderWidget::refreshData() {
    m_viewModel->refreshOrders();
}

void OrderWidget::updateTable() {
    m_model->removeRows(0, m_model->rowCount());
    
    OrderListModel* model = m_viewModel->orderModel();
    for (int i = 0; i < model->rowCount(); ++i) {
        Order order = model->getOrderAt(i);
        
        QList<QStandardItem*> row;
        row << new QStandardItem(QString::number(order.id()));
        row << new QStandardItem(order.customerName());
        row << new QStandardItem(QString("¥ %1").arg(order.totalAmount(), 0, 'f', 2));
        row << new QStandardItem(order.statusText());
        row << new QStandardItem(order.remark());
        row << new QStandardItem(order.createTime().toString("yyyy-MM-dd hh:mm:ss"));
        
        for (QStandardItem* item : row) {
            item->setTextAlignment(Qt::AlignCenter);
        }
        
        m_model->appendRow(row);
    }
}

int OrderWidget::getSelectedOrderId() const {
    QModelIndex index = m_tableView->currentIndex();
    if (index.isValid()) {
        return m_model->item(index.row(), 0)->text().toInt();
    }
    return -1;
}

bool OrderWidget::hasSelection() const {
    return m_tableView->currentIndex().isValid();
}

void OrderWidget::onCreateOrderClicked() {
    if (!m_createDialog) {
        m_createDialog = new CreateOrderDialog(this);
        connect(m_createDialog, &CreateOrderDialog::orderCreated, this, &OrderWidget::refreshData);
    } else {
        m_createDialog->loadCustomers();
        m_createDialog->loadProducts();
    }
    m_createDialog->show();
    m_createDialog->raise();
    m_createDialog->activateWindow();
}

void OrderWidget::onCompleteOrderClicked() {
    if (!hasSelection()) {
        QMessageBox::warning(this, "提示", "请先选择要完成的订单");
        return;
    }
    
    int id = getSelectedOrderId();
    
    QMessageBox::StandardButton reply = QMessageBox::question(
        this, "确认完成", "确定要完成该订单吗？",
        QMessageBox::Yes | QMessageBox::No);
    
    if (reply == QMessageBox::Yes) {
        m_viewModel->completeOrder(id);
    }
}

void OrderWidget::onCancelOrderClicked() {
    if (!hasSelection()) {
        QMessageBox::warning(this, "提示", "请先选择要取消的订单");
        return;
    }
    
    int id = getSelectedOrderId();
    
    QMessageBox::StandardButton reply = QMessageBox::question(
        this, "确认取消", "确定要取消该订单吗？取消后库存将恢复。",
        QMessageBox::Yes | QMessageBox::No);
    
    if (reply == QMessageBox::Yes) {
        m_viewModel->cancelOrder(id);
    }
}

void OrderWidget::onSearchClicked() {
    QString keyword = m_searchEdit->text().trimmed();
    m_viewModel->searchOrders(keyword);
}

void OrderWidget::onRefreshClicked() {
    m_searchEdit->clear();
    refreshData();
}

void OrderWidget::onSearchReturnPressed() {
    onSearchClicked();
}

void OrderWidget::onTableDoubleClicked(const QModelIndex& index) {
    Q_UNUSED(index)
    int orderId = getSelectedOrderId();
    if (orderId > 0) {
        showOrderDetail(orderId);
    }
}

void OrderWidget::onTableContextMenu(const QPoint& pos) {
    QModelIndex index = m_tableView->indexAt(pos);
    if (!index.isValid()) return;
    
    m_tableView->selectRow(index.row());
    
    QMenu menu(this);
    QAction* detailAction = menu.addAction("查看详情");
    QAction* completeAction = menu.addAction("完成订单");
    QAction* cancelAction = menu.addAction("取消订单");
    
    QAction* action = menu.exec(m_tableView->viewport()->mapToGlobal(pos));
    
    if (action == detailAction) {
        showOrderDetail(getSelectedOrderId());
    } else if (action == completeAction) {
        onCompleteOrderClicked();
    } else if (action == cancelAction) {
        onCancelOrderClicked();
    }
}

void OrderWidget::showOrderDetail(int /*orderId*/) {
    Order order = m_viewModel->orderModel()->getOrderAt(
        m_tableView->currentIndex().row());
    
    QString detail = QString(
        "订单ID: %1\n"
        "客户: %2\n"
        "总金额: ¥%3\n"
        "状态: %4\n"
        "备注: %5\n"
        "创建时间: %6\n\n"
        "商品列表:\n"
    ).arg(order.id())
     .arg(order.customerName())
     .arg(order.totalAmount(), 0, 'f', 2)
     .arg(order.statusText())
     .arg(order.remark().isEmpty() ? "无" : order.remark())
     .arg(order.createTime().toString("yyyy-MM-dd hh:mm:ss"));
    
    for (const auto& item : order.items()) {
        detail += QString("- %1 x %2 = ¥%3\n")
            .arg(item.productName())
            .arg(item.quantity())
            .arg(item.subtotal(), 0, 'f', 2);
    }
    
    QMessageBox::information(this, "订单详情", detail);
}

void OrderWidget::onOperationSuccess(const QString& message) {
    Q_UNUSED(message)
}

void OrderWidget::onOperationFailed(const QString& error) {
    QMessageBox::warning(this, "操作失败", error);
}

void OrderWidget::onOrdersUpdated() {
    updateTable();
}
