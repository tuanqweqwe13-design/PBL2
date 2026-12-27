#ifndef PRICING_CONSTANTS_H
#define PRICING_CONSTANTS_H

/// Tập trung toàn bộ hằng số giá vé, phụ phí và quy tắc nghiệp vụ dùng chung
/// cho tầng Core lẫn giao diện đồ họa Qt6 (tránh rải "magic numbers" khắp nơi).
namespace BusPricing {
    // Giá vé xe bus nội đô DanaBus (VNĐ)
    constexpr double CITY_SINGLE_PRICE         = 6000.0;
    constexpr double CITY_MONTHLY_SINGLE_PRICE = 130000.0;
    constexpr double CITY_MONTHLY_INTER_PRICE  = 200000.0;
    constexpr int    CITY_MONTHLY_VALID_DAYS   = 30;

    // Giá mặc định & phụ phí xe khách liên tỉnh (VNĐ)
    constexpr double INTERCITY_DEFAULT_PRICE   = 70000.0;
    constexpr double INTERCITY_LUGGAGE_FEE     = 20000.0;

    // Tỷ lệ giảm giá cho Đối tượng ưu tiên đã duyệt (50%)
    constexpr double PRIORITY_DISCOUNT_RATE    = 0.5;

    // Mốc bắt đầu sinh mã vé tự động trên Qt GUI
    constexpr int    CITY_TICKET_ID_BASE       = 500;   // TC_501, TC_502...
    constexpr int    INTERCITY_TICKET_ID_BASE  = 700;   // TI_701, TI_702...
}

#endif
