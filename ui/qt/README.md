# HƯỚNG DẪN MỞ VÀ BIÊN DỊCH GIAO DIỆN QT (GUI)

Thư mục `ui/qt/` chứa toàn bộ mã nguồn giao diện đồ họa Qt Widgets kết nối trực tiếp với tầng Core (`include/` và `src/`).

---

### 1. Hệ thống Tài khoản & Phân quyền đăng nhập (`accounts.txt` & `account.txt`)
Dữ liệu tài khoản được lưu trữ đồng bộ tại:
- `data/accounts.txt`
- `data/account.txt`

Định dạng lưu trữ:
```text
username|password|role|fullName
```

Các tài khoản mặc định sẵn sàng để đăng nhập thử nghiệm:
| Tài khoản | Mật khẩu | Chức danh (Role) | Quyền hạn truy cập |
| :--- | :--- | :--- | :--- |
| **`admin`** | `admin123` | **ADMIN** (Quản trị viên) | Toàn quyền truy cập tất cả 5 Tabs (Bao gồm Quản trị và Thống kê) |
| **`nv_mai`** | `mai123` | **STAFF** (Nhân viên) | Đặt vé, tra cứu/hủy vé, xem danh sách tuyến và xe |
| **`khach_bao`** | `bao123` | **USER** (Hành khách) | Đặt vé DanaBus, đặt vé xe liên tỉnh chọn ghế, tra cứu/hủy vé |

---

### 2. Cách khởi chạy giao diện GUI nhanh nhất:
1. **Cách 1-Click (Không cần mở Qt Creator):**
   - Chạy file `run_gui.bat` ở thư mục gốc để mở ngay giao diện đồ họa.
   - Để biên dịch lại sau khi chỉnh sửa code, chạy `build_gui.bat`.

2. **Cách mở bằng Qt Creator:**
   - Mở **Qt Creator**.
   - Bấm **File $\to$ Open File or Project...** (`Ctrl + O`).
   - Mở file: `ui/qt/CMakeLists.txt` (hoặc `ui/qt/BusTicketGUI.pro`).
   - Chọn bộ kit **Desktop Qt 6.12.0 MinGW 64-bit** $\to$ Bấm **Configure Project**.
   - Nhấn **`Ctrl + R`** (hoặc nút **Run** xanh lá) để khởi chạy!

---

### 3. Các Tab tính năng trên Giao diện:
1. **Xe Bus Nội Đô (DanaBus):** Xem danh sách các tuyến trợ giá Đà Nẵng, mua vé lượt đồng giá (6k - 1 lượt trong ngày), vé tháng đơn tuyến (130k - 1 tuyến / 30 ngày), vé tháng liên tuyến (200k - toàn tuyến nội thành / 30 ngày).
2. **Xe Bus Liên Tỉnh:** Chọn chuyến xe từ Dropdown, hiển thị sơ đồ 32 ghế ngồi (Ghế đỏ: đã đặt, Ghế xanh: còn trống, Ghế cam: đang chọn). Đặt vé chọn vị trí ghế cụ thể.
3. **Tra Cứu & Hủy Vé:** Tra cứu danh sách vé theo số điện thoại, hủy vé và tự động mở khóa lại ghế trên chuyến xe.
4. **Quản Trị - Tuyến, Xe & Tài Xế (ADMIN/STAFF):** Xem/Thêm/Xóa tuyến xe, Xem/Thêm/Xóa xe bus, Xem bảng danh sách toàn bộ tài xế.
5. **Quản Trị - Thống Kê & Báo Cáo (ADMIN):** Hiển thị tổng doanh thu, Khách hàng chi nhiều tiền nhất, Chuyến xe đặt nhiều/ít nhất, Bảng tỷ lệ lấp đầy ghế các chuyến xe.
