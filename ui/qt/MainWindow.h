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
#include <QVBoxLayout>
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

class AnalyticsDonutChartWidget;
class AnalyticsBarChartWidget;

struct AppDataPaths {
    std::string routeFile;
    std::string busFile;
    std::string tripFile;
    std::string ticketFile;
    std::string accountFile;
};

class MainWindow : public QMainWindow {
    Q_OBJECT

public:
    explicit MainWindow(const AppDataPaths& paths, QWidget *parent = nullptr);
    ~MainWindow();

    RouteManager& getRouteManager() { return routeMgr; }
    BusManager& getBusManager() { return busMgr; }
    TripManager& getTripManager() { return tripMgr; }
    TicketManager& getTicketManager() { return ticketMgr; }
    AccountManager& getAccountManager() { return accMgr; }
    void setupUI();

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
    void onAddBus();
    void onRefreshStats();
    void onLogout();
    void onOpenRegisterDialog();
    void onOpenPriorityDialog();
    void onVerifyPriorityAccount(const QString& username);
    void handleLoginAction();
    void showForgotPasswordDialog();
    void onEditRouteDirect(const QString& routeId);
    void onDeleteRouteDirect(const QString& routeId);
    void onEditBusDirect(const QString& busPlate);
    void onDeleteBusDirect(const QString& busPlate);
    void onAddAccount();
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

    QVector<int> selectedSeats;
    QVector<QPushButton*> seatButtons;

    QStackedWidget *rootStack;
    QWidget *pageLogin;
    QWidget *pageMainApp;

    QLineEdit *txtLoginUser;
    QLineEdit *txtLoginPass;
    QLabel *lblLoginError;

    QLabel *lblUserInfo;
    QPushButton *btnPriority;
    QPushButton *btnLogout;
    QPushButton *btnRegisterAcc;
    QVector<QPushButton*> topNavButtons;
    QStackedWidget *skyHeroStack;

    QTabWidget *mainTabs;

    QTableWidget *tblCityRoutes;
    QLabel *lblCityEmpty;
    QLineEdit *txtSearchCityRoute;
    QLabel *lblCityPriceBanner;
    QLabel *lblCityStubCode;
    QLabel *lblCityStubPath;
    QLabel *lblCityTicketRule;
    QComboBox *cbCityRouteId;
    QLabel *lblCityRouteHoursNote;
    QLabel *lblCityOrderLeft;
    QLabel *lblCityOrderSummary;
    QLabel *lblCityNeedHint;
    QWidget *cityStopsCard;
    QLabel *lblCityStopsTitle;
    QLabel *lblCityStopsCount;
    QPushButton *btnCityDirOutbound;
    QPushButton *btnCityDirReturn;
    int cityStopsDirection;
    QString currentCityRouteId;
    QVBoxLayout *cityStopsListLayout;
    QLabel *lblCitySumDist;
    QLabel *lblCitySumHours;
    QLabel *lblCitySumCount;
    QComboBox *cbCityTicketType;
    QLineEdit *txtCityName;
    QLineEdit *txtCityPhone;
    QPushButton *btnBookCity;

    QComboBox *cbIntercityTrips;
    QLabel *lblTripRouteVal;
    QLabel *lblTripPlateVal;
    QLabel *lblTripSeatsVal;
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
    QWidget *seatChipsContainer;
    QGridLayout *seatChipsLayout;
    QLabel *lblSelectedSeat;
    QLabel *lblInterPriceLabel;
    QLabel *lblInterTicketPrice;
    QLabel *lblInterTotalPrice;
    QPushButton *btnBookIntercity;

    QLineEdit *txtSearchPhone;
    QPushButton *btnSearchPhone;
    QTableWidget *tblLookupTickets;
    QLabel *lblLookupFooter;
    QLineEdit *txtCancelId;
    QPushButton *btnCancelTicket;
    QLabel *lblCancelStatus;
    QFrame *boxScanCard;
    QLineEdit *txtScanTicketId;
    QComboBox *cbScanRouteId;
    QPushButton *btnScanTicket;
    QLabel *lblScanStatus;

    QTableWidget *tblAdminRoutes;
    QTableWidget *tblAdminBuses;
    QTableWidget *tblAdminDrivers;
    QTableWidget *tblAdminAccounts;
    QTableWidget *tblAdminPriority;

    int currentAdminTab;
    QPushButton *btnNavRoutes;
    QPushButton *btnNavBuses;
    QPushButton *btnNavDrivers;
    QPushButton *btnNavAccounts;
    QPushButton *btnNavPriority;
    QLineEdit *txtSearchAdmin;
    QPushButton *btnAddAdmin;
    QPushButton *btnRemoveAdmin;
    QStackedWidget *stackAdmin;
    QLabel *lblAdminFooter;

    QWidget* createActionWidget(const QString& itemId, bool isRoute);
    QWidget* createAccountActionWidget(const QString& username);
    QWidget* createBadgeWidget(const QString& text, const QString& bgColor, const QString& textColor);

    QLabel *lblStatsDate;
    QLabel *lblTotalRevenue;
    QLabel *lblTopCustomer;
    QLabel *lblTripStats;
    AnalyticsDonutChartWidget *chartRevShare;
    AnalyticsBarChartWidget *chartTopRoutes;
    QStackedWidget *statsStack;
    QVector<QPushButton*> statsSegButtons;
    QTableWidget *tblTopCustomers;
    QTableWidget *tblTopRoutes;
    QTableWidget *tblTopBuses;
    QTableWidget *tblOccupancy;
    QPushButton *btnRefreshAnalytics;

    void applyCityRouteFilters();
    void updateLookupActionButtons();
    void saveData();

    std::string resolveCurrentUserPhone() const;
    QString resolvePriorityImagePath(const std::string& storedPath) const;
    void updatePriorityButtonState();
    void updateCityRouteHoursDisplay(const std::string& routeId);
    void showRegisterDialog();
    void updateUIPermissions();

    QWidget* createLoginPage();
    QWidget* createMainAppPage();
    QWidget* createCityHeroWidget();
    QWidget* createIntercityHeroWidget();
    QWidget* createLookupHeroWidget();
    QWidget* createAdminHeroWidget();
    QWidget* createStatsHeroWidget();
    QWidget* createCityBusTab();
    QWidget* createIntercityBusTab();
    QWidget* createLookupCancelTab();
    QWidget* createAdminManageTab();
    QWidget* createAdminStatsTab();

    void syncTopNavSelection(int index);
    void refreshCityRoutesTable();
    void updateCityRoutesTableHeight();
    void updateCityOrderSummary();
    void updateCityBookButtonState();
    void selectCityRouteById(const QString& routeId);
    void updateCityTableSelectionBadges();
    void updateCityRouteDetailCard(const std::string& routeId);
    void refreshScanRoutesCombo();
    void refreshIntercityTripsCombo();
    void refreshSeatMap(const std::string& tripId);
    void updatePickupDropoffList(const std::string& tripId);
    void updateIntercityBookingSummary();
    void updateIntercityBookButtonState();
    void refreshAdminData();
    void updateBatchDeleteButton();
    void onBatchRemoveSelected();
    void refreshAnalyticsData();

    void animateTabTransition(int index);
    void animateAdminSubTabTransition(int tabIndex);
    void animateRootPageTransition(QWidget *targetPage);
};

#endif
