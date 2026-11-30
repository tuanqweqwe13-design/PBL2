#include "ConsoleUI.h"
#include "models/bus/CityBus.h"
#include "models/bus/IntercityBus.h"
#include "models/ticket/CityBusTicket.h"
#include "models/ticket/IntercityBusTicket.h"
#include <iostream>
#include <iomanip>
#include <cctype>
#include <algorithm>
#include <vector>

#ifdef _WIN32
#include <windows.h>
#endif

static std::string trimString(const std::string& s) {
    size_t start = s.find_first_not_of(" \t\r\n");
    if (start == std::string::npos) return "";
    size_t end = s.find_last_not_of(" \t\r\n");
    return s.substr(start, end - start + 1);
}

static std::string toLowerString(const std::string& s) {
    std::string res = s;
    for (char& c : res) {
        c = static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
    }
    return res;
}

static std::string promptValidatedPhone(const std::string& promptText) {
    std::string phone, phoneErr;
    std::cout << promptText;
    std::getline(std::cin, phone);
    phone = trimString(phone);
    while (!Account::validatePhone(phone, &phoneErr)) {
        std::cout << "[!] " << phoneErr << " Nhập lại: ";
        std::getline(std::cin, phone);
        phone = trimString(phone);
    }
    return phone;
}

static void formatTicketRowSummary(Ticket* t, std::string& loaiVe, std::string& tuyenChuyen) {
    loaiVe = "Vé xe bus";
    tuyenChuyen = "-";
    if (CityBusTicket* ct = dynamic_cast<CityBusTicket*>(t)) {
        if (ct->getTicketType() == CityTicketType::SINGLE_PASS) {
            loaiVe = "Vé lượt";
            tuyenChuyen = ct->getRouteId() + (ct->isSingleRideUsed() ? " (Đã dùng)" : " (Chưa dùng)");
        } else if (ct->getTicketType() == CityTicketType::MONTHLY_SINGLE_ROUTE) {
            loaiVe = "Tháng 1 tuyến";
            tuyenChuyen = ct->getRouteId() + " (HSD: " + ct->getExpiryDate() + ")";
        } else {
            loaiVe = "Tháng liên tuyến";
            tuyenChuyen = "Toàn tuyến (HSD: " + ct->getExpiryDate() + ")";
        }
    } else if (IntercityBusTicket* it = dynamic_cast<IntercityBusTicket*>(t)) {
        loaiVe = "Bus liên tỉnh";
        std::string seatStr = (it->getSeatNumber() < 10 ? "0" : "") + std::to_string(it->getSeatNumber());
        tuyenChuyen = it->getTripId() + " (Ghế " + seatStr + ")";
    }
}

ConsoleUI::ConsoleUI()
    : currentAccount(nullptr),
      routeFile("data/routes.txt"), busFile("data/buses.txt"),
      tripFile("data/trips.txt"), ticketFile("data/tickets.txt"),
      accountFile("data/accounts.txt"), accountAltFile("data/account.txt") {}

ConsoleUI::~ConsoleUI() {}

void ConsoleUI::initSampleData() {
    if (accMgr.getAccountList().isEmpty()) {
        accMgr.addAccount(Account("admin", "admin123", UserRole::ADMIN, "Quản Trị Viên Hệ Thống", "Nam", "01/01/1990", "0905000001"));
        accMgr.addAccount(Account("nv_mai", "mai123", UserRole::STAFF, "Nguyễn Thị Mai", "Nữ", "12/04/1995", "0905123456"));
        accMgr.addAccount(Account("nv_nam", "nam123", UserRole::STAFF, "Lê Hoàng Nam", "Nam", "08/09/1994", "0905888999"));
        accMgr.addAccount(Account("khach_bao", "bao123", UserRole::USER, "Trần Quốc Bảo", "Nam", "15/05/2000", "0914987654"));
        accMgr.addAccount(Account("khach_tuan", "tuan123", UserRole::USER, "Phạm Văn Tuấn", "Nam", "20/08/1999", "0935112233"));
        FileManager::saveAccounts(accMgr, accountFile);
        FileManager::saveAccounts(accMgr, accountAltFile);
    }
    if (routeMgr.getRouteList().isEmpty()) {
        routeMgr.addRoute(Route("R05", "BX Trung Tâm - Biển Đông", "BX Trung Tâm", "Biển Đông", 18.5, 6000, BusType::CITY));
        routeMgr.addRoute(Route("R07", "Xuân Diệu - Bến xe Phía Nam", "Xuân Diệu", "BX Phía Nam", 22.0, 6000, BusType::CITY));
        routeMgr.addRoute(Route("R_HUE", "Đà Nẵng - TP Huế", "BX Trung Tâm Đà Nẵng", "BX Phía Nam Huế", 102.0, 70000, BusType::INTERCITY));
        routeMgr.addRoute(Route("R_TAMKY", "Đà Nẵng - Tam Kỳ", "BX Trung Tâm Đà Nẵng", "BX Tam Kỳ", 68.0, 50000, BusType::INTERCITY));
    }

    if (busMgr.getBusList().isEmpty()) {
        busMgr.addBus(new CityBus("43B-011.22", "Nguyễn Văn An", 20, 20, "R05"));
        busMgr.addBus(new CityBus("43B-015.66", "Trần Đình Bình", 20, 20, "R07"));
        busMgr.addBus(new IntercityBus("43B-028.88", "Lê Văn Cường", 32, true, true));
        busMgr.addBus(new IntercityBus("75B-009.99", "Hoàng Minh Đức", 32, true, true));
    }

    if (tripMgr.getTripList().isEmpty()) {
        Trip t1("TR_HUE_01", "R_HUE", "43B-028.88", "26/10/2026", "07:30", 32);
        Trip t2("TR_HUE_02", "R_HUE", "43B-028.88", "26/10/2026", "13:30", 32);
        Trip t3("TR_TK_01", "R_TAMKY", "75B-009.99", "26/10/2026", "08:00", 32);

        t1.bookSeat(3);
        t1.bookSeat(4);

        tripMgr.addTrip(t1);
        tripMgr.addTrip(t2);
        tripMgr.addTrip(t3);
    }
}

void ConsoleUI::handleBuyCityTicket() {
    std::cout << "\n--- ĐẶT VÉ XE BUS NỘI ĐÔ DANABUS ---\n";
    std::cout << "Chọn loại vé (Phân theo thời hạn sử dụng):\n";
    std::cout << "  [1] Vé lượt (Đồng giá - 6.000 VNĐ)\n";
    std::cout << "      -> Giá cố định bất kể trạm lên/xuống; giá trị 1 lần lên xe trên tuyến đã chọn, hết hạn cuối ngày mua.\n";
    std::cout << "  [2] Vé tháng - Gói đơn tuyến (130.000 VNĐ / 30 ngày)\n";
    std::cout << "      -> Không giới hạn số lượt trong 30 ngày; chỉ quét được trên đúng 1 mã tuyến cố định đã đăng ký.\n";
    std::cout << "  [3] Vé tháng - Gói liên tuyến (200.000 VNĐ / 30 ngày)\n";
    std::cout << "      -> Không giới hạn số lượt trong 30 ngày; quét được trên toàn bộ các tuyến buýt nội thành hệ thống.\n";
    std::cout << "Lựa chọn của bạn (1-3): ";

    int choice = 0;
    std::cin >> choice;
    if (std::cin.fail() || choice < 1 || choice > 3) {
        std::cin.clear();
        std::cin.ignore(1000, '\n');
        std::cout << "[X] Lựa chọn loại vé không hợp lệ!\n";
        return;
    }

    CityTicketType tType = CityTicketType::SINGLE_PASS;
    if (choice == 2) tType = CityTicketType::MONTHLY_SINGLE_ROUTE;
    else if (choice == 3) tType = CityTicketType::MONTHLY_INTER_ROUTE;

    std::string routeId = "ALL";
    std::string depTime = "05:30";
    std::string arrTime = "21:00";
    double basePrice = 200000.0;

    if (tType != CityTicketType::MONTHLY_INTER_ROUTE) {
        routeMgr.displayRoutesByType(BusType::CITY);
        std::cout << "Nhập mã tuyến muốn đăng ký (ví dụ: R05): ";
        std::cin >> routeId;

        Route* r = routeMgr.findRoute(routeId);
        if (!r || r->getRouteType() != BusType::CITY) {
            std::cout << "Mã tuyến xe không hợp lệ hoặc không phải tuyến nội đô!\n";
            return;
        }

        std::cout << "-> Tuyến: [" << r->getRouteId() << "] " << r->getRouteName() << "\n"
                  << "   Lộ trình: " << r->getDeparture() << " -> " << r->getDestination() << "\n"
                  << "   Giờ xe chạy: " << r->getDepartureTime() << " - " << r->getArrivalTime() << "\n";
        if (tType == CityTicketType::SINGLE_PASS) {
            std::cout << "   (*) Vé lượt đồng giá 6.000 VNĐ bất kể lên xuống ở trạm nào.\n";
        }

        depTime = r->getDepartureTime();
        arrTime = r->getArrivalTime();
        basePrice = (tType == CityTicketType::SINGLE_PASS) ? 6000.0 : 130000.0;

        std::cin.ignore(1000, '\n');
        if (currentAccount && currentAccount->getRole() != UserRole::USER) {
            std::cout << "Giờ khởi hành (hh:mm, Enter để dùng giờ mở bến " << depTime << "): ";
            std::string inDep;
            std::getline(std::cin, inDep);
            inDep = trimString(inDep);
            if (!inDep.empty()) depTime = inDep;

            std::cout << "Giờ kết thúc (hh:mm, Enter để dùng giờ đóng bến " << arrTime << "): ";
            std::string inArr;
            std::getline(std::cin, inArr);
            inArr = trimString(inArr);
            if (!inArr.empty()) arrTime = inArr;
        }
    } else {
        std::cin.ignore(1000, '\n');
        std::cout << "-> Gói Vé tháng liên tuyến áp dụng trên TOÀN BỘ các tuyến nội thành (ALL).\n";
    }

    std::string name;
    std::cout << "Nhập họ và tên hành khách: ";
    std::getline(std::cin, name);
    std::string phone = promptValidatedPhone("Nhập số điện thoại (10 chữ số): ");

    std::string bookingDate = CityBusTicket::getCurrentDateStr();
    std::string expDate = CityBusTicket::calculateExpiryDate(bookingDate, tType);
    std::string ticketId = ticketMgr.getNextTicketId("TC_", 100);

    double discountRate = (currentAccount != nullptr) ? currentAccount->getDiscountRate() : 0.0;
    if (discountRate > 0.0) {
        basePrice = basePrice * (1.0 - discountRate);
        std::cout << "-> Áp dụng ưu đãi Đối tượng ưu tiên (" << currentAccount->getPriorityCategoryLabel()
                  << "): Giảm " << static_cast<int>(discountRate * 100)
                  << "% -> Còn " << static_cast<long long>(basePrice) << " VNĐ\n";
    }

    CityBusTicket* ticket = new CityBusTicket(ticketId, name, phone, bookingDate, basePrice, tType, routeId, expDate, depTime, arrTime, 0);
    ticketMgr.addTicket(ticket);
    FileManager::saveTickets(ticketMgr, ticketFile);

    std::cout << "\n>>> ĐẶT VÉ XE BUS NỘI ĐÔ THÀNH CÔNG! <<<\n";
    ticket->printTicket();
}

void ConsoleUI::handleBuyIntercityTicket() {
    std::cout << "\n--- ĐẶT VÉ XE BUS LIÊN TỈNH LIỀN KỀ ---\n";
    tripMgr.displayAllTrips();

    std::string tripId;
    std::cout << "Nhập mã chuyến xe muốn đặt (ví dụ: TR_HUE_01): ";
    std::cin >> tripId;

    Trip* trip = tripMgr.findTrip(tripId);
    if (!trip) {
        std::cout << "Không tìm thấy chuyến xe đã nhập!\n";
        return;
    }

    trip->displaySeatMap();

    int seatNo;
    std::cout << "Chọn số ghế còn trống: ";
    std::cin >> seatNo;

    if (trip->isSeatBooked(seatNo)) {
        std::cout << "Ghế này đã có người đặt hoặc số ghế không hợp lệ!\n";
        return;
    }

    std::cin.ignore();
    std::string name;
    std::cout << "Nhập họ và tên hành khách: ";
    std::getline(std::cin, name);
    std::string phone = promptValidatedPhone("Nhập số điện thoại (10 chữ số): ");

    double luggageFee = 0.0;
    char hasLuggage;
    std::cout << "Có gửi thêm hành lý cồng kềnh không? (y/n): ";
    std::cin >> hasLuggage;
    if (hasLuggage == 'y' || hasLuggage == 'Y') {
        luggageFee = 20000.0;
    }

    trip->bookSeat(seatNo);

    Route* r = routeMgr.findRoute(trip->getRouteId());
    double basePrice = r ? r->getBasePrice() : 70000.0;
    double discountRate = (currentAccount != nullptr) ? currentAccount->getDiscountRate() : 0.0;
    if (discountRate > 0.0) {
        basePrice = basePrice * (1.0 - discountRate);
        std::cout << "-> Áp dụng ưu đãi Đối tượng ưu tiên (" << currentAccount->getPriorityCategoryLabel()
                  << "): Giảm " << static_cast<int>(discountRate * 100)
                  << "% -> Giá vé còn " << static_cast<long long>(basePrice) << " VNĐ\n";
    }
    std::string pickup = r ? r->getDeparture() : "Bến xe khởi hành";
    std::string dropoff = r ? r->getDestination() : "Bến xe đến";

    std::string ticketId = ticketMgr.getNextTicketId("TI_", 200);

    IntercityBusTicket* ticket = new IntercityBusTicket(ticketId, name, phone, CityBusTicket::getCurrentDateStr(),
                                                        basePrice, tripId, seatNo, pickup, dropoff, luggageFee);
    ticketMgr.addTicket(ticket);
    FileManager::saveTickets(ticketMgr, ticketFile);
    FileManager::saveTrips(tripMgr, tripFile);

    std::cout << "\n>>> ĐẶT VÉ XE LIÊN TỈNH THÀNH CÔNG! <<<\n";
    ticket->printTicket();
}

void ConsoleUI::handleCheckSeatAvailability() {
    std::cout << "\n--- KIỂM TRA TÌNH TRẠNG CHỖ NGỒI TRÊN CHUYẾN XE ---\n";
    tripMgr.displayAllTrips();

    std::string tripId;
    std::cout << "Nhập mã chuyến xe cần xem (ví dụ: TR_HUE_01): ";
    std::cin >> tripId;

    Trip* trip = tripMgr.findTrip(tripId);
    if (!trip) {
        std::cout << "Không tìm thấy chuyến xe hợp lệ!\n";
        return;
    }

    std::cout << "\nThông tin chuyến: [" << trip->getTripId() << "] Tuyến: " << trip->getRouteId()
              << " | Biển số xe: " << trip->getBusPlate()
              << " | Ngày chạy: " << trip->getDepartureDate()
              << " | Giờ chạy: " << trip->getDepartureTime() << "\n";
    std::cout << "Tổng số ghế: " << trip->getTotalSeats()
              << " | Số ghế còn trống: " << trip->getAvailableSeatsCount()
              << " | Số ghế đã đặt: " << (trip->getTotalSeats() - trip->getAvailableSeatsCount()) << "\n";

    trip->displaySeatMap();
}

void ConsoleUI::handleDisplayAllVehicles() {
    std::cout << "\n================================ DANH SÁCH TẤT CẢ PHƯƠNG TIỆN ================================\n";
    const LinkedList<Bus*>& buses = busMgr.getBusList();
    if (buses.isEmpty()) {
        std::cout << "Chưa có phương tiện nào trong hệ thống!\n";
        std::cout << "===============================================================================================\n";
        return;
    }

    std::cout << std::left << std::setw(5)  << "STT"
              << std::setw(14) << "Biển số"
              << std::setw(22) << "Họ tên tài xế"
              << std::setw(16) << "Loại phương tiện"
              << std::setw(30) << "Tuyến phục vụ (Liên kết)"
              << "Thông số / Sức chứa\n";
    std::cout << "-----------------------------------------------------------------------------------------------\n";

    for (int i = 0; i < buses.size(); i++) {
        Bus* b = buses[i];
        std::string typeStr = (b->getType() == BusType::CITY) ? "Bus nội đô" : "Bus liên tỉnh";
        std::string routeInfo = "";
        std::string extra = "";

        if (b->getType() == BusType::CITY) {
            CityBus* cb = dynamic_cast<CityBus*>(b);
            if (cb) {
                std::string rId = cb->getRouteId();
                Route* r = routeMgr.findRoute(rId);
                if (r) {
                    routeInfo = rId + " (" + r->getRouteName() + ")";
                } else if (!rId.empty()) {
                    routeInfo = rId;
                } else {
                    routeInfo = "(Chưa gán tuyến)";
                }
                extra = std::to_string(cb->getSeatingSeats()) + " ngồi, " + std::to_string(cb->getStandingSpaces()) + " đứng (Tổng: " + std::to_string(cb->getTotalCapacity()) + ")";
            }
        } else {
            IntercityBus* ib = dynamic_cast<IntercityBus*>(b);
            if (ib) {
                std::string foundRoutes = "";
                const LinkedList<Trip>& trips = tripMgr.getTripList();
                for (int j = 0; j < trips.size(); j++) {
                    if (trips[j].getBusPlate() == b->getBusPlate()) {
                        std::string tRoute = trips[j].getRouteId();
                        if (foundRoutes.find(tRoute) == std::string::npos) {
                            if (!foundRoutes.empty()) foundRoutes += ", ";
                            Route* r = routeMgr.findRoute(tRoute);
                            if (r) {
                                foundRoutes += tRoute + " (" + r->getRouteName() + ")";
                            } else {
                                foundRoutes += tRoute;
                            }
                        }
                    }
                }
                if (!foundRoutes.empty()) {
                    routeInfo = foundRoutes;
                } else {
                    routeInfo = "(Chưa xếp chuyến/tuyến)";
                }
                extra = std::to_string(ib->getTotalSeats()) + " ghế, ĐH: " + (ib->getHasAirConditioner() ? "Có" : "Không") + ", Hầm: " + (ib->getHasLuggageCompartment() ? "Có" : "Không");
            }
        }

        std::string displayRoute = routeInfo;
        if (displayRoute.length() > 28) {
            displayRoute = displayRoute.substr(0, 25) + "...";
        }

        std::cout << std::left << std::setw(5)  << (i + 1)
                  << std::setw(14) << b->getBusPlate()
                  << std::setw(22) << b->getDriverName()
                  << std::setw(16) << typeStr
                  << std::setw(30) << displayRoute
                  << extra << "\n";
    }
    std::cout << "===============================================================================================\n";
    std::cout << "Tổng cộng: " << buses.size() << " phương tiện đang hoạt động trong hệ thống.\n";
}

void ConsoleUI::handleAddBus() {
    std::cout << "\n================= THÊM PHƯƠNG TIỆN XE BUS MỚI =================\n";
    std::cout << "1. Thêm xe bus nội đô (DanaBus)\n";
    std::cout << "2. Thêm xe bus liên tỉnh liền kề\n";
    std::cout << "0. Hủy thao tác\n";
    std::cout << "Chọn loại xe muốn thêm: ";
    int typeChoice;
    std::cin >> typeChoice;

    if (typeChoice != 1 && typeChoice != 2) {
        std::cout << "Đã hủy hoặc lựa chọn không hợp lệ!\n";
        return;
    }

    std::cin.ignore(1000, '\n');
    std::string plate, driver;
    std::cout << "Nhập biển số xe (ví dụ: 43B-099.99): ";
    std::getline(std::cin, plate);

    if (plate.empty()) {
        std::cout << "[X] Biển số xe không được để trống!\n";
        return;
    }

    if (busMgr.findBus(plate) != nullptr) {
        std::cout << "[X] Biển số xe '" << plate << "' đã tồn tại trong hệ thống!\n";
        return;
    }

    std::cout << "Nhập họ và tên tài xế phụ trách: ";
    std::getline(std::cin, driver);
    if (driver.empty()) {
        driver = "Chưa phân công";
    }

    if (typeChoice == 1) {
        int seats, stands;
        std::cout << "Nhập số ghế ngồi: ";
        std::cin >> seats;
        std::cout << "Nhập số chỗ đứng: ";
        std::cin >> stands;

        std::cout << "\nDanh sách các tuyến xe bus nội đô hiện có:\n";
        routeMgr.displayRoutesByType(BusType::CITY);

        std::string routeId;
        std::cout << "Nhập mã tuyến xe nội đô muốn liên kết (ví dụ: R05): ";
        std::cin >> routeId;

        Route* r = routeMgr.findRoute(routeId);
        if (r == nullptr || r->getRouteType() != BusType::CITY) {
            std::cout << "[!] Cảnh báo: Mã tuyến [" << routeId << "] không tồn tại hoặc không phải tuyến nội đô.\n";
            std::cout << "Phương tiện vẫn được thêm nhưng chưa được xác thực tuyến.\n";
        }

        busMgr.addBus(new CityBus(plate, driver, seats, stands, routeId));
        std::cout << "\n>>> ĐÃ THÊM PHƯƠNG TIỆN NỘI ĐÔ THÀNH CÔNG! <<<\n";
        std::cout << "Biển số: " << plate << " | Tài xế: " << driver
                  << " | Tuyến liên kết: " << routeId << "\n";
    } else {
        int totalSeats;
        char hasAC, hasLuggage;
        std::cout << "Nhập tổng số ghế ngồi: ";
        std::cin >> totalSeats;
        std::cout << "Xe có điều hòa không? (y/n): ";
        std::cin >> hasAC;
        std::cout << "Xe có hầm hành lý không? (y/n): ";
        std::cin >> hasLuggage;

        bool ac = (hasAC == 'y' || hasAC == 'Y');
        bool luggage = (hasLuggage == 'y' || hasLuggage == 'Y');

        busMgr.addBus(new IntercityBus(plate, driver, totalSeats, ac, luggage));
        std::cout << "\n>>> ĐÃ THÊM PHƯƠNG TIỆN LIÊN TỈNH THÀNH CÔNG! <<<\n";
        std::cout << "Biển số: " << plate << " | Tài xế: " << driver << "\n";

        std::cout << "\nDanh sách các tuyến xe liên tỉnh hiện có:\n";
        routeMgr.displayRoutesByType(BusType::INTERCITY);
        std::cout << "Bạn có muốn liên kết ngay phương tiện với một chuyến xe trên tuyến không? (y/n): ";
        char linkChoice;
        std::cin >> linkChoice;
        if (linkChoice == 'y' || linkChoice == 'Y') {
            std::string rId, tripId, depDate, depTime;
            std::cout << "Nhập mã tuyến liên tỉnh: ";
            std::cin >> rId;
            std::cout << "Nhập mã chuyến xe mới (ví dụ: TR_HUE_99): ";
            std::cin >> tripId;
            std::cout << "Nhập ngày chạy (dd/mm/yyyy): ";
            std::cin >> depDate;
            std::cout << "Nhập giờ xuất bến (hh:mm): ";
            std::cin >> depTime;

            Trip newTrip(tripId, rId, plate, depDate, depTime, totalSeats);
            tripMgr.addTrip(newTrip);
            std::cout << ">>> Đã tạo chuyến xe [" << tripId << "] và liên kết xe [" << plate
                      << "] với tuyến [" << rId << "] thành công!\n";
        }
    }
}

void ConsoleUI::handleRemoveBus() {
    std::cout << "\n================= XÓA PHƯƠNG TIỆN KHỎI HỆ THỐNG =================\n";
    handleDisplayAllVehicles();

    std::string plate;
    std::cout << "\nNhập biển số xe cần xóa (hoặc nhập 0 để quay lại): ";
    std::cin >> plate;
    if (plate == "0") return;

    Bus* b = busMgr.findBus(plate);
    if (!b) {
        std::cout << "[X] Không tìm thấy phương tiện có biển số: " << plate << "\n";
        return;
    }

    std::cout << "\n--- THÔNG TIN PHƯƠNG TIỆN ĐANG XÓA ---\n";
    std::cout << "Biển số: " << b->getBusPlate() << " | Tài xế: " << b->getDriverName()
              << " | Loại: " << (b->getType() == BusType::CITY ? "Bus nội đô" : "Bus liên tỉnh") << "\n";

    if (b->getType() == BusType::CITY) {
        CityBus* cb = dynamic_cast<CityBus*>(b);
        if (cb && !cb->getRouteId().empty()) {
            std::cout << "[!] Xe đang được liên kết phục vụ tuyến nội đô: " << cb->getRouteId() << "\n";
        }
    } else {
        int linkedTrips = 0;
        const LinkedList<Trip>& trips = tripMgr.getTripList();
        for (int i = 0; i < trips.size(); i++) {
            if (trips[i].getBusPlate() == plate) {
                linkedTrips++;
                std::cout << "  - Chuyến xe liên quan: [" << trips[i].getTripId()
                          << "] - Tuyến: " << trips[i].getRouteId()
                          << " | Ngày: " << trips[i].getDepartureDate()
                          << " | Giờ: " << trips[i].getDepartureTime() << "\n";
            }
        }
        if (linkedTrips > 0) {
            std::cout << "[!] CẢNH BÁO: Phương tiện này đang được phân công cho "
                      << linkedTrips << " chuyến xe liên tỉnh!\n";
        }
    }

    std::cout << "Bạn có chắc chắn muốn xóa phương tiện này khỏi hệ thống? (y/n): ";
    char confirm;
    std::cin >> confirm;
    if (confirm == 'y' || confirm == 'Y') {
        int removedTrips = 0;
        for (int i = tripMgr.getTripList().size() - 1; i >= 0; i--) {
            if (tripMgr.getTripList()[i].getBusPlate() == plate) {
                tripMgr.removeTrip(tripMgr.getTripList()[i].getTripId());
                removedTrips++;
            }
        }
        if (removedTrips > 0) {
            std::cout << "[!] Đã hủy " << removedTrips << " chuyến xe liên quan đến phương tiện khỏi hệ thống.\n";
        }

        busMgr.removeBus(plate);
        std::cout << ">>> XÓA PHƯƠNG TIỆN [" << plate << "] VÀ HỦY TOÀN BỘ LIÊN KẾT THÀNH CÔNG! <<<\n";
    } else {
        std::cout << "Đã hủy thao tác xóa phương tiện.\n";
    }
}

void ConsoleUI::handleVehicleMenu() {
    int choice = -1;
    do {
        std::cout << "\n================= QUẢN LÝ PHƯƠNG TIỆN (XE BUS) =================\n";
        std::cout << "1. Xem tất cả phương tiện (Liên kết với tuyến xe và tài xế)\n";
        std::cout << "2. Thêm phương tiện mới (Liên kết với tuyến xe và tài xế)\n";
        std::cout << "3. Xóa phương tiện (Kiểm tra liên kết tuyến xe và tài xế)\n";
        std::cout << "0. Quay lại menu quản trị viên\n";
        std::cout << "----------------------------------------------------------------\n";
        std::cout << "Nhập lựa chọn: ";
        std::cin >> choice;

        switch (choice) {
            case 1:
                handleDisplayAllVehicles();
                break;
            case 2:
                handleAddBus();
                break;
            case 3:
                handleRemoveBus();
                break;
            case 0:
                break;
            default:
                std::cout << "Lựa chọn không hợp lệ!\n";
        }
    } while (choice != 0);
}

void ConsoleUI::handleDisplayRoutes(int filterType) {
    std::string title;
    if (filterType == 1) title = "DANH SÁCH TUYẾN XE BUS NỘI ĐÔ DANABUS";
    else if (filterType == 2) title = "DANH SÁCH TUYẾN XE BUS LIÊN TỈNH LIỀN KỀ";
    else title = "DANH SÁCH TẤT CẢ TUYẾN XE BUS (KÈM PHƯƠNG TIỆN LIÊN KẾT)";

    std::cout << "\n=================================== " << title << " ===================================\n";
    const LinkedList<Route>& routes = routeMgr.getRouteList();
    if (routes.isEmpty()) {
        std::cout << "Chưa có tuyến xe nào trong hệ thống!\n";
        std::cout << "====================================================================================================\n";
        return;
    }

    std::cout << std::left << std::setw(10) << "Mã tuyến"
              << std::setw(30) << "Tên tuyến"
              << std::setw(20) << "Lộ trình"
              << std::setw(15) << "Giờ chạy"
              << std::setw(10) << "Cự ly"
              << std::setw(12) << "Giá sàn"
              << std::setw(16) << "Phân loại" << "\n";
    std::cout << "--------------------------------------------------------------------------------------------------------------------\n";

    int displayedCount = 0;
    for (int i = 0; i < routes.size(); i++) {
        const Route& r = routes[i];
        if (filterType == 1 && r.getRouteType() != BusType::CITY) continue;
        if (filterType == 2 && r.getRouteType() != BusType::INTERCITY) continue;

        displayedCount++;
        std::string pathStr = r.getDeparture() + " -> " + r.getDestination();
        if (pathStr.length() > 18) {
            pathStr = pathStr.substr(0, 15) + "...";
        }
        std::string typeStr = (r.getRouteType() == BusType::CITY) ? "Nội đô" : "Liên tỉnh";
        std::string timeStr = r.getDepartureTime() + " - " + r.getArrivalTime();

        std::cout << std::left << std::setw(10) << r.getRouteId()
                  << std::setw(30) << r.getRouteName()
                  << std::setw(20) << pathStr
                  << std::setw(15) << timeStr
                  << std::setw(10) << (std::to_string((int)r.getDistanceKm()) + " km")
                  << std::setw(12) << ((long long)r.getBasePrice())
                  << std::setw(16) << typeStr << "\n";

        std::string linkedVehicles = "";
        if (r.getRouteType() == BusType::CITY) {
            const LinkedList<Bus*>& buses = busMgr.getBusList();
            for (int b = 0; b < buses.size(); b++) {
                CityBus* cb = dynamic_cast<CityBus*>(buses[b]);
                if (cb && cb->getRouteId() == r.getRouteId()) {
                    if (!linkedVehicles.empty()) linkedVehicles += "; ";
                    linkedVehicles += cb->getBusPlate() + " (TX: " + cb->getDriverName() + ")";
                }
            }
        } else {
            const LinkedList<Trip>& trips = tripMgr.getTripList();
            for (int t = 0; t < trips.size(); t++) {
                if (trips[t].getRouteId() == r.getRouteId()) {
                    std::string bPlate = trips[t].getBusPlate();
                    if (linkedVehicles.find(bPlate) == std::string::npos) {
                        if (!linkedVehicles.empty()) linkedVehicles += "; ";
                        Bus* bPtr = busMgr.findBus(bPlate);
                        std::string dName = bPtr ? bPtr->getDriverName() : "Chưa rõ";
                        linkedVehicles += bPlate + " (TX: " + dName + ")";
                    }
                }
            }
        }

        if (linkedVehicles.empty()) {
            linkedVehicles = "(Chưa có phương tiện nào phân công)";
        }
        std::cout << "   [+] Phương tiện phục vụ: " << linkedVehicles << "\n";
        std::cout << "   - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -\n";
    }

    if (displayedCount == 0) {
        std::cout << "Không có tuyến xe nào thuộc phân loại này!\n";
    }
    std::cout << "====================================================================================================\n";
}

void ConsoleUI::handleAddRoute() {
    std::cout << "\n================= THÊM TUYẾN XE BUS MỚI =================\n";
    std::string rId, rName, dep, dest;
    double dist, price;
    int typeChoice;

    std::cin.ignore(1000, '\n');
    std::cout << "Nhập mã tuyến (ví dụ: R20, R_QUANGTRI): ";
    std::getline(std::cin, rId);

    if (rId.empty()) {
        std::cout << "[X] Mã tuyến không được để trống!\n";
        return;
    }

    if (routeMgr.findRoute(rId) != nullptr) {
        std::cout << "[X] Mã tuyến '" << rId << "' đã tồn tại trong hệ thống!\n";
        return;
    }

    std::cout << "Nhập tên tuyến: ";
    std::getline(std::cin, rName);
    std::cout << "Nhập điểm khởi hành: ";
    std::getline(std::cin, dep);
    std::cout << "Nhập điểm đến: ";
    std::getline(std::cin, dest);
    std::cout << "Nhập cự ly (km): ";
    std::cin >> dist;
    std::cout << "Nhập giá vé sàn (VNĐ): ";
    std::cin >> price;
    std::cout << "Loại tuyến (0: Nội đô DanaBus, 1: Liên tỉnh liền kề): ";
    std::cin >> typeChoice;

    std::string depTime, arrTime;
    std::cin.ignore(1000, '\n');
    std::cout << "Nhập giờ khởi hành (hh:mm, mặc định 05:30): ";
    std::getline(std::cin, depTime);
    depTime = trimString(depTime);
    if (depTime.empty()) depTime = "05:30";

    std::cout << "Nhập giờ kết thúc (hh:mm, mặc định 21:00): ";
    std::getline(std::cin, arrTime);
    arrTime = trimString(arrTime);
    if (arrTime.empty()) arrTime = "21:00";

    BusType bType = (typeChoice == 0) ? BusType::CITY : BusType::INTERCITY;
    routeMgr.addRoute(Route(rId, rName, dep, dest, dist, price, bType, depTime, arrTime));
    std::cout << "\n>>> ĐÃ THÊM TUYẾN XE [" << rId << "] THÀNH CÔNG! <<<\n";

    std::cout << "Bạn có muốn liên kết ngay một phương tiện xe bus cho tuyến này không? (y/n): ";
    char linkChoice;
    std::cin >> linkChoice;
    if (linkChoice == 'y' || linkChoice == 'Y') {
        if (bType == BusType::CITY) {
            std::cout << "\nDanh sách xe bus nội đô hiện có:\n";
            busMgr.displayBusesByType(BusType::CITY);
            std::string plate;
            std::cout << "Nhập biển số xe muốn phân công cho tuyến [" << rId << "]: ";
            std::cin >> plate;
            Bus* b = busMgr.findBus(plate);
            CityBus* cb = dynamic_cast<CityBus*>(b);
            if (cb) {
                cb->setRouteId(rId);
                std::cout << ">>> Đã phân công xe [" << plate << "] (TX: " << cb->getDriverName()
                          << ") cho tuyến [" << rId << "] thành công!\n";
            } else {
                std::cout << "[X] Không tìm thấy xe bus nội đô hợp lệ với biển số đã nhập!\n";
            }
        } else {
            std::cout << "\nDanh sách xe bus liên tỉnh hiện có:\n";
            busMgr.displayBusesByType(BusType::INTERCITY);
            std::string plate, tripId, depDate, depTime;
            std::cout << "Nhập biển số xe liên tỉnh muốn phân công: ";
            std::cin >> plate;
            Bus* b = busMgr.findBus(plate);
            IntercityBus* ib = dynamic_cast<IntercityBus*>(b);
            if (ib) {
                std::cout << "Nhập mã chuyến xe cho tuyến này (ví dụ: TR_NEW_01): ";
                std::cin >> tripId;
                std::cout << "Nhập ngày khởi hành (dd/mm/yyyy): ";
                std::cin >> depDate;
                std::cout << "Nhập giờ khởi hành (hh:mm): ";
                std::cin >> depTime;
                Trip t(tripId, rId, plate, depDate, depTime, ib->getTotalSeats());
                tripMgr.addTrip(t);
                std::cout << ">>> Đã tạo chuyến xe [" << tripId << "] và liên kết xe [" << plate
                          << "] vào tuyến [" << rId << "] thành công!\n";
            } else {
                std::cout << "[X] Không tìm thấy xe liên tỉnh hợp lệ với biển số đã nhập!\n";
            }
        }
    }
}

void ConsoleUI::handleRemoveRoute() {
    std::cout << "\n================= HỦY / XÓA TUYẾN XE BUS =================\n";
    handleDisplayRoutes(0);

    std::string rId;
    std::cout << "\nNhập mã tuyến cần hủy (hoặc 0 để quay lại): ";
    std::cin >> rId;
    if (rId == "0") return;

    Route* r = routeMgr.findRoute(rId);
    if (!r) {
        std::cout << "[X] Không tìm thấy mã tuyến: " << rId << "\n";
        return;
    }

    int linkedBuses = 0;
    int linkedTrips = 0;
    std::cout << "\n--- KIỂM TRA LIÊN KẾT PHƯƠNG TIỆN CỦA TUYẾN [" << rId << "] ---\n";

    const LinkedList<Bus*>& buses = busMgr.getBusList();
    for (int i = 0; i < buses.size(); i++) {
        CityBus* cb = dynamic_cast<CityBus*>(buses[i]);
        if (cb && cb->getRouteId() == rId) {
            linkedBuses++;
            std::cout << "  - Xe bus nội đô liên kết: " << cb->getBusPlate()
                      << " | Tài xế: " << cb->getDriverName() << "\n";
        }
    }

    const LinkedList<Trip>& trips = tripMgr.getTripList();
    for (int i = 0; i < trips.size(); i++) {
        if (trips[i].getRouteId() == rId) {
            linkedTrips++;
            std::cout << "  - Chuyến xe liên tỉnh liên kết: [" << trips[i].getTripId()
                      << "] | Xe: " << trips[i].getBusPlate()
                      << " | Ngày chạy: " << trips[i].getDepartureDate() << "\n";
        }
    }

    if (linkedBuses > 0 || linkedTrips > 0) {
        std::cout << "[!] CẢNH BÁO: Tuyến xe [" << rId << "] hiện đang có "
                  << linkedBuses << " xe bus và " << linkedTrips << " chuyến xe liên kết!\n";
        std::cout << "Hủy tuyến sẽ tự động gỡ bỏ liên kết tuyến khỏi các xe và hủy các chuyến xe trên.\n";
    }

    std::cout << "Bạn có chắc chắn muốn HỦY tuyến xe [" << rId << " - " << r->getRouteName() << "] không? (y/n): ";
    char confirm;
    std::cin >> confirm;
    if (confirm == 'y' || confirm == 'Y') {
        for (int i = 0; i < buses.size(); i++) {
            CityBus* cb = dynamic_cast<CityBus*>(buses[i]);
            if (cb && cb->getRouteId() == rId) {
                cb->setRouteId("");
            }
        }

        for (int i = tripMgr.getTripList().size() - 1; i >= 0; i--) {
            if (tripMgr.getTripList()[i].getRouteId() == rId) {
                tripMgr.removeTrip(tripMgr.getTripList()[i].getTripId());
            }
        }

        routeMgr.removeRoute(rId);
        std::cout << ">>> ĐÃ HỦY TUYẾN XE [" << rId << "] VÀ GỠ BỎ TOÀN BỘ LIÊN KẾT PHƯƠNG TIỆN THÀNH CÔNG! <<<\n";
    } else {
        std::cout << "Đã hủy thao tác hủy tuyến xe.\n";
    }
}

void ConsoleUI::handleRouteMenu() {
    int choice = -1;
    do {
        std::cout << "\n================= QUẢN LÝ TUYẾN XE BUS =================\n";
        std::cout << "1. Xem tất cả tuyến xe (Liên kết với phương tiện phục vụ)\n";
        std::cout << "2. Xem tuyến xe nội đô DanaBus\n";
        std::cout << "3. Xem tuyến xe liên tỉnh liền kề\n";
        std::cout << "4. Thêm tuyến xe mới (Có thể liên kết phương tiện)\n";
        std::cout << "5. Hủy / Xóa tuyến xe (Kiểm tra liên kết phương tiện)\n";
        std::cout << "0. Quay lại menu quản trị viên\n";
        std::cout << "--------------------------------------------------------\n";
        std::cout << "Nhập lựa chọn: ";
        std::cin >> choice;

        switch (choice) {
            case 1:
                handleDisplayRoutes(0);
                break;
            case 2:
                handleDisplayRoutes(1);
                break;
            case 3:
                handleDisplayRoutes(2);
                break;
            case 4:
                handleAddRoute();
                break;
            case 5:
                handleRemoveRoute();
                break;
            case 0:
                break;
            default:
                std::cout << "Lựa chọn không hợp lệ!\n";
        }
    } while (choice != 0);
}

void ConsoleUI::handleViewDrivers() {
    std::cout << "\n============================== DANH SÁCH TÀI XẾ (LIÊN KẾT PHƯƠNG TIỆN) ==============================\n";
    const LinkedList<Bus*>& buses = busMgr.getBusList();
    if (buses.isEmpty()) {
        std::cout << "Chưa có dữ liệu tài xế trong hệ thống!\n";
        std::cout << "====================================================================================================\n";
        return;
    }

    std::cout << std::left << std::setw(6)  << "STT"
              << std::setw(24) << "Họ và tên tài xế"
              << std::setw(16) << "Biển số xe"
              << std::setw(18) << "Loại phương tiện"
              << "Tuyến xe phụ trách\n";
    std::cout << "----------------------------------------------------------------------------------------------------\n";

    for (int i = 0; i < buses.size(); i++) {
        Bus* b = buses[i];
        std::string typeStr = (b->getType() == BusType::CITY) ? "Xe bus nội đô" : "Xe bus liên tỉnh";
        std::string routeInfo = "";

        if (b->getType() == BusType::CITY) {
            CityBus* cb = dynamic_cast<CityBus*>(b);
            if (cb) {
                std::string rId = cb->getRouteId();
                Route* r = routeMgr.findRoute(rId);
                if (r) {
                    routeInfo = rId + " - " + r->getRouteName();
                } else if (!rId.empty()) {
                    routeInfo = "Tuyến " + rId;
                } else {
                    routeInfo = "(Chưa phân công tuyến)";
                }
            }
        } else {
            std::string foundRoutes = "";
            const LinkedList<Trip>& trips = tripMgr.getTripList();
            for (int j = 0; j < trips.size(); j++) {
                if (trips[j].getBusPlate() == b->getBusPlate()) {
                    std::string tRoute = trips[j].getRouteId();
                    if (foundRoutes.find(tRoute) == std::string::npos) {
                        if (!foundRoutes.empty()) foundRoutes += ", ";
                        Route* r = routeMgr.findRoute(tRoute);
                        if (r) {
                            foundRoutes += tRoute + " (" + r->getRouteName() + ")";
                        } else {
                            foundRoutes += tRoute;
                        }
                    }
                }
            }
            if (!foundRoutes.empty()) {
                routeInfo = foundRoutes;
            } else {
                routeInfo = "(Chưa phân công tuyến)";
            }
        }

        std::cout << std::left << std::setw(6)  << (i + 1)
                  << std::setw(24) << b->getDriverName()
                  << std::setw(16) << b->getBusPlate()
                  << std::setw(18) << typeStr
                  << routeInfo << "\n";
    }
    std::cout << "====================================================================================================\n";
    std::cout << "Tổng số tài xế đang quản lý: " << buses.size() << " tài xế.\n";
}

void ConsoleUI::handleViewSoldTickets() {
    int choice = -1;
    do {
        std::cout << "\n======================== DANH SÁCH VÉ XE ĐÃ BÁN ========================\n";
        std::cout << "1. Xem tất cả vé đã bán (Toàn bộ hệ thống)\n";
        std::cout << "2. Tra cứu vé theo Số điện thoại hành khách\n";
        std::cout << "3. Quét vé lên xe buýt nội thành (Kiểm tra hợp lệ)\n";
        std::cout << "0. Quay lại menu quản trị viên\n";
        std::cout << "------------------------------------------------------------------------\n";
        std::cout << "Nhập lựa chọn: ";
        std::cin >> choice;

        switch (choice) {
            case 1: {
                ticketMgr.displayAllTickets();
                std::cout << "\n>>> TỔNG DOANH THU BÁN VÉ HỆ THỐNG: "
                          << (long long)ticketMgr.calculateTotalRevenue() << " VNĐ <<<\n";
                break;
            }
            case 2: {
                std::string phone;
                std::cout << "\nNhập số điện thoại hành khách cần tra cứu: ";
                std::cin >> phone;
                phone = trimString(phone);
                if (phone.empty()) {
                    std::cout << "[!] Số điện thoại không được để trống!\n";
                    break;
                }

                // Lấy danh sách vé theo SĐT
                std::vector<Ticket*> foundTickets;
                LinkedList<Ticket*>& allTickets = ticketMgr.getTicketList();
                for (int i = 0; i < allTickets.size(); i++) {
                    if (trimString(allTickets[i]->getPassengerPhone()) == phone) {
                        foundTickets.push_back(allTickets[i]);
                    }
                }

                if (foundTickets.empty()) {
                    std::cout << "[!] Không tìm thấy vé nào với số điện thoại: " << phone << "\n";
                    break;
                }

                // Hàm hiển thị danh sách vé tìm được
                auto displayFound = [&]() {
                    std::cout << "\n============================== KẾT QUẢ TRA CỨU VÉ (SĐT: " << phone << ") ==============================\n";
                    std::cout << std::left << std::setw(6)  << "STT"
                              << std::setw(12) << "Mã vé"
                              << std::setw(20) << "Tên hành khách"
                              << std::setw(18) << "Loại vé"
                              << std::setw(25) << "Tuyến / Chuyến"
                              << std::setw(14) << "Ngày đặt"
                              << std::setw(16) << "Giá vé(VNĐ)"
                              << "Trạng thái\n";
                    std::cout << "----------------------------------------------------------------------------------------------------\n";
                    for (size_t i = 0; i < foundTickets.size(); i++) {
                        Ticket* t = foundTickets[i];
                        std::string loaiVe, tuyenChuyen;
                        formatTicketRowSummary(t, loaiVe, tuyenChuyen);
                        std::string statusStr = (t->getStatus() == TicketStatus::PAID) ? "ĐÃ THANH TOÁN" : "ĐÃ HỦY";
                        std::cout << std::left << std::setw(6)  << (i + 1)
                                  << std::setw(12) << t->getTicketId()
                                  << std::setw(20) << t->getPassengerName()
                                  << std::setw(18) << loaiVe
                                  << std::setw(25) << tuyenChuyen
                                  << std::setw(14) << t->getBookingDate()
                                  << std::setw(16) << (long long)t->calculateFinalPrice()
                                  << statusStr << "\n";
                    }
                    std::cout << "====================================================================================================\n";
                };

                displayFound();

                // Menu con: xem chi tiết / hủy vé (giống bên Hành khách)
                auto findTicketInList = [&](const std::string& input) -> Ticket* {
                    std::string s = trimString(input);
                    if (s.empty()) return nullptr;
                    try {
                        int idx = std::stoi(s);
                        if (idx >= 1 && idx <= static_cast<int>(foundTickets.size()))
                            return foundTickets[idx - 1];
                    } catch (...) {}
                    std::string lower = toLowerString(s);
                    for (size_t i = 0; i < foundTickets.size(); i++) {
                        if (toLowerString(trimString(foundTickets[i]->getTicketId())) == lower)
                            return foundTickets[i];
                    }
                    return nullptr;
                };

                int subChoice = -1;
                do {
                    std::cout << "\n----------------- TÙY CHỌN QUẢN LÝ VÉ -----------------\n";
                    std::cout << "1. Xem chi tiết vé theo STT hoặc Mã vé\n";
                    std::cout << "2. Hủy vé theo STT hoặc Mã vé\n";
                    std::cout << "0. Quay lại\n";
                    std::cout << "-------------------------------------------------------\n";
                    std::cout << "Nhập lựa chọn: ";
                    std::cin >> subChoice;

                    if (subChoice == 1) {
                        std::string input;
                        std::cout << "Nhập STT hoặc Mã vé cần xem chi tiết: ";
                        std::cin >> input;
                        Ticket* target = findTicketInList(input);
                        if (!target) {
                            std::cout << "[X] Không tìm thấy vé [" << input << "] trong danh sách!\n";
                        } else {
                            target->printTicket();
                        }
                    } else if (subChoice == 2) {
                        std::string input;
                        std::cout << "Nhập STT hoặc Mã vé cần hủy: ";
                        std::cin >> input;
                        Ticket* target = findTicketInList(input);
                        if (!target) {
                            std::cout << "[X] Không tìm thấy vé [" << input << "] trong danh sách!\n";
                        } else if (target->getStatus() == TicketStatus::CANCELLED) {
                            std::cout << "[!] Vé [" << target->getTicketId() << "] đã được hủy trước đó, không thể hủy lại!\n";
                        } else {
                            std::cout << "\n--- THÔNG TIN VÉ YÊU CẦU HỦY ---";
                            target->printTicket();
                            std::cout << "Bạn có chắc chắn muốn hủy vé [" << target->getTicketId() << "] này không? (y/n): ";
                            std::string confirm;
                            std::cin >> confirm;
                            confirm = toLowerString(trimString(confirm));
                            if (confirm == "y" || confirm == "yes") {
                                if (ticketMgr.cancelTicket(target->getTicketId(), &tripMgr)) {
                                    FileManager::saveTickets(ticketMgr, ticketFile);
                                    FileManager::saveTrips(tripMgr, tripFile);
                                    std::cout << "\n>>> XÁC NHẬN: Đã hủy vé [" << target->getTicketId() << "] thành công!\n";
                                    if (dynamic_cast<IntercityBusTicket*>(target))
                                        std::cout << "    [!] Vị trí ghế trên chuyến xe đã được giải phóng.\n";
                                    // Làm mới danh sách
                                    foundTickets.clear();
                                    for (int i = 0; i < allTickets.size(); i++) {
                                        if (trimString(allTickets[i]->getPassengerPhone()) == phone)
                                            foundTickets.push_back(allTickets[i]);
                                    }
                                    displayFound();
                                } else {
                                    std::cout << "\n[X] Có lỗi xảy ra khi hủy vé!\n";
                                }
                            } else {
                                std::cout << "\n>>> Đã hủy thao tác. Vé [" << target->getTicketId() << "] vẫn giữ nguyên. <<<\n";
                            }
                        }
                    } else if (subChoice != 0) {
                        std::cout << "Lựa chọn không hợp lệ! Vui lòng nhập lại.\n";
                    }
                } while (subChoice != 0);
                break;
            }
            case 3:
                handleScanCityTicket();
                break;
            case 0:
                break;
            default:
                std::cout << "Lựa chọn không hợp lệ!\n";
        }
    } while (choice != 0);
}

void ConsoleUI::handleAnalytics() {
    int choice = -1;
    do {
        std::cout << "\n================= BÁO CÁO & THỐNG KÊ NÂNG CAO =================\n";
        std::cout << "1. Thống kê TOP 10 hành khách chi nhiều tiền nhất\n";
        std::cout << "2. Thống kê TOP 10 tuyến xe thu về nhiều tiền nhất\n";
        std::cout << "3. Thống kê TOP 10 xe (biển số) thu về nhiều tiền nhất\n";
        std::cout << "4. Thống kê chuyến xe đặt vé NHIỀU nhất và ÍT nhất\n";
        std::cout << "5. Thống kê tỷ lệ lấp đầy ghế CAO nhất và THẤP nhất\n";
        std::cout << "6. Xem bảng báo cáo tỷ lệ lấp đầy tất cả các chuyến xe\n";
        std::cout << "7. Tổng doanh thu bán vé hệ thống\n";
        std::cout << "0. Quay lại menu quản trị viên\n";
        std::cout << "Nhập lựa chọn: ";
        std::cin >> choice;

        switch (choice) {
            case 1:
                handleTopPassengers();
                break;
            case 2:
                handleTopRoutes();
                break;
            case 3:
                handleTopBuses();
                break;
            case 4: {
                Trip* most = tripMgr.getMostBookedTrip();
                Trip* least = tripMgr.getLeastBookedTrip();
                std::cout << "\n---------------------------------------------------------------\n";
                if (most) {
                    int bMost = most->getTotalSeats() - most->getAvailableSeatsCount();
                    std::cout << " [!] Chuyến xe đặt NHIỀU vé nhất: [" << most->getTripId()
                              << "] - Tuyến " << most->getRouteId()
                              << " | Đã đặt: " << bMost << "/" << most->getTotalSeats() << " ghế\n";
                }
                if (least) {
                    int bLeast = least->getTotalSeats() - least->getAvailableSeatsCount();
                    std::cout << " [!] Chuyến xe đặt ÍT vé nhất    : [" << least->getTripId()
                              << "] - Tuyến " << least->getRouteId()
                              << " | Đã đặt: " << bLeast << "/" << least->getTotalSeats() << " ghế\n";
                }
                std::cout << "---------------------------------------------------------------\n";
                break;
            }
            case 5: {
                double maxRate = 0.0, minRate = 0.0;
                Trip* high = tripMgr.getHighestOccupancyTrip(maxRate);
                Trip* low = tripMgr.getLowestOccupancyTrip(minRate);
                std::cout << "\n---------------------------------------------------------------\n";
                if (high) {
                    std::cout << " [!] Chuyến có tỷ lệ lấp đầy CAO nhất : [" << high->getTripId()
                              << "] - Đặt: " << std::fixed << std::setprecision(1) << maxRate << "%\n";
                }
                if (low) {
                    std::cout << " [!] Chuyến có tỷ lệ lấp đầy THẤP nhất: [" << low->getTripId()
                              << "] - Đặt: " << std::fixed << std::setprecision(1) << minRate << "%\n";
                }
                std::cout << "---------------------------------------------------------------\n";
                break;
            }
            case 6:
                tripMgr.displayOccupancyReport();
                break;
            case 7:
                std::cout << "\n>>> TỔNG DOANH THU BÁN VÉ HỆ THỐNG: "
                          << (long long)ticketMgr.calculateTotalRevenue() << " VNĐ <<<\n";
                break;
            case 0:
                break;
            default:
                std::cout << "Lựa chọn không hợp lệ!\n";
        }
    } while (choice != 0);
}

void ConsoleUI::handleTopPassengers() {
    ticketMgr.displayTopPassengers(10);
}

void ConsoleUI::handleTopRoutes() {
    std::vector<RouteStat> routeStats = ticketMgr.getTopRouteStats(routeMgr, tripMgr);
    int limit = (static_cast<int>(routeStats.size()) < 10) ? static_cast<int>(routeStats.size()) : 10;
    std::cout << "\n====================== TOP " << limit << " TUYẾN XE THU VỀ NHIỀU TIỀN NHẤT ======================\n";
    std::cout << std::left << std::setw(6)  << "Hạng"
              << std::setw(12) << "Mã tuyến"
              << std::setw(28) << "Tên tuyến"
              << std::setw(14) << "Loại tuyến"
              << std::setw(10) << "Số vé"
              << "Doanh thu (VNĐ)\n";
    std::cout << "------------------------------------------------------------------------------------\n";
    for (int i = 0; i < limit; i++) {
        std::cout << std::left << std::setw(6)  << (i + 1)
                  << std::setw(12) << routeStats[i].routeId
                  << std::setw(28) << routeStats[i].routeName
                  << std::setw(14) << routeStats[i].routeType
                  << std::setw(10) << routeStats[i].ticketCount
                  << (long long)routeStats[i].totalRev << " VNĐ\n";
    }
    std::cout << "====================================================================================\n";
}

void ConsoleUI::handleTopBuses() {
    std::vector<BusStat> busStats = ticketMgr.getTopBusStats(busMgr, tripMgr);
    int limit = (static_cast<int>(busStats.size()) < 10) ? static_cast<int>(busStats.size()) : 10;
    std::cout << "\n========================= TOP " << limit << " XE THU VỀ NHIỀU TIỀN NHẤT =========================\n";
    std::cout << std::left << std::setw(6)  << "Hạng"
              << std::setw(16) << "Biển số xe"
              << std::setw(24) << "Tài xế phụ trách"
              << std::setw(22) << "Loại xe"
              << std::setw(10) << "Số vé"
              << "Doanh thu (VNĐ)\n";
    std::cout << "------------------------------------------------------------------------------------\n";
    for (int i = 0; i < limit; i++) {
        std::cout << std::left << std::setw(6)  << (i + 1)
                  << std::setw(16) << busStats[i].busPlate
                  << std::setw(24) << busStats[i].driverName
                  << std::setw(22) << busStats[i].busType
                  << std::setw(10) << busStats[i].ticketCount
                  << (long long)busStats[i].totalRev << " VNĐ\n";
    }
    std::cout << "====================================================================================\n";
}

void ConsoleUI::handleBookTicket() {
    int bookChoice = -1;
    do {
        std::cout << "\n================= ĐẶT VÉ XE BUS =================\n";
        std::cout << "1. Đặt vé xe bus nội đô (DanaBus)\n";
        std::cout << "2. Đặt vé xe bus liên tỉnh liền kề (Chọn ghế)\n";
        std::cout << "3. Xem tình trạng chỗ ngồi còn trống trên chuyến xe\n";
        std::cout << "0. Quay lại menu hành khách\n";
        std::cout << "=================================================\n";
        std::cout << "Nhập lựa chọn: ";
        std::cin >> bookChoice;

        switch (bookChoice) {
            case 1:
                handleBuyCityTicket();
                break;
            case 2:
                handleBuyIntercityTicket();
                break;
            case 3:
                handleCheckSeatAvailability();
                break;
            case 0:
                break;
            default:
                std::cout << "Lựa chọn không hợp lệ! Vui lòng nhập lại.\n";
        }
    } while (bookChoice != 0);
}

void ConsoleUI::handleManageTickets() {
    std::cout << "\n============================== QUẢN LÝ VÉ ĐÃ MUA ==============================\n";

    if (currentAccount == nullptr) {
        std::cout << "[X] Lỗi bảo mật: Bạn chưa đăng nhập tài khoản hành khách!\n";
        return;
    }

    std::string userFullName = trimString(currentAccount->getFullName());
    std::string username = trimString(currentAccount->getUsername());
    std::string phone = trimString(currentAccount->getPhone());

    LinkedList<Ticket*>& allTickets = ticketMgr.getTicketList();

    if (phone.empty() && !userFullName.empty()) {
        for (int i = 0; i < allTickets.size(); i++) {
            if (trimString(allTickets[i]->getPassengerName()) == userFullName) {
                std::string p = trimString(allTickets[i]->getPassengerPhone());
                if (!p.empty()) {
                    phone = p;
                    break;
                }
            }
        }
    }


    if (phone.empty()) {
        if (username == "khach_bao" || userFullName == "Trần Quốc Bảo") phone = "0914987654";
        else if (username == "khach_tuan" || userFullName == "Phạm Văn Tuấn") phone = "0935112233";
        else if (username == "nv_mai" || userFullName == "Nguyễn Thị Mai") phone = "0905123456";
        else if (username == "nv_nam" || userFullName == "Lê Hoàng Nam") phone = "0905888999";
        else if (username == "admin") phone = "0905000001";
    }

    std::cout << "[BẢO MẬT] Đã tự động định danh tài khoản: " << userFullName;
    if (!phone.empty()) {
        std::cout << " (SĐT: " << phone << ")";
    }
    std::cout << "\n";

    std::vector<Ticket*> myTickets;

    auto refreshMyTickets = [&]() {
        myTickets.clear();
        for (int i = 0; i < allTickets.size(); i++) {
            bool match = false;
            std::string tPhone = trimString(allTickets[i]->getPassengerPhone());
            std::string tName = trimString(allTickets[i]->getPassengerName());

            if (!phone.empty() && tPhone == phone) {
                match = true;
            } else if (!userFullName.empty() && tName == userFullName) {
                match = true;
            }

            if (match) {
                myTickets.push_back(allTickets[i]);
            }
        }
    };

    refreshMyTickets();

    if (myTickets.empty()) {
        std::cout << "\n[!] Hiện tại tài khoản của bạn (" << userFullName << ") chưa có vé nào trong hệ thống!\n";
        std::cout << "    (Gợi ý: Hãy chọn mục 'Đặt vé xe' để tiến hành mua vé)\n";
        return;
    }

    auto displayCustomerTickets = [&]() {
        std::cout << "\n============================== DANH SÁCH VÉ CỦA BẠN (" << userFullName;
        if (!phone.empty()) std::cout << " - SĐT: " << phone;
        std::cout << ") ==============================\n";
        std::cout << std::left << std::setw(6)  << "STT"
                  << std::setw(12) << "Mã vé"
                  << std::setw(18) << "Loại vé"
                  << std::setw(25) << "Tuyến / Chuyến"
                  << std::setw(14) << "Ngày đặt"
                  << std::setw(16) << "Giá vé(VNĐ)"
                  << std::setw(16) << "Trạng thái" << "\n";
        std::cout << "----------------------------------------------------------------------------------------------------\n";

        for (size_t i = 0; i < myTickets.size(); i++) {
            Ticket* t = myTickets[i];
            std::string loaiVe, tuyenChuyen;
            formatTicketRowSummary(t, loaiVe, tuyenChuyen);
            std::string statusStr = (t->getStatus() == TicketStatus::PAID) ? "ĐÃ THANH TOÁN" : "ĐÃ HỦY";

            std::cout << std::left << std::setw(6)  << (i + 1)
                      << std::setw(12) << t->getTicketId()
                      << std::setw(18) << loaiVe
                      << std::setw(25) << tuyenChuyen
                      << std::setw(14) << t->getBookingDate()
                      << std::setw(16) << (long long)t->calculateFinalPrice()
                      << std::setw(16) << statusStr << "\n";
        }
        std::cout << "====================================================================================================\n";
    };

    auto findTicket = [&](const std::string& input) -> Ticket* {
        std::string s = trimString(input);
        if (s.empty()) return nullptr;

        try {
            int idx = std::stoi(s);
            if (idx >= 1 && idx <= static_cast<int>(myTickets.size())) {
                return myTickets[idx - 1];
            }
        } catch (...) {}

        std::string lowerInput = toLowerString(s);
        for (size_t i = 0; i < myTickets.size(); i++) {
            if (toLowerString(trimString(myTickets[i]->getTicketId())) == lowerInput) {
                return myTickets[i];
            }
        }
        return nullptr;
    };

    displayCustomerTickets();

    int manageChoice = -1;
    do {
        std::cout << "\n----------------- TÙY CHỌN QUẢN LÝ VÉ -----------------\n";
        std::cout << "1. Xem chi tiết vé theo STT hoặc Mã vé\n";
        std::cout << "2. Yêu cầu hủy vé xe theo STT hoặc Mã vé\n";
        std::cout << "0. Quay lại menu hành khách\n";
        std::cout << "-------------------------------------------------------\n";
        std::cout << "Nhập lựa chọn: ";
        std::cin >> manageChoice;

        if (manageChoice == 1) {
            std::string input;
            std::cout << "Nhập STT (1, 2..) hoặc Mã vé cần xem chi tiết (ví dụ: TC_101, TI_201): ";
            std::cin >> input;

            Ticket* target = findTicket(input);
            if (target == nullptr) {
                std::cout << "[X] Không tìm thấy vé [" << input << "] trong danh sách vé của bạn!\n";
            } else {
                target->printTicket();
            }
        } else if (manageChoice == 2) {
            std::string input;
            std::cout << "Nhập STT (1, 2..) hoặc Mã vé cần hủy: ";
            std::cin >> input;

            Ticket* target = findTicket(input);
            if (target == nullptr) {
                std::cout << "[X] Không tìm thấy vé [" << input << "] trong danh sách vé của bạn!\n";
            } else if (target->getStatus() == TicketStatus::CANCELLED) {
                std::cout << "[!] Vé [" << target->getTicketId() << "] đã được hủy trước đó, không thể hủy lại!\n";
            } else {
                std::cout << "\n--- THÔNG TIN VÉ YÊU CẦU HỦY ---";
                target->printTicket();

                std::cout << "Bạn có chắc chắn muốn hủy vé [" << target->getTicketId() << "] này không? (y/n): ";
                std::string confirm;
                std::cin >> confirm;
                confirm = toLowerString(trimString(confirm));

                if (confirm == "y" || confirm == "yes" || confirm == "c" || confirm == "co" || confirm == "ok" || confirm == "1") {
                    if (ticketMgr.cancelTicket(target->getTicketId(), &tripMgr)) {

                        FileManager::saveTickets(ticketMgr, ticketFile);
                        FileManager::saveTrips(tripMgr, tripFile);

                        std::cout << "\n>>> XÁC NHẬN: Đã hủy vé [" << target->getTicketId() << "] thành công!\n";
                        std::cout << "    [!] Dữ liệu đã được lưu cập nhật vào hệ thống.\n";
                        if (dynamic_cast<IntercityBusTicket*>(target) != nullptr) {
                            std::cout << "    [!] Vị trí ghế trên chuyến xe đã được giải phóng cho khách khác.\n";
                        }
                        refreshMyTickets();
                        displayCustomerTickets();
                    } else {
                        std::cout << "\n[X] Có lỗi xảy ra khi hủy vé!\n";
                    }
                } else {
                    std::cout << "\n>>> Đã hủy thao tác. Vé [" << target->getTicketId() << "] vẫn giữ nguyên trạng thái. <<<\n";
                }
            }
        } else if (manageChoice == 0) {
            break;
        } else {
            std::cout << "Lựa chọn không hợp lệ! Vui lòng nhập lại.\n";
        }
    } while (manageChoice != 0);
}

void ConsoleUI::handleScanCityTicket() {
    std::cout << "\n================ QUÉT VÉ LÊN XE BUÝT NỘI THÀNH ================\n";
    routeMgr.displayRoutesByType(BusType::CITY);

    std::string ticketId, routeId;
    std::cout << "Nhập mã vé cần quét (ví dụ: TC_104): ";
    std::cin >> ticketId;
    ticketId = trimString(ticketId);

    std::cout << "Nhập mã tuyến xe buýt đang lên (ví dụ: R04): ";
    std::cin >> routeId;
    routeId = trimString(routeId);

    ScanTicketResult res = ticketMgr.scanCityTicket(ticketId, routeId, &routeMgr);
    if (res.success) {
        FileManager::saveTickets(ticketMgr, ticketFile);
        std::cout << "\n[OK] " << res.message << "\n";
    } else {
        std::cout << "\n[X] TỪ CHỐI QUÉT VÉ: " << res.message << "\n";
    }
}

void ConsoleUI::handlePassengerPriority() {
    if (!currentAccount) return;

    std::cout << "\n================ ĐỐI TƯỢNG ƯU TIÊN (GIẢM GIÁ 50%) ================\n";
    std::cout << "Đối tượng hiện tại : " << currentAccount->getPriorityCategoryLabel() << "\n";
    std::cout << "Trạng thái xác minh: " << currentAccount->getPriorityStatusLabel() << "\n";
    if (currentAccount->isPriorityApproved()) {
        std::cout << "Ưu đãi đang áp dụng: Giảm " << static_cast<int>(currentAccount->getDiscountRate() * 100) << "% giá vé khi đặt vé.\n";
    }
    if (!currentAccount->getFrontImagePath().empty()) {
        std::cout << "Ảnh mặt trước      : " << currentAccount->getFrontImagePath() << "\n";
    }
    if (!currentAccount->getBackImagePath().empty()) {
        std::cout << "Ảnh mặt sau        : " << currentAccount->getBackImagePath() << "\n";
    }
    std::cout << "------------------------------------------------------------------\n";
    std::cout << "Bạn có muốn đăng ký / cập nhật hồ sơ Đối tượng ưu tiên không? (y/n): ";
    char ans = 'n';
    std::cin >> ans;
    std::cin.ignore(1000, '\n');
    if (ans != 'y' && ans != 'Y') {
        return;
    }

    std::cout << "Chọn loại đối tượng ưu tiên:\n";
    std::cout << "  [1] Học sinh / Sinh viên (Giảm 50%)\n";
    std::cout << "  [2] Người cao tuổi (Giảm 50%)\n";
    std::cout << "Lựa chọn (1-2): ";
    int catChoice = 0;
    std::cin >> catChoice;
    std::cin.ignore(1000, '\n');

    PassengerCategory cat = PassengerCategory::NORMAL;
    if (catChoice == 1) cat = PassengerCategory::STUDENT;
    else if (catChoice == 2) cat = PassengerCategory::ELDERLY;
    else {
        std::cout << "[X] Lựa chọn không hợp lệ!\n";
        return;
    }

    std::string frontPath, backPath;
    std::cout << "Nhập đường dẫn / tên file ảnh MẶT TRƯỚC (Thẻ HSSV / CCCD): ";
    std::getline(std::cin, frontPath);
    frontPath = trimString(frontPath);

    std::cout << "Nhập đường dẫn / tên file ảnh MẶT SAU (Thẻ HSSV / CCCD): ";
    std::getline(std::cin, backPath);
    backPath = trimString(backPath);

    if (frontPath.empty() || backPath.empty()) {
        std::cout << "[X] Phải cung cấp đầy đủ ảnh cả 2 mặt để Admin xác minh!\n";
        return;
    }

    currentAccount->setPriorityCategory(cat);
    currentAccount->setFrontImagePath(frontPath);
    currentAccount->setBackImagePath(backPath);
    currentAccount->setPriorityStatus(PriorityStatus::PENDING);

    FileManager::saveAccounts(accMgr, accountFile);
    FileManager::saveAccounts(accMgr, accountAltFile);

    std::cout << "\n[OK] Đã gửi hồ sơ Đối tượng ưu tiên (" << currentAccount->getPriorityCategoryLabel()
              << ")! Vui lòng đợi Admin duyệt để được áp dụng giảm giá 50%.\n";
}

void ConsoleUI::handleAdminVerifyPriority() {
    std::cout << "\n================ XÁC MINH ĐỐI TƯỢNG ƯU TIÊN ================\n";
    LinkedList<Account>& list = accMgr.getAccountList();

    int count = 0;
    for (int i = 0; i < list.size(); i++) {
        if (list[i].getRole() == UserRole::USER && list[i].getPriorityStatus() != PriorityStatus::NONE) {
            count++;
            std::cout << "[" << count << "] Tài khoản: " << list[i].getUsername()
                      << " | Họ tên: " << list[i].getFullName()
                      << " | SĐT: " << list[i].getPhone() << "\n"
                      << "    Đối tượng : " << list[i].getPriorityCategoryLabel()
                      << " | Trạng thái: " << list[i].getPriorityStatusLabel() << "\n"
                      << "    Mặt trước : " << list[i].getFrontImagePath() << "\n"
                      << "    Mặt sau   : " << list[i].getBackImagePath() << "\n";
        }
    }

    if (count == 0) {
        std::cout << "Hiện chưa có hồ sơ Đối tượng ưu tiên nào cần xác minh.\n";
        return;
    }

    std::cout << "------------------------------------------------------------\n";
    std::cout << "Nhập tên đăng nhập cần xác minh (hoặc '0' để quay lại): ";
    std::string uname;
    std::cin >> uname;
    if (uname == "0") return;

    Account* target = accMgr.findAccount(uname);
    if (!target || target->getRole() != UserRole::USER || target->getPriorityStatus() == PriorityStatus::NONE) {
        std::cout << "[X] Không tìm thấy hồ sơ ưu tiên cho tài khoản này!\n";
        return;
    }

    std::cout << "\n--- Hồ sơ: " << target->getUsername() << " (" << target->getFullName() << ") ---\n";
    std::cout << "Đối tượng : " << target->getPriorityCategoryLabel() << "\n";
    std::cout << "Trạng thái: " << target->getPriorityStatusLabel() << "\n";
    std::cout << "Mặt trước : " << target->getFrontImagePath() << "\n";
    std::cout << "Mặt sau   : " << target->getBackImagePath() << "\n";
    std::cout << "Chọn hành động: [1] Duyệt (Giảm 50%)  [2] Từ chối  [0] Hủy: ";

    int action = 0;
    std::cin >> action;
    if (action == 1) {
        target->setPriorityStatus(PriorityStatus::APPROVED);
        FileManager::saveAccounts(accMgr, accountFile);
        FileManager::saveAccounts(accMgr, accountAltFile);
        std::cout << "[OK] Đã DUYỆT đối tượng ưu tiên cho tài khoản [" << target->getUsername() << "] (Áp dụng giảm giá 50%).\n";
    } else if (action == 2) {
        target->setPriorityStatus(PriorityStatus::REJECTED);
        FileManager::saveAccounts(accMgr, accountFile);
        FileManager::saveAccounts(accMgr, accountAltFile);
        std::cout << "[OK] Đã TỪ CHỐI hồ sơ đối tượng ưu tiên của tài khoản [" << target->getUsername() << "].\n";
    } else {
        std::cout << "Đã hủy thao tác.\n";
    }
}

void ConsoleUI::handlePassengerMenu() {
    int userChoice = -1;
    do {
        std::cout << "\n================ MENU HÀNH KHÁCH ================\n";
        std::cout << "1. Xem danh sách tất cả các tuyến xe\n";
        std::cout << "2. Đặt vé xe (Nội đô DanaBus / Liên tỉnh)\n";
        std::cout << "3. Quản lý vé đã mua (Xem chi tiết / Hủy vé)\n";
        std::cout << "4. Quét vé lên xe buýt nội thành\n";
        std::cout << "5. Đối tượng ưu tiên (Đăng ký giảm giá / Xem trạng thái)\n";
        std::cout << "0. Quay lại menu chính\n";
        std::cout << "=================================================\n";
        std::cout << "Nhập lựa chọn: ";
        std::cin >> userChoice;

        switch (userChoice) {
            case 1:
                routeMgr.displayAllRoutes();
                break;
            case 2:
                handleBookTicket();
                break;
            case 3:
                handleManageTickets();
                break;
            case 4:
                handleScanCityTicket();
                break;
            case 5:
                handlePassengerPriority();
                break;
            case 0:
                FileManager::saveTickets(ticketMgr, ticketFile);
                FileManager::saveTrips(tripMgr, tripFile);
                break;
            default:
                std::cout << "Lựa chọn không hợp lệ! Vui lòng nhập lại.\n";
        }
    } while (userChoice != 0);
}

void ConsoleUI::handleAdminMenu() {
    int adminChoice = -1;
    do {
        std::cout << "\n---------------- MENU QUẢN TRỊ VIÊN ----------------\n";
        std::cout << "1. Quản lý phương tiện (Xem tất cả, Thêm, Xóa - Liên kết tuyến xe & tài xế)\n";
        std::cout << "2. Quản lý tuyến xe (Xem nội đô/liên tỉnh, Thêm, Hủy - Liên kết phương tiện)\n";
        std::cout << "3. Xem danh sách tài xế (Liên kết với phương tiện)\n";
        std::cout << "4. Xem danh sách vé đã bán (Tra cứu, Hủy vé)\n";
        std::cout << "5. Báo cáo & Thống kê\n";
        std::cout << "6. Xem danh sách tất cả tài khoản trong hệ thống\n";
        std::cout << "7. Đăng ký tài khoản mới (Admin / Staff / Khách hàng)\n";
        std::cout << "8. Quét vé lên xe buýt nội thành\n";
        std::cout << "9. Xác minh Đối tượng ưu tiên\n";
        std::cout << "0. Đăng xuất tài khoản\n";
        std::cout << "----------------------------------------------------\n";
        std::cout << "Nhập lựa chọn: ";
        std::cin >> adminChoice;

        switch (adminChoice) {
            case 1:
                handleVehicleMenu();
                break;
            case 2:
                handleRouteMenu();
                break;
            case 3:
                handleViewDrivers();
                break;
            case 4:
                handleViewSoldTickets();
                break;
            case 5:
                handleAnalytics();
                break;
            case 6:
                accMgr.displayAllAccounts();
                break;
            case 7:
                handleAdminRegisterAccount();
                break;
            case 8:
                handleScanCityTicket();
                break;
            case 9:
                handleAdminVerifyPriority();
                break;
            case 0:
                break;
            default:
                std::cout << "Lựa chọn không hợp lệ!\n";
        }
    } while (adminChoice != 0);
}

void ConsoleUI::handleStaffMenu() {
    int staffChoice = -1;
    do {
        std::cout << "\n---------------- MENU NHÂN VIÊN ----------------\n";
        std::cout << "1. Xem danh sách các tuyến xe\n";
        std::cout << "2. Xem danh sách phương tiện xe bus\n";
        std::cout << "3. Xem danh sách tài xế\n";
        std::cout << "4. Đặt vé xe (Nội đô DanaBus / Liên tỉnh)\n";
        std::cout << "5. Quản lý vé xe (Xem tất cả vé, Tra cứu theo SĐT, Hủy vé)\n";
        std::cout << "6. Đăng ký tài khoản mới cho Hành khách\n";
        std::cout << "7. Quét vé lên xe buýt nội thành\n";
        std::cout << "0. Đăng xuất tài khoản\n";
        std::cout << "------------------------------------------------\n";
        std::cout << "Nhập lựa chọn: ";
        std::cin >> staffChoice;

        switch (staffChoice) {
            case 1:
                handleDisplayRoutes(0);
                break;
            case 2:
                handleDisplayAllVehicles();
                break;
            case 3:
                handleViewDrivers();
                break;
            case 4:
                handleBookTicket();
                break;
            case 5:
                handleViewSoldTickets();
                break;
            case 6:
                handleStaffRegisterPassenger();
                break;
            case 7:
                handleScanCityTicket();
                break;
            case 0:
                break;
            default:
                std::cout << "Lựa chọn không hợp lệ! Vui lòng nhập lại.\n";
        }
    } while (staffChoice != 0);
}

void ConsoleUI::registerAccountInteractive(UserRole role, const std::string& headerTitle) {
    std::cout << "\n================= " << headerTitle << " =================\n";
    std::string roleName = (role == UserRole::STAFF) ? "Nhân viên (STAFF)" :
                           (role == UserRole::ADMIN) ? "Quản trị viên (ADMIN)" :
                                                       "Hành khách (USER)";
    std::cout << "(*) Vai trò tài khoản: " << roleName << "\n";

    std::string u;
    std::cout << "Nhập tên đăng nhập: ";
    std::cin >> u;
    u = trimString(u);

    if (u.empty() || accMgr.findAccount(u) != nullptr) {
        std::cout << "[X] Tên đăng nhập không hợp lệ hoặc '" << u << "' đã tồn tại!\n";
        return;
    }

    std::cin.ignore(1000, '\n');

    std::string fullName;
    std::cout << "Nhập họ và tên: ";
    std::getline(std::cin, fullName);
    fullName = trimString(fullName);
    while (fullName.empty()) {
        std::cout << "[!] Họ và tên không được để trống. Vui lòng nhập lại: ";
        std::getline(std::cin, fullName);
        fullName = trimString(fullName);
    }

    int gChoice = 0;
    std::cout << "Chọn giới tính (1. Nam | 2. Nữ): ";
    std::cin >> gChoice;
    while (std::cin.fail() || (gChoice != 1 && gChoice != 2)) {
        std::cin.clear();
        std::cin.ignore(1000, '\n');
        std::cout << "[!] Vui lòng chọn 1 (Nam) hoặc 2 (Nữ): ";
        std::cin >> gChoice;
    }
    std::string gender = (gChoice == 1) ? "Nam" : "Nữ";
    std::cin.ignore(1000, '\n');

    std::string dobRaw, dobErr;
    std::cout << "Nhập ngày sinh (đúng định dạng DD/MM/YYYY, VD: 15/05/2000): ";
    std::getline(std::cin, dobRaw);
    dobRaw = trimString(dobRaw);
    while (!Account::validateBirthDate(dobRaw, &dobErr)) {
        std::cout << "[!] " << dobErr << " Nhập lại (DD/MM/YYYY): ";
        std::getline(std::cin, dobRaw);
        dobRaw = trimString(dobRaw);
    }

    std::string phone = promptValidatedPhone("Nhập số điện thoại (10 chữ số, bắt đầu bằng 0): ");
    while (accMgr.isPhoneUsed(phone)) {
        std::cout << "[!] Số điện thoại này đã được đăng ký cho tài khoản khác.\n";
        phone = promptValidatedPhone("Nhập số điện thoại khác (10 chữ số, bắt đầu bằng 0): ");
    }

    std::string p, pConfirm;
    std::cout << "Nhập mật khẩu: ";
    std::getline(std::cin, p);
    while (p.empty()) {
        std::cout << "[!] Mật khẩu không được để trống. Nhập lại mật khẩu: ";
        std::getline(std::cin, p);
    }
    std::cout << "Xác nhận mật khẩu: ";
    std::getline(std::cin, pConfirm);
    while (pConfirm != p) {
        std::cout << "[!] Mật khẩu xác nhận không khớp! Nhập lại mật khẩu xác nhận: ";
        std::getline(std::cin, pConfirm);
    }

    if (accMgr.registerAccount(u, p, role, fullName, gender, dobRaw, phone)) {
        FileManager::saveAccounts(accMgr, accountFile);
        FileManager::saveAccounts(accMgr, accountAltFile);
        std::cout << "\n>>> ĐĂNG KÝ TÀI KHOẢN THÀNH CÔNG! <<<\n";
        std::cout << "Tài khoản: " << u << " | Họ tên: " << fullName
                  << " | Giới tính: " << gender << " | Ngày sinh: " << dobRaw
                  << " | SĐT: " << phone << " | Quyền: " << roleName << "\n";
    } else {
        std::cout << "[X] Đăng ký thất bại!\n";
    }
}

void ConsoleUI::handleAdminRegisterAccount() {
    std::cout << "\n================= QUẢN TRỊ VIÊN ĐĂNG KÝ TÀI KHOẢN MỚI =================\n";
    std::cout << "Chọn vai trò tài khoản muốn tạo:\n";
    std::cout << "1. Nhân viên bán vé (STAFF)\n";
    std::cout << "2. Hành khách (USER)\n";
    std::cout << "3. Quản trị viên (ADMIN)\n";
    std::cout << "Chọn (1-3): ";
    int rChoice = 2;
    std::cin >> rChoice;

    UserRole role = UserRole::USER;
    if (rChoice == 1) role = UserRole::STAFF;
    else if (rChoice == 3) role = UserRole::ADMIN;

    registerAccountInteractive(role, "QUẢN TRỊ VIÊN TẠO TÀI KHOẢN MỚI");
}

void ConsoleUI::handleStaffRegisterPassenger() {
    registerAccountInteractive(UserRole::USER, "NHÂN VIÊN ĐĂNG KÝ TÀI KHOẢN CHO HÀNH KHÁCH");
}

bool ConsoleUI::handleLogin() {
    std::cout << "\n=================== ĐĂNG NHẬP HỆ THỐNG ===================\n";
    std::cout << "Tên đăng nhập: ";
    std::string u, p;
    std::cin >> u;
    std::cout << "Mật khẩu: ";
    std::cin >> p;

    Account* acc = accMgr.authenticate(u, p);
    if (acc != nullptr) {
        currentAccount = acc;
        std::cout << "\n[OK] Đăng nhập thành công!\n";
        std::cout << "Xin chào: " << acc->getFullName()
                  << " | Chức danh: " << acc->getRoleVietnamese() << "\n";
        return true;
    } else {
        std::cout << "\n[X] Sai tên đăng nhập hoặc mật khẩu! Vui lòng thử lại.\n";
        return false;
    }
}

void ConsoleUI::handleRegister() {
    registerAccountInteractive(UserRole::USER, "ĐĂNG KÝ TÀI KHOẢN MỚI (HÀNH KHÁCH)");
}

void ConsoleUI::run() {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
#endif

    FileManager::loadRoutes(routeMgr, routeFile);
    FileManager::loadBuses(busMgr, busFile);
    FileManager::loadTrips(tripMgr, tripFile);
    FileManager::loadTickets(ticketMgr, ticketFile);
    FileManager::loadAccounts(accMgr, accountFile);
    if (accMgr.getAccountList().isEmpty()) {
        FileManager::loadAccounts(accMgr, accountAltFile);
    }

    initSampleData();

    int authChoice = -1;
    do {
        std::cout << "\n======================================================\n";
        std::cout << "   HỆ THỐNG QUẢN LÝ BÁN VÉ XE BUS ĐÀ NẴNG (PBL2)      \n";
        std::cout << "======================================================\n";
        std::cout << "1. Đăng nhập hệ thống                                 \n";
        std::cout << "2. Đăng ký tài khoản khách hàng mới                   \n";
        std::cout << "0. Lưu dữ liệu và Thoát chương trình                  \n";
        std::cout << "------------------------------------------------------\n";
        std::cout << "Nhập lựa chọn: ";
        std::cin >> authChoice;

        if (authChoice == 1) {
            if (handleLogin()) {
                if (currentAccount->getRole() == UserRole::ADMIN) {
                    handleAdminMenu();
                    currentAccount = nullptr;
                } else if (currentAccount->getRole() == UserRole::STAFF) {
                    handleStaffMenu();
                    currentAccount = nullptr;
                } else {

                    handlePassengerMenu();
                    currentAccount = nullptr;
                }
            }
        } else if (authChoice == 2) {
            handleRegister();
        }

    } while (authChoice != 0);

    FileManager::saveRoutes(routeMgr, routeFile);
    FileManager::saveBuses(busMgr, busFile);
    FileManager::saveTrips(tripMgr, tripFile);
    FileManager::saveTickets(ticketMgr, ticketFile);
    FileManager::saveAccounts(accMgr, accountFile);
    FileManager::saveAccounts(accMgr, accountAltFile);

    std::cout << "\n[!] Đã lưu toàn bộ dữ liệu ra thư mục data/. Tạm biệt!\n";
}
