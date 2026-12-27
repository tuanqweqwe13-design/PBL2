#include <QApplication>
#include <QFile>
#include <QFont>
#include <QFontDatabase>
#include <QStringList>
#include "MainWindow.h"

static void loadAppFonts(QApplication& a) {
    const char* fontPaths[] = {
        ":/assets/fonts/BeVietnamPro-Regular.ttf",
        ":/assets/fonts/BeVietnamPro-Medium.ttf",
        ":/assets/fonts/BeVietnamPro-SemiBold.ttf",
        ":/assets/fonts/BeVietnamPro-Bold.ttf"
    };
    QString primaryFamily;
    for (const char* path : fontPaths) {
        int id = QFontDatabase::addApplicationFont(QString::fromLatin1(path));
        if (id != -1 && primaryFamily.isEmpty()) {
            const QStringList families = QFontDatabase::applicationFontFamilies(id);
            if (!families.isEmpty()) {
                primaryFamily = families.first();
            }
        }
    }

    QFont appFont(primaryFamily.isEmpty() ? QStringLiteral("Segoe UI") : primaryFamily, 10);
    appFont.setStyleStrategy(QFont::PreferAntialias);
    a.setFont(appFont);
}

static AppDataPaths detectDataFiles() {
    AppDataPaths paths;
    if (QFile::exists("data/routes.txt")) {
        paths.routeFile = "data/routes.txt";
        paths.busFile = "data/buses.txt";
        paths.tripFile = "data/trips.txt";
        paths.ticketFile = "data/tickets.txt";
        paths.accountFile = "data/accounts.txt";
    } else if (QFile::exists("../../data/routes.txt")) {
        paths.routeFile = "../../data/routes.txt";
        paths.busFile = "../../data/buses.txt";
        paths.tripFile = "../../data/trips.txt";
        paths.ticketFile = "../../data/tickets.txt";
        paths.accountFile = "../../data/accounts.txt";
    } else if (QFile::exists("../data/routes.txt")) {
        paths.routeFile = "../data/routes.txt";
        paths.busFile = "../data/buses.txt";
        paths.tripFile = "../data/trips.txt";
        paths.ticketFile = "../data/tickets.txt";
        paths.accountFile = "../data/accounts.txt";
    } else {
        paths.routeFile = "../../data/routes.txt";
        paths.busFile = "../../data/buses.txt";
        paths.tripFile = "../../data/trips.txt";
        paths.ticketFile = "../../data/tickets.txt";
        paths.accountFile = "../../data/accounts.txt";
    }
    return paths;
}

static void loadInitialData(RouteManager& routeMgr,
                            BusManager& busMgr,
                            TripManager& tripMgr,
                            TicketManager& ticketMgr,
                            AccountManager& accMgr,
                            const AppDataPaths& paths) {
    FileManager::loadRoutes(routeMgr, paths.routeFile);
    FileManager::loadBuses(busMgr, paths.busFile);
    FileManager::loadTrips(tripMgr, paths.tripFile);
    FileManager::loadTickets(ticketMgr, paths.ticketFile);
    FileManager::loadAccounts(accMgr, paths.accountFile);

    if (accMgr.getAccountList().isEmpty()) {
        accMgr.addAccount(Account("admin", "admin123", UserRole::ADMIN, "Quản Trị Viên Hệ Thống", "Nam", "01/01/1990", "0905000001"));
        accMgr.addAccount(Account("nv_mai", "mai123", UserRole::STAFF, "Nguyễn Thị Mai", "Nữ", "12/04/1995", "0905123456"));
        accMgr.addAccount(Account("nv_nam", "nam123", UserRole::STAFF, "Lê Hoàng Nam", "Nam", "08/09/1994", "0905888999"));
        accMgr.addAccount(Account("khach_bao", "bao123", UserRole::USER, "Trần Quốc Bảo", "Nam", "15/05/2000", "0914987654"));
        accMgr.addAccount(Account("khach_tuan", "tuan123", UserRole::USER, "Phạm Văn Tuấn", "Nam", "20/08/1999", "0935112233"));
        FileManager::saveAccounts(accMgr, paths.accountFile);
    }
}

int main(int argc, char *argv[]) {
    QApplication a(argc, argv);

    loadAppFonts(a);

    AppDataPaths paths = detectDataFiles();
    MainWindow w(paths);
    loadInitialData(w.getRouteManager(),
                    w.getBusManager(),
                    w.getTripManager(),
                    w.getTicketManager(),
                    w.getAccountManager(),
                    paths);
    w.setupUI();
    w.show();
    return a.exec();
}
