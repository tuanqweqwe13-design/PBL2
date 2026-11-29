#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QTabWidget>
#include <QTableWidget>
#include <QLineEdit>
#include <QComboBox>
#include <QPushButton>
#include <QLabel>
#include <QCheckBox>
#include <QGridLayout>
#include <QVector>
#include <QCloseEvent>
#include <QStackedWidget>
#include <QFrame>
#include <QGroupBox>
#include <QPropertyAnimation>
#include <QGraphicsOpacityEffect>
#include <QEasingCurve>
#include <QPointer>

#include "managers/BusManager.h"
#include "managers/RouteManager.h"
#include "managers/TripManager.h"
#include "managers/TicketManager.h"
#include "managers/AccountManager.h"
#include "managers/FileManager.h"

class MainWindow : public QMainWindow {
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

protected:
    void closeEvent(QCloseEvent *event) override;

private slots:
    void onBookCityTicket();
    void onTripSelectionChanged(int index);
    void onSeatClicked();
    void onBookIntercityTicket();
    void onSearchPhone();
    void onCancelTicket();
    void onScanCityTicket();
    void onAddRoute();
    void onRemoveRoute();
    void onAddBus();
    void onRemoveBus();
    void onRefreshStats();
    void onLogout();
    void onOpenRegisterDialog();
    void handleLoginAction();
    void showForgotPasswordDialog();
    void onEditRouteDirect(const QString& routeId);
    void onDeleteRouteDirect(const QString& routeId);
    void onEditBusDirect(const QString& busPlate);
    void onDeleteBusDirect(const QString& busPlate);
    void onAddAccount();
    void onRemoveAccount();
    void onEditAccountDirect(const QString& username);
    void onDeleteAccountDirect(const QString& username);
    void onFilterAdminTable(const QString& query);
    void setAdminSubTab(int tabIndex);

private:
    BusManager busMgr;
    RouteManager routeMgr;
    TripManager tripMgr;
    TicketManager ticketMgr;
    AccountManager accMgr;
    Account* currentAccount;

    std::string routeFile;
    std::string busFile;
    std::string tripFile;
    std::string ticketFile;
    std::string accountFile;
    std::string accountAltFile;

    int selectedSeat;
    QVector<QPushButton*> seatButtons;

    QStackedWidget *rootStack;
    QWidget *pageLogin;
    QWidget *pageMainApp;

    QLineEdit *txtLoginUser;
    QLineEdit *txtLoginPass;
    QLabel *lblLoginError;
    QLabel *lblMenuBanner;

    QLabel *lblUserInfo;
    QPushButton *btnLogout;
    QPushButton *btnRegisterAcc;

    QTabWidget *mainTabs;

    QTableWidget *tblCityRoutes;
    QLineEdit *txtSearchCityRoute;
    QLabel *lblCityPriceBanner;
    QLabel *lblCityTicketRule;
    QComboBox *cbCityRouteId;
    QLineEdit *txtCityDepTime;
    QLineEdit *txtCityArrTime;
    QComboBox *cbCityTicketType;
    QLineEdit *txtCityName;
    QLineEdit *txtCityPhone;
    QPushButton *btnBookCity;

    QComboBox *cbIntercityTrips;
    QLabel *lblTripDetail;
    QWidget *seatGridWidget;
    QGridLayout *seatLayout;
    QLineEdit *txtInterName;
    QLineEdit *txtInterPhone;
    QComboBox *cbPickup;
    QComboBox *cbDropoff;
    QCheckBox *chkCustomLocation;
    QLabel *lblLocationHint;
    QPushButton *btnSwapLocation;
    QCheckBox *chkLuggage;
    QLabel *lblSelectedSeat;
    QPushButton *btnBookIntercity;

    QLineEdit *txtSearchPhone;
    QPushButton *btnSearchPhone;
    QTableWidget *tblLookupTickets;
    QLabel *lblLookupFooter;
    QLineEdit *txtCancelId;
    QPushButton *btnCancelTicket;
    QLineEdit *txtScanTicketId;
    QComboBox *cbScanRouteId;
    QPushButton *btnScanTicket;

    QTableWidget *tblAdminRoutes;
    QTableWidget *tblAdminBuses;
    QTableWidget *tblAdminDrivers;
    QTableWidget *tblAdminAccounts;

    int currentAdminTab;
    QPushButton *btnNavRoutes;
    QPushButton *btnNavBuses;
    QPushButton *btnNavDrivers;
    QPushButton *btnNavAccounts;
    QLineEdit *txtSearchAdmin;
    QPushButton *btnAddAdmin;
    QPushButton *btnRemoveAdmin;
    QStackedWidget *stackAdmin;
    QLabel *lblAdminFooter;

    QWidget* createActionWidget(const QString& itemId, bool isRoute);
    QWidget* createAccountActionWidget(const QString& username);
    QWidget* createBadgeWidget(const QString& text, const QString& bgColor, const QString& textColor);

    QLabel *lblTotalRevenue;
    QLabel *lblTopCustomer;
    QLabel *lblTripStats;
    QTableWidget *tblTopCustomers;
    QTableWidget *tblTopRoutes;
    QTableWidget *tblTopBuses;
    QTableWidget *tblOccupancy;
    QPushButton *btnRefreshAnalytics;

    void detectDataFiles();
    void loadData();
    void saveData();

    std::string resolveCurrentUserPhone() const;
    void updateCityRouteHoursDisplay(const std::string& routeId);
    void showRegisterDialog();
    void updateUIPermissions();

    void setupUI();
    QWidget* createLoginPage();
    QWidget* createMainAppPage();
    QWidget* createCityBusTab();
    QWidget* createIntercityBusTab();
    QWidget* createLookupCancelTab();
    QWidget* createAdminManageTab();
    QWidget* createAdminStatsTab();

    void refreshCityRoutesTable();
    void refreshScanRoutesCombo();
    void refreshIntercityTripsCombo();
    void refreshSeatMap(const std::string& tripId);
    void updatePickupDropoffList(const std::string& tripId);
    void refreshAdminData();
    void refreshAnalyticsData();

    void animateTabTransition(int index);
    void animateAdminSubTabTransition(int tabIndex);
    void animateRootPageTransition(QWidget *targetPage);
};

#endif
