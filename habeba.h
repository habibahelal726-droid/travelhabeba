#ifndef HABEBA_H
#define HABEBA_H

#include <QWidget>
#include <QTabWidget>
#include <QPushButton>
#include <QButtonGroup>
#include <QComboBox>
#include <QLineEdit>
#include <QSpinBox>
#include <QLabel>
#include <QTableWidget>
#include <QSqlDatabase>

class Widget : public QWidget
{
    Q_OBJECT

public:
    explicit Widget(QWidget *parent = nullptr);
    ~Widget() override;

private slots:
    void onCategoryChanged(int id);
    void onPackageChanged(int index);
    void onTravelersCountChanged(int count);

    void onInsertBooking();
    void onSelectBookings();
    void onUpdateBooking();
    void onDeleteBooking();
    void onBookingRowSelected(int row, int column);

    void onInsertPackage();
    void onSelectPackages();
    void onUpdatePackage();
    void onDeletePackage();
    void onPackageRowSelected(int row, int column);

    void updateCrudButtonsState();

private:
    void setupUi();
    QWidget *createBookingTab();
    QWidget *createPackagesTab();
    void applyGreyBabyBlueTheme();

    bool initDatabase();
    void seedDefaultPackages();

    void loadPackagesForCategory();
    void updatePriceLabels();
    void refreshBookingsTable();
    void refreshPackagesTable();
    void updateStats();

    void clearBookingInputs();
    void clearPackageInputs();

    QSqlDatabase m_db;
    QString m_currentCategory = "hajj_umrah";
    int m_selectedBookingId = -1;
    int m_selectedPackageId = -1;
    double m_unitPrice = 0.0;

    QTabWidget *m_tabs = nullptr;

    QLabel *m_statTotalBookings = nullptr;
    QLabel *m_statHajjCount = nullptr;
    QLabel *m_statTourismCount = nullptr;
    QLabel *m_statRevenue = nullptr;

    QButtonGroup *m_categoryGroup = nullptr;
    QPushButton *m_hajjBtn = nullptr;
    QPushButton *m_tourismBtn = nullptr;

    QLabel *m_step2Title = nullptr;
    QLabel *m_field1Label = nullptr;
    QLabel *m_field2Label = nullptr;

    QLineEdit *m_nameInput = nullptr;
    QLineEdit *m_phoneInput = nullptr;
    QComboBox *m_packageCombo = nullptr;
    QComboBox *m_field1Combo = nullptr;
    QComboBox *m_field2Combo = nullptr;
    QSpinBox *m_travelersSpin = nullptr;

    QLabel *m_unitPriceLabel = nullptr;
    QLabel *m_totalPriceLabel = nullptr;

    QPushButton *m_bookInsertBtn = nullptr;
    QPushButton *m_bookSelectBtn = nullptr;
    QPushButton *m_bookUpdateBtn = nullptr;
    QPushButton *m_bookDeleteBtn = nullptr;
    QTableWidget *m_bookingsTable = nullptr;

    QComboBox *m_pkgCatCombo = nullptr;
    QLineEdit *m_pkgTitleInput = nullptr;
    QLineEdit *m_pkgDestInput = nullptr;
    QLineEdit *m_pkgPriceInput = nullptr;
    QPushButton *m_pkgInsertBtn = nullptr;
    QPushButton *m_pkgSelectBtn = nullptr;
    QPushButton *m_pkgUpdateBtn = nullptr;
    QPushButton *m_pkgDeleteBtn = nullptr;
    QTableWidget *m_packagesTable = nullptr;
};

#endif // HABEBA_H