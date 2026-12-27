#ifndef UI_WIDGETS_H
#define UI_WIDGETS_H

// ==============================================================================
// PHẦN 1 — STYLE, ICON, LOGIN BACKGROUND & DELEGATE BẢNG (UiStyleHelpers)
// ==============================================================================

#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QGridLayout>
#include <QFormLayout>
#include <QGroupBox>
#include <QHeaderView>
#include <QTableWidget>
#include <QStackedWidget>
#include <QScrollArea>
#include <QScrollBar>
#include <QFrame>
#include <QLabel>
#include <QLineEdit>
#include <QComboBox>
#include <QPushButton>
#include <QCheckBox>
#include <QRadioButton>
#include <QButtonGroup>
#include <QDate>
#include <QDateEdit>
#include <QDateTime>
#include <QTime>
#include <QFile>
#include <QFileDialog>
#include <QDir>
#include <QFileInfo>
#include <QPixmap>
#include <QDialog>
#include <QPainter>
#include <QPainterPath>
#include <QAction>
#include <QIcon>
#include <QPaintEvent>
#include <QMouseEvent>
#include <QWheelEvent>
#include <QShowEvent>
#include <QAbstractItemView>
#include <QEvent>
#include <QIntValidator>
#include <QDoubleValidator>
#include <QLocale>
#include <QStyle>
#include <QScreen>
#include <QPair>
#include <QGraphicsDropShadowEffect>
#include <QGraphicsOpacityEffect>
#include <QPropertyAnimation>
#include <QEasingCurve>
#include <QVariantAnimation>
#include <QRegularExpression>
#include <QRegularExpressionValidator>
#include <QFontDatabase>
#include <QStyledItemDelegate>
#include <QShortcut>
#include <QKeySequence>
#include <QSet>
#include <QPointer>
#include <QSignalBlocker>
#include <algorithm>
#include <functional>

/// Nền ảnh HiDPI có bộ nhớ đệm cho màn hình đăng nhập.
class LoginBackgroundWidget : public QWidget {
public:
    explicit LoginBackgroundWidget(QWidget *parent = nullptr) : QWidget(parent) {
        bgPixmap.load(":/assets/login_bg.png");
        if (bgPixmap.isNull()) bgPixmap.load("ui/qt/assets/login_bg.png");
        if (bgPixmap.isNull()) bgPixmap.load("assets/login_bg.png");
        if (bgPixmap.isNull()) bgPixmap.load("../../ui/qt/assets/login_bg.png");
        setAttribute(Qt::WA_StyledBackground, true);
    }

protected:
    void paintEvent(QPaintEvent *event) override {
        Q_UNUSED(event);
        QPainter p(this);
        p.setRenderHint(QPainter::SmoothPixmapTransform, true);
        if (!bgPixmap.isNull()) {
            const qreal dpr = devicePixelRatioF();
            const QSize physicalTarget(qRound(width() * dpr), qRound(height() * dpr));
            if (cachedScaledBg.isNull() || cachedPhysicalSize != physicalTarget) {
                cachedPhysicalSize = physicalTarget;
                cachedScaledBg = bgPixmap.scaled(physicalTarget, Qt::KeepAspectRatioByExpanding, Qt::SmoothTransformation);
                cachedScaledBg.setDevicePixelRatio(dpr);
            }
            const QSize logicalScaled(qRound(cachedScaledBg.width() / dpr), qRound(cachedScaledBg.height() / dpr));
            const int x = (width() - logicalScaled.width()) / 2;
            const int y = (height() - logicalScaled.height()) * 65 / 100;
            p.drawPixmap(x, y, cachedScaledBg);
        } else {
            QLinearGradient grad(0, 0, 0, height());
            grad.setColorAt(0.0, QColor("#7dd3fc"));
            grad.setColorAt(1.0, QColor("#e0f2fe"));
            p.fillRect(rect(), grad);
        }
    }

private:
    QPixmap bgPixmap;
    QPixmap cachedScaledBg;
    QSize cachedPhysicalSize;
};

/// Bộ vẽ vector logo xe bus DanaBus & 7 icon nét mảnh 2x DPR.
void drawFrontBusVector(QPainter &p, const QRectF &box, const QColor &busColor);
QPixmap createLoginBusBadgePixmap(int size = 72);
QPixmap createSmallBusIconPixmap(int size = 18);
QPixmap createDanaBusHeaderLogoPixmap(int size = 38);

QIcon createUserOutlineIcon(const QColor &color = QColor("#64748b"));
QIcon createLockOutlineIcon(const QColor &color = QColor("#64748b"));
QIcon createEyeOutlineIcon(bool visible, const QColor &color = QColor("#64748b"));
QIcon createSearchOutlineIcon(const QColor &color = QColor("#94a3b8"));
QIcon createEditOutlineIcon(const QColor &color = QColor("#64748b"));
QIcon createTrashOutlineIcon(const QColor &color = QColor("#64748b"));
QIcon createSwapOutlineIcon(const QColor &color = QColor("#1d6fe0"));

/// Nút icon 28x28 tự đổi icon & nền khi rê chuột.
class HoverIconButton : public QPushButton {
public:
    HoverIconButton(const QIcon &restIcon, const QIcon &hoverIcon,
                    const QString &hoverBg, QWidget *parent = nullptr)
        : QPushButton(parent), normalIcon(restIcon), activeIcon(hoverIcon) {
        setIcon(normalIcon);
        setIconSize(QSize(16, 16));
        setFixedSize(28, 28);
        setCursor(Qt::PointingHandCursor);
        setStyleSheet(QString(
            "QPushButton { background: transparent; border: none; border-radius: 5px; }"
            "QPushButton:hover { background-color: %1; }"
        ).arg(hoverBg));
    }
protected:
    void enterEvent(QEnterEvent *e) override {
        setIcon(activeIcon);
        QPushButton::enterEvent(e);
    }
    void leaveEvent(QEvent *e) override {
        setIcon(normalIcon);
        QPushButton::leaveEvent(e);
    }
private:
    QIcon normalIcon;
    QIcon activeIcon;
};

/// Định dạng tiền tệ, khoảng cách và helper tạo cell widget trên bảng.
QString formatCurrencyVND(double amount);
QString formatCurrencyVN(double amount);
QString formatDistanceVN(double km);
void applyMonoCodeStyle(QTableWidgetItem *item);
QWidget* createRoutePlateWidget(const QString& routeId, bool isCity = true);
QWidget* createDotStatusWidget(const QString& text, const QString& dotColor, const QString& textColor = "#334155");
QWidget* createRowEditDeleteWidget(const QString& editTip, const QString& delTip, QPushButton*& outEdit, QPushButton*& outDel);

/// 3 Delegate vẽ bảng tùy chỉnh: chọn hàng mượt, huy chương Top 1-3, thanh tiến độ.
class CleanSelectionDelegate : public QStyledItemDelegate {
public:
    explicit CleanSelectionDelegate(QObject *parent = nullptr) : QStyledItemDelegate(parent) {}

    void paint(QPainter *painter, const QStyleOptionViewItem &option, const QModelIndex &index) const override {
        QStyleOptionViewItem opt(option);
        initStyleOption(&opt, index);
        opt.state &= ~QStyle::State_HasFocus;

        painter->save();
        if (opt.state & QStyle::State_Selected) {
            painter->fillRect(opt.rect, QColor("#c9e0fb"));
            if (index.column() == 0) {
                painter->fillRect(QRect(opt.rect.left(), opt.rect.top(), 5, opt.rect.height()), QColor("#3b8bf0"));
            }
        } else if (opt.state & QStyle::State_MouseOver) {
            painter->fillRect(opt.rect, QColor("#e6f1fd"));
        }
        painter->restore();

        // Keep selected text legible without letting Qt repaint default focus/selection boxes
        opt.state &= ~QStyle::State_Selected;
        opt.state &= ~QStyle::State_MouseOver;
        QStyledItemDelegate::paint(painter, opt, index);
    }
};

class RankMedalDelegate : public CleanSelectionDelegate {
public:
    explicit RankMedalDelegate(QObject *parent = nullptr) : CleanSelectionDelegate(parent) {}

    void paint(QPainter *painter, const QStyleOptionViewItem &option, const QModelIndex &index) const override {
        CleanSelectionDelegate::paint(painter, option, index);
        int rank = index.data(Qt::UserRole).toInt();
        if (rank <= 0) return;

        painter->save();
        painter->setRenderHint(QPainter::Antialiasing, true);
        QRectF cell = option.rect;
        if (rank <= 3) {
            qreal d = 26.0;
            QRectF circle(cell.center().x() - d / 2.0, cell.center().y() - d / 2.0, d, d);
            painter->setPen(Qt::NoPen);
            painter->setBrush(QColor("#f5b83d"));
            painter->drawEllipse(circle);

            QFont f = option.font;
            f.setWeight(QFont::Bold);
            f.setPointSize(10);
            painter->setFont(f);
            painter->setPen(QColor("#3b2a00"));
            painter->drawText(circle, Qt::AlignCenter, QString::number(rank));
        } else {
            QFont f = option.font;
            f.setWeight(QFont::DemiBold);
            f.setPointSize(10);
            painter->setFont(f);
            painter->setPen(QColor("#5a738c"));
            painter->drawText(cell, Qt::AlignCenter, QString::number(rank));
        }
        painter->restore();
    }
};

class MetricBarDelegate : public CleanSelectionDelegate {
public:
    explicit MetricBarDelegate(QObject *parent = nullptr) : CleanSelectionDelegate(parent) {}

    void paint(QPainter *painter, const QStyleOptionViewItem &option, const QModelIndex &index) const override {
        CleanSelectionDelegate::paint(painter, option, index);
        QVariant ratioVar = index.data(Qt::UserRole);
        if (!ratioVar.isValid()) return;

        double ratio = qBound(0.0, ratioVar.toDouble(), 1.0);
        QString labelTxt = index.data(Qt::UserRole + 1).toString();
        bool hasLabel = !labelTxt.isEmpty();

        painter->save();
        painter->setRenderHint(QPainter::Antialiasing, true);

        QRectF r = option.rect.adjusted(12, 0, hasLabel ? -64 : -14, 0);
        QRectF track(r.left(), r.center().y() - 4.0, qMax(40.0, r.width()), 8.0);
        painter->setPen(Qt::NoPen);
        painter->setBrush(QColor("#c9e0fb"));
        painter->drawRoundedRect(track, 4.0, 4.0);

        if (ratio > 0.0) {
            double fillW = qMax(8.0, track.width() * ratio);
            QRectF fillRect(track.left(), track.top(), qMin(track.width(), fillW), track.height());
            QLinearGradient grad(fillRect.topLeft(), fillRect.topRight());
            grad.setColorAt(0.0, QColor("#3b8bf0"));
            grad.setColorAt(1.0, QColor("#1d6fe0"));
            painter->setBrush(grad);
            painter->drawRoundedRect(fillRect, 4.0, 4.0);
        }

        if (hasLabel) {
            QRectF lblRect(option.rect.right() - 58, option.rect.top(), 46, option.rect.height());
            QFont f = option.font;
            f.setWeight(QFont::DemiBold);
            f.setPointSize(9);
            painter->setFont(f);
            painter->setPen(QColor("#0c2340"));
            painter->drawText(lblRect, Qt::AlignRight | Qt::AlignVCenter, labelTxt);
        }
        painter->restore();
    }
};

/// Hiệu ứng bóng đổ, căn lề header, sắp xếp số/ngày và QSS bảng hiện đại.
void applyCardElevation(QWidget *card, int blur = 22, int yOffset = 5, int alpha = 15);
void applyHeaderAlignments(QTableWidget *tbl, const QVector<Qt::Alignment> &aligns);

class SortableTableItem : public QTableWidgetItem {
public:
    using QTableWidgetItem::QTableWidgetItem;
    bool operator<(const QTableWidgetItem &other) const override {
        QVariant v1 = data(Qt::UserRole);
        QVariant v2 = other.data(Qt::UserRole);
        if (v1.isValid() && v2.isValid()) {
            if (v1.typeId() == QMetaType::Double || v2.typeId() == QMetaType::Double) {
                return v1.toDouble() < v2.toDouble();
            }
            if (v1.typeId() == QMetaType::Int || v1.typeId() == QMetaType::LongLong ||
                v2.typeId() == QMetaType::Int || v2.typeId() == QMetaType::LongLong) {
                return v1.toLongLong() < v2.toLongLong();
            }
            if (v1.typeId() == QMetaType::QDate && v2.typeId() == QMetaType::QDate) {
                return v1.toDate() < v2.toDate();
            }
            return v1.toString().localeAwareCompare(v2.toString()) < 0;
        }
        return text().localeAwareCompare(other.text()) < 0;
    }
};

void applyCleanTableStyle(QTableWidget *tbl, int rowHeight = 46);

/// Style & helper cho form, combobox, ô nhập ngày sinh/SĐT/mật khẩu và hiệu ứng mờ dần.
QString modernDialogInputStyle();
QString modernDialogComboStyle();
QString modernMainComboStyle(int height = 36);
void configureModernCombo(QComboBox *cb, int height = 36, int minChars = 14);
QString modernDialogPrimaryBtnStyle(const QString &c1 = "#4b91ea", const QString &c2 = "#5ea3f8",
                                    const QString &hover = "#3b82f6", const QString &pressed = "#2563eb");
QString modernDialogSecondaryBtnStyle();
QLabel* createRequiredFieldLabel(const QString& text, QWidget* parent, bool required = true);
QString modernGenderRadioStyle();
void attachDobAutoFormat(QLineEdit *edit);
void attachPhoneInputFilter(QLineEdit *edit);
QLineEdit* createPasswordInput(QWidget *parent, const QString& placeholder, int height = 40,
                               const QString& styleSheet = QString());
QHBoxLayout* createGenderRadioRow(QWidget *parent, const QString& initialGender,
                                  QRadioButton*& outMale, QRadioButton*& outFemale);
void applyFadeInAnimation(QWidget *target, int durationMs, qreal startOpacity);

// ==============================================================================
// PHẦN 2 — HIỆU ỨNG CẢNH QUAN, HEADER & CUỐNG VÉ (ScenicWidgets)
// ==============================================================================

/// Vết cắt bán nguyệt xé cuống vé.
class TicketPerforationWidget : public QWidget {
public:
    explicit TicketPerforationWidget(QWidget *parent = nullptr) : QWidget(parent) {
        setFixedHeight(22);
    }

protected:
    void paintEvent(QPaintEvent *) override {
        QPainter p(this);
        p.setRenderHint(QPainter::Antialiasing, true);

        const qreal cy = height() / 2.0;
        const qreal r = 9.5;

        // Dashed tear line across the ticket
        QPen dashPen(QColor("#bcd3e8"), 1.6, Qt::DashLine, Qt::RoundCap);
        p.setPen(dashPen);
        p.drawLine(QPointF(r + 6.0, cy), QPointF(width() - r - 6.0, cy));

        // Left & right semicircular ticket cutouts matching sky canvas background (#d4e7f8)
        p.setPen(QPen(QColor("#bcd3e8"), 1.0));
        p.setBrush(QColor("#d4e7f8"));
        p.drawEllipse(QPointF(0.0, cy), r, r);
        p.drawEllipse(QPointF(static_cast<qreal>(width()), cy), r, r);
    }
};

/// QStackedWidget co giãn chiều cao vừa khít theo trang hiện tại.
class AutoFitStackedWidget : public QStackedWidget {
public:
    explicit AutoFitStackedWidget(QWidget *parent = nullptr) : QStackedWidget(parent) {
        setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Preferred);
        connect(this, &QStackedWidget::currentChanged, [this](int) {
            updateGeometry();
        });
    }

    QSize sizeHint() const override {
        return currentWidget() ? currentWidget()->sizeHint() : QStackedWidget::sizeHint();
    }

    QSize minimumSizeHint() const override {
        return currentWidget() ? currentWidget()->minimumSizeHint() : QStackedWidget::minimumSizeHint();
    }
};

/// Viền mây trắng dưới vùng Hero.
class CloudEdgeWidget : public QWidget {
public:
    explicit CloudEdgeWidget(QWidget *parent = nullptr) : QWidget(parent) {
        setFixedHeight(36);
        setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);
        setAttribute(Qt::WA_TransparentForMouseEvents, true);
    }

protected:
    void paintEvent(QPaintEvent *) override {
        QPainter p(this);
        p.setRenderHint(QPainter::Antialiasing, true);

        struct CloudArc { qreal x; qreal y; qreal r; };
        static const CloudArc arcs[] = {
            {24, 3, 22}, {56, 5, 18}, {86, 2, 26}, {122, 6, 20}, {154, 4, 24},
            {194, 7, 17}, {226, 2, 27}, {268, 4, 23}, {304, 2, 18}, {336, 5, 25},
            {374, 4, 22}, {410, 6, 26}, {450, 4, 22}, {490, 3, 25}, {534, 5, 18},
            {568, 4, 20}, {602, 7, 25}, {642, 3, 27}, {684, 5, 23}, {724, 6, 26},
            {768, 2, 24}
        };
        const qreal period = 792.0;

        auto drawClouds = [&](const QColor& col, qreal dy) {
            p.setPen(Qt::NoPen);
            p.setBrush(col);
            p.drawRect(QRectF(0.0, 0.0, static_cast<qreal>(width()), 8.0 + dy));
            for (qreal offset = -period; offset < width() + period; offset += period) {
                for (const CloudArc& a : arcs) {
                    p.drawEllipse(QPointF(offset + a.x, a.y + dy), a.r, a.r);
                }
            }
        };

        // Subtle soft sky-cloud shadow underneath white cloud edge
        drawClouds(QColor(15, 63, 143, 18), 3.0);
        drawClouds(QColor("#ffffff"), 0.0);
    }
};

/// Khung cảnh skyline Đà Nẵng + xe bus DanaBus vẽ dưới chân trang.
class CitySceneFooterWidget : public QWidget {
public:
    explicit CitySceneFooterWidget(QWidget *parent = nullptr) : QWidget(parent) {
        setFixedHeight(124);
        setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);
        setAttribute(Qt::WA_TransparentForMouseEvents, true);
    }

protected:
    void paintEvent(QPaintEvent *) override {
        QPainter p(this);
        p.setRenderHint(QPainter::Antialiasing, true);

        const qreal w = static_cast<qreal>(width());
        const qreal h = static_cast<qreal>(height());
        const qreal sx = w / 1400.0;
        const qreal sy = h / 170.0;

        p.save();
        p.scale(sx, sy);

        struct Building { qreal x, y, bw, bh; const char* col; };
        static const Building blds[] = {
            {0, 39, 48, 79, "#bcd6ee"}, {52, 62, 72, 56, "#bcd6ee"}, {124, 36, 55, 82, "#c4dcf1"},
            {187, 44, 43, 74, "#bcd6ee"}, {231, 49, 86, 69, "#bcd6ee"}, {322, 37, 52, 81, "#c4dcf1"},
            {382, 18, 76, 100, "#d3e6f6"}, {468, 58, 56, 60, "#c4dcf1"}, {530, 53, 89, 65, "#c4dcf1"},
            {627, 37, 73, 81, "#bcd6ee"}, {700, 47, 43, 71, "#d3e6f6"}, {747, 38, 54, 80, "#d3e6f6"},
            {806, 72, 65, 46, "#c4dcf1"}, {872, 22, 56, 96, "#c4dcf1"}, {933, 21, 55, 97, "#bcd6ee"},
            {997, 21, 42, 97, "#bcd6ee"}, {1044, 72, 83, 46, "#bcd6ee"}, {1128, 57, 66, 61, "#d3e6f6"},
            {1196, 40, 69, 78, "#c4dcf1"}, {1271, 31, 71, 87, "#bcd6ee"}, {1343, 62, 88, 56, "#c4dcf1"}
        };
        p.setPen(Qt::NoPen);
        for (const auto& b : blds) {
            p.setBrush(QColor(b.col));
            p.drawRoundedRect(QRectF(b.x, b.y, b.bw, b.bh), 3.0, 3.0);
        }

        // Green trees along sidewalk
        static const qreal treeX[] = {90, 250, 470, 1010, 1190, 1330};
        for (qreal tx : treeX) {
            p.setBrush(QColor("#8a6a52"));
            p.drawRect(QRectF(tx - 2.0, 96.0, 5.0, 24.0));
            p.setBrush(QColor("#5fb88a"));
            p.drawEllipse(QPointF(tx, 86.0), 24.0, 24.0);
            p.setBrush(QColor("#6cc496"));
            p.drawEllipse(QPointF(tx - 16.0, 96.0), 17.0, 17.0);
            p.setBrush(QColor("#52b080"));
            p.drawEllipse(QPointF(tx + 16.0, 96.0), 17.0, 17.0);
        }

        // Sidewalk + curb + road
        p.setBrush(QColor("#dfe6ee"));
        p.drawRect(QRectF(0, 118, 1400, 14));
        p.setBrush(QColor("#c9d4df"));
        p.drawRect(QRectF(0, 130, 1400, 3));
        p.setBrush(QColor("#55718f"));
        p.drawRect(QRectF(0, 133, 1400, 37));

        QPen lanePen(QColor(255, 255, 255, 217), 3.0, Qt::CustomDashLine);
        lanePen.setDashPattern({28.0, 22.0});
        p.setPen(lanePen);
        p.drawLine(QPointF(0, 153), QPointF(1400, 153));

        // Bus stop sign pole
        p.setPen(Qt::NoPen);
        p.setBrush(QColor("#4a6682"));
        p.drawRect(QRectF(639, 62, 3, 58));
        p.setBrush(QColor("#1d6fe0"));
        p.drawRoundedRect(QRectF(624, 44, 34, 28), 7.0, 7.0);
        p.setBrush(QColor("#ffffff"));
        p.drawRoundedRect(QRectF(632, 51, 18, 11), 3.0, 3.0);
        p.drawEllipse(QPointF(637, 67), 2.0, 2.0);
        p.drawEllipse(QPointF(645, 67), 2.0, 2.0);

        // DanaBus city coach parked near stop
        p.translate(800.0, 0.0);
        p.setPen(QPen(QColor("#bcd3e8"), 1.5));
        p.setBrush(QColor("#ffffff"));
        p.drawRoundedRect(QRectF(0, 84, 290, 62), 14.0, 14.0);

        QPainterPath lowerSkirt;
        lowerSkirt.moveTo(0, 118);
        lowerSkirt.lineTo(290, 118);
        lowerSkirt.lineTo(290, 132);
        lowerSkirt.quadTo(290, 146, 276, 146);
        lowerSkirt.lineTo(14, 146);
        lowerSkirt.quadTo(0, 146, 0, 132);
        lowerSkirt.closeSubpath();
        p.setPen(Qt::NoPen);
        p.setBrush(QColor("#1d6fe0"));
        p.drawPath(lowerSkirt);

        QPainterPath stripe;
        stripe.moveTo(0, 112);
        stripe.cubicTo(60, 100, 120, 124, 290, 108);
        stripe.lineTo(290, 116);
        stripe.cubicTo(130, 132, 60, 108, 0, 120);
        stripe.closeSubpath();
        p.setBrush(QColor("#f5b83d"));
        p.drawPath(stripe);

        p.setBrush(QColor("#cfe6fa"));
        p.drawRoundedRect(QRectF(16, 94, 30, 20), 4, 4);
        p.drawRoundedRect(QRectF(54, 94, 30, 20), 4, 4);
        p.drawRoundedRect(QRectF(92, 94, 30, 20), 4, 4);
        p.drawRoundedRect(QRectF(130, 94, 30, 20), 4, 4);
        p.drawRoundedRect(QRectF(172, 92, 34, 46), 4, 4);
        p.drawRoundedRect(QRectF(214, 94, 24, 20), 4, 4);
        p.drawRoundedRect(QRectF(246, 92, 36, 28), 6, 6);

        p.setPen(QPen(QColor("#8fb4d6"), 2.0));
        p.drawLine(QPointF(189, 94), QPointF(189, 136));

        p.setPen(Qt::NoPen);
        p.setBrush(QColor("#0c2340"));
        p.drawRoundedRect(QRectF(246, 74, 36, 12), 3, 3);
        QFont busTagFont = font();
        busTagFont.setPixelSize(10);
        busTagFont.setWeight(QFont::Bold);
        p.setFont(busTagFont);
        p.setPen(QColor("#ffd25a"));
        p.drawText(QRectF(246, 73, 36, 14), Qt::AlignCenter, "BUS");

        p.setPen(Qt::NoPen);
        p.setBrush(QColor("#ffd25a"));
        p.drawRoundedRect(QRectF(284, 122, 8, 8), 3, 3);

        p.setBrush(QColor("#1b2b3d"));
        p.drawEllipse(QPointF(62, 148), 14, 14);
        p.drawEllipse(QPointF(232, 148), 14, 14);
        p.setBrush(QColor("#cfd8e3"));
        p.drawEllipse(QPointF(62, 148), 5, 5);
        p.drawEllipse(QPointF(232, 148), 5, 5);

        p.restore();
    }
};

/// Hàm chuẩn hóa giờ chạy & tên trạm dừng phục vụ phát hiện trạm trung chuyển.
bool isRouteLiveNow(const QString& depStr, const QString& arrStr);
QString formatStopDisplayName(const QString& raw);
QString normalizeStopBase(const QString& raw);

/// Widget ô mã tuyến (có chấm xanh "Đang chạy"), đường nối lộ trình và timeline trạm dừng.
class RouteCodeCellWidget : public QWidget {
public:
    RouteCodeCellWidget(const QString& code, bool liveNow, QWidget *parent = nullptr)
        : QWidget(parent) {
        QHBoxLayout *lay = new QHBoxLayout(this);
        lay->setContentsMargins(10, 0, 6, 0);
        lay->setSpacing(7);
        lay->setAlignment(Qt::AlignLeft | Qt::AlignVCenter);

        lblCode = new QLabel(code, this);
        lblCode->setMinimumWidth(48);
        lblCode->setAlignment(Qt::AlignCenter);
        QFont f = lblCode->font();
        f.setPointSize(9);
        f.setWeight(QFont::Bold);
        lblCode->setFont(f);
        lay->addWidget(lblCode);

        if (liveNow) {
            QFrame *dot = new QFrame(this);
            dot->setFixedSize(7, 7);
            dot->setToolTip("Đang chạy");
            dot->setStyleSheet("background-color: #34c38f; border-radius: 3px; border: none;");
            lay->addWidget(dot);
        }
        lay->addStretch(1);
        setSelected(false);
    }

    void setSelected(bool selected) {
        if (!lblCode) return;
        lblCode->setStyleSheet(selected
            ? "background-color: #f5b83d; color: #3b2a00; border-radius: 8px; padding: 3px 9px; border: none;"
            : "background-color: #1d6fe0; color: #ffffff; border-radius: 8px; padding: 3px 9px; border: none;");
    }

private:
    QLabel *lblCode;
};

class RouteConnectorGraphic : public QWidget {
public:
    explicit RouteConnectorGraphic(QWidget *parent = nullptr) : QWidget(parent) {
        setFixedSize(14, 34);
    }

protected:
    void paintEvent(QPaintEvent *) override {
        QPainter p(this);
        p.setRenderHint(QPainter::Antialiasing, true);

        const qreal cx = width() / 2.0;
        const qreal topY = 7.0;
        const qreal botY = height() - 7.0;
        const qreal r = 4.2;

        p.setPen(QPen(QColor(59, 139, 240, 128), 2.0));
        p.drawLine(QPointF(cx, topY + r), QPointF(cx, botY - r));

        p.setPen(QPen(QColor("#3b8bf0"), 2.0));
        p.setBrush(QColor("#ffffff"));
        p.drawEllipse(QPointF(cx, topY), r, r);

        p.setPen(QPen(QColor("#3b8bf0"), 2.0));
        p.setBrush(QColor("#3b8bf0"));
        p.drawEllipse(QPointF(cx, botY), r, r);
    }
};

class RoutePathCellWidget : public QWidget {
public:
    RoutePathCellWidget(const QString& dep, const QString& dest, QWidget *parent = nullptr)
        : QWidget(parent) {
        QHBoxLayout *lay = new QHBoxLayout(this);
        lay->setContentsMargins(6, 4, 8, 4);
        lay->setSpacing(10);
        lay->setAlignment(Qt::AlignVCenter);

        lay->addWidget(new RouteConnectorGraphic(this));

        QVBoxLayout *stopsLay = new QVBoxLayout();
        stopsLay->setContentsMargins(0, 0, 0, 0);
        stopsLay->setSpacing(2);

        lblDep = new QLabel(dep, this);
        lblDest = new QLabel(dest, this);
        stopsLay->addWidget(lblDep);
        stopsLay->addWidget(lblDest);

        lay->addLayout(stopsLay, 1);
        setSelected(false);
    }

    void setSelected(bool selected) {
        QString css = QString("font-size: 13px; font-weight: %1; color: #0c2340; background: transparent; border: none;")
                          .arg(selected ? "600" : "400");
        if (lblDep) lblDep->setStyleSheet(css);
        if (lblDest) lblDest->setStyleSheet(css);
    }

private:
    QLabel *lblDep;
    QLabel *lblDest;
};

class RouteStopRowWidget : public QWidget {
public:
    RouteStopRowWidget(const QString& stopName, int index, int totalCount,
                       const QStringList& transferRoutes,
                       const std::function<void(const QString&)>& onTransferClick,
                       QWidget *parent = nullptr)
        : QWidget(parent), isFirst(index == 0), isLast(index == totalCount - 1),
          stopNum(index + 1) {
        QHBoxLayout *lay = new QHBoxLayout(this);
        lay->setContentsMargins(40, 8, 4, 8);
        lay->setSpacing(8);

        QString displayTxt = formatStopDisplayName(stopName).toHtmlEscaped();
        if (isFirst || isLast) {
            QString tag = isFirst ? "điểm đầu" : "điểm cuối";
            displayTxt = QString("<span style='font-weight:600; color:#0c2340;'>%1</span> "
                                 "<span style='font-weight:400; color:#46607c; font-size:12px;'>%2</span>")
                             .arg(displayTxt, tag);
        } else {
            displayTxt = QString("<span style='font-weight:500; color:#0c2340;'>%1</span>").arg(displayTxt);
        }

        lblStop = new QLabel(displayTxt, this);
        lblStop->setTextFormat(Qt::RichText);
        lblStop->setWordWrap(true);
        QFont f = lblStop->font();
        f.setPixelSize(13.5);
        lblStop->setFont(f);
        lblStop->setStyleSheet("background: transparent; border: none;");
        lay->addWidget(lblStop, 1, Qt::AlignVCenter);

        if (!transferRoutes.isEmpty()) {
            QHBoxLayout *chipsLay = new QHBoxLayout();
            chipsLay->setContentsMargins(0, 0, 0, 0);
            chipsLay->setSpacing(5);
            for (const QString& rCode : transferRoutes) {
                QPushButton *chip = new QPushButton(rCode, this);
                chip->setCursor(Qt::PointingHandCursor);
                chip->setToolTip(QString("Chuyển sang tuyến %1").arg(rCode));
                chip->setStyleSheet(
                    "QPushButton { background-color: #c9e0fb; color: #1d6fe0; font-size: 11.5px; font-weight: 700; border: none; border-radius: 7px; padding: 3px 9px; }"
                    "QPushButton:hover { background-color: #1d6fe0; color: #ffffff; }"
                );
                QObject::connect(chip, &QPushButton::clicked, [onTransferClick, rCode]() {
                    if (onTransferClick) onTransferClick(rCode);
                });
                chipsLay->addWidget(chip);
            }
            lay->addLayout(chipsLay);
        }
    }

protected:
    void paintEvent(QPaintEvent *) override {
        QPainter p(this);
        p.setRenderHint(QPainter::Antialiasing, true);

        const qreal cx = 14.0;
        const qreal r = 13.0;
        const qreal cy = qMin(static_cast<qreal>(height()) / 2.0, 21.0);
        const bool isEnd = (isFirst || isLast);

        p.setPen(QPen(QColor("#c9e0fb"), 2.0, Qt::SolidLine, Qt::FlatCap));
        if (!isFirst) {
            p.drawLine(QPointF(cx, 0.0), QPointF(cx, qMax(0.0, cy - r)));
        }
        if (!isLast) {
            p.drawLine(QPointF(cx, qMin(static_cast<qreal>(height()), cy + r)),
                       QPointF(cx, static_cast<qreal>(height())));
        }

        QRectF circleRect(cx - r, cy - r, r * 2.0, r * 2.0);
        if (isEnd) {
            p.setPen(QPen(QColor("#1d6fe0"), 2.0));
            p.setBrush(QColor("#1d6fe0"));
        } else {
            p.setPen(QPen(QColor("#3b8bf0"), 2.0));
            p.setBrush(QColor("#ffffff"));
        }
        p.drawEllipse(circleRect);

        QFont nf = font();
        nf.setPixelSize(12);
        nf.setWeight(QFont::Bold);
        p.setFont(nf);
        p.setPen(isEnd ? QColor("#ffffff") : QColor("#1d6fe0"));
        p.drawText(circleRect, Qt::AlignCenter, QString::number(stopNum));
    }

private:
    QLabel *lblStop;
    bool isFirst;
    bool isLast;
    int stopNum;
};

// ==============================================================================
// PHẦN 3 — BIỂU ĐỒ THỐNG KÊ DONUT & BAR (AnalyticsCharts)
// ==============================================================================

/// Biểu đồ tròn Donut cơ cấu doanh thu theo loại vé vẽ bằng QPainter.
struct AnalyticsSliceItem {
    QString label;
    int count;
    double value;
    QColor color;
};

class AnalyticsDonutChartWidget : public QWidget {
public:
    explicit AnalyticsDonutChartWidget(QWidget *parent = nullptr) : QWidget(parent) {
        setMinimumHeight(210);
    }

    void setData(const QVector<AnalyticsSliceItem>& items, int totalCount, double totalRev) {
        slices = items;
        totalTickets = totalCount;
        totalRevenue = totalRev;
        update();
    }

protected:
    void paintEvent(QPaintEvent *) override {
        QPainter p(this);
        p.setRenderHint(QPainter::Antialiasing, true);

        if (slices.isEmpty() || totalRevenue <= 0.0) {
            p.setPen(QColor("#5a738c"));
            QFont f = font();
            f.setPointSize(10);
            p.setFont(f);
            p.drawText(rect(), Qt::AlignCenter, "Chưa có dữ liệu doanh thu để hiển thị biểu đồ.");
            return;
        }

        const qreal donutSize = qMin(164.0, qMax(120.0, height() - 28.0));
        QRectF ringRect(12.0, (height() - donutSize) / 2.0, donutSize, donutSize);
        const qreal penWidth = 22.0;
        QRectF arcRect = ringRect.adjusted(penWidth / 2.0, penWidth / 2.0, -penWidth / 2.0, -penWidth / 2.0);

        // Background track
        p.setPen(QPen(QColor("#eef8fe"), penWidth, Qt::SolidLine, Qt::FlatCap));
        p.drawEllipse(arcRect);

        // Slices with small white gap
        int activeCount = 0;
        for (const auto& s : slices) {
            if (s.value > 0.0) activeCount++;
        }
        const qreal gapDeg = (activeCount > 1) ? 3.0 : 0.0;
        qreal startDeg = 90.0;

        for (const auto& s : slices) {
            if (s.value <= 0.0) continue;
            qreal spanDeg = (s.value / totalRevenue) * 360.0;
            qreal drawSpan = qMax(2.0, spanDeg - gapDeg);
            p.setPen(QPen(s.color, penWidth, Qt::SolidLine, Qt::RoundCap));
            p.drawArc(arcRect, qRound((startDeg - drawSpan) * 16.0), qRound(drawSpan * 16.0));
            startDeg -= spanDeg;
        }

        // Center donut readout
        QFont bigF = font();
        bigF.setPointSize(15);
        bigF.setWeight(QFont::Bold);
        p.setFont(bigF);
        p.setPen(QColor("#12304f"));
        p.drawText(ringRect.adjusted(0, -10, 0, 0), Qt::AlignCenter, QString::number(totalTickets) + " vé");

        QFont subF = font();
        subF.setPointSize(9);
        p.setFont(subF);
        p.setPen(QColor("#5a738c"));
        p.drawText(ringRect.adjusted(0, 22, 0, 0), Qt::AlignCenter, "Đã thanh toán");

        // Legend on the right
        qreal legX = ringRect.right() + 26.0;
        qreal legW = qMax(120.0, width() - legX - 8.0);
        qreal rowH = 44.0;
        qreal startY = (height() - slices.size() * rowH) / 2.0;

        for (int i = 0; i < slices.size(); i++) {
            const auto& s = slices[i];
            qreal y = startY + i * rowH;
            double pct = (totalRevenue > 0.0) ? (s.value / totalRevenue * 100.0) : 0.0;

            p.setPen(Qt::NoPen);
            p.setBrush(s.color);
            p.drawEllipse(QPointF(legX + 6.0, y + 14.0), 5.5, 5.5);

            QFont lblF = font();
            lblF.setPointSize(10);
            lblF.setWeight(QFont::DemiBold);
            p.setFont(lblF);
            p.setPen(QColor("#12304f"));
            p.drawText(QRectF(legX + 18.0, y + 2.0, legW - 22.0, 20.0), Qt::AlignLeft | Qt::AlignVCenter, s.label);

            QFont detailF = font();
            detailF.setPointSize(9);
            p.setFont(detailF);
            p.setPen(QColor("#5a738c"));
            QString sub = QString("%1 vé · %2 (%3%)")
                              .arg(s.count)
                              .arg(formatCurrencyVN(s.value))
                              .arg(QString::number(pct, 'f', 1).replace('.', ','));
            p.drawText(QRectF(legX + 18.0, y + 21.0, legW - 22.0, 18.0), Qt::AlignLeft | Qt::AlignVCenter, sub);
        }
    }

private:
    QVector<AnalyticsSliceItem> slices;
    int totalTickets = 0;
    double totalRevenue = 0.0;
};

/// Biểu đồ cột ngang Top tuyến doanh thu cao / tỷ lệ lấp đầy chuyến xe.
struct AnalyticsBarItem {
    QString code;
    QString subLabel;
    double value;
    QString valueLabel;
};

class AnalyticsBarChartWidget : public QWidget {
public:
    explicit AnalyticsBarChartWidget(QWidget *parent = nullptr) : QWidget(parent) {
        setMinimumHeight(210);
    }

    void setData(const QVector<AnalyticsBarItem>& items, double maxVal) {
        bars = items;
        maxValue = maxVal;
        update();
    }

protected:
    void paintEvent(QPaintEvent *) override {
        QPainter p(this);
        p.setRenderHint(QPainter::Antialiasing, true);

        if (bars.isEmpty() || maxValue <= 0.0) {
            p.setPen(QColor("#5a738c"));
            QFont f = font();
            f.setPointSize(10);
            p.setFont(f);
            p.drawText(rect(), Qt::AlignCenter, "Chưa có dữ liệu tuyến / chuyến xe.");
            return;
        }

        int count = qMin(bars.size(), 6);
        qreal rowH = qMin(34.0, qMax(26.0, (height() - 10.0) / qMax(1, count)));
        qreal topOffset = (height() - count * rowH) / 2.0;

        qreal codeColW = 92.0;
        qreal valColW = 96.0;
        qreal trackLeft = codeColW + 10.0;
        qreal trackRight = width() - valColW - 8.0;
        qreal trackW = qMax(80.0, trackRight - trackLeft);

        QFont codeFont = QFontDatabase::systemFont(QFontDatabase::FixedFont);
        codeFont.setPointSize(9);
        codeFont.setWeight(QFont::Bold);

        QFont valFont = font();
        valFont.setPointSize(9);
        valFont.setWeight(QFont::DemiBold);

        for (int i = 0; i < count; i++) {
            const auto& b = bars[i];
            qreal y = topOffset + i * rowH;

            // Left route/trip pill
            QRectF codeRect(4.0, y + (rowH - 22.0) / 2.0, codeColW - 4.0, 22.0);
            p.setPen(QPen(QColor("#bcd3e8"), 1.0));
            p.setBrush(QColor("#e6f1fd"));
            p.drawRoundedRect(codeRect, 6.0, 6.0);
            p.setFont(codeFont);
            p.setPen(QColor("#1d6fe0"));
            p.drawText(codeRect, Qt::AlignCenter, b.code);

            // Bar track + royal blue gradient fill
            QRectF trackRect(trackLeft, y + (rowH - 12.0) / 2.0, trackW, 12.0);
            p.setPen(Qt::NoPen);
            p.setBrush(QColor("#e6f1fd"));
            p.drawRoundedRect(trackRect, 6.0, 6.0);

            double ratio = qBound(0.0, b.value / maxValue, 1.0);
            if (ratio > 0.0) {
                qreal fillW = qMax(10.0, trackW * ratio);
                QRectF fillRect(trackLeft, trackRect.top(), qMin(trackW, fillW), trackRect.height());
                QLinearGradient grad(fillRect.topLeft(), fillRect.topRight());
                grad.setColorAt(0.0, QColor("#3b8bf0"));
                grad.setColorAt(1.0, QColor("#1d6fe0"));
                p.setBrush(grad);
                p.drawRoundedRect(fillRect, 6.0, 6.0);
            }

            // Right formatted value
            QRectF valRect(trackRight + 8.0, y, valColW - 6.0, rowH);
            p.setFont(valFont);
            p.setPen(QColor("#0c2340"));
            p.drawText(valRect, Qt::AlignRight | Qt::AlignVCenter, b.valueLabel);
        }
    }

private:
    QVector<AnalyticsBarItem> bars;
    double maxValue = 1.0;
};

// ==============================================================================
// PHẦN 4 — HỘP THOẠI HIỆN ĐẠI & BIÊN LAI VÉ (ModernDialogs)
// ==============================================================================

/// 5 tông màu trạng thái cho hệ thống hộp thoại hiện đại.
enum class ModernDialogTone {
    Info,
    Success,
    Warning,
    Error,
    Danger
};

QPixmap createToneBadgePixmap(ModernDialogTone tone, int size = 60);

/// Ô nhập số có đơn vị bên phải & kiểm tra biên QDoubleValidator/QIntValidator.
class ModernNumberInput : public QFrame {
public:
    explicit ModernNumberInput(const QString &unitText, QWidget *parent = nullptr)
        : QFrame(parent), validatorDouble(nullptr), validatorInt(nullptr) {
        setObjectName("modernNumberBox");
        setFixedHeight(43);
        setStyleSheet(
            "QFrame#modernNumberBox {"
            "  border: 1.5px solid #dbe4f0;"
            "  border-radius: 10px;"
            "  background-color: #ffffff;"
            "}"
            "QFrame#modernNumberBox[focused=\"true\"] {"
            "  border: 1.5px solid #4b91ea;"
            "}"
        );

        QHBoxLayout *lay = new QHBoxLayout(this);
        lay->setContentsMargins(12, 0, 12, 0);
        lay->setSpacing(6);

        edit = new QLineEdit(this);
        edit->setStyleSheet(
            "QLineEdit {"
            "  border: none;"
            "  background: transparent;"
            "  font-size: 13.5px;"
            "  color: #1e293b;"
            "  padding: 0px;"
            "}"
        );
        edit->installEventFilter(this);

        lay->addWidget(edit, 1);
        if (!unitText.isEmpty()) {
            QLabel *lblUnit = new QLabel(unitText, this);
            lblUnit->setStyleSheet("font-size: 12.5px; font-weight: 600; color: #64748b; background: transparent; border: none;");
            lay->addWidget(lblUnit);
        }
    }

    void configureDouble(double minVal, double maxVal, int decimals, double initialVal) {
        validatorDouble = new QDoubleValidator(minVal, maxVal, decimals, this);
        validatorDouble->setLocale(QLocale::c());
        validatorDouble->setNotation(QDoubleValidator::StandardNotation);
        edit->setValidator(validatorDouble);
        edit->setText(QString::number(initialVal, 'f', decimals));
        dMin = minVal;
        dMax = maxVal;
    }

    void configureInt(int minVal, int maxVal, int initialVal) {
        validatorInt = new QIntValidator(minVal, maxVal, this);
        edit->setValidator(validatorInt);
        edit->setText(QString::number(initialVal));
        iMin = minVal;
        iMax = maxVal;
    }

    bool parseDouble(double &out) const {
        bool ok = false;
        QString txt = edit->text().trimmed();
        txt.replace(',', '.');
        double v = QLocale::c().toDouble(txt, &ok);
        if (!ok || v < dMin || v > dMax) return false;
        out = v;
        return true;
    }

    bool parseInt(int &out) const {
        bool ok = false;
        int v = edit->text().trimmed().toInt(&ok);
        if (!ok || v < iMin || v > iMax) return false;
        out = v;
        return true;
    }

    QLineEdit* lineEdit() const { return edit; }

protected:
    bool eventFilter(QObject *obj, QEvent *event) override {
        if (obj == edit && (event->type() == QEvent::FocusIn || event->type() == QEvent::FocusOut)) {
            setProperty("focused", event->type() == QEvent::FocusIn);
            style()->unpolish(this);
            style()->polish(this);
        }
        return QFrame::eventFilter(obj, event);
    }

private:
    QLineEdit *edit;
    QDoubleValidator *validatorDouble;
    QIntValidator *validatorInt;
    double dMin = 0.0, dMax = 0.0;
    int iMin = 0, iMax = 0;
};

/// Hộp thoại bo tròn không viền khung hệ điều hành, đổ bóng mềm, kéo thả bằng chuột.
class ModernDialogBase : public QDialog {
public:
    explicit ModernDialogBase(QWidget *parent = nullptr, int cardWidth = 420)
        : QDialog(parent), dragging(false) {
        setWindowFlags(Qt::Dialog | Qt::FramelessWindowHint);
        setAttribute(Qt::WA_TranslucentBackground, true);
        setModal(true);
        QFont dlgFont = font();
        dlgFont.setPointSize(10);
        setFont(dlgFont);

        QVBoxLayout *outer = new QVBoxLayout(this);
        outer->setContentsMargins(22, 22, 22, 22);
        outer->setSpacing(0);

        cardFrame = new QFrame(this);
        cardFrame->setObjectName("modernDialogCard");
        cardFrame->setFixedWidth(cardWidth);
        cardFrame->setStyleSheet(
            "QFrame#modernDialogCard {"
            "  background-color: #ffffff;"
            "  border: 1px solid #dbe4f0;"
            "  border-radius: 22px;"
            "}"
        );

        QGraphicsDropShadowEffect *shadow = new QGraphicsDropShadowEffect(cardFrame);
        shadow->setBlurRadius(34);
        shadow->setOffset(0, 10);
        shadow->setColor(QColor(15, 35, 66, 56));
        cardFrame->setGraphicsEffect(shadow);

        QVBoxLayout *cardLay = new QVBoxLayout(cardFrame);
        cardLay->setContentsMargins(28, 16, 28, 26);
        cardLay->setSpacing(0);

        QHBoxLayout *topBar = new QHBoxLayout();
        topBar->setContentsMargins(0, 0, 0, 0);
        topBar->addStretch(1);

        QPushButton *btnClose = new QPushButton(QString::fromUtf8("\u2715"), cardFrame);
        btnClose->setFixedSize(28, 28);
        btnClose->setAutoDefault(false);
        btnClose->setCursor(Qt::PointingHandCursor);
        btnClose->setToolTip("Đóng");
        btnClose->setStyleSheet(
            "QPushButton { background: transparent; border: none; border-radius: 14px; color: #94a3b8; font-size: 13px; font-weight: bold; }"
            "QPushButton:hover { background-color: #f1f5f9; color: #334155; }"
        );
        connect(btnClose, &QPushButton::clicked, this, &QDialog::reject);
        topBar->addWidget(btnClose);
        cardLay->addLayout(topBar);

        contentLay = new QVBoxLayout();
        contentLay->setContentsMargins(0, 0, 0, 0);
        contentLay->setSpacing(0);
        cardLay->addLayout(contentLay);

        outer->addWidget(cardFrame);
    }

    QVBoxLayout* bodyLayout() const { return contentLay; }
    QFrame* cardWidget() const { return cardFrame; }

    void addHeaderBadgeAndTitle(ModernDialogTone tone, const QString &title, const QString &subtitle = QString()) {
        QLabel *lblBadge = new QLabel(cardFrame);
        lblBadge->setFixedSize(60, 60);
        lblBadge->setAlignment(Qt::AlignCenter);
        lblBadge->setStyleSheet("background: transparent; border: none;");
        lblBadge->setPixmap(createToneBadgePixmap(tone, 60));
        contentLay->addWidget(lblBadge, 0, Qt::AlignHCenter);

        contentLay->addSpacing(14);

        QLabel *lblTitle = new QLabel(title, cardFrame);
        lblTitle->setAlignment(Qt::AlignCenter);
        lblTitle->setWordWrap(true);
        lblTitle->setStyleSheet("font-size: 20px; font-weight: 700; color: #0e3a67; background: transparent; border: none;");
        contentLay->addWidget(lblTitle);

        if (!subtitle.isEmpty()) {
            contentLay->addSpacing(5);
            QLabel *lblSub = new QLabel(subtitle, cardFrame);
            lblSub->setAlignment(Qt::AlignCenter);
            lblSub->setWordWrap(true);
            lblSub->setStyleSheet("font-size: 13px; color: #64748b; background: transparent; border: none;");
            contentLay->addWidget(lblSub);
        }
    }

    void addBusFooterDivider(const QString &caption = QString()) {
        contentLay->addSpacing(18);
        QHBoxLayout *div = new QHBoxLayout();
        div->setContentsMargins(0, 0, 0, 0);
        div->setSpacing(10);

        QFrame *l1 = new QFrame(cardFrame);
        l1->setFixedHeight(1);
        l1->setStyleSheet("background-color: #e2e8f0; border: none;");
        QLabel *ico = new QLabel(cardFrame);
        ico->setFixedSize(16, 16);
        ico->setAlignment(Qt::AlignCenter);
        ico->setStyleSheet("background: transparent; border: none;");
        ico->setPixmap(createSmallBusIconPixmap(16));
        QFrame *l2 = new QFrame(cardFrame);
        l2->setFixedHeight(1);
        l2->setStyleSheet("background-color: #e2e8f0; border: none;");

        div->addWidget(l1, 1);
        div->addWidget(ico);
        div->addWidget(l2, 1);
        contentLay->addLayout(div);

        if (!caption.isEmpty()) {
            contentLay->addSpacing(8);
            QLabel *lblCap = new QLabel(caption, cardFrame);
            lblCap->setAlignment(Qt::AlignCenter);
            lblCap->setStyleSheet("font-size: 12px; color: #64748b; font-style: italic; background: transparent; border: none;");
            contentLay->addWidget(lblCap);
        }
    }

protected:
    void showEvent(QShowEvent *event) override {
        QDialog::showEvent(event);
        adjustSize();
        QWidget *ref = parentWidget() ? parentWidget()->window() : nullptr;
        if (ref && ref->isVisible()) {
            QRect refGeom = ref->frameGeometry();
            QPoint pos = refGeom.center() - QPoint(width() / 2, height() / 2);
            if (QScreen *scr = ref->screen()) {
                QRect avail = scr->availableGeometry();
                pos.setX(qBound(avail.left(), pos.x(), qMax(avail.left(), avail.right() - width())));
                pos.setY(qBound(avail.top(), pos.y(), qMax(avail.top(), avail.bottom() - height())));
            }
            move(pos);
        }
    }

    void mousePressEvent(QMouseEvent *event) override {
        if (event->button() == Qt::LeftButton) {
            dragging = true;
            dragOffset = event->globalPosition().toPoint() - frameGeometry().topLeft();
            event->accept();
        }
        QDialog::mousePressEvent(event);
    }

    void mouseMoveEvent(QMouseEvent *event) override {
        if (dragging && (event->buttons() & Qt::LeftButton)) {
            move(event->globalPosition().toPoint() - dragOffset);
            event->accept();
        }
        QDialog::mouseMoveEvent(event);
    }

    void mouseReleaseEvent(QMouseEvent *event) override {
        dragging = false;
        QDialog::mouseReleaseEvent(event);
    }

private:
    QFrame *cardFrame;
    QVBoxLayout *contentLay;
    bool dragging;
    QPoint dragOffset;
};

/// 4 hàm hộp thoại dùng chung toàn ứng dụng.
void showModernAlert(QWidget *parent, ModernDialogTone tone, const QString &title,
                     const QString &message, const QString &btnText = "Đã hiểu");
bool showModernConfirm(QWidget *parent, ModernDialogTone tone, const QString &title,
                       const QString &message, const QString &confirmText = "Xác nhận",
                       const QString &cancelText = "Hủy bỏ");
void showTicketReceiptDialog(QWidget *parent, const QString &title, const QString &subtitle,
                             const QVector<QPair<QString, QString>> &details, const QString &totalText);
QString showSingleTextPromptDialog(QWidget *parent, const QString &title, const QString &subtitle,
                                   const QString &fieldLabel, const QString &placeholder,
                                   const QString &defaultVal, bool destructive, bool *okOut);

// ==============================================================================
// PHẦN 5 — SƠ ĐỒ GHẾ XE KHÁCH LIÊN TỈNH (CoachSeatWidgets)
// ==============================================================================

/// Nút ghế xe khách liên tỉnh vẽ bằng QPainter (hover nổi mượt, gạch chéo đã đặt, xanh đậm đang chọn).
class CoachSeatButton : public QPushButton {
public:
    CoachSeatButton(int seatNo, bool isBooked, QWidget *parent = nullptr)
        : QPushButton(QString("%1").arg(seatNo, 2, 10, QChar('0')), parent),
          booked(isBooked), selected(false), hovered(false), hoverProgress(0.0) {
        setProperty("seatNo", seatNo);
        setFixedSize(84, 54);
        setEnabled(!isBooked);
        setCursor(isBooked ? Qt::ArrowCursor : Qt::PointingHandCursor);
        setFocusPolicy(Qt::NoFocus);
        setStyleSheet("QPushButton { background: transparent; border: none; }");

        hoverAnim = new QVariantAnimation(this);
        hoverAnim->setDuration(130);
        hoverAnim->setEasingCurve(QEasingCurve::OutCubic);
        connect(hoverAnim, &QVariantAnimation::valueChanged, [this](const QVariant& val) {
            hoverProgress = val.toReal();
            update();
        });
    }

    void setSelected(bool sel) {
        if (selected != sel) {
            selected = sel;
            update();
        }
    }

protected:
    void enterEvent(QEnterEvent *e) override {
        hovered = true;
        if (!booked && hoverAnim) {
            hoverAnim->stop();
            hoverAnim->setStartValue(hoverProgress);
            hoverAnim->setEndValue(1.0);
            hoverAnim->start();
        } else {
            update();
        }
        QPushButton::enterEvent(e);
    }

    void leaveEvent(QEvent *e) override {
        hovered = false;
        if (!booked && hoverAnim) {
            hoverAnim->stop();
            hoverAnim->setStartValue(hoverProgress);
            hoverAnim->setEndValue(0.0);
            hoverAnim->start();
        } else {
            update();
        }
        QPushButton::leaveEvent(e);
    }

    void paintEvent(QPaintEvent *) override {
        QPainter p(this);
        p.setRenderHint(QPainter::Antialiasing, true);

        const qreal liftY = (!booked && !selected) ? (-1.5 * hoverProgress) : (selected ? -1.0 : 0.0);
        QRectF r = QRectF(rect()).adjusted(2, 3 + liftY, -2, -2 + liftY);

        QColor fill("#ffffff");
        QColor border("#3b8bf0");
        QColor headrest("#c9e0fb");
        QColor textCol("#0c2340");

        if (booked) {
            fill = QColor("#f4f9fd");
            border = QColor("#bcd3e8");
            textCol = QColor("#7c94aa");
        } else if (selected) {
            fill = QColor("#1d6fe0");
            border = QColor("#155bc0");
            headrest = QColor(255, 255, 255, 115);
            textCol = QColor("#ffffff");
        } else if (hoverProgress > 0.01) {
            fill = QColor(
                qRound(255 + (230 - 255) * hoverProgress),
                qRound(255 + (241 - 255) * hoverProgress),
                qRound(255 + (253 - 255) * hoverProgress)
            );
            border = hovered ? QColor("#1d6fe0") : QColor("#3b8bf0");
            headrest = QColor("#c9e0fb");
            textCol = QColor("#1d6fe0");
        }

        // Seat outer contour
        p.setPen(QPen(border, selected ? 2.0 : 1.7));
        p.setBrush(fill);
        p.drawRoundedRect(r, 11, 11);

        if (booked) {
            // Diagonal hatched pattern for booked seats matching HTML prototype
            QPainterPath clip;
            clip.addRoundedRect(r.adjusted(1.5, 1.5, -1.5, -1.5), 9.5, 9.5);
            p.save();
            p.setClipPath(clip);
            p.setPen(QPen(QColor("#d3e5f5"), 2.2));
            for (qreal x = r.left() - r.height(); x < r.right() + r.height(); x += 9.0) {
                p.drawLine(QPointF(x, r.bottom()), QPointF(x + r.height(), r.top()));
            }
            p.restore();
        } else {
            // Top headrest cushion pill
            QRectF topBar(r.left() + 10, r.top() + 4.5, r.width() - 20, 5.0);
            p.setPen(Qt::NoPen);
            p.setBrush(headrest);
            p.drawRoundedRect(topBar, 2.5, 2.5);
        }

        QFont f = font();
        f.setPointSize(11);
        f.setWeight(QFont::Bold);
        p.setFont(f);
        p.setPen(textCol);
        p.drawText(r.adjusted(0, booked ? 1 : 6, 0, 0), Qt::AlignCenter, text());
    }

private:
    bool booked;
    bool selected;
    bool hovered;
    qreal hoverProgress;
    QVariantAnimation *hoverAnim;
};

class SeatLegendSwatch : public QWidget {
public:
    explicit SeatLegendSwatch(int mode, QWidget *parent = nullptr) : QWidget(parent), swatchMode(mode) {
        setFixedSize(18, 15);
    }

protected:
    void paintEvent(QPaintEvent *) override {
        QPainter p(this);
        p.setRenderHint(QPainter::Antialiasing, true);
        QRectF r = QRectF(rect()).adjusted(1, 1, -1, -1);
        if (swatchMode == 0) {
            p.setPen(QPen(QColor("#3b8bf0"), 1.6));
            p.setBrush(QColor("#ffffff"));
            p.drawRoundedRect(r, 4, 4);
        } else if (swatchMode == 1) {
            p.setPen(QPen(QColor("#bcd3e8"), 1.5));
            p.setBrush(QColor("#bcd3e8"));
            p.drawRoundedRect(r, 4, 4);
        } else {
            p.setPen(QPen(QColor("#1d6fe0"), 1.5));
            p.setBrush(QColor("#1d6fe0"));
            p.drawRoundedRect(r, 4, 4);
        }
    }

private:
    int swatchMode;
};

class SteeringWheelIcon : public QWidget {
public:
    explicit SteeringWheelIcon(QWidget *parent = nullptr) : QWidget(parent) {
        setFixedSize(22, 22);
    }

protected:
    void paintEvent(QPaintEvent *) override {
        QPainter p(this);
        p.setRenderHint(QPainter::Antialiasing, true);
        p.setPen(QPen(QColor("#64748b"), 1.7));
        p.setBrush(Qt::NoBrush);
        QPointF c(width() / 2.0, height() / 2.0);
        p.drawEllipse(c, 8.0, 8.0);
        p.drawEllipse(c, 2.2, 2.2);
        p.drawLine(QPointF(c.x() - 7.5, c.y()), QPointF(c.x() - 2.2, c.y()));
        p.drawLine(QPointF(c.x() + 2.2, c.y()), QPointF(c.x() + 7.5, c.y()));
        p.drawLine(QPointF(c.x(), c.y() + 2.2), QPointF(c.x(), c.y() + 8.0));
    }
};

class VerticalBusWidget : public QFrame {
public:
    explicit VerticalBusWidget(QWidget *parent = nullptr) : QFrame(parent) {
        setObjectName("verticalCoachBody");
        setMinimumWidth(510);
        setMaximumWidth(560);
        setStyleSheet(
            "QFrame#verticalCoachBody {"
            "  background-color: #ffffff;"
            "  border: 1.5px solid #d3e5f5;"
            "  border-top-left-radius: 34px;"
            "  border-top-right-radius: 34px;"
            "  border-bottom-left-radius: 18px;"
            "  border-bottom-right-radius: 18px;"
            "}"
        );

        QVBoxLayout *outer = new QVBoxLayout(this);
        outer->setContentsMargins(28, 18, 28, 24);
        outer->setSpacing(12);

        QHBoxLayout *cockpit = new QHBoxLayout();
        cockpit->setContentsMargins(2, 2, 2, 4);

        SteeringWheelIcon *wheel = new SteeringWheelIcon(this);
        QLabel *lblDriver = new QLabel("Tài xế", this);
        lblDriver->setStyleSheet("font-size: 12px; font-weight: 500; color: #5a738c; border: none; background: transparent;");

        QLabel *lblFront = new QLabel("Đầu xe", this);
        lblFront->setStyleSheet("font-size: 12px; font-weight: 600; color: #5a738c; border: none; background: transparent;");

        QLabel *lblDoor = new QLabel("Cửa lên", this);
        lblDoor->setStyleSheet("font-size: 11.5px; font-weight: 500; color: #5a738c; background-color: #ffffff; border: 1px solid #d3e5f5; border-radius: 10px; padding: 2px 10px;");

        cockpit->addWidget(wheel);
        cockpit->addSpacing(4);
        cockpit->addWidget(lblDriver);
        cockpit->addStretch(1);
        cockpit->addWidget(lblFront);
        cockpit->addStretch(1);
        cockpit->addWidget(lblDoor);
        outer->addLayout(cockpit);

        QFrame *sep = new QFrame(this);
        sep->setFixedHeight(2);
        sep->setStyleSheet("background: transparent; border: none; border-bottom: 2px dashed #d3e5f5;");
        outer->addWidget(sep);

        gridContainer = new QWidget(this);
        gridContainer->setStyleSheet("background: transparent; border: none;");
        outer->addWidget(gridContainer);
    }

    QWidget* seatsHost() const { return gridContainer; }

private:
    QWidget *gridContainer;
};

#endif // UI_WIDGETS_H
