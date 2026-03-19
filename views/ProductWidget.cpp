/**
 * @file ProductWidget.cpp
 * @brief 商品管理界面实现文件
 * @author Cashier System
 * @date 2026-03-19
 * 
 * 说明：实现商品管理界面的所有交互逻辑
 */

#include "ProductWidget.h"
#include "viewmodels/CashierViewModel.h"
#include <QDebug>

// ==================== ProductDialog 实现 ====================

/**
 * @brief 构造函数
 */
ProductDialog::ProductDialog(QWidget* parent, bool isEdit)
    : QDialog(parent)
    , m_nameEdit(nullptr)
    , m_pinyinEdit(nullptr)
    , m_priceSpinBox(nullptr)
    , m_stockSpinBox(nullptr)
    , m_okBtn(nullptr)
    , m_cancelBtn(nullptr)
    , m_productId(0)
    , m_isEdit(isEdit)
{
    setupUI();
    setupConnections();
    setStyles();
    
    setWindowTitle(isEdit ? "编辑商品" : "新增商品");
    setFixedSize(400, 280);
    setWindowFlags(windowFlags() & ~Qt::WindowContextHelpButtonHint);
}

/**
 * @brief 析构函数
 */
ProductDialog::~ProductDialog() {
}

/**
 * @brief 初始化界面
 */
void ProductDialog::setupUI() {
    QVBoxLayout* mainLayout = new QVBoxLayout(this);
    mainLayout->setSpacing(15);
    mainLayout->setContentsMargins(20, 20, 20, 20);
    
    // 表单区域
    QGridLayout* formLayout = new QGridLayout();
    formLayout->setSpacing(10);
    
    // 名称
    QLabel* nameLabel = new QLabel("名称:", this);
    m_nameEdit = new QLineEdit(this);
    m_nameEdit->setPlaceholderText("请输入商品名称");
    m_nameEdit->setMaxLength(100);
    formLayout->addWidget(nameLabel, 0, 0);
    formLayout->addWidget(m_nameEdit, 0, 1);
    
    // 拼音
    QLabel* pinyinLabel = new QLabel("拼音:", this);
    m_pinyinEdit = new QLineEdit(this);
    m_pinyinEdit->setPlaceholderText("商品拼音首字母，用于搜索（可选）");
    m_pinyinEdit->setMaxLength(50);
    formLayout->addWidget(pinyinLabel, 1, 0);
    formLayout->addWidget(m_pinyinEdit, 1, 1);
    
    // 价格
    QLabel* priceLabel = new QLabel("价格:", this);
    m_priceSpinBox = new QDoubleSpinBox(this);
    m_priceSpinBox->setRange(0.00, 999999.99);
    m_priceSpinBox->setDecimals(2);
    m_priceSpinBox->setSingleStep(0.5);
    m_priceSpinBox->setPrefix("¥ ");
    m_priceSpinBox->setMinimumHeight(30);
    formLayout->addWidget(priceLabel, 2, 0);
    formLayout->addWidget(m_priceSpinBox, 2, 1);
    
    // 库存
    QLabel* stockLabel = new QLabel("库存:", this);
    m_stockSpinBox = new QSpinBox(this);
    m_stockSpinBox->setRange(0, 999999);
    m_stockSpinBox->setSingleStep(1);
    m_stockSpinBox->setSuffix(" 件");
    m_stockSpinBox->setMinimumHeight(30);
    formLayout->addWidget(stockLabel, 3, 0);
    formLayout->addWidget(m_stockSpinBox, 3, 1);
    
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
void ProductDialog::setupConnections() {
    connect(m_okBtn, &QPushButton::clicked, this, &QDialog::accept);
    connect(m_cancelBtn, &QPushButton::clicked, this, &QDialog::reject);
    connect(m_nameEdit, &QLineEdit::returnPressed, this, &QDialog::accept);
}

/**
 * @brief 设置样式
 */
void ProductDialog::setStyles() {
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
        
        QDoubleSpinBox, QSpinBox {
            padding: 5px 10px;
            border: 1px solid #cccccc;
            border-radius: 4px;
            background-color: white;
            font-size: 14px;
        }
        
        QDoubleSpinBox:focus, QSpinBox:focus {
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
 * @brief 设置商品数据
 */
void ProductDialog::setProductData(int id, const QString& name, const QString& pinyin, double price, int stock) {
    m_productId = id;
    m_nameEdit->setText(name);
    m_pinyinEdit->setText(pinyin);
    m_priceSpinBox->setValue(price);
    m_stockSpinBox->setValue(stock);
}

/**
 * @brief 获取商品名称
 */
QString ProductDialog::getName() const {
    return m_nameEdit->text().trimmed();
}

/**
 * @brief 获取商品拼音
 */
QString ProductDialog::getPinyin() const {
    return m_pinyinEdit->text().trimmed();
}

/**
 * @brief 获取商品价格
 */
double ProductDialog::getPrice() const {
    return m_priceSpinBox->value();
}

/**
 * @brief 获取商品库存
 */
int ProductDialog::getStock() const {
    return m_stockSpinBox->value();
}

/**
 * @brief 获取商品ID
 */
int ProductDialog::getProductId() const {
    return m_productId;
}

// ==================== ProductWidget 实现 ====================

/**
 * @brief 构造函数
 */
ProductWidget::ProductWidget(QWidget* parent)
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
ProductWidget::~ProductWidget() {
}

/**
 * @brief 初始化界面
 */
void ProductWidget::setupUI() {
    QVBoxLayout* mainLayout = new QVBoxLayout(this);
    mainLayout->setSpacing(15);
    mainLayout->setContentsMargins(15, 15, 15, 15);
    
    // 标题
    m_titleLabel = new QLabel("商品管理", this);
    QFont titleFont = m_titleLabel->font();
    titleFont.setPointSize(16);
    titleFont.setBold(true);
    m_titleLabel->setFont(titleFont);
    mainLayout->addWidget(m_titleLabel);
    
    // 工具栏
    QHBoxLayout* toolbarLayout = new QHBoxLayout();
    toolbarLayout->setSpacing(10);
    
    m_searchEdit = new QLineEdit(this);
    m_searchEdit->setPlaceholderText("搜索商品（ID/名称/拼音）");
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
    
    m_addBtn = new QPushButton("新增商品", this);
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
    m_model->setHorizontalHeaderLabels({"ID", "名称", "拼音", "价格", "库存", "创建时间"});
    m_tableView->setModel(m_model);
    
    // 设置列宽
    m_tableView->setColumnWidth(0, 60);
    m_tableView->setColumnWidth(1, 120);
    m_tableView->setColumnWidth(2, 100);
    m_tableView->setColumnWidth(3, 100);
    m_tableView->setColumnWidth(4, 80);
    m_tableView->horizontalHeader()->setStretchLastSection(true);
    
    mainLayout->addWidget(m_tableView);
}

/**
 * @brief 初始化信号连接
 */
void ProductWidget::setupConnections() {
    // 按钮点击
    connect(m_addBtn, &QPushButton::clicked, this, &ProductWidget::onAddClicked);
    connect(m_editBtn, &QPushButton::clicked, this, &ProductWidget::onEditClicked);
    connect(m_deleteBtn, &QPushButton::clicked, this, &ProductWidget::onDeleteClicked);
    connect(m_searchBtn, &QPushButton::clicked, this, &ProductWidget::onSearchClicked);
    connect(m_refreshBtn, &QPushButton::clicked, this, &ProductWidget::onRefreshClicked);
    
    // 搜索框回车
    connect(m_searchEdit, &QLineEdit::returnPressed, this, &ProductWidget::onSearchReturnPressed);
    
    // 表格双击
    connect(m_tableView, &QTableView::doubleClicked, this, &ProductWidget::onTableDoubleClicked);
    
    // 右键菜单
    connect(m_tableView, &QTableView::customContextMenuRequested, this, &ProductWidget::onTableContextMenu);
    
    // ViewModel 信号
    connect(m_viewModel, &CashierViewModel::operationSuccess, this, &ProductWidget::onOperationSuccess);
    connect(m_viewModel, &CashierViewModel::operationFailed, this, &ProductWidget::onOperationFailed);
    connect(m_viewModel, &CashierViewModel::productsUpdated, this, &ProductWidget::onProductsUpdated);
}

/**
 * @brief 设置样式
 */
void ProductWidget::setStyles() {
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
void ProductWidget::refreshData() {
    m_viewModel->refreshProducts();
}

/**
 * @brief 更新表格数据
 */
void ProductWidget::updateTable() {
    m_model->removeRows(0, m_model->rowCount());
    
    ProductListModel* model = m_viewModel->productModel();
    for (int i = 0; i < model->rowCount(); ++i) {
        Product product = model->getProductAt(i);
        
        QList<QStandardItem*> row;
        row << new QStandardItem(QString::number(product.id()));
        row << new QStandardItem(product.name());
        row << new QStandardItem(product.pinyin().isEmpty() ? "-" : product.pinyin());
        row << new QStandardItem(QString("¥ %1").arg(product.price(), 0, 'f', 2));
        row << new QStandardItem(QString::number(product.stock()));
        row << new QStandardItem(product.createTime().toString("yyyy-MM-dd hh:mm:ss"));
        
        // 设置文本居中
        for (QStandardItem* item : row) {
            item->setTextAlignment(Qt::AlignCenter);
        }
        
        m_model->appendRow(row);
    }
}

/**
 * @brief 获取选中的商品ID
 */
int ProductWidget::getSelectedProductId() const {
    QModelIndex index = m_tableView->currentIndex();
    if (index.isValid()) {
        return m_model->item(index.row(), 0)->text().toInt();
    }
    return -1;
}

/**
 * @brief 检查是否有选中行
 */
bool ProductWidget::hasSelection() const {
    return m_tableView->currentIndex().isValid();
}

/**
 * @brief 处理新增按钮点击
 */
void ProductWidget::onAddClicked() {
    ProductDialog dialog(this, false);
    if (dialog.exec() == QDialog::Accepted) {
        QString name = dialog.getName();
        QString pinyin = dialog.getPinyin();
        double price = dialog.getPrice();
        int stock = dialog.getStock();
        
        if (name.isEmpty()) {
            QMessageBox::warning(this, "提示", "商品名称不能为空");
            return;
        }
        
        m_viewModel->addProduct(name, pinyin, price, stock);
    }
}

/**
 * @brief 处理编辑按钮点击
 */
void ProductWidget::onEditClicked() {
    if (!hasSelection()) {
        QMessageBox::warning(this, "提示", "请先选择要编辑的商品");
        return;
    }
    
    int row = m_tableView->currentIndex().row();
    int id = m_model->item(row, 0)->text().toInt();
    QString name = m_model->item(row, 1)->text();
    QString pinyin = m_model->item(row, 2)->text();
    if (pinyin == "-") pinyin = "";
    
    // 解析价格（去掉 ¥ 符号）
    QString priceStr = m_model->item(row, 3)->text();
    priceStr.remove("¥ ");
    priceStr = priceStr.trimmed();
    double price = priceStr.toDouble();
    
    int stock = m_model->item(row, 4)->text().toInt();
    
    ProductDialog dialog(this, true);
    dialog.setProductData(id, name, pinyin, price, stock);
    
    if (dialog.exec() == QDialog::Accepted) {
        m_viewModel->updateProduct(id, dialog.getName(), dialog.getPinyin(), dialog.getPrice(), dialog.getStock());
    }
}

/**
 * @brief 处理删除按钮点击
 */
void ProductWidget::onDeleteClicked() {
    if (!hasSelection()) {
        QMessageBox::warning(this, "提示", "请先选择要删除的商品");
        return;
    }
    
    int id = getSelectedProductId();
    QString name = m_model->item(m_tableView->currentIndex().row(), 1)->text();
    
    QMessageBox::StandardButton reply = QMessageBox::question(
        this, "确认删除",
        QString("确定要删除商品 \"%1\" 吗？").arg(name),
        QMessageBox::Yes | QMessageBox::No
    );
    
    if (reply == QMessageBox::Yes) {
        m_viewModel->deleteProduct(id);
    }
}

/**
 * @brief 处理搜索按钮点击
 */
void ProductWidget::onSearchClicked() {
    QString keyword = m_searchEdit->text().trimmed();
    m_viewModel->searchProducts(keyword);
}

/**
 * @brief 处理刷新按钮点击
 */
void ProductWidget::onRefreshClicked() {
    m_searchEdit->clear();
    refreshData();
}

/**
 * @brief 处理搜索框回车
 */
void ProductWidget::onSearchReturnPressed() {
    onSearchClicked();
}

/**
 * @brief 处理表格双击
 */
void ProductWidget::onTableDoubleClicked(const QModelIndex& index) {
    Q_UNUSED(index)
    onEditClicked();
}

/**
 * @brief 处理表格右键菜单
 */
void ProductWidget::onTableContextMenu(const QPoint& pos) {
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
void ProductWidget::onOperationSuccess(const QString& message) {
    Q_UNUSED(message)
    // 操作成功时不显示消息框，避免干扰用户操作
}

/**
 * @brief 处理操作失败
 */
void ProductWidget::onOperationFailed(const QString& error) {
    QMessageBox::warning(this, "操作失败", error);
}

/**
 * @brief 处理商品列表更新
 */
void ProductWidget::onProductsUpdated() {
    updateTable();
}
