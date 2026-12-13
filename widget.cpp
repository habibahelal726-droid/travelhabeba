#include "habeba.h"

#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QGridLayout>
#include <QFormLayout>
#include <QFrame>
#include <QHeaderView>
#include <QMessageBox>
#include <QSqlQuery>
#include <QSqlError>

Widget::Widget(QWidget *parent)
    : QWidget(parent)
{
    setWindowTitle("Travel Habeba — نظام الحج والعمرة والسياحة");
    setLayoutDirection(Qt::RightToLeft);
    resize(1060, 740);

    setupUi();
    applyGreyBabyBlueTheme();
    updateCrudButtonsState();

    if (initDatabase()) {
        seedDefaultPackages();
        onCategoryChanged(0);
        refreshBookingsTable();
        refreshPackagesTable();
        updateStats();
    }
}

Widget::~Widget()
{
    if (m_db.isOpen()) {
        m_db.close();
    }
}

void Widget::setupUi()
{
    auto *mainLayout = new QVBoxLayout(this);
    mainLayout->setContentsMargins(18, 16, 18, 16);
    mainLayout->setSpacing(12);

    auto *header = new QFrame(this);
    header->setObjectName("headerBox");
    auto *headerLayout = new QHBoxLayout(header);
    headerLayout->setContentsMargins(16, 12, 16, 12);

    auto *titleCol = new QVBoxLayout();
    auto *titleLbl = new QLabel("Travel Habeba — إدارة رحلات الحج والعمرة والسياحة", header);
    titleLbl->setObjectName("headerTitle");
    auto *subLbl = new QLabel("اختر نوع الرحلة أولاً لتظهر الحقول الخاصة به ويخرج السعر تلقائياً من قاعدة البيانات", header);
    subLbl->setObjectName("headerSub");
    titleCol->addWidget(titleLbl);
    titleCol->addWidget(subLbl);

    headerLayout->addLayout(titleCol);
    headerLayout->addStretch();
    mainLayout->addWidget(header);

    auto *statsRow = new QHBoxLayout();
    statsRow->setSpacing(10);

    auto makeStatCard = [this](const QString &caption, QLabel *&valPtr) -> QFrame * {
        auto *box = new QFrame(this);
        box->setObjectName("statBox");
        auto *v = new QVBoxLayout(box);
        v->setContentsMargins(12, 8, 12, 8);
        v->setSpacing(2);

        auto *cap = new QLabel(caption, box);
        cap->setObjectName("statCaption");
        valPtr = new QLabel("0", box);
        valPtr->setObjectName("statNumber");

        v->addWidget(cap);
        v->addWidget(valPtr);
        return box;
    };

    statsRow->addWidget(makeStatCard("إجمالي الحجوزات", m_statTotalBookings));
    statsRow->addWidget(makeStatCard("حجوزات الحج والعمرة", m_statHajjCount));
    statsRow->addWidget(makeStatCard("حجوزات السياحة", m_statTourismCount));
    statsRow->addWidget(makeStatCard("إجمالي الإيرادات (ج.م)", m_statRevenue));
    mainLayout->addLayout(statsRow);

    m_tabs = new QTabWidget(this);
    m_tabs->setLayoutDirection(Qt::RightToLeft);
    m_tabs->addTab(createBookingTab(), "حجز رحلة");
    m_tabs->addTab(createPackagesTab(), "الباقات والأسعار في الداتابيز");
    mainLayout->addWidget(m_tabs);
}

QWidget *Widget::createBookingTab()
{
    auto *page = new QWidget(this);
    page->setLayoutDirection(Qt::RightToLeft);
    auto *layout = new QVBoxLayout(page);
    layout->setContentsMargins(12, 12, 12, 12);
    layout->setSpacing(10);

    auto *step1Lbl = new QLabel("أولاً: اختر نوع الرحلة", page);
    step1Lbl->setObjectName("stepTitle");
    layout->addWidget(step1Lbl);

    auto *typeRow = new QHBoxLayout();
    typeRow->setSpacing(12);

    m_hajjBtn = new QPushButton("حج وعمرة\nبرامج مكة والمدينة، نوع النسك، ومستوى الفندق", page);
    m_hajjBtn->setObjectName("typeCardBtn");
    m_hajjBtn->setCheckable(true);
    m_hajjBtn->setChecked(true);
    m_hajjBtn->setMinimumHeight(60);

    m_tourismBtn = new QPushButton("رحلة سياحية\nالوجهات السياحية، وسيلة الانتقال، ونوع الإقامة", page);
    m_tourismBtn->setObjectName("typeCardBtn");
    m_tourismBtn->setCheckable(true);
    m_tourismBtn->setMinimumHeight(60);

    m_categoryGroup = new QButtonGroup(this);
    m_categoryGroup->setExclusive(true);
    m_categoryGroup->addButton(m_hajjBtn, 0);
    m_categoryGroup->addButton(m_tourismBtn, 1);

    typeRow->addWidget(m_hajjBtn);
    typeRow->addWidget(m_tourismBtn);
    layout->addLayout(typeRow);

    m_step2Title = new QLabel("ثانياً: بيانات حجز الحج والعمرة", page);
    m_step2Title->setObjectName("stepTitle");
    layout->addWidget(m_step2Title);

    auto *formCard = new QFrame(page);
    formCard->setObjectName("cardBox");
    auto *formCardLayout = new QHBoxLayout(formCard);
    formCardLayout->setContentsMargins(14, 12, 14, 12);
    formCardLayout->setSpacing(14);

    auto *grid = new QGridLayout();
    grid->setHorizontalSpacing(10);
    grid->setVerticalSpacing(8);

    m_nameInput = new QLineEdit(formCard);
    m_nameInput->setPlaceholderText("اكتب اسم العميل أو المعتمر");

    m_phoneInput = new QLineEdit(formCard);
    m_phoneInput->setPlaceholderText("مثال: 01012345678");

    m_packageCombo = new QComboBox(formCard);

    m_travelersSpin = new QSpinBox(formCard);
    m_travelersSpin->setRange(1, 50);
    m_travelersSpin->setValue(1);
    m_travelersSpin->setSuffix(" فرد");

    m_field1Label = new QLabel("نوع النسك:", formCard);
    m_field1Combo = new QComboBox(formCard);

    m_field2Label = new QLabel("مستوى الفندق:", formCard);
    m_field2Combo = new QComboBox(formCard);

    grid->addWidget(new QLabel("اسم العميل:", formCard), 0, 0);
    grid->addWidget(m_nameInput, 0, 1);
    grid->addWidget(new QLabel("رقم الهاتف:", formCard), 0, 2);
    grid->addWidget(m_phoneInput, 0, 3);

    grid->addWidget(new QLabel("الباقة / الرحلة:", formCard), 1, 0);
    grid->addWidget(m_packageCombo, 1, 1);
    grid->addWidget(new QLabel("عدد الأفراد:", formCard), 1, 2);
    grid->addWidget(m_travelersSpin, 1, 3);

    grid->addWidget(m_field1Label, 2, 0);
    grid->addWidget(m_field1Combo, 2, 1);
    grid->addWidget(m_field2Label, 2, 2);
    grid->addWidget(m_field2Combo, 2, 3);

    formCardLayout->addLayout(grid, 3);

    auto *priceCard = new QFrame(formCard);
    priceCard->setObjectName("priceCard");
    priceCard->setMinimumWidth(215);
    auto *priceLayout = new QVBoxLayout(priceCard);
    priceLayout->setContentsMargins(12, 10, 12, 10);
    priceLayout->setSpacing(4);

    auto *priceHead = new QLabel("السعر من الداتابيز", priceCard);
    priceHead->setObjectName("priceHead");

    auto *unitCap = new QLabel("سعر الفرد:", priceCard);
    unitCap->setObjectName("priceCaption");
    m_unitPriceLabel = new QLabel("0.00 ج.م", priceCard);
    m_unitPriceLabel->setObjectName("unitPriceVal");

    auto *totCap = new QLabel("الإجمالي:", priceCard);
    totCap->setObjectName("priceCaption");
    m_totalPriceLabel = new QLabel("0.00 ج.م", priceCard);
    m_totalPriceLabel->setObjectName("totalPriceVal");

    priceLayout->addWidget(priceHead);
    priceLayout->addWidget(unitCap);
    priceLayout->addWidget(m_unitPriceLabel);
    priceLayout->addSpacing(4);
    priceLayout->addWidget(totCap);
    priceLayout->addWidget(m_totalPriceLabel);
    priceLayout->addStretch();

    formCardLayout->addWidget(priceCard, 1);
    layout->addWidget(formCard);

    auto *btnRow = new QHBoxLayout();
    btnRow->setSpacing(8);

    m_bookInsertBtn = new QPushButton("إضافة حجز (Insert)", page);
    m_bookInsertBtn->setObjectName("babyBlueBtn");

    m_bookSelectBtn = new QPushButton("عرض / تحديث (Select)", page);
    m_bookSelectBtn->setObjectName("greyBtn");

    m_bookUpdateBtn = new QPushButton("تعديل المحدد (Update)", page);
    m_bookUpdateBtn->setObjectName("greyBtn");

    m_bookDeleteBtn = new QPushButton("حذف المحدد (Delete)", page);
    m_bookDeleteBtn->setObjectName("deleteBtn");

    btnRow->addWidget(m_bookInsertBtn);
    btnRow->addWidget(m_bookSelectBtn);
    btnRow->addWidget(m_bookUpdateBtn);
    btnRow->addWidget(m_bookDeleteBtn);
    btnRow->addStretch();
    layout->addLayout(btnRow);

    m_bookingsTable = new QTableWidget(page);
    m_bookingsTable->setLayoutDirection(Qt::RightToLeft);
    m_bookingsTable->setColumnCount(9);
    m_bookingsTable->setHorizontalHeaderLabels({
        "ID", "النوع", "اسم العميل", "الهاتف", "الباقة / الرحلة",
        "تفصيل 1", "تفصيل 2", "الأفراد", "الإجمالي"
    });
    m_bookingsTable->setSelectionBehavior(QAbstractItemView::SelectRows);
    m_bookingsTable->setSelectionMode(QAbstractItemView::SingleSelection);
    m_bookingsTable->setEditTriggers(QAbstractItemView::NoEditTriggers);
    m_bookingsTable->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    m_bookingsTable->verticalHeader()->setDefaultSectionSize(32);
    m_bookingsTable->verticalHeader()->setVisible(false);
    layout->addWidget(m_bookingsTable);

    connect(m_categoryGroup, &QButtonGroup::idClicked, this, &Widget::onCategoryChanged);
    connect(m_packageCombo, &QComboBox::currentIndexChanged, this, &Widget::onPackageChanged);
    connect(m_travelersSpin, &QSpinBox::valueChanged, this, &Widget::onTravelersCountChanged);

    connect(m_bookInsertBtn, &QPushButton::clicked, this, &Widget::onInsertBooking);
    connect(m_bookSelectBtn, &QPushButton::clicked, this, &Widget::onSelectBookings);
    connect(m_bookUpdateBtn, &QPushButton::clicked, this, &Widget::onUpdateBooking);
    connect(m_bookDeleteBtn, &QPushButton::clicked, this, &Widget::onDeleteBooking);
    connect(m_bookingsTable, &QTableWidget::cellClicked, this, &Widget::onBookingRowSelected);
    connect(m_bookingsTable, &QTableWidget::itemSelectionChanged, this, &Widget::updateCrudButtonsState);

    return page;
}

QWidget *Widget::createPackagesTab()
{
    auto *page = new QWidget(this);
    page->setLayoutDirection(Qt::RightToLeft);
    auto *layout = new QVBoxLayout(page);
    layout->setContentsMargins(14, 14, 14, 14);
    layout->setSpacing(10);

    auto *info = new QLabel("إدارة باقات الحج والعمرة والرحلات السياحية وأسعارها في قاعدة البيانات:", page);
    info->setObjectName("stepTitle");
    layout->addWidget(info);

    auto *card = new QFrame(page);
    card->setObjectName("cardBox");
    auto *form = new QFormLayout(card);
    form->setContentsMargins(14, 12, 14, 12);
    form->setSpacing(8);

    m_pkgCatCombo = new QComboBox(card);
    m_pkgCatCombo->addItem("حج وعمرة", "hajj_umrah");
    m_pkgCatCombo->addItem("رحلة سياحية", "tourism");

    m_pkgTitleInput = new QLineEdit(card);
    m_pkgTitleInput->setPlaceholderText("مثال: عمرة رجب أو رحلة شرم الشيخ");

    m_pkgDestInput = new QLineEdit(card);
    m_pkgDestInput->setPlaceholderText("مثال: مكة والمدينة أو شرم الشيخ");

    m_pkgPriceInput = new QLineEdit(card);
    m_pkgPriceInput->setPlaceholderText("مثال: 28000");

    form->addRow("النوع:", m_pkgCatCombo);
    form->addRow("اسم الباقة / الرحلة:", m_pkgTitleInput);
    form->addRow("الوجهة:", m_pkgDestInput);
    form->addRow("سعر الفرد:", m_pkgPriceInput);
    layout->addWidget(card);

    auto *btnRow = new QHBoxLayout();
    btnRow->setSpacing(8);

    m_pkgInsertBtn = new QPushButton("إضافة باقة (Insert)", page);
    m_pkgInsertBtn->setObjectName("babyBlueBtn");

    m_pkgSelectBtn = new QPushButton("عرض / تحديث (Select)", page);
    m_pkgSelectBtn->setObjectName("greyBtn");

    m_pkgUpdateBtn = new QPushButton("تعديل الباقة (Update)", page);
    m_pkgUpdateBtn->setObjectName("greyBtn");

    m_pkgDeleteBtn = new QPushButton("حذف الباقة (Delete)", page);
    m_pkgDeleteBtn->setObjectName("deleteBtn");

    btnRow->addWidget(m_pkgInsertBtn);
    btnRow->addWidget(m_pkgSelectBtn);
    btnRow->addWidget(m_pkgUpdateBtn);
    btnRow->addWidget(m_pkgDeleteBtn);
    btnRow->addStretch();
    layout->addLayout(btnRow);

    m_packagesTable = new QTableWidget(page);
    m_packagesTable->setLayoutDirection(Qt::RightToLeft);
    m_packagesTable->setColumnCount(5);
    m_packagesTable->setHorizontalHeaderLabels({"ID", "النوع", "اسم الباقة", "الوجهة", "سعر الفرد"});
    m_packagesTable->setSelectionBehavior(QAbstractItemView::SelectRows);
    m_packagesTable->setSelectionMode(QAbstractItemView::SingleSelection);
    m_packagesTable->setEditTriggers(QAbstractItemView::NoEditTriggers);
    m_packagesTable->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    m_packagesTable->verticalHeader()->setDefaultSectionSize(32);
    m_packagesTable->verticalHeader()->setVisible(false);
    layout->addWidget(m_packagesTable);

    connect(m_pkgInsertBtn, &QPushButton::clicked, this, &Widget::onInsertPackage);
    connect(m_pkgSelectBtn, &QPushButton::clicked, this, &Widget::onSelectPackages);
    connect(m_pkgUpdateBtn, &QPushButton::clicked, this, &Widget::onUpdatePackage);
    connect(m_pkgDeleteBtn, &QPushButton::clicked, this, &Widget::onDeletePackage);
    connect(m_packagesTable, &QTableWidget::cellClicked, this, &Widget::onPackageRowSelected);
    connect(m_packagesTable, &QTableWidget::itemSelectionChanged, this, &Widget::updateCrudButtonsState);

    return page;
}

void Widget::applyGreyBabyBlueTheme()
{
    const QString qss =
        "QWidget { background-color: #ECEFF2; color: #2D3748; font-family: \"Segoe UI\", Arial, sans-serif; font-size: 13px; }"
        "QLineEdit::placeholder { color: #718096; }"
        "QFrame#headerBox { background-color: #4A5568; border-radius: 10px; border-bottom: 3px solid #89CFF0; }"
        "QLabel#headerTitle { color: #FFFFFF; font-size: 18px; font-weight: 700; background: transparent; }"
        "QLabel#headerSub { color: #E2E8F0; font-size: 12px; background: transparent; }"
        "QFrame#statBox { background-color: #FFFFFF; border: 1px solid #CBD5E0; border-right: 4px solid #63B3ED; border-radius: 8px; }"
        "QLabel#statCaption { color: #718096; font-size: 12px; font-weight: 600; background: transparent; }"
        "QLabel#statNumber { color: #2B6CB0; font-size: 18px; font-weight: 700; background: transparent; }"
        "QLabel#stepTitle { color: #2D3748; font-size: 14px; font-weight: 700; }"
        "QPushButton#typeCardBtn { background-color: #FFFFFF; color: #2D3748; border: 2px solid #CBD5E0; border-radius: 10px; padding: 10px 14px; text-align: right; font-size: 13px; font-weight: 700; }"
        "QPushButton#typeCardBtn:hover { background-color: #EBF8FF; border-color: #89CFF0; }"
        "QPushButton#typeCardBtn:checked { background-color: #BEE3F8; color: #1A365D; border: 2px solid #4299E1; }"
        "QFrame#cardBox { background-color: #FFFFFF; border: 1px solid #CBD5E0; border-radius: 10px; }"
        "QFrame#priceCard { background-color: #EBF8FF; border: 1.5px solid #89CFF0; border-radius: 9px; }"
        "QLabel#priceHead { color: #1A365D; font-size: 13px; font-weight: 700; border-bottom: 1px solid #90CDF4; padding-bottom: 4px; background: transparent; }"
        "QLabel#priceCaption { color: #4A5568; font-size: 12px; background: transparent; }"
        "QLabel#unitPriceVal { color: #2D3748; font-size: 15px; font-weight: 700; background: transparent; }"
        "QLabel#totalPriceVal { color: #2B6CB0; font-size: 18px; font-weight: 800; background: transparent; }"
        "QTabWidget::pane { background-color: #ECEFF2; border: 1px solid #CBD5E0; border-radius: 8px; }"
        "QTabBar::tab { background-color: #CBD5E0; color: #2D3748; padding: 8px 16px; margin-left: 4px; border-top-left-radius: 7px; border-top-right-radius: 7px; font-weight: 600; }"
        "QTabBar::tab:selected { background-color: #63B3ED; color: #FFFFFF; }"
        "QLineEdit, QComboBox, QSpinBox { background-color: #FFFFFF; color: #2D3748; border: 1px solid #CBD5E0; border-radius: 6px; padding: 6px 10px; }"
        "QLineEdit:focus, QComboBox:focus, QSpinBox:focus { border: 1.5px solid #4299E1; }"
        "QPushButton#babyBlueBtn { background-color: #63B3ED; color: #FFFFFF; border: 1px solid #4299E1; border-radius: 7px; padding: 8px 16px; font-weight: 700; }"
        "QPushButton#babyBlueBtn:hover { background-color: #4299E1; }"
        "QPushButton#greyBtn { background-color: #E2E8F0; color: #2D3748; border: 1px solid #A0AEC0; border-radius: 7px; padding: 8px 16px; font-weight: 600; }"
        "QPushButton#greyBtn:hover { background-color: #BEE3F8; border-color: #63B3ED; }"
        "QPushButton#greyBtn:disabled { background-color: #EDF2F7; color: #A0AEC0; border-color: #CBD5E0; }"
        "QPushButton#deleteBtn { background-color: #FFF5F5; color: #9B2C2C; border: 1px solid #E53E3E; border-radius: 7px; padding: 8px 16px; font-weight: 600; }"
        "QPushButton#deleteBtn:hover { background-color: #FED7D7; }"
        "QPushButton#deleteBtn:disabled { background-color: #EDF2F7; color: #A0AEC0; border-color: #CBD5E0; }"
        "QTableWidget { background-color: #FFFFFF; color: #2D3748; border: 1px solid #CBD5E0; border-radius: 8px; gridline-color: #E2E8F0; selection-background-color: #BEE3F8; selection-color: #1A365D; }"
        "QHeaderView::section { background-color: #4A5568; color: #FFFFFF; font-weight: 700; padding: 7px; border: none; border-right: 1px solid #718096; }";

    setStyleSheet(qss);
}
void Widget::updateCrudButtonsState()
{
    const bool hasBooking = (m_selectedBookingId > 0) || (m_bookingsTable && m_bookingsTable->currentRow() >= 0);
    if (m_bookUpdateBtn) m_bookUpdateBtn->setEnabled(hasBooking);
    if (m_bookDeleteBtn) m_bookDeleteBtn->setEnabled(hasBooking);

    const bool hasPkg = (m_selectedPackageId > 0) || (m_packagesTable && m_packagesTable->currentRow() >= 0);
    if (m_pkgUpdateBtn) m_pkgUpdateBtn->setEnabled(hasPkg);
    if (m_pkgDeleteBtn) m_pkgDeleteBtn->setEnabled(hasPkg);
}

bool Widget::initDatabase()
{
    if (!QSqlDatabase::isDriverAvailable("QMYSQL")) {
        QMessageBox::critical(this, "خطأ", "مشغل MySQL (QMYSQL) غير متوفر.");
        return false;
    }

    if (QSqlDatabase::contains("qt_sql_default_connection")) {
        m_db = QSqlDatabase::database();
    } else {
        m_db = QSqlDatabase::addDatabase("QMYSQL");
    }

    m_db.setHostName("127.0.0.1");
    m_db.setPort(3306);
    m_db.setDatabaseName("travelhabeba");
    m_db.setUserName("root");
    m_db.setPassword("root");

    if (!m_db.open()) {
        QMessageBox::critical(this, "خطأ قاعدة البيانات", m_db.lastError().text());
        return false;
    }

    QSqlQuery q(m_db);

    if (!q.exec("CREATE TABLE IF NOT EXISTS packages ("
                "id INT AUTO_INCREMENT PRIMARY KEY, "
                "category VARCHAR(50) NOT NULL, "
                "title VARCHAR(255) NOT NULL, "
                "destination VARCHAR(255) NOT NULL, "
                "unit_price DOUBLE NOT NULL)")) {
        QMessageBox::critical(this, "خطأ SQL", q.lastError().text());
        return false;
    }

    if (!q.exec("CREATE TABLE IF NOT EXISTS reservations ("
                "id INT AUTO_INCREMENT PRIMARY KEY, "
                "category VARCHAR(50) NOT NULL, "
                "customer_name VARCHAR(255) NOT NULL, "
                "customer_phone VARCHAR(100) NOT NULL, "
                "package_id INT NOT NULL, "
                "package_title VARCHAR(255) NOT NULL, "
                "detail1 VARCHAR(255) NOT NULL, "
                "detail2 VARCHAR(255) NOT NULL, "
                "travelers INT NOT NULL, "
                "unit_price DOUBLE NOT NULL, "
                "total_price DOUBLE NOT NULL)")) {
        QMessageBox::critical(this, "خطأ SQL", q.lastError().text());
        return false;
    }

    return true;
}

void Widget::seedDefaultPackages()
{
    QSqlQuery check(m_db);
    if (!check.exec("SELECT COUNT(*) FROM packages") || !check.next()) {
        return;
    }
    if (check.value(0).toInt() > 0) {
        return;
    }

    struct PkgSeed {
        const char *cat;
        const char *title;
        const char *dest;
        double price;
    };

    const PkgSeed items[] = {
        {"hajj_umrah", "عمرة المولد النبوي (10 أيام)", "مكة والمدينة", 34000.0},
        {"hajj_umrah", "عمرة رمضان (14 يوم)", "مكة والمدينة", 48000.0},
        {"hajj_umrah", "برنامج الحج الاقتصادي", "مكة والمشاعر", 185000.0},
        {"tourism", "رحلة شرم الشيخ (4 أيام)", "شرم الشيخ", 6500.0},
        {"tourism", "رحلة الأقصر وأسوان", "الأقصر وأسوان", 9200.0},
        {"tourism", "رحلة دهب", "دهب", 4800.0}
    };

    QSqlQuery ins(m_db);
    ins.prepare("INSERT INTO packages (category, title, destination, unit_price) VALUES (:c, :t, :d, :p)");
    for (const auto &it : items) {
        ins.bindValue(":c", QString::fromUtf8(it.cat));
        ins.bindValue(":t", QString::fromUtf8(it.title));
        ins.bindValue(":d", QString::fromUtf8(it.dest));
        ins.bindValue(":p", it.price);
        ins.exec();
    }
}

void Widget::onCategoryChanged(int id)
{
    m_field1Combo->clear();
    m_field2Combo->clear();

    if (id == 0) {
        m_currentCategory = "hajj_umrah";
        m_step2Title->setText("ثانياً: بيانات حجز الحج والعمرة (السعر تلقائي من الداتابيز)");
        m_field1Label->setText("نوع النسك:");
        m_field1Combo->addItem("عمرة");
        m_field1Combo->addItem("حج");

        m_field2Label->setText("مستوى الفندق:");
        m_field2Combo->addItem("5 نجوم");
        m_field2Combo->addItem("4 نجوم");
        m_field2Combo->addItem("اقتصادي");
    } else {
        m_currentCategory = "tourism";
        m_step2Title->setText("ثانياً: بيانات الرحلة السياحية (السعر تلقائي من الداتابيز)");
        m_field1Label->setText("وسيلة الانتقال:");
        m_field1Combo->addItem("طيران");
        m_field1Combo->addItem("أتوبيس سياحي");
        m_field1Combo->addItem("قطار نوم");

        m_field2Label->setText("نوع الإقامة:");
        m_field2Combo->addItem("شامل كلي");
        m_field2Combo->addItem("نصف إقامة");
        m_field2Combo->addItem("إفطار فقط");
    }

    loadPackagesForCategory();
}

void Widget::loadPackagesForCategory()
{
    if (!m_db.isOpen()) return;

    m_packageCombo->blockSignals(true);
    m_packageCombo->clear();

    QSqlQuery q(m_db);
    q.prepare("SELECT id, title, destination, unit_price FROM packages WHERE category = :cat ORDER BY id ASC");
    q.bindValue(":cat", m_currentCategory);

    if (q.exec()) {
        while (q.next()) {
            const int id = q.value(0).toInt();
            const QString title = q.value(1).toString();
            const QString dest = q.value(2).toString();
            const double price = q.value(3).toDouble();

            const QString label = title + " (" + dest + ")";
            const int idx = m_packageCombo->count();
            m_packageCombo->addItem(label, id);
            m_packageCombo->setItemData(idx, price, Qt::UserRole + 1);
            m_packageCombo->setItemData(idx, title, Qt::UserRole + 2);
        }
    }

    m_packageCombo->blockSignals(false);
    onPackageChanged(m_packageCombo->currentIndex());
}

void Widget::onPackageChanged(int index)
{
    if (index < 0) {
        m_unitPrice = 0.0;
    } else {
        m_unitPrice = m_packageCombo->itemData(index, Qt::UserRole + 1).toDouble();
    }
    updatePriceLabels();
}

void Widget::onTravelersCountChanged(int count)
{
    Q_UNUSED(count);
    updatePriceLabels();
}

void Widget::updatePriceLabels()
{
    const double total = m_unitPrice * static_cast<double>(m_travelersSpin->value());
    m_unitPriceLabel->setText(QString::number(m_unitPrice, 'f', 2) + " ج.م");
    m_totalPriceLabel->setText(QString::number(total, 'f', 2) + " ج.م");
}

void Widget::updateStats()
{
    if (!m_db.isOpen()) return;

    QSqlQuery q(m_db);
    if (q.exec("SELECT COUNT(*), COALESCE(SUM(total_price), 0) FROM reservations") && q.next()) {
        m_statTotalBookings->setText(q.value(0).toString());
        m_statRevenue->setText(QString::number(q.value(1).toDouble(), 'f', 0));
    }
    if (q.exec("SELECT COUNT(*) FROM reservations WHERE category = 'hajj_umrah'") && q.next()) {
        m_statHajjCount->setText(q.value(0).toString());
    }
    if (q.exec("SELECT COUNT(*) FROM reservations WHERE category = 'tourism'") && q.next()) {
        m_statTourismCount->setText(q.value(0).toString());
    }
}

void Widget::clearBookingInputs()
{
    m_selectedBookingId = -1;
    m_nameInput->clear();
    m_phoneInput->clear();
    m_travelersSpin->setValue(1);
    m_bookingsTable->clearSelection();
    m_nameInput->setFocus();
    updateCrudButtonsState();
}

void Widget::refreshBookingsTable()
{
    if (!m_db.isOpen()) return;

    QSqlQuery q(m_db);
    if (!q.exec("SELECT id, category, customer_name, customer_phone, package_title, detail1, detail2, travelers, total_price FROM reservations ORDER BY id DESC")) {
        QMessageBox::warning(this, "خطأ", q.lastError().text());
        return;
    }

    m_bookingsTable->setRowCount(0);
    int r = 0;
    while (q.next()) {
        m_bookingsTable->insertRow(r);
        const QString cat = q.value(1).toString();
        const QString catAr = (cat == "hajj_umrah") ? "حج وعمرة" : "سياحة";

        m_bookingsTable->setItem(r, 0, new QTableWidgetItem(q.value(0).toString()));
        m_bookingsTable->setItem(r, 1, new QTableWidgetItem(catAr));
        m_bookingsTable->setItem(r, 2, new QTableWidgetItem(q.value(2).toString()));
        m_bookingsTable->setItem(r, 3, new QTableWidgetItem(q.value(3).toString()));
        m_bookingsTable->setItem(r, 4, new QTableWidgetItem(q.value(4).toString()));
        m_bookingsTable->setItem(r, 5, new QTableWidgetItem(q.value(5).toString()));
        m_bookingsTable->setItem(r, 6, new QTableWidgetItem(q.value(6).toString()));
        m_bookingsTable->setItem(r, 7, new QTableWidgetItem(q.value(7).toString() + " فرد"));
        m_bookingsTable->setItem(r, 8, new QTableWidgetItem(QString::number(q.value(8).toDouble(), 'f', 2) + " ج.م"));
        ++r;
    }
    updateCrudButtonsState();
}

void Widget::onBookingRowSelected(int row, int column)
{
    Q_UNUSED(column);
    if (row < 0) return;

    QTableWidgetItem *idItem = m_bookingsTable->item(row, 0);
    if (!idItem) return;

    const int id = idItem->text().toInt();
    QSqlQuery q(m_db);
    q.prepare("SELECT category, customer_name, customer_phone, package_id, detail1, detail2, travelers FROM reservations WHERE id = :id");
    q.bindValue(":id", id);
    if (!q.exec() || !q.next()) return;

    m_selectedBookingId = id;
    const QString cat = q.value(0).toString();
    const int pkgId = q.value(3).toInt();

    if (cat == "hajj_umrah") {
        m_hajjBtn->setChecked(true);
        onCategoryChanged(0);
    } else {
        m_tourismBtn->setChecked(true);
        onCategoryChanged(1);
    }

    int pkgIdx = m_packageCombo->findData(pkgId);
    if (pkgIdx >= 0) {
        m_packageCombo->setCurrentIndex(pkgIdx);
    }

    m_nameInput->setText(q.value(1).toString());
    m_phoneInput->setText(q.value(2).toString());

    int f1 = m_field1Combo->findText(q.value(4).toString());
    if (f1 >= 0) m_field1Combo->setCurrentIndex(f1);

    int f2 = m_field2Combo->findText(q.value(5).toString());
    if (f2 >= 0) m_field2Combo->setCurrentIndex(f2);

    m_travelersSpin->setValue(q.value(6).toInt());
    updateCrudButtonsState();
}

void Widget::onInsertBooking()
{
    if (!m_db.isOpen()) return;

    const QString name = m_nameInput->text().trimmed();
    const QString phone = m_phoneInput->text().trimmed();
    if (name.isEmpty() || phone.isEmpty()) {
        QMessageBox::warning(this, "تنبيه", "من فضلك أدخل اسم العميل ورقم الهاتف.");
        return;
    }
    if (m_packageCombo->currentIndex() < 0) {
        QMessageBox::warning(this, "تنبيه", "من فضلك اختر باقة من القائمة.");
        return;
    }

    const int pkgId = m_packageCombo->currentData().toInt();
    const QString pkgTitle = m_packageCombo->currentData(Qt::UserRole + 2).toString();
    const QString d1 = m_field1Combo->currentText();
    const QString d2 = m_field2Combo->currentText();
    const int travelers = m_travelersSpin->value();
    const double total = m_unitPrice * static_cast<double>(travelers);

    QSqlQuery q(m_db);
    q.prepare("INSERT INTO reservations (category, customer_name, customer_phone, package_id, package_title, detail1, detail2, travelers, unit_price, total_price) "
              "VALUES (:cat, :name, :phone, :pkgId, :pkgTitle, :d1, :d2, :trav, :unit, :tot)");
    q.bindValue(":cat", m_currentCategory);
    q.bindValue(":name", name);
    q.bindValue(":phone", phone);
    q.bindValue(":pkgId", pkgId);
    q.bindValue(":pkgTitle", pkgTitle);
    q.bindValue(":d1", d1);
    q.bindValue(":d2", d2);
    q.bindValue(":trav", travelers);
    q.bindValue(":unit", m_unitPrice);
    q.bindValue(":tot", total);

    if (!q.exec()) {
        QMessageBox::critical(this, "خطأ", q.lastError().text());
        return;
    }

    clearBookingInputs();
    refreshBookingsTable();
    updateStats();
}

void Widget::onSelectBookings()
{
    refreshBookingsTable();
    updateStats();
}

void Widget::onUpdateBooking()
{
    if (!m_db.isOpen()) return;
    if (m_selectedBookingId <= 0) {
        QMessageBox::information(this, "تنبيه", "اختر حجزاً من الجدول أولاً لتعديله.");
        return;
    }

    const QString name = m_nameInput->text().trimmed();
    const QString phone = m_phoneInput->text().trimmed();
    if (name.isEmpty() || phone.isEmpty() || m_packageCombo->currentIndex() < 0) {
        QMessageBox::warning(this, "تنبيه", "تأكد من إدخال البيانات واختيار الباقة.");
        return;
    }

    const int pkgId = m_packageCombo->currentData().toInt();
    const QString pkgTitle = m_packageCombo->currentData(Qt::UserRole + 2).toString();
    const QString d1 = m_field1Combo->currentText();
    const QString d2 = m_field2Combo->currentText();
    const int travelers = m_travelersSpin->value();
    const double total = m_unitPrice * static_cast<double>(travelers);

    QSqlQuery q(m_db);
    q.prepare("UPDATE reservations SET category=:cat, customer_name=:name, customer_phone=:phone, "
              "package_id=:pkgId, package_title=:pkgTitle, detail1=:d1, detail2=:d2, "
              "travelers=:trav, unit_price=:unit, total_price=:tot WHERE id=:id");
    q.bindValue(":cat", m_currentCategory);
    q.bindValue(":name", name);
    q.bindValue(":phone", phone);
    q.bindValue(":pkgId", pkgId);
    q.bindValue(":pkgTitle", pkgTitle);
    q.bindValue(":d1", d1);
    q.bindValue(":d2", d2);
    q.bindValue(":trav", travelers);
    q.bindValue(":unit", m_unitPrice);
    q.bindValue(":tot", total);
    q.bindValue(":id", m_selectedBookingId);

    if (!q.exec()) {
        QMessageBox::critical(this, "خطأ", q.lastError().text());
        return;
    }

    clearBookingInputs();
    refreshBookingsTable();
    updateStats();
}

void Widget::onDeleteBooking()
{
    if (!m_db.isOpen()) return;
    const int row = m_bookingsTable->currentRow();
    if (row < 0) {
        QMessageBox::information(this, "تنبيه", "اختر حجزاً من الجدول أولاً لحذفه.");
        return;
    }

    QTableWidgetItem *idItem = m_bookingsTable->item(row, 0);
    if (!idItem) return;

    const int id = idItem->text().toInt();
    const auto ans = QMessageBox::question(this, "تأكيد الحذف", "هل أنت متأكد من حذف هذا الحجز؟",
                                           QMessageBox::Yes | QMessageBox::No, QMessageBox::No);
    if (ans != QMessageBox::Yes) return;

    QSqlQuery q(m_db);
    q.prepare("DELETE FROM reservations WHERE id = :id");
    q.bindValue(":id", id);
    if (!q.exec()) {
        QMessageBox::critical(this, "خطأ", q.lastError().text());
        return;
    }

    clearBookingInputs();
    refreshBookingsTable();
    updateStats();
}

void Widget::clearPackageInputs()
{
    m_selectedPackageId = -1;
    m_pkgTitleInput->clear();
    m_pkgDestInput->clear();
    m_pkgPriceInput->clear();
    m_packagesTable->clearSelection();
    m_pkgTitleInput->setFocus();
    updateCrudButtonsState();
}

void Widget::refreshPackagesTable()
{
    if (!m_db.isOpen()) return;

    QSqlQuery q(m_db);
    if (!q.exec("SELECT id, category, title, destination, unit_price FROM packages ORDER BY id DESC")) {
        QMessageBox::warning(this, "خطأ", q.lastError().text());
        return;
    }

    m_packagesTable->setRowCount(0);
    int r = 0;
    while (q.next()) {
        m_packagesTable->insertRow(r);
        const QString cat = q.value(1).toString();
        const QString catAr = (cat == "hajj_umrah") ? "حج وعمرة" : "رحلة سياحية";

        auto *idItem = new QTableWidgetItem(q.value(0).toString());
        idItem->setData(Qt::UserRole, cat);

        m_packagesTable->setItem(r, 0, idItem);
        m_packagesTable->setItem(r, 1, new QTableWidgetItem(catAr));
        m_packagesTable->setItem(r, 2, new QTableWidgetItem(q.value(2).toString()));
        m_packagesTable->setItem(r, 3, new QTableWidgetItem(q.value(3).toString()));
        m_packagesTable->setItem(r, 4, new QTableWidgetItem(QString::number(q.value(4).toDouble(), 'f', 2) + " ج.م"));
        ++r;
    }
    updateCrudButtonsState();
}

void Widget::onPackageRowSelected(int row, int column)
{
    Q_UNUSED(column);
    if (row < 0) return;

    QTableWidgetItem *idItem = m_packagesTable->item(row, 0);
    QTableWidgetItem *tItem = m_packagesTable->item(row, 2);
    QTableWidgetItem *dItem = m_packagesTable->item(row, 3);
    QTableWidgetItem *pItem = m_packagesTable->item(row, 4);
    if (!idItem || !tItem || !dItem || !pItem) return;

    m_selectedPackageId = idItem->text().toInt();
    const QString cat = idItem->data(Qt::UserRole).toString();
    int idx = m_pkgCatCombo->findData(cat);
    if (idx >= 0) m_pkgCatCombo->setCurrentIndex(idx);

    m_pkgTitleInput->setText(tItem->text());
    m_pkgDestInput->setText(dItem->text());
    m_pkgPriceInput->setText(pItem->text().split(" ").first().trimmed());
    updateCrudButtonsState();
}

void Widget::onInsertPackage()
{
    if (!m_db.isOpen()) return;

    const QString cat = m_pkgCatCombo->currentData().toString();
    const QString title = m_pkgTitleInput->text().trimmed();
    const QString dest = m_pkgDestInput->text().trimmed();
    bool ok = false;
    const double price = m_pkgPriceInput->text().trimmed().toDouble(&ok);

    if (title.isEmpty() || dest.isEmpty() || !ok || price <= 0.0) {
        QMessageBox::warning(this, "تنبيه", "أدخل اسم الباقة والوجهة وسعراً صحيحاً أكبر من الصفر.");
        return;
    }

    QSqlQuery q(m_db);
    q.prepare("INSERT INTO packages (category, title, destination, unit_price) VALUES (:c, :t, :d, :p)");
    q.bindValue(":c", cat);
    q.bindValue(":t", title);
    q.bindValue(":d", dest);
    q.bindValue(":p", price);

    if (!q.exec()) {
        QMessageBox::critical(this, "خطأ", q.lastError().text());
        return;
    }

    clearPackageInputs();
    refreshPackagesTable();
    loadPackagesForCategory();
}

void Widget::onSelectPackages()
{
    refreshPackagesTable();
}

void Widget::onUpdatePackage()
{
    if (!m_db.isOpen()) return;
    if (m_selectedPackageId <= 0) {
        QMessageBox::information(this, "تنبيه", "اختر باقة من الجدول أولاً لتعديلها.");
        return;
    }

    const QString cat = m_pkgCatCombo->currentData().toString();
    const QString title = m_pkgTitleInput->text().trimmed();
    const QString dest = m_pkgDestInput->text().trimmed();
    bool ok = false;
    const double price = m_pkgPriceInput->text().trimmed().toDouble(&ok);

    if (title.isEmpty() || dest.isEmpty() || !ok || price <= 0.0) {
        QMessageBox::warning(this, "تنبيه", "أدخل اسم الباقة والوجهة وسعراً صحيحاً أكبر من الصفر.");
        return;
    }

    QSqlQuery q(m_db);
    q.prepare("UPDATE packages SET category=:c, title=:t, destination=:d, unit_price=:p WHERE id=:id");
    q.bindValue(":c", cat);
    q.bindValue(":t", title);
    q.bindValue(":d", dest);
    q.bindValue(":p", price);
    q.bindValue(":id", m_selectedPackageId);

    if (!q.exec()) {
        QMessageBox::critical(this, "خطأ", q.lastError().text());
        return;
    }

    clearPackageInputs();
    refreshPackagesTable();
    loadPackagesForCategory();
}

void Widget::onDeletePackage()
{
    if (!m_db.isOpen()) return;
    const int row = m_packagesTable->currentRow();
    if (row < 0) {
        QMessageBox::information(this, "تنبيه", "اختر باقة من الجدول أولاً لحذفها.");
        return;
    }

    QTableWidgetItem *idItem = m_packagesTable->item(row, 0);
    if (!idItem) return;

    const int id = idItem->text().toInt();
    const auto ans = QMessageBox::question(this, "تأكيد الحذف", "هل أنت متأكد من حذف هذه الباقة؟",
                                           QMessageBox::Yes | QMessageBox::No, QMessageBox::No);
    if (ans != QMessageBox::Yes) return;

    QSqlQuery q(m_db);
    q.prepare("DELETE FROM packages WHERE id = :id");
    q.bindValue(":id", id);
    if (!q.exec()) {
        QMessageBox::critical(this, "خطأ", q.lastError().text());
        return;
    }

    clearPackageInputs();
    refreshPackagesTable();
    loadPackagesForCategory();
}