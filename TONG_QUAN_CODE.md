# Tổng quan mã nguồn hệ thống quản lý bán vé xe buýt (PBL2 - DanaBus)

## 1. Giới thiệu chung
Dự án xây dựng hệ thống quản lý bán vé xe buýt gồm **2 mảng vận hành**:
- **Xe buýt nội đô (DanaBus)**: vé lượt (`SINGLE_PASS`), vé tháng đơn tuyến (`MONTHLY_SINGLE_ROUTE`), vé tháng liên tuyến (`MONTHLY_INTER_ROUTE`), kèm danh sách trạm dừng chiều đi/chiều về và tính năng quét vé lên xe.
- **Xe khách liên tỉnh**: quản lý chuyến xe (`Trip`), sơ đồ chọn ghế, đón/trả tùy chọn và phụ phí hành lý.

Hệ thống hỗ trợ song song **2 giao diện** dùng chung tầng lõi (`src/` + `include/`):
- **Qt 6 Desktop GUI** (`ui/qt/`, C++17, CMake + Ninja).
- **Console CLI** (`ui/console/`, C++11, `g++`).

---

## 2. Cấu trúc thư mục

```text
.
├── build.bat                 # Biên dịch bản Console -> app.exe
├── build_gui.bat             # Biên dịch bản Qt6 GUI -> ui/qt/build/BusTicketGUI.exe
├── run_gui.bat               # Chạy giao diện Qt GUI
├── data/                     # Dữ liệu văn bản phân tách bằng dấu '|'
│   ├── accounts.txt          # Tài khoản, vai trò, SĐT, hồ sơ ưu tiên & ngày hết hạn
│   ├── buses.txt             # Danh sách xe nội đô & liên tỉnh
│   ├── routes.txt            # Tuyến đường, cự ly, giá sàn, giờ chạy, trạm dừng
│   ├── trips.txt             # Chuyến xe liên tỉnh & trạng thái ghế
│   ├── tickets.txt           # Vé nội đô & liên tỉnh đã xuất
│   └── priority_docs/        # Ảnh 2 mặt thẻ xác minh đối tượng ưu tiên
├── include/
│   ├── core/
│   │   └── LinkedList.h      # Cấu trúc danh sách liên kết tự cài đặt
│   ├── models/
│   │   ├── person/           # Person, Passenger, Staff, Account
│   │   ├── bus/              # Bus, CityBus, IntercityBus
│   │   ├── route/            # Route, Trip
│   │   └── ticket/           # Ticket, CityBusTicket, IntercityBusTicket
│   └── managers/             # AccountManager, BusManager, RouteManager, TripManager, TicketManager, FileManager
├── src/
│   ├── main.cpp              # Điểm vào bản Console
│   ├── models/               # Cài đặt các lớp Model
│   └── managers/             # Cài đặt các lớp Manager & File I/O
└── ui/
    ├── console/              # ConsoleUI.h, ConsoleUI.cpp
    └── qt/                   # main.cpp, MainWindow.h, MainWindow.cpp, CMakeLists.txt, resources.qrc, assets/
```

---

## 3. Kiến trúc phân tầng & các lớp chính

### 3.1. Cấu trúc dữ liệu lõi (`include/core/`)
- **`LinkedList<T>`** (`LinkedList.h`): Danh sách liên kết tự xây dựng dùng làm container chính cho các lớp Manager (`Account`, `Bus*`, `Route`, `Trip`, `Ticket*`).

### 3.2. Tầng Model (`include/models/` & `src/models/`)
- **Con người & Tài khoản (`person/`)**:
  - `Person`: Lớp cơ sở thông tin cá nhân.
  - `Passenger`: Chứa `PassengerCategory` (`NORMAL`, `STUDENT`, `ELDERLY`) và hàm `getDiscountRate()` (giảm 50% cho học sinh/sinh viên và người cao tuổi).
  - `Staff`: Thông tin nhân viên.
  - `Account`: Lưu `username`, `password`, `UserRole` (`ADMIN`, `STAFF`, `USER`), `fullName`, `gender`, `birthDate`, `phone`, hồ sơ ưu tiên (`priorityCategory`, `priorityStatus` gồm `NONE/PENDING/APPROVED/REJECTED`, `frontImagePath`, `backImagePath`, `priorityExpiryDate`).
    - Kiểm tra SĐT Việt Nam (`Account::validatePhone`: đúng 10 chữ số, bắt đầu bằng `03`, `05`, `07`, `08` hoặc `09`) và ngày sinh `DD/MM/YYYY` (`Account::validateBirthDate`).
    - `isPriorityExpired()` & `isPriorityApproved()`: tự động hết hiệu lực giảm giá nếu quá `priorityExpiryDate`.
- **Phương tiện (`bus/`)**:
  - `Bus` (lớp trừu tượng, `BusType::CITY` / `BusType::INTERCITY`, biển số, tài xế, sức chứa).
  - `CityBus`: Gắn với `routeId` tuyến nội đô.
  - `IntercityBus`: Xe khách liên tỉnh.
- **Tuyến & Chuyến (`route/`)**:
  - `Route`: Lưu mã tuyến, tên tuyến, điểm đi/đến, cự ly (km), giá sàn, giờ khởi hành/kết thúc, danh sách trạm chiều đi (`outboundStops`) và chiều về (`returnStops`).
  - `Trip`: Chuyến xe liên tỉnh gắn với `routeId`, `busPlate`, ngày/giờ khởi hành và sơ đồ ghế (`bookSeat`, `cancelSeat`, `isSeatBooked`).
- **Vé (`ticket/`)**:
  - `Ticket` (lớp trừu tượng): `ticketId`, `passengerName`, `passengerPhone`, `bookingDate`, `basePrice`, `TicketStatus` (`PAID`, `CANCELLED`), `calculateFinalPrice()`.
  - `CityBusTicket`: Hỗ trợ `CityTicketType` (`SINGLE_PASS`, `MONTHLY_SINGLE_ROUTE`, `MONTHLY_INTER_ROUTE`), `expiryDate`, `scanCount`, `isSingleRideUsed()`, `isExpired()`.
  - `IntercityBusTicket`: Lưu `tripId`, `seatNumber`, điểm đón/trả và phụ phí hành lý.

### 3.3. Tầng Quản lý (`include/managers/` & `src/managers/`)
- `AccountManager`: Đăng nhập, đăng ký, kiểm tra trùng username & trùng SĐT (`isPhoneUsed`), tìm/xóa tài khoản.
- `BusManager`, `RouteManager`, `TripManager`: Thêm/tìm/xóa xe, tuyến và chuyến xe.
- `TicketManager`:
  - `scanCityTicket()`: Kiểm tra vé hợp lệ, đúng tuyến, chưa hết hạn và chưa vượt lượt (vé lượt chỉ 1/1 lượt; vé tháng không giới hạn lượt trong hạn).
  - `cancelTicket()`: Chặn hủy vé đã hủy, vé lượt nội đô đã quét lên xe, vé nội đô đã hết hạn, hoặc vé liên tỉnh của chuyến đã qua ngày khởi hành; tự động mở lại ghế trên `Trip` nếu là vé liên tỉnh.
  - `getTopCustomerStats()`, `getTopRouteStats()`, `calculateTotalRevenue()`: Thống kê doanh thu và bảng xếp hạng từ các vé `PAID`.
- `FileManager`: Đọc/ghi toàn bộ dữ liệu từ thư mục `data/` theo định dạng văn bản phân tách `|`.

### 3.4. Tầng Giao diện (`ui/qt/` & `ui/console/`)
- **Qt 6 GUI (`MainWindow.h` / `MainWindow.cpp`)**:
  - **Màn hình Đăng nhập / Đăng ký / Quên mật khẩu**:
    - Đăng ký tài khoản kiểm tra SĐT không trùng, đầu số hợp lệ, và cho phép hành khách đăng ký kèm hồ sơ **đối tượng ưu tiên** (tải 2 mặt thẻ) ngay lúc tạo tài khoản.
    - Quên mật khẩu yêu cầu khớp đủ `username`, `Họ tên`, `SĐT` và `Ngày sinh`.
  - **5 tab chức năng chính** (phân quyền theo `ADMIN`, `STAFF`, `USER`) với header đám mây tự thu gọn khi cuộn:
    1. **Xe buýt nội đô**: Tìm tuyến, xem trạm đi/về, đặt vé lượt/tháng. Giảm giá 50% đối tượng ưu tiên chỉ áp dụng tại đây và chỉ khi SĐT đặt vé khớp SĐT tài khoản đã duyệt còn hạn.
    2. **Xe buýt liên tỉnh**: Chọn chuyến, chọn nhiều ghế trên sơ đồ xe, chọn điểm đón/trả và hành lý (không áp dụng giảm giá ưu tiên).
    3. **Tra cứu / quét vé**:
       - `USER` chỉ xem được vé khớp SĐT của chính mình và chỉ được hủy vé của chính mình; không được tự quét vé.
       - `ADMIN` / `STAFF` tìm kiếm theo chuỗi con SĐT, quét vé nội đô, hủy vé.
       - Bảng hỗ trợ sắp xếp khi bấm vào tiêu đề từng cột (`SortableTableItem`).
    4. **Quản trị** (`ADMIN` xem/sửa/xóa, `STAFF` chỉ xem): Quản lý Tuyến xe, Xe bus, Tài xế, Tài khoản và tab **Xác minh ưu tiên** (xem ảnh 2 mặt thẻ, chọn **Ngày hết hạn** khi duyệt hoặc từ chối). Chặn xóa tuyến/xe đang có chuyến hoặc vé hoạt động.
    5. **Thống kê**: Tổng doanh thu, tỷ trọng nội đô/liên tỉnh, Top 10 khách hàng, Top 10 tuyến, Top 10 xe và tỷ lệ lấp đầy ghế.
- **Console UI (`ConsoleUI.h` / `ConsoleUI.cpp`)**: Giao diện dòng lệnh đầy đủ các nghiệp vụ đăng nhập, đăng ký, đặt/hủy/quét vé, quản trị và thống kê.

---

## 4. Hướng dẫn biên dịch & chạy
- **Bản Qt GUI**:
  1. Đóng `BusTicketGUI.exe` nếu đang chạy.
  2. Chạy `build_gui.bat` (dùng CMake + Ninja + Qt `6.12.0` MinGW, cấu hình C++17).
  3. Chạy `run_gui.bat` để mở ứng dụng.
- **Bản Console**:
  1. Chạy `build.bat` (dùng `g++ -std=c++11 -Iinclude -Iui/console ... -o app.exe`).
  2. Chạy `app.exe`.
