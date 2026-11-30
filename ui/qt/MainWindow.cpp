#include "MainWindow.h"
#include "models/bus/CityBus.h"
#include "models/bus/IntercityBus.h"
#include "models/ticket/CityBusTicket.h"
#include "models/ticket/IntercityBusTicket.h"

#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QGroupBox>
#include <QHeaderView>
#include <QDate>
#include <QDateEdit>
#include <QFile>
#include <QFileDialog>
#include <QDir>
#include <QFileInfo>
#include <QPixmap>
#include <QDialog>
#include <QFormLayout>
#include <QScrollArea>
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
#include <QRadioButton>
#include <QButtonGroup>
#include <QGraphicsDropShadowEffect>
#include <QRegularExpression>
#include <QRegularExpressionValidator>
#include <QFontDatabase>
#include <QStyledItemDelegate>
#include <QShortcut>
#include <QKeySequence>
#include <QVariantAnimation>
#include <QScrollBar>
#include <QDateTime>
#include <QTime>
#include <QSet>
#include <algorithm>
#include <functional>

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

static void drawFrontBusVector(QPainter &p, const QRectF &box, const QColor &busColor) {
    qreal x = box.x();
    qreal y = box.y();
    qreal w = box.width();
    qreal h = box.height();

    p.save();
    p.setRenderHint(QPainter::Antialiasing);

    // Side mirrors
    p.setPen(Qt::NoPen);
    p.setBrush(busColor);
    p.drawRoundedRect(QRectF(x + w * 0.02, y + h * 0.25, w * 0.08, h * 0.20), w * 0.03, w * 0.03);
    p.drawRoundedRect(QRectF(x + w * 0.90, y + h * 0.25, w * 0.08, h * 0.20), w * 0.03, w * 0.03);
    p.drawRect(QRectF(x + w * 0.09, y + h * 0.32, w * 0.06, h * 0.05));
    p.drawRect(QRectF(x + w * 0.85, y + h * 0.32, w * 0.06, h * 0.05));

    // Wheels peeking at bottom
    p.drawRoundedRect(QRectF(x + w * 0.19, y + h * 0.82, w * 0.14, h * 0.15), w * 0.04, w * 0.04);
    p.drawRoundedRect(QRectF(x + w * 0.67, y + h * 0.82, w * 0.14, h * 0.15), w * 0.04, w * 0.04);

    // Main bus body
    QRectF bodyRect(x + w * 0.13, y + h * 0.05, w * 0.74, h * 0.82);
    p.drawRoundedRect(bodyRect, w * 0.14, w * 0.14);

    // Windshield
    p.setBrush(QColor("#ffffff"));
    p.drawRoundedRect(QRectF(x + w * 0.20, y + h * 0.16, w * 0.60, h * 0.37), w * 0.07, w * 0.07);

    // Headlights
    qreal r = w * 0.065;
    p.drawEllipse(QPointF(x + w * 0.28, y + h * 0.70), r, r);
    p.drawEllipse(QPointF(x + w * 0.72, y + h * 0.70), r, r);

    p.restore();
}

static QPixmap createLoginBusBadgePixmap(int size = 72) {
    const qreal dpr = 2.0;
    QPixmap pix(qRound(size * dpr), qRound(size * dpr));
    pix.setDevicePixelRatio(dpr);
    pix.fill(Qt::transparent);

    QPainter p(&pix);
    p.setRenderHint(QPainter::Antialiasing);

    p.setPen(Qt::NoPen);
    p.setBrush(QColor("#e3effd"));
    p.drawEllipse(QRectF(0, 0, size, size));

    qreal iconSize = size * 0.52;
    qreal offset = (size - iconSize) / 2.0;
    drawFrontBusVector(p, QRectF(offset, offset, iconSize, iconSize), QColor("#2b6fe8"));

    p.end();
    return pix;
}

static QPixmap createSmallBusIconPixmap(int size = 18) {
    const qreal dpr = 2.0;
    QPixmap pix(qRound(size * dpr), qRound(size * dpr));
    pix.setDevicePixelRatio(dpr);
    pix.fill(Qt::transparent);

    QPainter p(&pix);
    drawFrontBusVector(p, QRectF(1, 1, size - 2, size - 2), QColor("#1d6fe0"));
    p.end();
    return pix;
}

static QPixmap createDanaBusHeaderLogoPixmap(int size = 38) {
    const qreal dpr = 2.0;
    QPixmap pix(qRound(size * dpr), qRound(size * dpr));
    pix.setDevicePixelRatio(dpr);
    pix.fill(Qt::transparent);

    QPainter p(&pix);
    p.setRenderHint(QPainter::Antialiasing);

    QRectF badgeRect(1.5, 3.0, size - 6.0, size - 6.0);
    p.setPen(Qt::NoPen);
    p.setBrush(QColor("#1d6fe0"));
    p.drawRoundedRect(badgeRect, 11.0, 11.0);

    qreal iconSize = badgeRect.width() * 0.56;
    QRectF iconRect(
        badgeRect.center().x() - iconSize / 2.0,
        badgeRect.center().y() - iconSize / 2.0,
        iconSize,
        iconSize
    );
    drawFrontBusVector(p, iconRect, QColor("#ffffff"));

    // Warm amber status dot at top-right matching prototype brand mark
    QPointF dotCenter(badgeRect.right() - 1.5, badgeRect.top() + 1.5);
    p.setBrush(QColor("#ffffff"));
    p.drawEllipse(dotCenter, 6.2, 6.2);
    p.setBrush(QColor("#f5b83d"));
    p.drawEllipse(dotCenter, 4.4, 4.4);

    p.end();
    return pix;
}

static QIcon createUserOutlineIcon(const QColor &color = QColor("#64748b")) {
    const int size = 22;
    const qreal dpr = 2.0;
    QPixmap pix(qRound(size * dpr), qRound(size * dpr));
    pix.setDevicePixelRatio(dpr);
    pix.fill(Qt::transparent);

    QPainter p(&pix);
    p.setRenderHint(QPainter::Antialiasing);
    QPen pen(color, 1.6, Qt::SolidLine, Qt::RoundCap, Qt::RoundJoin);
    p.setPen(pen);
    p.setBrush(Qt::NoBrush);

    p.drawEllipse(QPointF(11.0, 7.2), 3.3, 3.3);
    QPainterPath shoulders;
    shoulders.moveTo(4.8, 17.8);
    shoulders.cubicTo(4.8, 13.4, 17.2, 13.4, 17.2, 17.8);
    p.drawPath(shoulders);

    p.end();
    return QIcon(pix);
}

static QIcon createLockOutlineIcon(const QColor &color = QColor("#64748b")) {
    const int size = 22;
    const qreal dpr = 2.0;
    QPixmap pix(qRound(size * dpr), qRound(size * dpr));
    pix.setDevicePixelRatio(dpr);
    pix.fill(Qt::transparent);

    QPainter p(&pix);
    p.setRenderHint(QPainter::Antialiasing);
    QPen pen(color, 1.6, Qt::SolidLine, Qt::RoundCap, Qt::RoundJoin);
    p.setPen(pen);
    p.setBrush(Qt::NoBrush);

    QPainterPath shackle;
    shackle.moveTo(7.5, 9.8);
    shackle.lineTo(7.5, 7.2);
    shackle.arcTo(7.5, 3.8, 7.0, 6.8, 180.0, -180.0);
    shackle.lineTo(14.5, 9.8);
    p.drawPath(shackle);

    p.drawRoundedRect(QRectF(5.5, 9.8, 11.0, 8.4), 2.3, 2.3);

    p.setPen(Qt::NoPen);
    p.setBrush(color);
    p.drawEllipse(QPointF(11.0, 14.0), 1.3, 1.3);

    p.end();
    return QIcon(pix);
}

static QIcon createEyeOutlineIcon(bool visible, const QColor &color = QColor("#64748b")) {
    const int size = 22;
    const qreal dpr = 2.0;
    QPixmap pix(qRound(size * dpr), qRound(size * dpr));
    pix.setDevicePixelRatio(dpr);
    pix.fill(Qt::transparent);

    QPainter p(&pix);
    p.setRenderHint(QPainter::Antialiasing);
    QPen pen(color, 1.6, Qt::SolidLine, Qt::RoundCap, Qt::RoundJoin);
    p.setPen(pen);
    p.setBrush(Qt::NoBrush);

    QPainterPath eye;
    eye.moveTo(3.0, 11.0);
    eye.quadTo(11.0, 4.4, 19.0, 11.0);
    eye.quadTo(11.0, 17.6, 3.0, 11.0);
    p.drawPath(eye);

    p.drawEllipse(QPointF(11.0, 11.0), 2.4, 2.4);

    if (!visible) {
        p.setPen(QPen(QColor("#ffffff"), 3.0, Qt::SolidLine, Qt::RoundCap));
        p.drawLine(QPointF(4.4, 17.0), QPointF(17.6, 5.0));
        p.setPen(QPen(color, 1.7, Qt::SolidLine, Qt::RoundCap));
        p.drawLine(QPointF(4.4, 17.0), QPointF(17.6, 5.0));
    }

    p.end();
    return QIcon(pix);
}

static QIcon createSearchOutlineIcon(const QColor &color = QColor("#94a3b8")) {
    const int size = 18;
    const qreal dpr = 2.0;
    QPixmap pix(qRound(size * dpr), qRound(size * dpr));
    pix.setDevicePixelRatio(dpr);
    pix.fill(Qt::transparent);

    QPainter p(&pix);
    p.setRenderHint(QPainter::Antialiasing);
    p.setPen(QPen(color, 1.6, Qt::SolidLine, Qt::RoundCap, Qt::RoundJoin));
    p.setBrush(Qt::NoBrush);
    p.drawEllipse(QRectF(3.0, 3.0, 9.0, 9.0));
    p.drawLine(QPointF(10.8, 10.8), QPointF(14.8, 14.8));
    p.end();
    return QIcon(pix);
}

static QIcon createEditOutlineIcon(const QColor &color = QColor("#64748b")) {
    const int size = 16;
    const qreal dpr = 2.0;
    QPixmap pix(qRound(size * dpr), qRound(size * dpr));
    pix.setDevicePixelRatio(dpr);
    pix.fill(Qt::transparent);

    QPainter p(&pix);
    p.setRenderHint(QPainter::Antialiasing);
    p.setPen(QPen(color, 1.5, Qt::SolidLine, Qt::RoundCap, Qt::RoundJoin));
    p.setBrush(Qt::NoBrush);
    QPainterPath path;
    path.moveTo(10.5, 2.8);
    path.lineTo(13.2, 5.5);
    path.lineTo(5.6, 13.1);
    path.lineTo(2.6, 13.4);
    path.lineTo(2.9, 10.4);
    path.closeSubpath();
    p.drawPath(path);
    p.drawLine(QPointF(9.1, 4.2), QPointF(11.8, 6.9));
    p.end();
    return QIcon(pix);
}

static QIcon createTrashOutlineIcon(const QColor &color = QColor("#64748b")) {
    const int size = 16;
    const qreal dpr = 2.0;
    QPixmap pix(qRound(size * dpr), qRound(size * dpr));
    pix.setDevicePixelRatio(dpr);
    pix.fill(Qt::transparent);

    QPainter p(&pix);
    p.setRenderHint(QPainter::Antialiasing);
    p.setPen(QPen(color, 1.5, Qt::SolidLine, Qt::RoundCap, Qt::RoundJoin));
    p.setBrush(Qt::NoBrush);
    p.drawLine(QPointF(2.8, 4.4), QPointF(13.2, 4.4));
    p.drawRoundedRect(QRectF(5.8, 2.2, 4.4, 2.2), 0.8, 0.8);
    p.drawRoundedRect(QRectF(4.2, 4.4, 7.6, 9.2), 1.4, 1.4);
    p.drawLine(QPointF(6.6, 7.0), QPointF(6.6, 11.2));
    p.drawLine(QPointF(9.4, 7.0), QPointF(9.4, 11.2));
    p.end();
    return QIcon(pix);
}

static QIcon createSwapOutlineIcon(const QColor &color = QColor("#1d6fe0")) {
    const int size = 16;
    const qreal dpr = 2.0;
    QPixmap pix(qRound(size * dpr), qRound(size * dpr));
    pix.setDevicePixelRatio(dpr);
    pix.fill(Qt::transparent);

    QPainter p(&pix);
    p.setRenderHint(QPainter::Antialiasing);
    p.setPen(QPen(color, 1.6, Qt::SolidLine, Qt::RoundCap, Qt::RoundJoin));
    p.setBrush(Qt::NoBrush);
    // Up arrow on left
    p.drawLine(QPointF(5.2, 13.0), QPointF(5.2, 3.2));
    p.drawLine(QPointF(2.8, 5.6), QPointF(5.2, 3.2));
    p.drawLine(QPointF(7.6, 5.6), QPointF(5.2, 3.2));
    // Down arrow on right
    p.drawLine(QPointF(10.8, 3.0), QPointF(10.8, 12.8));
    p.drawLine(QPointF(8.4, 10.4), QPointF(10.8, 12.8));
    p.drawLine(QPointF(13.2, 10.4), QPointF(10.8, 12.8));
    p.end();
    return QIcon(pix);
}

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

static QPixmap createBusCockpit(int width = 424, int height = 115) {
    QPixmap pix(width, height);
    pix.fill(Qt::transparent);
    QPainter p(&pix);
    p.setRenderHint(QPainter::Antialiasing);

    p.setPen(Qt::NoPen);
    p.setBrush(QColor("#475569"));
    p.drawRoundedRect(QRectF(4, 4, width - 8, 12), 3, 3);

    QPainterPath dash;
    dash.moveTo(4, 16);
    dash.lineTo(240, 16);
    dash.quadTo(252, 16, 252, 28);
    dash.lineTo(252, 60);
    dash.quadTo(250, 75, 235, 78);
    dash.lineTo(190, 78);
    dash.quadTo(180, 78, 175, 88);
    dash.lineTo(170, 102);
    dash.lineTo(10, 102);
    dash.quadTo(4, 102, 4, 90);
    dash.closeSubpath();

    p.fillPath(dash, QColor("#64748b"));
    p.setPen(QPen(QColor("#475569"), 2));
    p.drawPath(dash);

    p.setPen(QPen(QColor("#94a3b8"), 1.5));
    p.drawLine(14, 22, 235, 22);

    QPainterPath hood;
    hood.moveTo(35, 80);
    hood.quadTo(85, 30, 135, 80);
    hood.closeSubpath();
    p.fillPath(hood, QColor("#475569"));
    p.setPen(QPen(QColor("#334155"), 1.5));
    p.drawPath(hood);

    p.setPen(QPen(QColor("#94a3b8"), 1.2));
    p.setBrush(QColor("#1e293b"));
    p.drawEllipse(QRectF(48, 52, 20, 20));
    p.drawEllipse(QRectF(74, 46, 24, 24));
    p.drawEllipse(QRectF(104, 52, 18, 18));

    p.setPen(QPen(QColor("#ef4444"), 1.5));
    p.drawLine(58, 62, 53, 56);
    p.drawLine(86, 58, 86, 50);
    p.drawLine(113, 61, 118, 57);

    int cx = 85, cy = 75;
    p.setPen(QPen(QColor("#1e293b"), 5));
    p.setBrush(Qt::NoBrush);
    p.drawEllipse(QPointF(cx, cy), 26, 26);
    p.setPen(QPen(QColor("#64748b"), 1.2));
    p.drawEllipse(QPointF(cx, cy), 29, 29);
    p.setPen(Qt::NoPen);
    p.setBrush(QColor("#334155"));
    p.drawEllipse(QPointF(cx, cy), 8, 8);

    p.setPen(QPen(QColor("#1e293b"), 4));
    p.drawLine(cx - 24, cy + 4, cx - 7, cy + 1);
    p.drawLine(cx + 24, cy + 4, cx + 7, cy + 1);
    p.drawLine(cx, cy + 8, cx, cy + 24);

    int sx = 142, sy = 65;
    p.setPen(QPen(QColor("#1e3a8a"), 1.5));
    p.setBrush(QColor("#2563eb"));
    p.drawRoundedRect(QRectF(sx, sy, 30, 26), 5, 5);
    p.setBrush(QColor("#1d4ed8"));
    p.drawRoundedRect(QRectF(sx + 4, sy - 9, 22, 10), 3, 3);
    p.setBrush(QColor("#1e40af"));
    p.drawRoundedRect(QRectF(sx - 4, sy + 3, 5, 18), 2, 2);
    p.drawRoundedRect(QRectF(sx + 29, sy + 3, 5, 18), 2, 2);

    p.end();
    return pix;
}

static QString formatCurrencyVND(double amount) {
    long long val = (long long)amount;
    QString s = QString::number(val);
    int len = s.length();
    for (int i = len - 3; i > 0; i -= 3) {
        s.insert(i, '.');
    }
    return s;
}

static QString formatCurrencyVN(double amount) {
    return formatCurrencyVND(amount) + " ₫";
}

static QString formatDistanceVN(double km) {
    QString s = QString::number(km, 'f', 1);
    if (s.endsWith(".0")) {
        s.chop(2);
    } else {
        s.replace('.', ',');
    }
    return s;
}

static void applyMonoCodeStyle(QTableWidgetItem *item) {
    if (!item) return;
    QFont mono = QFontDatabase::systemFont(QFontDatabase::FixedFont);
    mono.setPointSize(10);
    mono.setWeight(QFont::DemiBold);
    item->setFont(mono);
    item->setForeground(QColor("#0f172a"));
}

static QWidget* createRoutePlateWidget(const QString& routeId, bool isCity = true) {
    QWidget *w = new QWidget();
    QHBoxLayout *lay = new QHBoxLayout(w);
    lay->setContentsMargins(6, 0, 6, 0);
    lay->setAlignment(Qt::AlignCenter);

    QLabel *lbl = new QLabel(routeId, w);
    lbl->setAlignment(Qt::AlignCenter);
    lbl->setMinimumWidth(52);
    QFont mono = QFontDatabase::systemFont(QFontDatabase::FixedFont);
    mono.setPointSize(9);
    mono.setWeight(QFont::Bold);
    lbl->setFont(mono);
    lbl->setStyleSheet(isCity
        ? "background-color: #1d6fe0; color: #ffffff; border: none; border-radius: 8px; padding: 3px 9px;"
        : "background-color: #e6f1fd; color: #0c2340; border: 1px solid #bcd3e8; border-radius: 8px; padding: 3px 9px;");

    lay->addWidget(lbl);
    return w;
}

static QWidget* createDotStatusWidget(const QString& text, const QString& dotColor, const QString& textColor = "#334155") {
    QWidget *w = new QWidget();
    QHBoxLayout *lay = new QHBoxLayout(w);
    lay->setContentsMargins(6, 0, 6, 0);
    lay->setSpacing(7);
    lay->setAlignment(Qt::AlignLeft | Qt::AlignVCenter);

    QFrame *dot = new QFrame(w);
    dot->setFixedSize(7, 7);
    dot->setStyleSheet(QString("background-color: %1; border-radius: 3px; border: none;").arg(dotColor));

    QLabel *lbl = new QLabel(text, w);
    lbl->setStyleSheet(QString("color: %1; font-size: 12.5px; font-weight: 500; background: transparent; border: none;").arg(textColor));

    lay->addWidget(dot);
    lay->addWidget(lbl);
    return w;
}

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

static void applyCardElevation(QWidget *card, int blur = 22, int yOffset = 5, int alpha = 15) {
    if (!card) return;
    QGraphicsDropShadowEffect *shadow = new QGraphicsDropShadowEffect(card);
    shadow->setBlurRadius(blur);
    shadow->setOffset(0, yOffset);
    shadow->setColor(QColor(18, 48, 79, alpha));
    card->setGraphicsEffect(shadow);
}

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

static bool isRouteLiveNow(const QString& depStr, const QString& arrStr) {
    QTime dep = QTime::fromString(depStr.trimmed(), "HH:mm");
    QTime arr = QTime::fromString(arrStr.trimmed(), "HH:mm");
    if (!dep.isValid() || !arr.isValid()) return true;
    QTime now = QTime::currentTime();
    return (now >= dep && now < arr);
}

static QString formatStopDisplayName(const QString& raw) {
    int parenIdx = raw.indexOf(" (");
    QString head = (parenIdx < 0) ? raw : raw.left(parenIdx);
    QString tail = (parenIdx < 0) ? QString() : raw.mid(parenIdx);
    bool isAllUpper = (head == head.toUpper() && head != head.toLower());
    if (!isAllUpper) return raw;

    static const QSet<QString> keepWords = {"ĐH", "CNTT", "TTHC", "CV", "&", "-"};
    QStringList words = head.split(' ', Qt::SkipEmptyParts);
    for (int i = 0; i < words.size(); i++) {
        const QString& w = words[i];
        bool hasDigit = false;
        for (QChar ch : w) {
            if (ch.isDigit()) {
                hasDigit = true;
                break;
            }
        }
        if (!keepWords.contains(w) && !hasDigit && w.length() > 1) {
            words[i] = w.left(1) + w.mid(1).toLower();
        }
    }
    return words.join(' ') + tail;
}

static QString normalizeStopBase(const QString& raw) {
    QString s = raw.trimmed();
    if (s.startsWith("Đối diện ", Qt::CaseInsensitive)) {
        s = s.mid(9).trimmed();
    }
    return s.toLower();
}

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

static void applyHeaderAlignments(QTableWidget *tbl, const QVector<Qt::Alignment> &aligns) {
    if (!tbl) return;
    for (int c = 0; c < aligns.size() && c < tbl->columnCount(); c++) {
        if (QTableWidgetItem *hdr = tbl->horizontalHeaderItem(c)) {
            hdr->setTextAlignment(aligns[c]);
        }
    }
}

static void applyCleanTableStyle(QTableWidget *tbl, int rowHeight = 46) {
    if (!tbl) return;
    tbl->setFocusPolicy(Qt::NoFocus);
    tbl->setMouseTracking(true);
    tbl->setItemDelegate(new CleanSelectionDelegate(tbl));
    tbl->verticalHeader()->setVisible(false);
    tbl->verticalHeader()->setSectionResizeMode(QHeaderView::Fixed);
    tbl->verticalHeader()->setDefaultSectionSize(rowHeight);
    tbl->verticalHeader()->setMinimumSectionSize(rowHeight);
    tbl->setTextElideMode(Qt::ElideNone);
    tbl->setWordWrap(true);
    tbl->setEditTriggers(QAbstractItemView::NoEditTriggers);
    tbl->setSelectionBehavior(QAbstractItemView::SelectRows);
    tbl->setAlternatingRowColors(false);
    tbl->setShowGrid(false);
    tbl->setStyleSheet(
        "QTableWidget {"
        "  background-color: #ffffff;"
        "  border: 1px solid #bcd3e8;"
        "  border-radius: 16px;"
        "  padding: 6px;"
        "  font-size: 13.5px;"
        "  color: #0c2340;"
        "  outline: none;"
        "}"
        "QHeaderView { background-color: transparent; border: none; }"
        "QTableCornerButton::section { background-color: transparent; border: none; }"
        "QHeaderView::section {"
        "  background-color: #ffffff;"
        "  color: #46607c;"
        "  font-weight: 600;"
        "  font-size: 12.5px;"
        "  border: none;"
        "  border-bottom: 1px solid #bcd3e8;"
        "  padding: 11px 10px;"
        "}"
        "QTableWidget::item {"
        "  padding: 0 10px;"
        "  border-bottom: 1px solid #e6f1fd;"
        "}"
        "QScrollBar:vertical { border: none; background: transparent; width: 8px; margin: 4px 2px; }"
        "QScrollBar::handle:vertical { background: #cfe4f7; border-radius: 4px; min-height: 28px; }"
        "QScrollBar::handle:vertical:hover { background: #7dd3fc; }"
        "QScrollBar::add-line:vertical, QScrollBar::sub-line:vertical { height: 0px; border: none; background: none; }"
        "QScrollBar::add-page:vertical, QScrollBar::sub-page:vertical { background: none; }"
        "QScrollBar:horizontal { border: none; background: transparent; height: 8px; margin: 2px 4px; }"
        "QScrollBar::handle:horizontal { background: #cfe4f7; border-radius: 4px; min-width: 28px; }"
        "QScrollBar::handle:horizontal:hover { background: #7dd3fc; }"
        "QScrollBar::add-line:horizontal, QScrollBar::sub-line:horizontal { width: 0px; border: none; background: none; }"
        "QScrollBar::add-page:horizontal, QScrollBar::sub-page:horizontal { background: none; }"
    );
}

enum class ModernDialogTone {
    Info,
    Success,
    Warning,
    Error,
    Danger
};

static QPixmap createToneBadgePixmap(ModernDialogTone tone, int size = 60) {
    const qreal dpr = 2.0;
    QPixmap pix(qRound(size * dpr), qRound(size * dpr));
    pix.setDevicePixelRatio(dpr);
    pix.fill(Qt::transparent);

    QColor bgColor("#e3effd");
    QColor fgColor("#2b6fe8");
    if (tone == ModernDialogTone::Success) {
        bgColor = QColor("#dcfce7");
        fgColor = QColor("#16a34a");
    } else if (tone == ModernDialogTone::Warning) {
        bgColor = QColor("#fef3c7");
        fgColor = QColor("#d97706");
    } else if (tone == ModernDialogTone::Error || tone == ModernDialogTone::Danger) {
        bgColor = QColor("#fee2e2");
        fgColor = QColor("#dc2626");
    }

    QPainter p(&pix);
    p.setRenderHint(QPainter::Antialiasing);

    p.setPen(Qt::NoPen);
    p.setBrush(bgColor);
    p.drawEllipse(QRectF(0, 0, size, size));

    const qreal cx = size / 2.0;
    const qreal cy = size / 2.0;

    if (tone == ModernDialogTone::Info) {
        const qreal iconSize = size * 0.50;
        const qreal off = (size - iconSize) / 2.0;
        drawFrontBusVector(p, QRectF(off, off, iconSize, iconSize), fgColor);
    } else if (tone == ModernDialogTone::Success) {
        QPen pen(fgColor, 3.2, Qt::SolidLine, Qt::RoundCap, Qt::RoundJoin);
        p.setPen(pen);
        p.setBrush(Qt::NoBrush);
        QPainterPath check;
        check.moveTo(cx - size * 0.17, cy + size * 0.01);
        check.lineTo(cx - size * 0.04, cy + size * 0.14);
        check.lineTo(cx + size * 0.19, cy - size * 0.13);
        p.drawPath(check);
    } else if (tone == ModernDialogTone::Warning) {
        QPen pen(fgColor, 2.8, Qt::SolidLine, Qt::RoundCap, Qt::RoundJoin);
        p.setPen(pen);
        p.setBrush(Qt::NoBrush);
        QPainterPath tri;
        tri.moveTo(cx, cy - size * 0.21);
        tri.lineTo(cx + size * 0.22, cy + size * 0.17);
        tri.lineTo(cx - size * 0.22, cy + size * 0.17);
        tri.closeSubpath();
        p.drawPath(tri);
        p.drawLine(QPointF(cx, cy - size * 0.07), QPointF(cx, cy + size * 0.04));
        p.setPen(Qt::NoPen);
        p.setBrush(fgColor);
        p.drawEllipse(QPointF(cx, cy + size * 0.105), 1.8, 1.8);
    } else if (tone == ModernDialogTone::Error) {
        QPen pen(fgColor, 3.0, Qt::SolidLine, Qt::RoundCap);
        p.setPen(pen);
        const qreal d = size * 0.15;
        p.drawLine(QPointF(cx - d, cy - d), QPointF(cx + d, cy + d));
        p.drawLine(QPointF(cx + d, cy - d), QPointF(cx - d, cy + d));
    } else { // Danger (trash/delete confirm)
        QPen pen(fgColor, 2.2, Qt::SolidLine, Qt::RoundCap, Qt::RoundJoin);
        p.setPen(pen);
        p.setBrush(Qt::NoBrush);
        p.drawLine(QPointF(cx - 10, cy - 7), QPointF(cx + 10, cy - 7));
        p.drawRoundedRect(QRectF(cx - 4, cy - 11, 8, 4), 1.5, 1.5);
        QPainterPath bin;
        bin.moveTo(cx - 8, cy - 7);
        bin.lineTo(cx - 6.5, cy + 10);
        bin.lineTo(cx + 6.5, cy + 10);
        bin.lineTo(cx + 8, cy - 7);
        p.drawPath(bin);
        p.drawLine(QPointF(cx - 3, cy - 2), QPointF(cx - 2.5, cy + 6));
        p.drawLine(QPointF(cx + 3, cy - 2), QPointF(cx + 2.5, cy + 6));
    }

    p.end();
    return pix;
}

static QString modernDialogInputStyle() {
    return "QLineEdit {"
           "  height: 40px;"
           "  padding: 0px 12px;"
           "  font-size: 13.5px;"
           "  border: 1.5px solid #dbe4f0;"
           "  border-radius: 10px;"
           "  background-color: #ffffff;"
           "  color: #1e293b;"
           "}"
           "QLineEdit:focus {"
           "  border: 1.5px solid #4b91ea;"
           "}";
}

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

static QString modernDialogComboStyle() {
    return "QComboBox {"
           "  height: 40px;"
           "  padding: 0px 34px 0px 12px;"
           "  font-size: 13.5px;"
           "  border: 1.5px solid #dbe4f0;"
           "  border-radius: 10px;"
           "  background-color: #ffffff;"
           "  color: #1e293b;"
           "}"
           "QComboBox:focus, QComboBox:on {"
           "  border: 1.5px solid #4b91ea;"
           "}"
           "QComboBox::drop-down {"
           "  subcontrol-origin: padding;"
           "  subcontrol-position: top right;"
           "  width: 34px;"
           "  border: none;"
           "  background: transparent;"
           "}"
           "QComboBox::down-arrow {"
           "  image: url(:/assets/chevron_down.png);"
           "  width: 14px;"
           "  height: 14px;"
           "}"
           "QComboBox QAbstractItemView {"
           "  background-color: #ffffff;"
           "  border: 1px solid #dbe4f0;"
           "  border-radius: 8px;"
           "  selection-background-color: #e3effd;"
           "  selection-color: #0e3a67;"
           "  padding: 4px;"
           "}";
}

static QString modernMainComboStyle(int height = 36) {
    return QString(
        "QComboBox {"
        "  height: %1px;"
        "  border: 1px solid #bcd3e8;"
        "  border-radius: 12px;"
        "  padding: 0 34px 0 12px;"
        "  font-size: 13.5px;"
        "  background-color: #ffffff;"
        "  color: #0c2340;"
        "}"
        "QComboBox:focus, QComboBox:on {"
        "  border: 1.5px solid #3b8bf0;"
        "}"
        "QComboBox::drop-down {"
        "  subcontrol-origin: padding;"
        "  subcontrol-position: top right;"
        "  width: 32px;"
        "  border: none;"
        "  background: transparent;"
        "  border-top-right-radius: 12px;"
        "  border-bottom-right-radius: 12px;"
        "}"
        "QComboBox::drop-down:hover {"
        "  background-color: #e6f1fd;"
        "}"
        "QComboBox::down-arrow {"
        "  image: url(:/assets/chevron_down.png);"
        "  width: 13px;"
        "  height: 13px;"
        "}"
        "QComboBox QAbstractItemView {"
        "  background-color: #ffffff;"
        "  border: 1px solid #bcd3e8;"
        "  border-radius: 10px;"
        "  selection-background-color: #e6f1fd;"
        "  selection-color: #1d6fe0;"
        "  padding: 4px;"
        "}"
    ).arg(height);
}

static void configureModernCombo(QComboBox *cb, int height = 36, int minChars = 14) {
    if (!cb) return;
    cb->setSizeAdjustPolicy(QComboBox::AdjustToMinimumContentsLengthWithIcon);
    cb->setMinimumContentsLength(minChars);
    cb->setStyleSheet(modernMainComboStyle(height));
    if (cb->view()) {
        cb->view()->setTextElideMode(Qt::ElideNone);
        cb->view()->setHorizontalScrollBarPolicy(Qt::ScrollBarAsNeeded);
    }
}

static QString modernDialogPrimaryBtnStyle(const QString &c1 = "#4b91ea", const QString &c2 = "#5ea3f8", const QString &hover = "#3b82f6", const QString &pressed = "#2563eb") {
    return QString(
        "QPushButton {"
        "  background: qlineargradient(x1:0, y1:0, x2:1, y2:0, stop:0 %1, stop:1 %2);"
        "  color: #ffffff;"
        "  font-size: 14px;"
        "  font-weight: 700;"
        "  border-radius: 10px;"
        "  border: none;"
        "  padding: 0px 18px;"
        "}"
        "QPushButton:hover { background: %3; }"
        "QPushButton:pressed { background: %4; }"
    ).arg(c1, c2, hover, pressed);
}

static QString modernDialogSecondaryBtnStyle() {
    return "QPushButton {"
           "  background-color: #f1f5f9;"
           "  color: #475569;"
           "  font-size: 13.5px;"
           "  font-weight: 600;"
           "  border-radius: 10px;"
           "  border: 1px solid #e2e8f0;"
           "  padding: 0px 18px;"
           "}"
           "QPushButton:hover { background-color: #e2e8f0; color: #1e293b; }"
           "QPushButton:pressed { background-color: #cbd5e1; }";
}

static QLabel* createRequiredFieldLabel(const QString& text, QWidget* parent, bool required = true) {
    QString html = required
        ? QString("<span>%1</span><span style='color:#ef4444; font-weight:700;'>*</span>").arg(text)
        : QString("<span>%1</span>").arg(text);
    QLabel *lbl = new QLabel(html, parent);
    lbl->setStyleSheet("font-size: 12.5px; font-weight: 600; color: #334155; background: transparent; border: none;");
    return lbl;
}

static QString modernGenderRadioStyle() {
    return "QRadioButton {"
           "  font-size: 13.5px;"
           "  font-weight: 600;"
           "  color: #1e293b;"
           "  spacing: 8px;"
           "  background: transparent;"
           "}"
           "QRadioButton::indicator {"
           "  width: 17px;"
           "  height: 17px;"
           "  border-radius: 9px;"
           "  border: 2px solid #cbd5e1;"
           "  background-color: #ffffff;"
           "}"
           "QRadioButton::indicator:checked {"
           "  border: 2px solid #3b82f6;"
           "  background-color: #3b82f6;"
           "}";
}

static void attachDobAutoFormat(QLineEdit *edit) {
    if (!edit) return;
    edit->setMaxLength(10);
    edit->setPlaceholderText("DD/MM/YYYY");
    edit->setValidator(new QRegularExpressionValidator(QRegularExpression("^[0-9/]{0,10}$"), edit));

    QObject::connect(edit, &QLineEdit::textEdited, [edit](const QString& text) {
        QString digits;
        for (QChar ch : text) {
            if (ch.isDigit()) digits.append(ch);
        }
        if (digits.length() > 8) digits = digits.left(8);

        QString formatted;
        if (digits.length() > 4) {
            formatted = digits.left(2) + "/" + digits.mid(2, 2) + "/" + digits.mid(4);
        } else if (digits.length() > 2) {
            formatted = digits.left(2) + "/" + digits.mid(2);
        } else {
            formatted = text;
        }

        if ((digits.length() > 2 || text.count('/') > 0) && formatted != text) {
            // Giữ dấu '/' vừa gõ ở vị trí 2 hoặc 5 (VD: "15/" hoặc "15/05/")
            if (text == digits.left(2) + "/" || text == digits.left(2) + "/" + digits.mid(2, 2) + "/") {
                return;
            }
            edit->blockSignals(true);
            edit->setText(formatted);
            edit->setCursorPosition(formatted.length());
            edit->blockSignals(false);
        }
    });
}

static void attachPhoneInputFilter(QLineEdit *edit) {
    if (!edit) return;
    edit->setMaxLength(10);
    edit->setValidator(new QRegularExpressionValidator(QRegularExpression("^[0-9]{0,10}$"), edit));
}

static QLineEdit* createPasswordInput(QWidget *parent, const QString& placeholder, int height = 40, const QString& styleSheet = QString()) {
    QLineEdit *edit = new QLineEdit(parent);
    edit->setFixedHeight(height);
    edit->setEchoMode(QLineEdit::Password);
    edit->setPlaceholderText(placeholder);
    edit->addAction(createLockOutlineIcon(), QLineEdit::LeadingPosition);
    edit->setStyleSheet(styleSheet.isEmpty() ? modernDialogInputStyle() : styleSheet);

    QAction *toggleAct = edit->addAction(createEyeOutlineIcon(false), QLineEdit::TrailingPosition);
    QObject::connect(toggleAct, &QAction::triggered, [edit, toggleAct]() {
        bool show = (edit->echoMode() == QLineEdit::Password);
        edit->setEchoMode(show ? QLineEdit::Normal : QLineEdit::Password);
        toggleAct->setIcon(createEyeOutlineIcon(show));
    });
    return edit;
}

static QHBoxLayout* createGenderRadioRow(QWidget *parent, const QString& initialGender,
                                         QRadioButton*& outMale, QRadioButton*& outFemale) {
    QHBoxLayout *row = new QHBoxLayout();
    row->setSpacing(18);
    outMale = new QRadioButton("Nam", parent);
    outFemale = new QRadioButton("Nữ", parent);
    if (initialGender == "Nữ") outFemale->setChecked(true);
    else outMale->setChecked(true);
    outMale->setCursor(Qt::PointingHandCursor);
    outFemale->setCursor(Qt::PointingHandCursor);
    outMale->setStyleSheet(modernGenderRadioStyle());
    outFemale->setStyleSheet(modernGenderRadioStyle());
    QButtonGroup *group = new QButtonGroup(parent);
    group->addButton(outMale);
    group->addButton(outFemale);

    row->addWidget(createRequiredFieldLabel("Giới tính", parent));
    row->addWidget(outMale);
    row->addWidget(outFemale);
    row->addStretch(1);
    return row;
}

static void applyFadeInAnimation(QWidget *target, int durationMs, qreal startOpacity) {
    if (!target) return;
    QPointer<QWidget> safeTarget(target);
    QGraphicsOpacityEffect *fadeEffect = new QGraphicsOpacityEffect(target);
    target->setGraphicsEffect(fadeEffect);

    QPropertyAnimation *anim = new QPropertyAnimation(fadeEffect, "opacity", target);
    anim->setDuration(durationMs);
    anim->setStartValue(startOpacity);
    anim->setEndValue(1.0);
    anim->setEasingCurve(QEasingCurve::OutCubic);
    QObject::connect(anim, &QPropertyAnimation::finished, [safeTarget]() {
        if (safeTarget) {
            safeTarget->setGraphicsEffect(nullptr);
        }
    });
    anim->start(QAbstractAnimation::DeleteWhenStopped);
}

static void applyTableFontSize(QTableWidget *tbl, int px) {
    if (!tbl) return;
    px = qBound(10, px, 24);
    tbl->setProperty("zoomFontPx", px);
    int rowH = qMax(42, px + 28);
    tbl->verticalHeader()->setDefaultSectionSize(rowH);
    tbl->verticalHeader()->setMinimumSectionSize(rowH);
    tbl->setStyleSheet(QString(
        "QTableWidget {"
        "  background-color: #ffffff;"
        "  border: 1px solid #bcd3e8;"
        "  border-radius: 16px;"
        "  padding: 6px;"
        "  font-size: %1px;"
        "  color: #0c2340;"
        "  outline: none;"
        "  selection-background-color: #eef8fe;"
        "  selection-color: #0c2340;"
        "}"
        "QHeaderView { background-color: transparent; border: none; }"
        "QTableCornerButton::section { background-color: transparent; border: none; }"
        "QHeaderView::section {"
        "  background-color: #ffffff;"
        "  color: #46607c;"
        "  font-weight: 700;"
        "  font-size: %2px;"
        "  border: none;"
        "  border-bottom: 1px solid #bcd3e8;"
        "  padding: 9px 10px;"
        "}"
        "QTableWidget::item {"
        "  padding: 0 10px;"
        "  border-bottom: 1px solid #e6f1fd;"
        "}"
        "QTableWidget::item:hover {"
        "  background-color: #eef8fe;"
        "}"
        "QScrollBar:vertical { border: none; background: transparent; width: 8px; margin: 4px 2px; }"
        "QScrollBar::handle:vertical { background: #cfe4f7; border-radius: 4px; min-height: 28px; }"
        "QScrollBar::handle:vertical:hover { background: #7dd3fc; }"
        "QScrollBar::add-line:vertical, QScrollBar::sub-line:vertical { height: 0px; border: none; background: none; }"
        "QScrollBar::add-page:vertical, QScrollBar::sub-page:vertical { background: none; }"
        "QScrollBar:horizontal { border: none; background: transparent; height: 8px; margin: 2px 4px; }"
        "QScrollBar::handle:horizontal { background: #cfe4f7; border-radius: 4px; min-width: 28px; }"
        "QScrollBar::handle:horizontal:hover { background: #7dd3fc; }"
        "QScrollBar::add-line:horizontal, QScrollBar::sub-line:horizontal { width: 0px; border: none; background: none; }"
        "QScrollBar::add-page:horizontal, QScrollBar::sub-page:horizontal { background: none; }"
    ).arg(px).arg(qMax(10, px - 2)));
}

class TableZoomFilter : public QObject {
public:
    explicit TableZoomFilter(QTableWidget *table) : QObject(table), tbl(table) {
        if (tbl) {
            tbl->setProperty("zoomFontPx", 13);
            tbl->viewport()->installEventFilter(this);
        }
    }

protected:
    bool eventFilter(QObject *obj, QEvent *event) override {
        if (tbl && obj == tbl->viewport() && event->type() == QEvent::Wheel) {
            QWheelEvent *we = static_cast<QWheelEvent*>(event);
            if (we->modifiers() & Qt::ControlModifier) {
                int cur = tbl->property("zoomFontPx").toInt();
                if (cur <= 0) cur = 13;
                int delta = (we->angleDelta().y() > 0) ? 1 : -1;
                applyTableFontSize(tbl, cur + delta);
                return true;
            }
        }
        return QObject::eventFilter(obj, event);
    }

private:
    QTableWidget *tbl;
};

static void installTableZoom(QTableWidget *tbl) {
    if (!tbl) return;
    new TableZoomFilter(tbl);
    if (tbl->toolTip().isEmpty()) {
        tbl->setToolTip("Mẹo: Giữ Ctrl + Lăn chuột để phóng to/thu nhỏ chữ trong bảng, hoặc bấm 'Phóng to bảng'");
    }
}

static QPushButton* createExpandTableButton(QWidget *parent = nullptr) {
    QPushButton *btn = new QPushButton("Phóng to bảng", parent);
    btn->setCursor(Qt::PointingHandCursor);
    btn->setToolTip("Mở bảng ở cửa sổ lớn (có thể phóng to toàn màn hình và chỉnh cỡ chữ)");
    btn->setStyleSheet(
        "QPushButton {"
        "  background-color: #ffffff;"
        "  color: #334155;"
        "  border: 1px solid #cbd5e1;"
        "  border-radius: 8px;"
        "  font-size: 12px;"
        "  font-weight: 600;"
        "  padding: 5px 12px;"
        "}"
        "QPushButton:hover { background-color: #f0f9ff; color: #0284c7; border-color: #bae6fd; }"
    );
    return btn;
}

static void showExpandedTableDialog(QWidget *parent, QTableWidget *sourceTable, const QString &title) {
    if (!sourceTable) return;

    QDialog dlg(parent);
    dlg.setWindowTitle(title + " - Chế độ xem phóng to");
    dlg.setWindowFlags(Qt::Window | Qt::WindowMinimizeButtonHint | Qt::WindowMaximizeButtonHint | Qt::WindowCloseButtonHint);
    dlg.resize(1180, 720);
    dlg.setStyleSheet("QDialog { background-color: #eaf4fd; }");

    QVBoxLayout *mainLay = new QVBoxLayout(&dlg);
    mainLay->setContentsMargins(24, 20, 24, 20);
    mainLay->setSpacing(16);

    // Thanh công cụ trên cùng
    QHBoxLayout *topBar = new QHBoxLayout();
    topBar->setSpacing(10);

    QLabel *lblTitle = new QLabel(title, &dlg);
    lblTitle->setStyleSheet("font-size: 16px; font-weight: 700; color: #0e3a67;");
    topBar->addWidget(lblTitle);
    topBar->addStretch(1);

    QLineEdit *txtFilter = new QLineEdit(&dlg);
    txtFilter->setPlaceholderText("Lọc nhanh trong bảng...");
    txtFilter->addAction(createSearchOutlineIcon(), QLineEdit::LeadingPosition);
    txtFilter->setFixedWidth(250);
    txtFilter->setStyleSheet("QLineEdit { height: 32px; padding: 0 10px 0 4px; border: 1px solid #cfe4f7; border-radius: 8px; background: #ffffff; font-size: 13px; } QLineEdit:focus { border-color: #0ea5e9; }");
    topBar->addWidget(txtFilter);

    QString zoomBtnStyle =
        "QPushButton { background-color: #ffffff; color: #334155; border: 1px solid #cfe4f7; border-radius: 8px; font-weight: 600; font-size: 12px; padding: 5px 11px; }"
        "QPushButton:hover { background-color: #f0f9ff; border-color: #7dd3fc; }";

    QPushButton *btnZoomOut = new QPushButton("A-", &dlg);
    btnZoomOut->setCursor(Qt::PointingHandCursor);
    btnZoomOut->setStyleSheet(zoomBtnStyle);

    QPushButton *btnZoomReset = new QPushButton("100%", &dlg);
    btnZoomReset->setCursor(Qt::PointingHandCursor);
    btnZoomReset->setStyleSheet(zoomBtnStyle);

    QPushButton *btnZoomIn = new QPushButton("A+", &dlg);
    btnZoomIn->setCursor(Qt::PointingHandCursor);
    btnZoomIn->setStyleSheet(zoomBtnStyle);

    QPushButton *btnMaximize = new QPushButton("Toàn màn hình", &dlg);
    btnMaximize->setCursor(Qt::PointingHandCursor);
    btnMaximize->setStyleSheet(
        "QPushButton { background-color: #0ea5e9; color: #ffffff; border: none; border-radius: 8px; font-weight: 600; font-size: 12px; padding: 6px 14px; }"
        "QPushButton:hover { background-color: #0284c7; }"
    );

    QPushButton *btnClose = new QPushButton("Đóng", &dlg);
    btnClose->setCursor(Qt::PointingHandCursor);
    btnClose->setStyleSheet(zoomBtnStyle);

    topBar->addWidget(btnZoomOut);
    topBar->addWidget(btnZoomReset);
    topBar->addWidget(btnZoomIn);
    topBar->addWidget(btnMaximize);
    topBar->addWidget(btnClose);
    mainLay->addLayout(topBar);

    QTableWidget *zoomTbl = new QTableWidget(&dlg);
    applyCleanTableStyle(zoomTbl, 42);

    // Xác định danh sách cột cần hiển thị (bỏ qua cột "Thao tác" dạng nút bấm)
    QVector<int> colMap;
    QStringList headers;
    for (int c = 0; c < sourceTable->columnCount(); c++) {
        if (sourceTable->isColumnHidden(c)) continue;
        QTableWidgetItem *hdr = sourceTable->horizontalHeaderItem(c);
        QString hText = hdr ? hdr->text() : QString("Cột %1").arg(c + 1);
        if (hText == "Thao tác") continue;
        colMap.append(c);
        headers.append(hText);
    }

    zoomTbl->setColumnCount(colMap.size());
    zoomTbl->setHorizontalHeaderLabels(headers);
    for (int dc = 0; dc < colMap.size(); dc++) {
        int sc = colMap[dc];
        if (QTableWidgetItem *srcHdr = sourceTable->horizontalHeaderItem(sc)) {
            if (QTableWidgetItem *dstHdr = zoomTbl->horizontalHeaderItem(dc)) {
                dstHdr->setTextAlignment(static_cast<Qt::Alignment>(srcHdr->textAlignment()));
            }
        }
        QAbstractItemDelegate *colDel = sourceTable->itemDelegateForColumn(sc);
        if (dynamic_cast<RankMedalDelegate*>(colDel)) {
            zoomTbl->setItemDelegateForColumn(dc, new RankMedalDelegate(zoomTbl));
        } else if (dynamic_cast<MetricBarDelegate*>(colDel)) {
            zoomTbl->setItemDelegateForColumn(dc, new MetricBarDelegate(zoomTbl));
        }
    }

    int destRow = 0;
    for (int r = 0; r < sourceTable->rowCount(); r++) {
        if (sourceTable->isRowHidden(r)) continue;
        zoomTbl->insertRow(destRow);
        for (int dc = 0; dc < colMap.size(); dc++) {
            int sc = colMap[dc];
            QTableWidgetItem *srcItem = sourceTable->item(r, sc);
            QTableWidgetItem *newItem = nullptr;
            if (srcItem && (!srcItem->text().isEmpty() || srcItem->data(Qt::UserRole).isValid())) {
                newItem = new QTableWidgetItem(srcItem->text());
                newItem->setTextAlignment(static_cast<Qt::Alignment>(srcItem->textAlignment()));
                newItem->setFont(srcItem->font());
                newItem->setForeground(srcItem->foreground());
                if (srcItem->data(Qt::UserRole).isValid()) {
                    newItem->setData(Qt::UserRole, srcItem->data(Qt::UserRole));
                }
                if (srcItem->data(Qt::UserRole + 1).isValid()) {
                    newItem->setData(Qt::UserRole + 1, srcItem->data(Qt::UserRole + 1));
                }
            } else if (QWidget *cw = sourceTable->cellWidget(r, sc)) {
                QList<QLabel*> lbls = cw->findChildren<QLabel*>();
                QStringList parts;
                for (QLabel *l : lbls) {
                    if (!l->text().trimmed().isEmpty()) parts << l->text().trimmed();
                }
                newItem = new QTableWidgetItem(parts.join(" → "));
                newItem->setTextAlignment(parts.size() > 1 ? (Qt::AlignLeft | Qt::AlignVCenter) : Qt::AlignCenter);
                QFont f = newItem->font();
                f.setWeight(QFont::DemiBold);
                newItem->setFont(f);
            } else {
                newItem = new QTableWidgetItem("");
            }
            zoomTbl->setItem(destRow, dc, newItem);
        }
        destRow++;
    }

    applyTableFontSize(zoomTbl, 15);
    installTableZoom(zoomTbl);
    zoomTbl->horizontalHeader()->setStretchLastSection(false);
    for (int dc = 0; dc < colMap.size(); dc++) {
        int sc = colMap[dc];
        QHeaderView::ResizeMode mode = sourceTable->horizontalHeader()->sectionResizeMode(sc);
        if (mode == QHeaderView::Stretch) {
            zoomTbl->horizontalHeader()->setSectionResizeMode(dc, QHeaderView::Stretch);
        } else {
            zoomTbl->horizontalHeader()->setSectionResizeMode(dc, QHeaderView::Interactive);
            int w = qMax(76, sourceTable->columnWidth(sc) + 16);
            if (dynamic_cast<MetricBarDelegate*>(sourceTable->itemDelegateForColumn(sc))) {
                w = qMax(w, 200);
            }
            zoomTbl->setColumnWidth(dc, w);
        }
    }

    mainLay->addWidget(zoomTbl, 1);

    QLabel *lblHint = new QLabel(QString("Hiển thị %1 dòng | Mẹo: Kéo viền cột để chỉnh độ rộng, hoặc giữ Ctrl + Lăn chuột để phóng to/thu nhỏ cỡ chữ.").arg(destRow), &dlg);
    lblHint->setStyleSheet("color: #64748b; font-size: 12px;");
    mainLay->addWidget(lblHint);

    QObject::connect(txtFilter, &QLineEdit::textChanged, [zoomTbl](const QString& q) {
        QString query = q.trimmed().toLower();
        for (int r = 0; r < zoomTbl->rowCount(); r++) {
            bool match = query.isEmpty();
            if (!match) {
                for (int c = 0; c < zoomTbl->columnCount(); c++) {
                    QTableWidgetItem *it = zoomTbl->item(r, c);
                    if (it && it->text().toLower().contains(query)) {
                        match = true;
                        break;
                    }
                }
            }
            zoomTbl->setRowHidden(r, !match);
        }
    });

    QObject::connect(btnZoomOut, &QPushButton::clicked, [zoomTbl]() {
        applyTableFontSize(zoomTbl, zoomTbl->property("zoomFontPx").toInt() - 2);
    });
    QObject::connect(btnZoomReset, &QPushButton::clicked, [zoomTbl]() {
        applyTableFontSize(zoomTbl, 15);
    });
    QObject::connect(btnZoomIn, &QPushButton::clicked, [zoomTbl]() {
        applyTableFontSize(zoomTbl, zoomTbl->property("zoomFontPx").toInt() + 2);
    });
    QObject::connect(btnMaximize, &QPushButton::clicked, [&dlg, btnMaximize]() {
        if (dlg.isMaximized()) {
            dlg.showNormal();
            btnMaximize->setText("⛶ Toàn màn hình");
        } else {
            dlg.showMaximized();
            btnMaximize->setText("🗗 Thu nhỏ cửa sổ");
        }
    });
    QObject::connect(btnClose, &QPushButton::clicked, &dlg, &QDialog::accept);

    dlg.exec();
}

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

static void showModernAlert(QWidget *parent, ModernDialogTone tone, const QString &title, const QString &message, const QString &btnText = "Đã hiểu") {
    ModernDialogBase dlg(parent, 400);
    dlg.addHeaderBadgeAndTitle(tone, title);

    QVBoxLayout *lay = dlg.bodyLayout();
    lay->addSpacing(10);

    QLabel *lblMsg = new QLabel(message, dlg.cardWidget());
    lblMsg->setAlignment(Qt::AlignCenter);
    lblMsg->setWordWrap(true);
    lblMsg->setStyleSheet("font-size: 13.5px; color: #475569; line-height: 1.45; background: transparent; border: none;");
    lay->addWidget(lblMsg);

    lay->addSpacing(22);

    QPushButton *btnOk = new QPushButton(btnText, dlg.cardWidget());
    btnOk->setFixedHeight(42);
    btnOk->setCursor(Qt::PointingHandCursor);
    if (tone == ModernDialogTone::Success) {
        btnOk->setStyleSheet(modernDialogPrimaryBtnStyle("#10b981", "#059669", "#047857", "#065f46"));
    } else if (tone == ModernDialogTone::Warning) {
        btnOk->setStyleSheet(modernDialogPrimaryBtnStyle("#f59e0b", "#d97706", "#b45309", "#92400e"));
    } else if (tone == ModernDialogTone::Error || tone == ModernDialogTone::Danger) {
        btnOk->setStyleSheet(modernDialogPrimaryBtnStyle("#ef4444", "#dc2626", "#b91c1c", "#991b1b"));
    } else {
        btnOk->setStyleSheet(modernDialogPrimaryBtnStyle());
    }
    btnOk->setDefault(true);
    QObject::connect(btnOk, &QPushButton::clicked, &dlg, &QDialog::accept);
    lay->addWidget(btnOk);

    dlg.exec();
}

static bool showModernConfirm(QWidget *parent, ModernDialogTone tone, const QString &title, const QString &message, const QString &confirmText = "Xác nhận", const QString &cancelText = "Hủy bỏ") {
    ModernDialogBase dlg(parent, 410);
    dlg.addHeaderBadgeAndTitle(tone, title);

    QVBoxLayout *lay = dlg.bodyLayout();
    lay->addSpacing(10);

    QLabel *lblMsg = new QLabel(message, dlg.cardWidget());
    lblMsg->setAlignment(Qt::AlignCenter);
    lblMsg->setWordWrap(true);
    lblMsg->setStyleSheet("font-size: 13.5px; color: #475569; line-height: 1.45; background: transparent; border: none;");
    lay->addWidget(lblMsg);

    lay->addSpacing(22);

    QHBoxLayout *btnRow = new QHBoxLayout();
    btnRow->setSpacing(10);

    QPushButton *btnCancel = new QPushButton(cancelText, dlg.cardWidget());
    btnCancel->setFixedHeight(42);
    btnCancel->setAutoDefault(false);
    btnCancel->setCursor(Qt::PointingHandCursor);
    btnCancel->setStyleSheet(modernDialogSecondaryBtnStyle());

    QPushButton *btnOk = new QPushButton(confirmText, dlg.cardWidget());
    btnOk->setFixedHeight(42);
    btnOk->setCursor(Qt::PointingHandCursor);
    if (tone == ModernDialogTone::Danger || tone == ModernDialogTone::Error) {
        btnOk->setStyleSheet(modernDialogPrimaryBtnStyle("#ef4444", "#dc2626", "#b91c1c", "#991b1b"));
    } else {
        btnOk->setStyleSheet(modernDialogPrimaryBtnStyle());
    }
    btnOk->setDefault(true);

    QObject::connect(btnCancel, &QPushButton::clicked, &dlg, &QDialog::reject);
    QObject::connect(btnOk, &QPushButton::clicked, &dlg, &QDialog::accept);

    btnRow->addWidget(btnCancel, 1);
    btnRow->addWidget(btnOk, 1);
    lay->addLayout(btnRow);

    return dlg.exec() == QDialog::Accepted;
}

static void showTicketReceiptDialog(QWidget *parent, const QString &title, const QString &subtitle,
                                    const QVector<QPair<QString, QString>> &details, const QString &totalText) {
    ModernDialogBase dlg(parent, 430);
    dlg.addHeaderBadgeAndTitle(ModernDialogTone::Success, title, subtitle);

    QVBoxLayout *lay = dlg.bodyLayout();
    lay->addSpacing(18);

    QFrame *ticketBox = new QFrame(dlg.cardWidget());
    ticketBox->setObjectName("ticketSummaryBox");
    ticketBox->setStyleSheet(
        "QFrame#ticketSummaryBox {"
        "  background-color: #f8fafc;"
        "  border: 1px solid #e2e8f0;"
        "  border-radius: 14px;"
        "}"
    );
    QVBoxLayout *boxLay = new QVBoxLayout(ticketBox);
    boxLay->setContentsMargins(16, 14, 16, 14);
    boxLay->setSpacing(10);

    for (int i = 0; i < details.size(); i++) {
        QHBoxLayout *row = new QHBoxLayout();
        row->setSpacing(8);

        QLabel *k = new QLabel(details[i].first, ticketBox);
        k->setStyleSheet("font-size: 13px; color: #64748b; background: transparent; border: none;");

        QLabel *v = new QLabel(details[i].second, ticketBox);
        v->setAlignment(Qt::AlignRight | Qt::AlignVCenter);
        v->setWordWrap(true);
        if (i == 0) {
            v->setStyleSheet(
                "font-size: 12.5px; font-weight: 700; color: #0369a1; "
                "background-color: #e0f2fe; padding: 3px 10px; border-radius: 8px; border: none;"
            );
        } else {
            v->setStyleSheet("font-size: 13px; font-weight: 700; color: #0f172a; background: transparent; border: none;");
        }

        row->addWidget(k);
        row->addStretch(1);
        row->addWidget(v);
        boxLay->addLayout(row);
    }

    QFrame *dashLine = new QFrame(ticketBox);
    dashLine->setFixedHeight(1);
    dashLine->setStyleSheet("border: none; border-top: 1px dashed #cbd5e1; background: transparent;");
    boxLay->addWidget(dashLine);

    QHBoxLayout *totalRow = new QHBoxLayout();
    QLabel *lblTotalKey = new QLabel("Thành tiền", ticketBox);
    lblTotalKey->setStyleSheet("font-size: 13.5px; font-weight: 600; color: #334155; background: transparent; border: none;");
    QLabel *lblTotalVal = new QLabel(totalText, ticketBox);
    lblTotalVal->setStyleSheet("font-size: 17px; font-weight: 800; color: #059669; background: transparent; border: none;");
    totalRow->addWidget(lblTotalKey);
    totalRow->addStretch(1);
    totalRow->addWidget(lblTotalVal);
    boxLay->addLayout(totalRow);

    lay->addWidget(ticketBox);
    lay->addSpacing(20);

    QPushButton *btnDone = new QPushButton(QString::fromUtf8("Hoàn tất  \u2713"), dlg.cardWidget());
    btnDone->setFixedHeight(44);
    btnDone->setCursor(Qt::PointingHandCursor);
    btnDone->setStyleSheet(modernDialogPrimaryBtnStyle());
    btnDone->setDefault(true);
    QObject::connect(btnDone, &QPushButton::clicked, &dlg, &QDialog::accept);
    lay->addWidget(btnDone);

    dlg.addBusFooterDivider("Chúc bạn có một chuyến đi an toàn và thoải mái!");
    dlg.exec();
}

static QString showSingleTextPromptDialog(QWidget *parent, const QString &title, const QString &subtitle,
                                          const QString &fieldLabel, const QString &placeholder,
                                          const QString &defaultVal, bool destructive, bool *okOut) {
    ModernDialogBase dlg(parent, 410);
    dlg.addHeaderBadgeAndTitle(destructive ? ModernDialogTone::Danger : ModernDialogTone::Info, title, subtitle);

    QVBoxLayout *lay = dlg.bodyLayout();
    lay->addSpacing(18);

    QLabel *lblField = new QLabel(fieldLabel, dlg.cardWidget());
    lblField->setStyleSheet("font-size: 12.5px; font-weight: 600; color: #334155; background: transparent; border: none;");
    lay->addWidget(lblField);
    lay->addSpacing(6);

    QLineEdit *txt = new QLineEdit(defaultVal, dlg.cardWidget());
    txt->setPlaceholderText(placeholder);
    txt->setStyleSheet(modernDialogInputStyle());
    lay->addWidget(txt);

    lay->addSpacing(20);

    QHBoxLayout *btnRow = new QHBoxLayout();
    btnRow->setSpacing(10);

    QPushButton *btnCancel = new QPushButton("Hủy bỏ", dlg.cardWidget());
    btnCancel->setFixedHeight(42);
    btnCancel->setAutoDefault(false);
    btnCancel->setCursor(Qt::PointingHandCursor);
    btnCancel->setStyleSheet(modernDialogSecondaryBtnStyle());

    QPushButton *btnOk = new QPushButton(destructive ? "Xác nhận xóa" : "Lưu thay đổi", dlg.cardWidget());
    btnOk->setFixedHeight(42);
    btnOk->setCursor(Qt::PointingHandCursor);
    btnOk->setStyleSheet(destructive
        ? modernDialogPrimaryBtnStyle("#ef4444", "#dc2626", "#b91c1c", "#991b1b")
        : modernDialogPrimaryBtnStyle());
    btnOk->setDefault(true);

    QObject::connect(btnCancel, &QPushButton::clicked, &dlg, &QDialog::reject);
    QObject::connect(btnOk, &QPushButton::clicked, &dlg, &QDialog::accept);
    QObject::connect(txt, &QLineEdit::returnPressed, &dlg, &QDialog::accept);

    btnRow->addWidget(btnCancel, 1);
    btnRow->addWidget(btnOk, 1);
    lay->addLayout(btnRow);

    bool accepted = (dlg.exec() == QDialog::Accepted);
    if (okOut) *okOut = accepted;
    return accepted ? txt->text() : QString();
}

QWidget* MainWindow::createBadgeWidget(const QString& text, const QString& bgColor, const QString& textColor) {
    QWidget *w = new QWidget();
    QHBoxLayout *lay = new QHBoxLayout(w);
    lay->setContentsMargins(4, 2, 4, 2);
    lay->setSpacing(0);
    lay->setAlignment(Qt::AlignCenter);

    QLabel *lbl = new QLabel(text, w);
    lbl->setAlignment(Qt::AlignCenter);
    lbl->setStyleSheet(QString(
        "background-color: %1;"
        "color: %2;"
        "font-weight: 600;"
        "font-size: 12px;"
        "padding: 3px 10px;"
        "border-radius: 10px;"
    ).arg(bgColor, textColor));

    lay->addWidget(lbl);
    return w;
}

static QWidget* createRowEditDeleteWidget(const QString& editTip, const QString& delTip, QPushButton*& outEdit, QPushButton*& outDel) {
    QWidget *w = new QWidget();
    QHBoxLayout *lay = new QHBoxLayout(w);
    lay->setContentsMargins(4, 2, 4, 2);
    lay->setSpacing(4);
    lay->setAlignment(Qt::AlignCenter);

    outEdit = new HoverIconButton(
        createEditOutlineIcon(QColor("#64748b")),
        createEditOutlineIcon(QColor("#0284c7")),
        "#f0f9ff",
        w
    );
    outEdit->setToolTip(editTip);

    outDel = new HoverIconButton(
        createTrashOutlineIcon(QColor("#64748b")),
        createTrashOutlineIcon(QColor("#dc2626")),
        "#fef2f2",
        w
    );
    outDel->setToolTip(delTip);

    lay->addWidget(outEdit);
    lay->addWidget(outDel);
    return w;
}

QWidget* MainWindow::createActionWidget(const QString& itemId, bool isRoute) {
    QPushButton *btnEdit = nullptr;
    QPushButton *btnDel = nullptr;
    QWidget *w = createRowEditDeleteWidget("Chỉnh sửa", "Xóa", btnEdit, btnDel);

    if (isRoute) {
        connect(btnEdit, &QPushButton::clicked, [this, itemId]() { onEditRouteDirect(itemId); });
        connect(btnDel, &QPushButton::clicked, [this, itemId]() { onDeleteRouteDirect(itemId); });
    } else {
        connect(btnEdit, &QPushButton::clicked, [this, itemId]() { onEditBusDirect(itemId); });
        connect(btnDel, &QPushButton::clicked, [this, itemId]() { onDeleteBusDirect(itemId); });
    }

    return w;
}

QWidget* MainWindow::createAccountActionWidget(const QString& username) {
    QPushButton *btnEdit = nullptr;
    QPushButton *btnDel = nullptr;
    QWidget *w = createRowEditDeleteWidget("Chỉnh sửa tài khoản", "Xóa tài khoản", btnEdit, btnDel);

    connect(btnEdit, &QPushButton::clicked, [this, username]() { onEditAccountDirect(username); });
    connect(btnDel, &QPushButton::clicked, [this, username]() { onDeleteAccountDirect(username); });

    return w;
}

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent), currentAccount(nullptr), btnPriority(nullptr), skyHeroStack(nullptr),
      lblCityEmpty(nullptr), txtSearchCityRoute(nullptr),
      cityFilterMode(0), lblCityPriceBanner(nullptr), lblCityStubCode(nullptr), lblCityStubPath(nullptr),
      lblCityTicketRule(nullptr), lblCityRouteHoursNote(nullptr), lblCityOrderLeft(nullptr), lblCityOrderSummary(nullptr),
      lblCityNeedHint(nullptr),
      cityStopsCard(nullptr), lblCityStopsTitle(nullptr), lblCityStopsCount(nullptr),
      btnCityDirOutbound(nullptr), btnCityDirReturn(nullptr), cityStopsDirection(0),
      cityStopsListLayout(nullptr), lblCitySumDist(nullptr), lblCitySumHours(nullptr), lblCitySumCount(nullptr),
      cbIntercityTrips(nullptr), lblTripRouteVal(nullptr), lblTripPlateVal(nullptr),
      lblTripSeatsVal(nullptr), seatChipsContainer(nullptr), seatChipsLayout(nullptr),
      lblInterPriceLabel(nullptr), lblInterTicketPrice(nullptr), lblInterTotalPrice(nullptr),
      txtSearchPhone(nullptr), btnSearchPhone(nullptr), cbLookupSort(nullptr),
      lblCancelStatus(nullptr), txtScanTicketId(nullptr), cbScanRouteId(nullptr), btnScanTicket(nullptr), lblScanStatus(nullptr),
      tblAdminAccounts(nullptr), tblAdminPriority(nullptr), currentAdminTab(0),
      btnNavRoutes(nullptr), btnNavBuses(nullptr), btnNavDrivers(nullptr), btnNavAccounts(nullptr), btnNavPriority(nullptr),
      txtSearchAdmin(nullptr), btnAddAdmin(nullptr), btnRemoveAdmin(nullptr),
      stackAdmin(nullptr), lblAdminFooter(nullptr),
      lblStatsDate(nullptr), chartRevShare(nullptr), chartTopRoutes(nullptr), statsStack(nullptr),
      btnRefreshAnalytics(nullptr) {
    setWindowTitle("HỆ THỐNG QUẢN LÝ BÁN VÉ XE BUS ĐÀ NẴNG - PBL2");
    resize(1260, 780);

    detectDataFiles();
    loadData();
    setupUI();
}

MainWindow::~MainWindow() {}

void MainWindow::closeEvent(QCloseEvent *event) {
    saveData();
    event->accept();
}

void MainWindow::detectDataFiles() {
    if (QFile::exists("data/routes.txt")) {
        routeFile = "data/routes.txt";
        busFile = "data/buses.txt";
        tripFile = "data/trips.txt";
        ticketFile = "data/tickets.txt";
        accountFile = "data/accounts.txt";
        accountAltFile = "data/account.txt";
    } else if (QFile::exists("../../data/routes.txt")) {
        routeFile = "../../data/routes.txt";
        busFile = "../../data/buses.txt";
        tripFile = "../../data/trips.txt";
        ticketFile = "../../data/tickets.txt";
        accountFile = "../../data/accounts.txt";
        accountAltFile = "../../data/account.txt";
    } else if (QFile::exists("../data/routes.txt")) {
        routeFile = "../data/routes.txt";
        busFile = "../data/buses.txt";
        tripFile = "../data/trips.txt";
        ticketFile = "../data/tickets.txt";
        accountFile = "../data/accounts.txt";
        accountAltFile = "../data/account.txt";
    } else {
        routeFile = "../../data/routes.txt";
        busFile = "../../data/buses.txt";
        tripFile = "../../data/trips.txt";
        ticketFile = "../../data/tickets.txt";
        accountFile = "../../data/accounts.txt";
        accountAltFile = "../../data/account.txt";
    }
}

void MainWindow::loadData() {
    FileManager::loadRoutes(routeMgr, routeFile);
    FileManager::loadBuses(busMgr, busFile);
    FileManager::loadTrips(tripMgr, tripFile);
    FileManager::loadTickets(ticketMgr, ticketFile);
    FileManager::loadAccounts(accMgr, accountFile);
    if (accMgr.getAccountList().isEmpty()) {
        FileManager::loadAccounts(accMgr, accountAltFile);
    }

    if (accMgr.getAccountList().isEmpty()) {
        accMgr.addAccount(Account("admin", "admin123", UserRole::ADMIN, "Quản Trị Viên Hệ Thống", "Nam", "01/01/1990", "0905000001"));
        accMgr.addAccount(Account("nv_mai", "mai123", UserRole::STAFF, "Nguyễn Thị Mai", "Nữ", "12/04/1995", "0905123456"));
        accMgr.addAccount(Account("nv_nam", "nam123", UserRole::STAFF, "Lê Hoàng Nam", "Nam", "08/09/1994", "0905888999"));
        accMgr.addAccount(Account("khach_bao", "bao123", UserRole::USER, "Trần Quốc Bảo", "Nam", "15/05/2000", "0914987654"));
        accMgr.addAccount(Account("khach_tuan", "tuan123", UserRole::USER, "Phạm Văn Tuấn", "Nam", "20/08/1999", "0935112233"));
        FileManager::saveAccounts(accMgr, accountFile);
        FileManager::saveAccounts(accMgr, accountAltFile);
    }
}

void MainWindow::saveData() {
    FileManager::saveRoutes(routeMgr, routeFile);
    FileManager::saveBuses(busMgr, busFile);
    FileManager::saveTrips(tripMgr, tripFile);
    FileManager::saveTickets(ticketMgr, ticketFile);
    FileManager::saveAccounts(accMgr, accountFile);
    FileManager::saveAccounts(accMgr, accountAltFile);
}

void MainWindow::setupUI() {
    rootStack = new QStackedWidget(this);
    setCentralWidget(rootStack);

    pageLogin = createLoginPage();
    pageMainApp = createMainAppPage();

    rootStack->addWidget(pageLogin);
    rootStack->addWidget(pageMainApp);

    rootStack->setCurrentWidget(pageLogin);
}

QWidget* MainWindow::createLoginPage() {
    LoginBackgroundWidget *page = new LoginBackgroundWidget(this);

    QHBoxLayout *pageLayout = new QHBoxLayout(page);
    pageLayout->setContentsMargins(32, 24, 32, 24);
    pageLayout->setSpacing(0);

    // Leave left side clear so the bus illustration background remains unobstructed
    pageLayout->addStretch(9);

    QFrame *card = new QFrame(page);
    card->setObjectName("loginCardFrame");
    card->setFixedWidth(430);
    card->setStyleSheet(
        "QFrame#loginCardFrame {"
        "  background-color: rgba(255, 255, 255, 0.96);"
        "  border: 1px solid rgba(255, 255, 255, 0.95);"
        "  border-radius: 22px;"
        "}"
    );

    QGraphicsDropShadowEffect *cardShadow = new QGraphicsDropShadowEffect(card);
    cardShadow->setBlurRadius(38);
    cardShadow->setOffset(0, 12);
    cardShadow->setColor(QColor(15, 35, 66, 42));
    card->setGraphicsEffect(cardShadow);

    QVBoxLayout *formLay = new QVBoxLayout(card);
    formLay->setContentsMargins(38, 40, 38, 32);
    formLay->setSpacing(0);

    QLabel *lblBusBadge = new QLabel(card);
    lblBusBadge->setFixedSize(72, 72);
    lblBusBadge->setAlignment(Qt::AlignCenter);
    lblBusBadge->setStyleSheet("background: transparent; border: none;");
    lblBusBadge->setPixmap(createLoginBusBadgePixmap(72));
    formLay->addWidget(lblBusBadge, 0, Qt::AlignHCenter);

    formLay->addSpacing(18);

    QLabel *lblFormTitle = new QLabel("Đăng nhập hệ thống", card);
    lblFormTitle->setAlignment(Qt::AlignCenter);
    lblFormTitle->setStyleSheet(
        "font-size: 23px; font-weight: 700; color: #0c2340; "
        "border: none; background: transparent;"
    );
    formLay->addWidget(lblFormTitle);

    formLay->addSpacing(6);

    QLabel *lblSubtitle = new QLabel("Vui lòng nhập thông tin tài khoản của bạn", card);
    lblSubtitle->setAlignment(Qt::AlignCenter);
    lblSubtitle->setStyleSheet(
        "font-size: 13px; font-weight: 400; color: #46607c; "
        "border: none; background: transparent;"
    );
    formLay->addWidget(lblSubtitle);

    formLay->addSpacing(26);

    const QString inputStyle =
        "QLineEdit {"
        "  padding: 0px 12px;"
        "  font-size: 14px;"
        "  border: 1.5px solid #bcd3e8;"
        "  border-radius: 12px;"
        "  background-color: #ffffff;"
        "  color: #0c2340;"
        "}"
        "QLineEdit:focus {"
        "  border: 1.5px solid #3b8bf0;"
        "  background-color: #ffffff;"
        "}";

    txtLoginUser = new QLineEdit(card);
    txtLoginUser->setFixedHeight(46);
    txtLoginUser->setPlaceholderText("Tên đăng nhập");
    txtLoginUser->addAction(createUserOutlineIcon(QColor("#46607c")), QLineEdit::LeadingPosition);
    txtLoginUser->setStyleSheet(inputStyle);
    formLay->addWidget(txtLoginUser);

    formLay->addSpacing(14);

    txtLoginPass = createPasswordInput(card, "Mật khẩu", 46, inputStyle);
    formLay->addWidget(txtLoginPass);

    formLay->addSpacing(10);

    lblLoginError = new QLabel(card);
    lblLoginError->setAlignment(Qt::AlignCenter);
    lblLoginError->setWordWrap(true);
    lblLoginError->setStyleSheet(
        "color: #dc2626; background-color: #fef2f2; border: 1px solid #fecaca; "
        "border-radius: 10px; padding: 7px 10px; font-weight: 600; font-size: 12px; margin-bottom: 4px;"
    );
    lblLoginError->hide();
    formLay->addWidget(lblLoginError);

    formLay->addSpacing(8);

    QPushButton *btnLogin = new QPushButton(QString::fromUtf8("Đăng nhập  \u203A"), card);
    btnLogin->setFixedHeight(46);
    btnLogin->setCursor(Qt::PointingHandCursor);
    btnLogin->setStyleSheet(
        "QPushButton {"
        "  background-color: #1d6fe0;"
        "  color: #ffffff;"
        "  font-size: 15px;"
        "  font-weight: 700;"
        "  border-radius: 23px;"
        "  border: none;"
        "}"
        "QPushButton:hover { background-color: #185ec2; }"
        "QPushButton:pressed { background-color: #0f4799; }"
    );
    formLay->addWidget(btnLogin);

    formLay->addSpacing(16);

    QHBoxLayout *linkRow = new QHBoxLayout();
    linkRow->setContentsMargins(0, 0, 0, 0);
    linkRow->setSpacing(10);
    linkRow->addStretch(1);

    const QString linkStyle =
        "QPushButton { background: transparent; border: none; color: #1d6fe0; font-size: 13px; font-weight: 600; padding: 2px 4px; }"
        "QPushButton:hover { color: #0f3f8f; text-decoration: underline; }";

    QPushButton *btnForgotPass = new QPushButton("Quên mật khẩu?", card);
    btnForgotPass->setCursor(Qt::PointingHandCursor);
    btnForgotPass->setFlat(true);
    btnForgotPass->setStyleSheet(linkStyle);

    QLabel *lblLinkSep = new QLabel(QString::fromUtf8("\u00b7"), card);
    lblLinkSep->setStyleSheet("color: #cbd5e1; font-size: 14px; font-weight: bold; background: transparent; border: none;");

    QPushButton *btnRegister = new QPushButton("Đăng ký tài khoản", card);
    btnRegister->setCursor(Qt::PointingHandCursor);
    btnRegister->setFlat(true);
    btnRegister->setStyleSheet(linkStyle);

    linkRow->addWidget(btnForgotPass);
    linkRow->addWidget(lblLinkSep);
    linkRow->addWidget(btnRegister);
    linkRow->addStretch(1);
    formLay->addLayout(linkRow);

    formLay->addSpacing(24);

    QHBoxLayout *dividerRow = new QHBoxLayout();
    dividerRow->setContentsMargins(0, 0, 0, 0);
    dividerRow->setSpacing(10);

    QFrame *lineLeft = new QFrame(card);
    lineLeft->setFixedHeight(1);
    lineLeft->setStyleSheet("background-color: #cbd5e1; border: none;");

    QLabel *lblSmallBus = new QLabel(card);
    lblSmallBus->setFixedSize(18, 18);
    lblSmallBus->setAlignment(Qt::AlignCenter);
    lblSmallBus->setStyleSheet("background: transparent; border: none;");
    lblSmallBus->setPixmap(createSmallBusIconPixmap(18));

    QFrame *lineRight = new QFrame(card);
    lineRight->setFixedHeight(1);
    lineRight->setStyleSheet("background-color: #cbd5e1; border: none;");

    dividerRow->addWidget(lineLeft, 1);
    dividerRow->addWidget(lblSmallBus);
    dividerRow->addWidget(lineRight, 1);
    formLay->addLayout(dividerRow);

    formLay->addSpacing(12);

    QLabel *lblTagline = new QLabel(
        QString::fromUtf8("<span style='color:#64748b; font-style:italic;'>Cùng bạn trên mọi hành trình </span>"
                          "<span style='color:#3b82f6; font-style:normal;'>\u2665</span>"),
        card
    );
    lblTagline->setAlignment(Qt::AlignCenter);
    lblTagline->setStyleSheet("font-size: 12.5px; background: transparent; border: none;");
    formLay->addWidget(lblTagline);

    QVBoxLayout *rightCol = new QVBoxLayout();
    rightCol->setContentsMargins(0, 0, 0, 0);
    rightCol->addStretch(1);
    rightCol->addWidget(card);
    rightCol->addStretch(1);

    pageLayout->addLayout(rightCol);
    pageLayout->addStretch(1);

    connect(btnLogin, &QPushButton::clicked, this, &MainWindow::handleLoginAction);
    connect(txtLoginPass, &QLineEdit::returnPressed, this, &MainWindow::handleLoginAction);
    connect(txtLoginUser, &QLineEdit::returnPressed, [this]() { txtLoginPass->setFocus(); });
    connect(txtLoginUser, &QLineEdit::textChanged, [this]() { if (lblLoginError->isVisible()) lblLoginError->hide(); });
    connect(txtLoginPass, &QLineEdit::textChanged, [this]() { if (lblLoginError->isVisible()) lblLoginError->hide(); });
    connect(btnForgotPass, &QPushButton::clicked, this, &MainWindow::showForgotPasswordDialog);
    connect(btnRegister, &QPushButton::clicked, this, &MainWindow::showRegisterDialog);

    return page;
}

QWidget* MainWindow::createMainAppPage() {
    QWidget *page = new QWidget(this);
    page->setObjectName("mainAppWorkspace");
    page->setStyleSheet("QWidget#mainAppWorkspace { background-color: #d4e7f8; }");

    QVBoxLayout *mainLayout = new QVBoxLayout(page);
    mainLayout->setContentsMargins(0, 0, 0, 0);
    mainLayout->setSpacing(0);

    // Top white .sky band containing Header + Pill Navigation + Active Tab Hero + Cloud Scallop Edge
    QFrame *skyBand = new QFrame(page);
    skyBand->setObjectName("skyHeaderBand");
    skyBand->setStyleSheet("QFrame#skyHeaderBand { background-color: #ffffff; border: none; }");
    QVBoxLayout *skyBandLay = new QVBoxLayout(skyBand);
    skyBandLay->setContentsMargins(28, 12, 28, 12);
    skyBandLay->setSpacing(10);

    QHBoxLayout *userBarLayout = new QHBoxLayout();
    userBarLayout->setContentsMargins(0, 0, 0, 0);
    userBarLayout->setSpacing(12);

    QLabel *headerBadge = new QLabel(skyBand);
    headerBadge->setFixedSize(38, 38);
    headerBadge->setStyleSheet("background: transparent; border: none;");
    headerBadge->setPixmap(createDanaBusHeaderLogoPixmap(38));
    userBarLayout->addWidget(headerBadge);

    QLabel *headerLabel = new QLabel("DanaBus", skyBand);
    headerLabel->setStyleSheet("font-size: 17px; font-weight: 700; color: #0c2340; background: transparent; border: none;");
    userBarLayout->addWidget(headerLabel);
    userBarLayout->addStretch(1);

    lblUserInfo = new QLabel("Chưa đăng nhập", skyBand);
    lblUserInfo->setTextFormat(Qt::RichText);
    lblUserInfo->setStyleSheet("font-size: 13px; color: #46607c; border: none; background: transparent; margin-right: 4px;");

    const QString pillHeaderBtn =
        "QPushButton { background-color: transparent; color: #0c2340; font-weight: 500; font-size: 13px; min-height: 32px; padding: 0 15px; border-radius: 16px; border: 1px solid #bcd3e8; }"
        "QPushButton:hover { background-color: #e6f1fd; border-color: #bcd3e8; color: #0c2340; }";

    btnPriority = new QPushButton("Đăng ký đối tượng ưu tiên", skyBand);
    btnPriority->setCursor(Qt::PointingHandCursor);
    btnPriority->setStyleSheet(pillHeaderBtn);

    btnRegisterAcc = new QPushButton("Tạo tài khoản", skyBand);
    btnRegisterAcc->setCursor(Qt::PointingHandCursor);
    btnRegisterAcc->setStyleSheet(pillHeaderBtn);

    btnLogout = new QPushButton("Đăng xuất", skyBand);
    btnLogout->setCursor(Qt::PointingHandCursor);
    btnLogout->setStyleSheet(pillHeaderBtn);

    userBarLayout->addWidget(lblUserInfo);
    userBarLayout->addWidget(btnPriority);
    userBarLayout->addWidget(btnRegisterAcc);
    userBarLayout->addWidget(btnLogout);
    skyBandLay->addLayout(userBarLayout);

    connect(btnPriority, &QPushButton::clicked, this, &MainWindow::onOpenPriorityDialog);
    connect(btnRegisterAcc, &QPushButton::clicked, this, &MainWindow::onOpenRegisterDialog);
    connect(btnLogout, &QPushButton::clicked, this, &MainWindow::onLogout);

    // Pill Navigation bar matching HTML <nav>
    QHBoxLayout *navLay = new QHBoxLayout();
    navLay->setContentsMargins(0, 0, 0, 4);
    navLay->setSpacing(6);
    topNavButtons.clear();
    const QStringList navLabels = {"Xe bus nội đô", "Xe bus liên tỉnh", "Tra cứu / quét vé", "Quản trị", "Thống kê"};
    for (int i = 0; i < navLabels.size(); i++) {
        QPushButton *navBtn = new QPushButton(navLabels[i], skyBand);
        navBtn->setCursor(Qt::PointingHandCursor);
        navBtn->setFocusPolicy(Qt::NoFocus);
        connect(navBtn, &QPushButton::clicked, [this, i]() {
            if (mainTabs) mainTabs->setCurrentIndex(i);
        });
        topNavButtons.append(navBtn);
        navLay->addWidget(navBtn);
    }
    navLay->addStretch(1);
    skyBandLay->addLayout(navLay);
    mainLayout->addWidget(skyBand);

    // Collapsible cloud hero container (hero content + scalloped cloud edge)
    QWidget *collapsibleCloudWrap = new QWidget(page);
    collapsibleCloudWrap->setStyleSheet("background: transparent; border: none;");
    QVBoxLayout *cloudWrapLay = new QVBoxLayout(collapsibleCloudWrap);
    cloudWrapLay->setContentsMargins(0, 0, 0, 0);
    cloudWrapLay->setSpacing(0);

    QFrame *heroWhiteBand = new QFrame(collapsibleCloudWrap);
    heroWhiteBand->setObjectName("heroWhiteBand");
    heroWhiteBand->setStyleSheet("QFrame#heroWhiteBand { background-color: #ffffff; border: none; }");
    QVBoxLayout *heroBandLay = new QVBoxLayout(heroWhiteBand);
    heroBandLay->setContentsMargins(28, 0, 28, 10);
    heroBandLay->setSpacing(0);

    skyHeroStack = new AutoFitStackedWidget(heroWhiteBand);
    skyHeroStack->setStyleSheet("background: transparent; border: none;");
    skyHeroStack->addWidget(createCityHeroWidget());
    skyHeroStack->addWidget(createIntercityHeroWidget());
    skyHeroStack->addWidget(createLookupHeroWidget());
    skyHeroStack->addWidget(createAdminHeroWidget());
    skyHeroStack->addWidget(createStatsHeroWidget());
    heroBandLay->addWidget(skyHeroStack);

    cloudWrapLay->addWidget(heroWhiteBand);
    cloudWrapLay->addWidget(new CloudEdgeWidget(collapsibleCloudWrap));
    mainLayout->addWidget(collapsibleCloudWrap);

    mainTabs = new QTabWidget(page);
    mainTabs->tabBar()->hide();
    mainTabs->setStyleSheet(
        "QTabWidget { background: transparent; border: none; }"
        "QTabWidget::pane { border: none; background-color: #d4e7f8; top: 0px; }"
    );

    mainTabs->addTab(createCityBusTab(), "Xe bus nội đô");
    mainTabs->addTab(createIntercityBusTab(), "Xe bus liên tỉnh");
    mainTabs->addTab(createLookupCancelTab(), "Tra cứu / quét vé");
    mainTabs->addTab(createAdminManageTab(), "Quản trị");
    mainTabs->addTab(createAdminStatsTab(), "Thống kê");

    mainLayout->addWidget(mainTabs, 1);

    // Smoothly collapse cloud hero when scrolling down, leaving compact DanaBus + tabs bar
    QVariantAnimation *heroCollapseAnim = new QVariantAnimation(page);
    heroCollapseAnim->setDuration(190);
    heroCollapseAnim->setEasingCurve(QEasingCurve::OutCubic);
    collapsibleCloudWrap->setProperty("heroCollapsed", false);

    connect(heroCollapseAnim, &QVariantAnimation::valueChanged, [collapsibleCloudWrap](const QVariant& val) {
        collapsibleCloudWrap->setMaximumHeight(val.toInt());
    });
    connect(heroCollapseAnim, &QVariantAnimation::finished, [collapsibleCloudWrap, skyBand]() {
        bool collapsed = collapsibleCloudWrap->property("heroCollapsed").toBool();
        if (collapsed) {
            collapsibleCloudWrap->setMaximumHeight(0);
            skyBand->setStyleSheet("QFrame#skyHeaderBand { background-color: #ffffff; border: none; border-bottom: 1px solid #d3e5f5; }");
        } else {
            collapsibleCloudWrap->setMaximumHeight(16777215);
            skyBand->setStyleSheet("QFrame#skyHeaderBand { background-color: #ffffff; border: none; }");
        }
    });

    auto setHeroCollapsed = [collapsibleCloudWrap, skyBand, heroCollapseAnim](bool collapse) {
        bool currentlyCollapsed = collapsibleCloudWrap->property("heroCollapsed").toBool();
        if (currentlyCollapsed == collapse) return;
        collapsibleCloudWrap->setProperty("heroCollapsed", collapse);
        collapsibleCloudWrap->setProperty("lastToggleMs", QDateTime::currentMSecsSinceEpoch());

        int expandedH = qMax(1, collapsibleCloudWrap->sizeHint().height());
        int startH = collapse ? collapsibleCloudWrap->height() : 0;
        int endH = collapse ? 0 : expandedH;

        if (!collapse) {
            skyBand->setStyleSheet("QFrame#skyHeaderBand { background-color: #ffffff; border: none; }");
        }
        heroCollapseAnim->stop();
        heroCollapseAnim->setStartValue(startH);
        heroCollapseAnim->setEndValue(endH);
        heroCollapseAnim->start();
    };

    for (int t = 0; t < mainTabs->count(); t++) {
        QWidget *tabW = mainTabs->widget(t);
        const QList<QAbstractScrollArea*> areas = tabW->findChildren<QAbstractScrollArea*>();
        for (QAbstractScrollArea *sa : areas) {
            if (!qobject_cast<QScrollArea*>(sa) && !qobject_cast<QTableWidget*>(sa)) continue;
            QScrollBar *vBar = sa->verticalScrollBar();
            if (!vBar) continue;
            connect(vBar, &QScrollBar::valueChanged, [heroCollapseAnim, collapsibleCloudWrap, setHeroCollapsed](int val) {
                if (heroCollapseAnim->state() == QAbstractAnimation::Running) return;
                qint64 elapsed = QDateTime::currentMSecsSinceEpoch() - collapsibleCloudWrap->property("lastToggleMs").toLongLong();
                if (elapsed < 350) return;
                bool isCollapsed = collapsibleCloudWrap->property("heroCollapsed").toBool();
                if (!isCollapsed && val > 18) {
                    setHeroCollapsed(true);
                } else if (isCollapsed && val <= 2) {
                    setHeroCollapsed(false);
                }
            });
        }
    }

    syncTopNavSelection(0);

    connect(mainTabs, &QTabWidget::currentChanged, [this, setHeroCollapsed](int index) {
        syncTopNavSelection(index);
        if (skyHeroStack && index >= 0 && index < skyHeroStack->count()) {
            skyHeroStack->setCurrentIndex(index);
        }
        if (index == 0) refreshCityRoutesTable();
        else if (index == 1) refreshIntercityTripsCombo();
        else if (index == 2) {
            refreshScanRoutesCombo();
            onSearchPhone();
        }
        else if (index == 3) refreshAdminData();
        else if (index == 4) refreshAnalyticsData();

        bool anyScrolled = false;
        if (QWidget *curPage = mainTabs->widget(index)) {
            const QList<QAbstractScrollArea*> areas = curPage->findChildren<QAbstractScrollArea*>();
            for (QAbstractScrollArea *sa : areas) {
                if (!qobject_cast<QScrollArea*>(sa) && !qobject_cast<QTableWidget*>(sa)) continue;
                if (sa->verticalScrollBar() && sa->verticalScrollBar()->value() > 18) {
                    anyScrolled = true;
                    break;
                }
            }
        }
        setHeroCollapsed(anyScrolled);
        animateTabTransition(index);
    });

    return page;
}

void MainWindow::syncTopNavSelection(int index) {
    const QString navOn =
        "QPushButton { background-color: #1d6fe0; color: #ffffff; font-size: 13.5px; font-weight: 600; min-height: 34px; padding: 0 16px; border-radius: 17px; border: none; }";
    const QString navOff =
        "QPushButton { background-color: transparent; color: #46607c; font-size: 13.5px; font-weight: 500; min-height: 34px; padding: 0 16px; border-radius: 17px; border: none; }"
        "QPushButton:hover { background-color: #e6f1fd; color: #0c2340; }";
    for (int i = 0; i < topNavButtons.size(); i++) {
        if (topNavButtons[i]) {
            topNavButtons[i]->setStyleSheet(i == index ? navOn : navOff);
        }
    }
}

QWidget* MainWindow::createCityHeroWidget() {
    QWidget *w = new QWidget();
    w->setStyleSheet("background: transparent;");
    QVBoxLayout *lay = new QVBoxLayout(w);
    lay->setContentsMargins(0, 4, 0, 4);
    lay->setSpacing(12);

    QLabel *lblTitle = new QLabel("Hôm nay bạn đi tuyến nào?", w);
    lblTitle->setStyleSheet("font-size: 28px; font-weight: 700; color: #0c2340; background: transparent; border: none;");
    lay->addWidget(lblTitle);

    txtSearchCityRoute = new QLineEdit(w);
    txtSearchCityRoute->setMaximumWidth(780);
    txtSearchCityRoute->setPlaceholderText("Tìm theo mã tuyến, điểm đầu cuối hoặc tên đường (Ctrl+K)");
    txtSearchCityRoute->addAction(createSearchOutlineIcon(QColor("#46607c")), QLineEdit::LeadingPosition);
    txtSearchCityRoute->setStyleSheet(
        "QLineEdit { height: 48px; padding: 0 20px 0 10px; font-size: 14.5px; border: 1px solid #bcd3e8; border-radius: 24px; background-color: #e6f1fd; color: #0c2340; }"
        "QLineEdit:focus { border: 1.5px solid #3b8bf0; background-color: #ffffff; }"
    );
    lay->addWidget(txtSearchCityRoute);

    QHBoxLayout *filterRow = new QHBoxLayout();
    filterRow->setSpacing(8);
    cityFilterButtons.clear();
    const QStringList filterLabels = {"Tất cả", "Từ BX Trung Tâm", "Dưới 20 km", "Chạy đến 21:00"};
    const QString filterActiveCss =
        "QPushButton { background-color: #1d6fe0; color: #ffffff; border: 1px solid #1d6fe0; border-radius: 16px; font-size: 13px; font-weight: 600; min-height: 32px; padding: 0 15px; }";
    const QString filterIdleCss =
        "QPushButton { background-color: #ffffff; color: #0c2340; border: 1px solid #bcd3e8; border-radius: 16px; font-size: 13px; font-weight: 500; min-height: 32px; padding: 0 15px; }"
        "QPushButton:hover { background-color: #e6f1fd; border-color: #bcd3e8; color: #0c2340; }";

    for (int i = 0; i < filterLabels.size(); i++) {
        QPushButton *pillBtn = new QPushButton(filterLabels[i], w);
        pillBtn->setFixedHeight(32);
        pillBtn->setCursor(Qt::PointingHandCursor);
        pillBtn->setStyleSheet(i == 0 ? filterActiveCss : filterIdleCss);
        connect(pillBtn, &QPushButton::clicked, [this, i, filterActiveCss, filterIdleCss]() {
            cityFilterMode = i;
            for (int j = 0; j < cityFilterButtons.size(); j++) {
                cityFilterButtons[j]->setStyleSheet(j == i ? filterActiveCss : filterIdleCss);
            }
            applyCityRouteFilters();
        });
        cityFilterButtons.append(pillBtn);
        filterRow->addWidget(pillBtn);
    }
    filterRow->addStretch(1);
    lay->addLayout(filterRow);

    QShortcut *searchShortcut = new QShortcut(QKeySequence("Ctrl+K"), w);
    connect(searchShortcut, &QShortcut::activated, [this]() {
        if (txtSearchCityRoute && mainTabs && mainTabs->currentIndex() == 0) {
            txtSearchCityRoute->setFocus();
            txtSearchCityRoute->selectAll();
        }
    });
    return w;
}

QWidget* MainWindow::createIntercityHeroWidget() {
    QWidget *w = new QWidget();
    w->setStyleSheet("background: transparent;");
    QVBoxLayout *lay = new QVBoxLayout(w);
    lay->setContentsMargins(0, 4, 0, 4);
    lay->setSpacing(10);

    QHBoxLayout *topRow = new QHBoxLayout();
    topRow->setSpacing(16);
    QVBoxLayout *titleCol = new QVBoxLayout();
    titleCol->setSpacing(3);
    QLabel *lblTitle = new QLabel("Chọn chuyến, chọn ghế", w);
    lblTitle->setStyleSheet("font-size: 26px; font-weight: 700; color: #0c2340; background: transparent; border: none;");
    QLabel *lblSub = new QLabel("Bấm vào ghế trống để chọn. Có thể chọn nhiều ghế cùng lúc.", w);
    lblSub->setStyleSheet("font-size: 13.5px; color: #46607c; background: transparent; border: none;");
    titleCol->addWidget(lblTitle);
    titleCol->addWidget(lblSub);
    topRow->addLayout(titleCol, 1);
    lay->addLayout(topRow);

    cbIntercityTrips = new QComboBox(w);
    cbIntercityTrips->setMaximumWidth(780);
    cbIntercityTrips->setFocusPolicy(Qt::ClickFocus);
    configureModernCombo(cbIntercityTrips, 42, 26);
    cbIntercityTrips->setStyleSheet(
        "QComboBox { height: 42px; border: 1px solid #bcd3e8; border-radius: 21px; padding: 0 36px 0 18px; font-size: 13.5px; background-color: #e6f1fd; color: #0c2340; }"
        "QComboBox:focus, QComboBox:on { border: 1.5px solid #3b8bf0; background-color: #ffffff; }"
        "QComboBox::drop-down { subcontrol-origin: padding; subcontrol-position: top right; width: 34px; border: none; background: transparent; }"
        "QComboBox::down-arrow { image: url(:/assets/chevron_down.png); width: 13px; height: 13px; }"
        "QComboBox QAbstractItemView { background-color: #ffffff; border: 1px solid #bcd3e8; border-radius: 12px; selection-background-color: #e6f1fd; selection-color: #1d6fe0; padding: 4px; }"
    );
    lay->addWidget(cbIntercityTrips);
    return w;
}

QWidget* MainWindow::createLookupHeroWidget() {
    QWidget *w = new QWidget();
    w->setStyleSheet("background: transparent;");
    QVBoxLayout *lay = new QVBoxLayout(w);
    lay->setContentsMargins(0, 4, 0, 4);
    lay->setSpacing(10);

    QLabel *lblTitle = new QLabel("Tra cứu & quét vé", w);
    lblTitle->setStyleSheet("font-size: 26px; font-weight: 700; color: #0c2340; background: transparent; border: none;");
    lay->addWidget(lblTitle);

    QLabel *lblSub = new QLabel("Nhập số điện thoại để lọc vé. Bấm vào một dòng để dùng mã vé đó ở bên phải.", w);
    lblSub->setStyleSheet("font-size: 13.5px; color: #46607c; background: transparent; border: none;");
    lay->addWidget(lblSub);

    QHBoxLayout *searchBarRow = new QHBoxLayout();
    searchBarRow->setSpacing(10);

    txtSearchPhone = new QLineEdit(w);
    txtSearchPhone->setMaxLength(10);
    txtSearchPhone->setValidator(new QRegularExpressionValidator(QRegularExpression("^[0-9]{0,10}$"), this));
    txtSearchPhone->setPlaceholderText("Số điện thoại (để trống để xem tất cả)...");
    txtSearchPhone->addAction(createSearchOutlineIcon(QColor("#46607c")), QLineEdit::LeadingPosition);
    txtSearchPhone->setStyleSheet(
        "QLineEdit { height: 46px; border: 1px solid #bcd3e8; border-radius: 23px; padding: 0 18px 0 10px; font-size: 14px; background-color: #e6f1fd; color: #0c2340; }"
        "QLineEdit:focus { border: 1.5px solid #3b8bf0; background-color: #ffffff; }"
    );
    searchBarRow->addWidget(txtSearchPhone, 1);

    btnSearchPhone = new QPushButton("Tra cứu", w);
    btnSearchPhone->setCursor(Qt::PointingHandCursor);
    btnSearchPhone->setStyleSheet(
        "QPushButton { background-color: #1d6fe0; color: #ffffff; font-weight: 600; font-size: 13.5px; height: 44px; padding: 0 22px; border-radius: 22px; border: none; }"
        "QPushButton:hover { background-color: #185ec2; }"
    );
    searchBarRow->addWidget(btnSearchPhone);

    cbLookupSort = new QComboBox(w);
    cbLookupSort->addItem("Sắp xếp: Mặc định", 0);
    cbLookupSort->addItem("Hạn dùng (Cũ / hết hạn trước)", 1);
    cbLookupSort->addItem("Hạn dùng (Mới nhất trước)", 2);
    cbLookupSort->addItem("Loại vé (Lượt › Tháng › Liên tỉnh)", 3);
    cbLookupSort->addItem("Trạng thái (Đã thanh toán trước)", 4);
    cbLookupSort->addItem("Trạng thái (Đã hủy trước)", 5);
    configureModernCombo(cbLookupSort, 44, 22);
    searchBarRow->addWidget(cbLookupSort);

    lay->addLayout(searchBarRow);
    return w;
}

QWidget* MainWindow::createAdminHeroWidget() {
    QWidget *w = new QWidget();
    w->setStyleSheet("background: transparent;");
    QVBoxLayout *lay = new QVBoxLayout(w);
    lay->setContentsMargins(0, 4, 0, 4);
    lay->setSpacing(10);

    QLabel *lblTitle = new QLabel("Quản trị hệ thống", w);
    lblTitle->setStyleSheet("font-size: 26px; font-weight: 700; color: #0c2340; background: transparent; border: none;");
    lay->addWidget(lblTitle);

    QHBoxLayout *topBar = new QHBoxLayout();
    topBar->setSpacing(10);

    QFrame *segFrame = new QFrame(w);
    segFrame->setObjectName("adminSegBar");
    segFrame->setStyleSheet("QFrame#adminSegBar { background-color: #e6f1fd; border: 1px solid #bcd3e8; border-radius: 20px; }");
    QHBoxLayout *segLay = new QHBoxLayout(segFrame);
    segLay->setContentsMargins(4, 4, 4, 4);
    segLay->setSpacing(4);

    btnNavRoutes = new QPushButton("Tuyến xe", segFrame);
    btnNavRoutes->setCursor(Qt::PointingHandCursor);
    btnNavBuses = new QPushButton("Xe bus", segFrame);
    btnNavBuses->setCursor(Qt::PointingHandCursor);
    btnNavDrivers = new QPushButton("Tài xế", segFrame);
    btnNavDrivers->setCursor(Qt::PointingHandCursor);
    btnNavAccounts = new QPushButton("Tài khoản", segFrame);
    btnNavAccounts->setCursor(Qt::PointingHandCursor);
    btnNavPriority = new QPushButton("Xác minh ưu tiên", segFrame);
    btnNavPriority->setCursor(Qt::PointingHandCursor);

    segLay->addWidget(btnNavRoutes);
    segLay->addWidget(btnNavBuses);
    segLay->addWidget(btnNavDrivers);
    segLay->addWidget(btnNavAccounts);
    segLay->addWidget(btnNavPriority);
    topBar->addWidget(segFrame);
    topBar->addStretch(1);

    txtSearchAdmin = new QLineEdit(w);
    txtSearchAdmin->setPlaceholderText("Tìm kiếm...");
    txtSearchAdmin->addAction(createSearchOutlineIcon(QColor("#46607c")), QLineEdit::LeadingPosition);
    txtSearchAdmin->setFixedWidth(260);
    txtSearchAdmin->setStyleSheet(
        "QLineEdit { height: 40px; padding: 0 16px 0 10px; font-size: 13.5px; border: 1px solid #bcd3e8; border-radius: 20px; background-color: #e6f1fd; color: #0c2340; }"
        "QLineEdit:focus { border: 1.5px solid #3b8bf0; background-color: #ffffff; }"
    );
    topBar->addWidget(txtSearchAdmin);

    btnAddAdmin = new QPushButton("+ Thêm tuyến", w);
    btnAddAdmin->setFixedHeight(38);
    btnAddAdmin->setCursor(Qt::PointingHandCursor);
    btnAddAdmin->setStyleSheet(
        "QPushButton { background-color: #1d6fe0; color: #ffffff; font-weight: 600; font-size: 13px; padding: 0 18px; border-radius: 19px; border: none; }"
        "QPushButton:hover { background-color: #185ec2; }"
    );
    topBar->addWidget(btnAddAdmin);

    btnRemoveAdmin = new QPushButton("Xóa đã chọn", w);
    btnRemoveAdmin->setFixedHeight(38);
    btnRemoveAdmin->setCursor(Qt::PointingHandCursor);
    btnRemoveAdmin->setStyleSheet(
        "QPushButton { background-color: #ffffff; color: #c2410c; font-weight: 600; font-size: 13px; padding: 0 16px; border-radius: 19px; border: 1px solid #c2410c; }"
        "QPushButton:hover { background-color: #fff7ed; }"
    );
    btnRemoveAdmin->hide();
    topBar->addWidget(btnRemoveAdmin);

    lay->addLayout(topBar);
    return w;
}

QWidget* MainWindow::createStatsHeroWidget() {
    QWidget *w = new QWidget();
    w->setStyleSheet("background: transparent;");
    QHBoxLayout *lay = new QHBoxLayout(w);
    lay->setContentsMargins(0, 4, 0, 4);
    lay->setSpacing(16);

    QVBoxLayout *leftCol = new QVBoxLayout();
    leftCol->setSpacing(4);
    QLabel *lblTitle = new QLabel("Thống kê", w);
    lblTitle->setStyleSheet("font-size: 26px; font-weight: 700; color: #0c2340; background: transparent; border: none;");
    lblStatsDate = new QLabel(QString("Số liệu tính đến hôm nay, %1.").arg(QDate::currentDate().toString("dd/MM/yyyy")), w);
    lblStatsDate->setStyleSheet("font-size: 13.5px; color: #46607c; background: transparent; border: none;");
    leftCol->addWidget(lblTitle);
    leftCol->addWidget(lblStatsDate);
    lay->addLayout(leftCol, 1);

    btnRefreshAnalytics = new QPushButton("Làm mới số liệu", w);
    btnRefreshAnalytics->setCursor(Qt::PointingHandCursor);
    btnRefreshAnalytics->setFixedHeight(38);
    btnRefreshAnalytics->setStyleSheet(
        "QPushButton { background-color: #1d6fe0; color: #ffffff; font-weight: 600; font-size: 13px; padding: 0 18px; border-radius: 19px; border: none; }"
        "QPushButton:hover { background-color: #185ec2; }"
    );
    lay->addWidget(btnRefreshAnalytics, 0, Qt::AlignBottom);
    return w;
}

QWidget* MainWindow::createCityBusTab() {
    QWidget *tab = new QWidget();
    QVBoxLayout *tabRootLay = new QVBoxLayout(tab);
    tabRootLay->setContentsMargins(0, 0, 0, 0);
    tabRootLay->setSpacing(0);

    QScrollArea *pageScroll = new QScrollArea(tab);
    pageScroll->setWidgetResizable(true);
    pageScroll->setFrameShape(QFrame::NoFrame);
    pageScroll->setStyleSheet("QScrollArea { background: transparent; border: none; }");

    QWidget *pageContent = new QWidget(pageScroll);
    pageContent->setStyleSheet("background: transparent;");
    QVBoxLayout *pageContentLay = new QVBoxLayout(pageContent);
    pageContentLay->setContentsMargins(0, 0, 0, 0);
    pageContentLay->setSpacing(0);

    QHBoxLayout *layout = new QHBoxLayout();
    layout->setContentsMargins(28, 16, 28, 20);
    layout->setSpacing(28);

    // Left column: route table + stops card (#stopsCard)
    QWidget *leftCol = new QWidget(pageContent);
    leftCol->setStyleSheet("background: transparent;");
    QVBoxLayout *routeLayout = new QVBoxLayout(leftCol);
    routeLayout->setContentsMargins(0, 0, 0, 0);
    routeLayout->setSpacing(18);

    tblCityRoutes = new QTableWidget(leftCol);
    installTableZoom(tblCityRoutes);
    applyCleanTableStyle(tblCityRoutes, 58);
    applyCardElevation(tblCityRoutes, 20, 4, 14);
    tblCityRoutes->setSelectionMode(QAbstractItemView::SingleSelection);
    tblCityRoutes->setCursor(Qt::PointingHandCursor);
    tblCityRoutes->setToolTip("Bấm vào một tuyến trong bảng để chọn đặt vé");
    tblCityRoutes->setColumnCount(5);
    tblCityRoutes->setHorizontalHeaderLabels({"Tuyến", "Lộ trình", "Khởi hành", "Kết thúc", "Cự ly (km)"});
    applyHeaderAlignments(tblCityRoutes, {Qt::AlignLeft | Qt::AlignVCenter, Qt::AlignLeft | Qt::AlignVCenter, Qt::AlignRight | Qt::AlignVCenter, Qt::AlignRight | Qt::AlignVCenter, Qt::AlignRight | Qt::AlignVCenter});
    tblCityRoutes->horizontalHeader()->setSectionResizeMode(QHeaderView::Interactive);
    tblCityRoutes->setColumnWidth(0, 98);
    tblCityRoutes->horizontalHeader()->setSectionResizeMode(1, QHeaderView::Stretch);
    tblCityRoutes->setColumnWidth(2, 108);
    tblCityRoutes->setColumnWidth(3, 108);
    tblCityRoutes->setColumnWidth(4, 106);
    tblCityRoutes->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Maximum);
    routeLayout->addWidget(tblCityRoutes);

    lblCityEmpty = new QLabel("Không có tuyến nào khớp. Thử bỏ bớt bộ lọc.", leftCol);
    lblCityEmpty->setStyleSheet("font-size: 13px; color: #46607c; background: transparent; border: none; padding: 4px 2px;");
    lblCityEmpty->hide();
    routeLayout->addWidget(lblCityEmpty);

    // #stopsCard matching HTML prototype
    cityStopsCard = new QFrame(leftCol);
    cityStopsCard->setObjectName("cityStopsCard");
    cityStopsCard->setStyleSheet("QFrame#cityStopsCard { background-color: #ffffff; border: 1px solid #bcd3e8; border-radius: 16px; }");
    applyCardElevation(cityStopsCard, 20, 4, 14);
    QVBoxLayout *stopsCardLay = new QVBoxLayout(cityStopsCard);
    stopsCardLay->setContentsMargins(24, 22, 24, 24);
    stopsCardLay->setSpacing(12);

    QHBoxLayout *stopsTopRow = new QHBoxLayout();
    stopsTopRow->setSpacing(10);

    lblCityStopsTitle = new QLabel("Trạm dừng · R04", cityStopsCard);
    lblCityStopsTitle->setStyleSheet("font-size: 18px; font-weight: 700; color: #0c2340; background: transparent; border: none;");
    stopsTopRow->addWidget(lblCityStopsTitle);

    lblCityStopsCount = new QLabel("9 trạm", cityStopsCard);
    lblCityStopsCount->setStyleSheet("font-size: 12.5px; font-weight: 600; background-color: #c9e0fb; color: #1d6fe0; border-radius: 11px; padding: 3px 10px; border: none;");
    stopsTopRow->addWidget(lblCityStopsCount);
    stopsTopRow->addStretch(1);

    QFrame *dirCapsule = new QFrame(cityStopsCard);
    dirCapsule->setObjectName("cityDirCapsule");
    dirCapsule->setStyleSheet("QFrame#cityDirCapsule { background-color: #e6f1fd; border: none; border-radius: 17px; }");
    QHBoxLayout *dirLay = new QHBoxLayout(dirCapsule);
    dirLay->setContentsMargins(3, 3, 3, 3);
    dirLay->setSpacing(2);

    btnCityDirOutbound = new QPushButton("Lượt đi", dirCapsule);
    btnCityDirReturn = new QPushButton("Lượt về", dirCapsule);
    btnCityDirOutbound->setCursor(Qt::PointingHandCursor);
    btnCityDirReturn->setCursor(Qt::PointingHandCursor);
    btnCityDirOutbound->setFocusPolicy(Qt::NoFocus);
    btnCityDirReturn->setFocusPolicy(Qt::NoFocus);
    dirLay->addWidget(btnCityDirOutbound);
    dirLay->addWidget(btnCityDirReturn);
    stopsTopRow->addWidget(dirCapsule);
    stopsCardLay->addLayout(stopsTopRow);

    QLabel *lblStopsHint = new QLabel("Nút xanh cạnh trạm là tuyến khác cùng dừng ở đó, bấm để chuyển tuyến.", cityStopsCard);
    lblStopsHint->setWordWrap(true);
    lblStopsHint->setStyleSheet("font-size: 13px; color: #46607c; background: transparent; border: none; margin-bottom: 4px;");
    stopsCardLay->addWidget(lblStopsHint);

    QHBoxLayout *stopsBodyGrid = new QHBoxLayout();
    stopsBodyGrid->setSpacing(28);

    QWidget *stopsListHost = new QWidget(cityStopsCard);
    stopsListHost->setStyleSheet("background: transparent; border: none;");
    cityStopsListLayout = new QVBoxLayout(stopsListHost);
    cityStopsListLayout->setContentsMargins(0, 0, 0, 0);
    cityStopsListLayout->setSpacing(0);
    stopsBodyGrid->addWidget(stopsListHost, 1, Qt::AlignTop);

    // Right summary stack (.sum2): 3 cards (Cự ly, Giờ chạy, Số trạm)
    QWidget *sumColWidget = new QWidget(cityStopsCard);
    sumColWidget->setFixedWidth(210);
    sumColWidget->setStyleSheet("background: transparent; border: none;");
    QVBoxLayout *sumColLay = new QVBoxLayout(sumColWidget);
    sumColLay->setContentsMargins(0, 0, 0, 0);
    sumColLay->setSpacing(10);

    auto makeStopSumBox = [&](const QString& capTxt, QLabel*& valLbl) {
        QFrame *box = new QFrame(sumColWidget);
        box->setObjectName("stopSumStatBox");
        box->setStyleSheet("QFrame#stopSumStatBox { background-color: #e6f1fd; border: none; border-radius: 12px; }");
        QVBoxLayout *bl = new QVBoxLayout(box);
        bl->setContentsMargins(16, 12, 16, 12);
        bl->setSpacing(2);
        QLabel *cap = new QLabel(capTxt, box);
        cap->setStyleSheet("font-size: 12.5px; color: #46607c; background: transparent; border: none;");
        valLbl = new QLabel("--", box);
        valLbl->setStyleSheet("font-size: 14.5px; font-weight: 600; color: #0c2340; background: transparent; border: none;");
        bl->addWidget(cap);
        bl->addWidget(valLbl);
        sumColLay->addWidget(box);
    };
    makeStopSumBox("Cự ly", lblCitySumDist);
    makeStopSumBox("Giờ chạy", lblCitySumHours);
    makeStopSumBox("Số trạm", lblCitySumCount);
    sumColLay->addStretch(1);
    stopsBodyGrid->addWidget(sumColWidget, 0, Qt::AlignTop);

    stopsCardLay->addLayout(stopsBodyGrid);
    routeLayout->addWidget(cityStopsCard);
    routeLayout->addStretch(1);

    layout->addWidget(leftCol, 1);

    // Right column: ticket-stub booking card (.ticket)
    QFrame *boxBooking = new QFrame(pageContent);
    boxBooking->setObjectName("cityBookingPanel");
    boxBooking->setFixedWidth(360);
    boxBooking->setStyleSheet(
        "QFrame#cityBookingPanel {"
        "  background-color: #ffffff;"
        "  border: 1px solid #bcd3e8;"
        "  border-radius: 16px;"
        "}"
    );
    applyCardElevation(boxBooking, 24, 8, 28);
    QVBoxLayout *bookOuterLay = new QVBoxLayout(boxBooking);
    bookOuterLay->setContentsMargins(0, 20, 0, 22);
    bookOuterLay->setSpacing(0);

    // Top stub: selected route + hero price + rule
    QVBoxLayout *stubTopLay = new QVBoxLayout();
    stubTopLay->setContentsMargins(22, 0, 22, 12);
    stubTopLay->setSpacing(8);

    QLabel *lblBookingHeader = new QLabel("Tuyến đã chọn", boxBooking);
    lblBookingHeader->setStyleSheet("font-size: 13px; font-weight: 500; color: #46607c; background: transparent; border: none;");
    stubTopLay->addWidget(lblBookingHeader);

    QHBoxLayout *stubRouteRow = new QHBoxLayout();
    stubRouteRow->setSpacing(10);
    lblCityStubCode = new QLabel("R04", boxBooking);
    QFont stubMono = lblCityStubCode->font();
    stubMono.setPointSize(9);
    stubMono.setWeight(QFont::Bold);
    lblCityStubCode->setFont(stubMono);
    lblCityStubCode->setFixedHeight(26);
    lblCityStubCode->setMinimumWidth(48);
    lblCityStubCode->setAlignment(Qt::AlignCenter);
    lblCityStubCode->setStyleSheet("background-color: #f5b83d; color: #3b2a00; border: none; border-radius: 8px; padding: 0 10px;");

    lblCityStubPath = new QLabel("BX Trung Tâm › Cầu Sông Hàn", boxBooking);
    lblCityStubPath->setWordWrap(true);
    lblCityStubPath->setStyleSheet("font-size: 16px; font-weight: 600; color: #0c2340; background: transparent; border: none;");
    stubRouteRow->addWidget(lblCityStubCode, 0, Qt::AlignTop);
    stubRouteRow->addWidget(lblCityStubPath, 1);
    stubTopLay->addLayout(stubRouteRow);

    lblCityPriceBanner = new QLabel(
        "<span style='font-size: 28px; font-weight: 700; color: #1d6fe0;'>6.000 ₫</span> "
        "<span style='font-size: 13px; color: #46607c;'>/ lượt</span>",
        boxBooking
    );
    lblCityPriceBanner->setTextFormat(Qt::RichText);
    lblCityPriceBanner->setWordWrap(true);
    lblCityPriceBanner->setStyleSheet("padding: 2px 0; background: transparent; border: none;");
    stubTopLay->addWidget(lblCityPriceBanner);

    lblCityTicketRule = new QLabel("Vé lượt có giá trị 1 lần lên xe trên tuyến này, hết hạn cuối ngày mua.", boxBooking);
    lblCityTicketRule->setWordWrap(true);
    lblCityTicketRule->setStyleSheet("color: #46607c; font-size: 13px; line-height: 1.4; background: transparent; border: none;");
    stubTopLay->addWidget(lblCityTicketRule);
    bookOuterLay->addLayout(stubTopLay);

    // Perforated ticket tear line with side cutouts matching #d4e7f8 sky
    bookOuterLay->addWidget(new TicketPerforationWidget(boxBooking));

    // Bottom ticket body: route switch, ticket type, passenger inputs, summary, CTA
    QVBoxLayout *bookLayout = new QVBoxLayout();
    bookLayout->setContentsMargins(22, 8, 22, 0);
    bookLayout->setSpacing(9);

    QLabel *lblRoute = new QLabel("Đổi tuyến", boxBooking);
    lblRoute->setStyleSheet("font-size: 13.5px; font-weight: 500; color: #0c2340;");
    bookLayout->addWidget(lblRoute);

    cbCityRouteId = new QComboBox(boxBooking);
    configureModernCombo(cbCityRouteId, 40, 14);
    bookLayout->addWidget(cbCityRouteId);

    lblCityRouteHoursNote = new QLabel(boxBooking);
    lblCityRouteHoursNote->setWordWrap(true);
    lblCityRouteHoursNote->setStyleSheet("font-size: 12px; color: #1d6fe0; background: transparent; border: none;");
    lblCityRouteHoursNote->hide();
    bookLayout->addWidget(lblCityRouteHoursNote);

    QLabel *lblType = new QLabel("Loại vé", boxBooking);
    lblType->setStyleSheet("font-size: 13.5px; font-weight: 500; color: #0c2340; margin-top: 2px;");
    bookLayout->addWidget(lblType);

    cbCityTicketType = new QComboBox(boxBooking);
    cbCityTicketType->addItem("Vé lượt (1 lượt)", 0);
    cbCityTicketType->addItem("Vé tháng đơn tuyến (30 ngày)", 1);
    cbCityTicketType->addItem("Vé tháng liên tuyến (30 ngày)", 2);
    configureModernCombo(cbCityTicketType, 40, 14);
    bookLayout->addWidget(cbCityTicketType);

    QLabel *lblName = new QLabel("Họ và tên <span style='color: #c2410c;'>*</span>", boxBooking);
    lblName->setTextFormat(Qt::RichText);
    lblName->setStyleSheet("font-size: 13.5px; font-weight: 500; color: #0c2340; margin-top: 2px;");
    bookLayout->addWidget(lblName);

    const QString cityInputStyle =
        "QLineEdit { height: 42px; border: 1px solid #bcd3e8; border-radius: 12px; padding: 0 14px; font-size: 14px; background-color: #ffffff; color: #0c2340; }"
        "QLineEdit:focus { border: 1.5px solid #3b8bf0; }";

    txtCityName = new QLineEdit(boxBooking);
    txtCityName->setPlaceholderText("Nguyễn Văn A");
    txtCityName->setStyleSheet(cityInputStyle);
    bookLayout->addWidget(txtCityName);

    QLabel *lblPhone = new QLabel("Số điện thoại <span style='color: #c2410c;'>*</span>", boxBooking);
    lblPhone->setTextFormat(Qt::RichText);
    lblPhone->setStyleSheet("font-size: 13.5px; font-weight: 500; color: #0c2340; margin-top: 2px;");
    bookLayout->addWidget(lblPhone);

    txtCityPhone = new QLineEdit(boxBooking);
    txtCityPhone->setMaxLength(10);
    txtCityPhone->setValidator(new QRegularExpressionValidator(QRegularExpression("^[0-9]{0,10}$"), this));
    txtCityPhone->setPlaceholderText("0905123456");
    txtCityPhone->setStyleSheet(cityInputStyle);
    bookLayout->addWidget(txtCityPhone);

    QHBoxLayout *sumLay = new QHBoxLayout();
    sumLay->setContentsMargins(2, 6, 2, 2);
    lblCityOrderLeft = new QLabel("1 vé lượt", boxBooking);
    lblCityOrderLeft->setStyleSheet("font-size: 14px; font-weight: 600; color: #0c2340; background: transparent; border: none;");
    lblCityOrderSummary = new QLabel("6.000 ₫", boxBooking);
    lblCityOrderSummary->setStyleSheet("font-size: 14.5px; font-weight: 700; color: #0c2340; background: transparent; border: none;");
    sumLay->addWidget(lblCityOrderLeft);
    sumLay->addStretch(1);
    sumLay->addWidget(lblCityOrderSummary);
    bookLayout->addLayout(sumLay);

    lblCityNeedHint = new QLabel("Nhập họ tên và số điện thoại để đặt vé.", boxBooking);
    lblCityNeedHint->setWordWrap(true);
    lblCityNeedHint->setStyleSheet("font-size: 12.5px; color: #46607c; background: transparent; border: none;");
    bookLayout->addWidget(lblCityNeedHint);

    btnBookCity = new QPushButton("Đặt vé này", boxBooking);
    btnBookCity->setCursor(Qt::PointingHandCursor);
    btnBookCity->setEnabled(false);
    btnBookCity->setStyleSheet(
        "QPushButton {"
        "  background-color: #1d6fe0;"
        "  color: #ffffff;"
        "  font-weight: 600;"
        "  font-size: 14px;"
        "  height: 44px;"
        "  border-radius: 22px;"
        "  border: none;"
        "  margin-top: 4px;"
        "}"
        "QPushButton:hover:enabled { background-color: #185ec2; }"
        "QPushButton:pressed:enabled { background-color: #0f4799; }"
        "QPushButton:disabled { background-color: #c2cfdc; color: #4b5f75; }"
    );
    bookLayout->addWidget(btnBookCity);
    bookOuterLay->addLayout(bookLayout);

    layout->addWidget(boxBooking, 0, Qt::AlignTop);

    pageContentLay->addLayout(layout, 1);
    pageContentLay->addWidget(new CitySceneFooterWidget(pageContent));

    pageScroll->setWidget(pageContent);
    tabRootLay->addWidget(pageScroll);

    auto syncDirButtons = [this]() {
        const QString dirOn =
            "QPushButton { background-color: #1d6fe0; color: #ffffff; font-size: 13px; font-weight: 600; border: none; border-radius: 14px; padding: 5px 16px; }";
        const QString dirOff =
            "QPushButton { background: transparent; color: #46607c; font-size: 13px; font-weight: 500; border: none; border-radius: 14px; padding: 5px 16px; }"
            "QPushButton:hover { color: #0c2340; }";
        if (btnCityDirOutbound) btnCityDirOutbound->setStyleSheet(cityStopsDirection == 0 ? dirOn : dirOff);
        if (btnCityDirReturn) btnCityDirReturn->setStyleSheet(cityStopsDirection == 1 ? dirOn : dirOff);
    };
    syncDirButtons();

    connect(btnCityDirOutbound, &QPushButton::clicked, [this, syncDirButtons]() {
        cityStopsDirection = 0;
        syncDirButtons();
        if (!currentCityRouteId.isEmpty()) {
            updateCityRouteDetailCard(currentCityRouteId.toStdString());
        }
    });
    connect(btnCityDirReturn, &QPushButton::clicked, [this, syncDirButtons]() {
        cityStopsDirection = 1;
        syncDirButtons();
        if (!currentCityRouteId.isEmpty()) {
            updateCityRouteDetailCard(currentCityRouteId.toStdString());
        }
    });

    connect(cbCityTicketType, QOverload<int>::of(&QComboBox::currentIndexChanged), [this](int idx) {
        if (idx == 0) {
            lblCityPriceBanner->setText(
                "<span style='font-size: 28px; font-weight: 700; color: #1d6fe0;'>6.000 ₫</span> "
                "<span style='font-size: 13px; color: #46607c;'>/ lượt</span>"
            );
            if (lblCityTicketRule) {
                lblCityTicketRule->setText("Vé lượt có giá trị 1 lần lên xe trên tuyến này, hết hạn cuối ngày mua.");
            }
            cbCityRouteId->setEnabled(true);
            QString curId = cbCityRouteId->currentData().toString();
            selectCityRouteById(curId);
        } else if (idx == 1) {
            lblCityPriceBanner->setText(
                "<span style='font-size: 28px; font-weight: 700; color: #1d6fe0;'>130.000 ₫</span> "
                "<span style='font-size: 13px; color: #46607c;'>/ 30 ngày · Đơn tuyến</span>"
            );
            if (lblCityTicketRule) {
                lblCityTicketRule->setText("Không giới hạn số lượt trong 30 ngày trên đúng 1 tuyến cố định đã chọn.");
            }
            cbCityRouteId->setEnabled(true);
            QString curId = cbCityRouteId->currentData().toString();
            selectCityRouteById(curId);
        } else if (idx == 2) {
            lblCityPriceBanner->setText(
                "<span style='font-size: 28px; font-weight: 700; color: #1d6fe0;'>200.000 ₫</span> "
                "<span style='font-size: 13px; color: #46607c;'>/ 30 ngày · Liên tuyến</span>"
            );
            if (lblCityStubCode) lblCityStubCode->setText("ALL");
            if (lblCityStubPath) lblCityStubPath->setText("Toàn hệ thống Đà Nẵng");
            if (lblCityTicketRule) {
                lblCityTicketRule->setText("Không giới hạn số lượt trong 30 ngày trên toàn bộ các tuyến buýt nội đô.");
            }
            cbCityRouteId->setEnabled(false);
            if (lblCityRouteHoursNote) lblCityRouteHoursNote->hide();
            if (tblCityRoutes) {
                tblCityRoutes->clearSelection();
                updateCityTableSelectionBadges();
            }
        }
        updateCityOrderSummary();
    });

    connect(cbCityRouteId, QOverload<int>::of(&QComboBox::currentIndexChanged), [this](int idx) {
        if (idx < 0) return;
        QString curId = cbCityRouteId->currentData().toString();
        updateCityRouteHoursDisplay(curId.toStdString());
        updateCityRouteDetailCard(curId.toStdString());
        if (cbCityTicketType->currentData().toInt() != 2 && tblCityRoutes) {
            tblCityRoutes->blockSignals(true);
            for (int r = 0; r < tblCityRoutes->rowCount(); r++) {
                QTableWidgetItem *it = tblCityRoutes->item(r, 0);
                if (it && it->data(Qt::UserRole).toString() == curId) {
                    tblCityRoutes->selectRow(r);
                    break;
                }
            }
            tblCityRoutes->blockSignals(false);
            updateCityTableSelectionBadges();
        }
        updateCityOrderSummary();
    });

    connect(tblCityRoutes, &QTableWidget::cellClicked, [this](int row, int col) {
        Q_UNUSED(col);
        if (!tblCityRoutes || !cbCityRouteId) return;
        QTableWidgetItem *idItem = tblCityRoutes->item(row, 0);
        if (!idItem) return;
        QString rId = idItem->data(Qt::UserRole).toString();
        if (rId.isEmpty()) rId = idItem->text();
        selectCityRouteById(rId);
    });

    if (txtSearchCityRoute) {
        connect(txtSearchCityRoute, &QLineEdit::textChanged, [this](const QString&) {
            applyCityRouteFilters();
        });
    }

    connect(txtCityName, &QLineEdit::textChanged, [this](const QString&) { updateCityBookButtonState(); });
    connect(txtCityPhone, &QLineEdit::textChanged, [this](const QString&) { updateCityBookButtonState(); });

    connect(btnBookCity, &QPushButton::clicked, this, &MainWindow::onBookCityTicket);
    refreshCityRoutesTable();

    return tab;
}

void MainWindow::selectCityRouteById(const QString& routeId) {
    if (routeId.isEmpty() || !cbCityRouteId) return;
    if (cbCityTicketType && cbCityTicketType->currentData().toInt() == 2) {
        cbCityTicketType->setCurrentIndex(0);
    }
    int comboIdx = cbCityRouteId->findData(routeId);
    if (comboIdx >= 0) {
        if (cbCityRouteId->currentIndex() != comboIdx) {
            cbCityRouteId->setCurrentIndex(comboIdx);
        } else {
            updateCityRouteHoursDisplay(routeId.toStdString());
            updateCityRouteDetailCard(routeId.toStdString());
            if (tblCityRoutes) {
                tblCityRoutes->blockSignals(true);
                for (int r = 0; r < tblCityRoutes->rowCount(); r++) {
                    QTableWidgetItem *it = tblCityRoutes->item(r, 0);
                    if (it && it->data(Qt::UserRole).toString() == routeId) {
                        tblCityRoutes->selectRow(r);
                        break;
                    }
                }
                tblCityRoutes->blockSignals(false);
                updateCityTableSelectionBadges();
            }
            updateCityOrderSummary();
        }
    }
}

void MainWindow::updateCityTableSelectionBadges() {
    if (!tblCityRoutes) return;
    int selRow = -1;
    QList<QTableWidgetSelectionRange> ranges = tblCityRoutes->selectedRanges();
    if (!ranges.isEmpty()) {
        selRow = ranges.first().topRow();
    }
    for (int r = 0; r < tblCityRoutes->rowCount(); r++) {
        bool isSel = (r == selRow);
        if (RouteCodeCellWidget *cw = dynamic_cast<RouteCodeCellWidget*>(tblCityRoutes->cellWidget(r, 0))) {
            cw->setSelected(isSel);
        }
        if (RoutePathCellWidget *pw = dynamic_cast<RoutePathCellWidget*>(tblCityRoutes->cellWidget(r, 1))) {
            pw->setSelected(isSel);
        }
    }
}

void MainWindow::applyCityRouteFilters() {
    if (!tblCityRoutes) return;
    QString query = txtSearchCityRoute ? txtSearchCityRoute->text().trimmed().toLower() : "";

    int visibleCount = 0;
    for (int i = 0; i < tblCityRoutes->rowCount(); i++) {
        bool matchSearch = query.isEmpty();
        if (!matchSearch) {
            for (int j = 0; j < tblCityRoutes->columnCount(); j++) {
                QTableWidgetItem *item = tblCityRoutes->item(i, j);
                QString cellTxt = item ? item->text() : "";
                if (cellTxt.isEmpty() && item) {
                    cellTxt = item->data(Qt::UserRole).toString();
                }
                if (!cellTxt.isEmpty() && cellTxt.toLower().contains(query)) {
                    matchSearch = true;
                    break;
                }
                if (j == 1 && item) {
                    QString extraTxt = item->data(Qt::UserRole + 1).toString();
                    if (!extraTxt.isEmpty() && extraTxt.toLower().contains(query)) {
                        matchSearch = true;
                        break;
                    }
                }
            }
        }

        bool matchPill = true;
        if (cityFilterMode == 1) {
            QTableWidgetItem *depItem = tblCityRoutes->item(i, 1);
            QString dep = depItem ? depItem->data(Qt::UserRole).toString() : "";
            matchPill = (dep == "BX Trung Tâm");
        } else if (cityFilterMode == 2) {
            QTableWidgetItem *distItem = tblCityRoutes->item(i, 4);
            double km = distItem ? distItem->data(Qt::UserRole).toDouble() : 999.0;
            matchPill = (km < 20.0);
        } else if (cityFilterMode == 3) {
            QTableWidgetItem *arrItem = tblCityRoutes->item(i, 3);
            QString arr = arrItem ? arrItem->text() : "";
            matchPill = (arr == "21:00");
        }

        bool showRow = (matchSearch && matchPill);
        tblCityRoutes->setRowHidden(i, !showRow);
        if (showRow) visibleCount++;
    }
    if (lblCityEmpty) {
        lblCityEmpty->setVisible(visibleCount == 0);
    }
    updateCityRoutesTableHeight();
}

void MainWindow::updateCityRoutesTableHeight() {
    if (!tblCityRoutes) return;
    int visibleRows = 0;
    for (int i = 0; i < tblCityRoutes->rowCount(); i++) {
        if (!tblCityRoutes->isRowHidden(i)) visibleRows++;
    }
    int headerH = tblCityRoutes->horizontalHeader()->sizeHint().height();
    if (headerH < 38) headerH = 42;
    int rowsToShow = qMax(1, qMin(visibleRows, 12));
    int totalH = headerH + rowsToShow * 58 + 4;
    tblCityRoutes->setMinimumHeight(totalH);
    tblCityRoutes->setMaximumHeight(totalH);
}

void MainWindow::refreshCityRoutesTable() {
    tblCityRoutes->setRowCount(0);
    cbCityRouteId->blockSignals(true);
    cbCityRouteId->clear();

    const LinkedList<Route>& list = routeMgr.getRouteList();
    int row = 0;
    for (int i = 0; i < list.size(); i++) {
        if (list[i].getRouteType() == BusType::CITY) {
            tblCityRoutes->insertRow(row);

            QString rId = QString::fromStdString(list[i].getRouteId());
            QString dep = QString::fromStdString(list[i].getDepartureTime());
            QString arr = QString::fromStdString(list[i].getArrivalTime());
            QString depPlace = QString::fromStdString(list[i].getDeparture());
            QString destPlace = QString::fromStdString(list[i].getDestination());

            QTableWidgetItem *item0 = new QTableWidgetItem("");
            item0->setData(Qt::UserRole, rId);
            tblCityRoutes->setItem(row, 0, item0);
            tblCityRoutes->setCellWidget(row, 0, new RouteCodeCellWidget(rId, isRouteLiveNow(dep, arr), tblCityRoutes));

            QString routePath = QString("%1 › %2").arg(depPlace, destPlace);
            QTableWidgetItem *pathItem = new QTableWidgetItem("");
            pathItem->setData(Qt::UserRole, depPlace);
            QStringList allSearchTokens;
            allSearchTokens << rId << depPlace << destPlace;
            for (const std::string& st : list[i].getOutboundStops()) {
                allSearchTokens << QString::fromStdString(st);
            }
            for (const std::string& st : list[i].getReturnStops()) {
                allSearchTokens << QString::fromStdString(st);
            }
            pathItem->setData(Qt::UserRole + 1, allSearchTokens.join(" | "));
            tblCityRoutes->setItem(row, 1, pathItem);
            tblCityRoutes->setCellWidget(row, 1, new RoutePathCellWidget(depPlace, destPlace, tblCityRoutes));

            QTableWidgetItem *itemDep = new QTableWidgetItem(dep);
            itemDep->setTextAlignment(Qt::AlignRight | Qt::AlignVCenter);
            itemDep->setForeground(QColor("#0c2340"));
            tblCityRoutes->setItem(row, 2, itemDep);

            QTableWidgetItem *itemArr = new QTableWidgetItem(arr);
            itemArr->setTextAlignment(Qt::AlignRight | Qt::AlignVCenter);
            itemArr->setForeground(QColor("#0c2340"));
            tblCityRoutes->setItem(row, 3, itemArr);

            double dist = list[i].getDistanceKm();
            QTableWidgetItem *itemDist = new QTableWidgetItem(formatDistanceVN(dist));
            itemDist->setData(Qt::UserRole, dist);
            itemDist->setTextAlignment(Qt::AlignRight | Qt::AlignVCenter);
            itemDist->setForeground(QColor("#0c2340"));
            tblCityRoutes->setItem(row, 4, itemDist);

            QString comboText = QString("%1 · %2").arg(rId, routePath);
            cbCityRouteId->addItem(comboText, rId);
            row++;
        }
    }
    cbCityRouteId->blockSignals(false);
    applyCityRouteFilters();

    if (cbCityRouteId->count() > 0) {
        QString targetId = (!currentCityRouteId.isEmpty() && cbCityRouteId->findData(currentCityRouteId) >= 0)
                               ? currentCityRouteId
                               : cbCityRouteId->currentData().toString();
        selectCityRouteById(targetId);
    }
    updateCityOrderSummary();
    updateCityBookButtonState();
}

void MainWindow::updateCityRouteHoursDisplay(const std::string& routeId) {
    Route* r = routeMgr.findRoute(routeId);
    if (!r || !lblCityRouteHoursNote) return;
    QString dep = QString::fromStdString(r->getDepartureTime());
    QString arr = QString::fromStdString(r->getArrivalTime());
    if (dep != "05:30" || arr != "21:00") {
        lblCityRouteHoursNote->setText(QString("Lưu ý: Tuyến %1 chạy khung giờ %2 – %3").arg(QString::fromStdString(routeId), dep, arr));
        lblCityRouteHoursNote->show();
    } else {
        lblCityRouteHoursNote->hide();
    }
}

void MainWindow::updateCityRouteDetailCard(const std::string& routeId) {
    Route* r = routeMgr.findRoute(routeId);
    if (!r) return;
    QString rIdStr = QString::fromStdString(r->getRouteId());
    currentCityRouteId = rIdStr;
    QString pathStr = QString("%1 › %2")
                          .arg(QString::fromStdString(r->getDeparture()), QString::fromStdString(r->getDestination()));

    if (cbCityTicketType && cbCityTicketType->currentData().toInt() != 2) {
        if (lblCityStubCode) lblCityStubCode->setText(rIdStr);
        if (lblCityStubPath) lblCityStubPath->setText(pathStr);
    }

    if (!cityStopsCard || !cityStopsListLayout) return;

    QLayoutItem *child = nullptr;
    while ((child = cityStopsListLayout->takeAt(0)) != nullptr) {
        if (child->widget()) {
            delete child->widget();
        }
        delete child;
    }

    const std::vector<std::string>& stops = (cityStopsDirection == 0) ? r->getOutboundStops() : r->getReturnStops();
    if (stops.empty() && r->getOutboundStops().empty() && r->getReturnStops().empty()) {
        cityStopsCard->hide();
        return;
    }
    cityStopsCard->show();

    if (lblCityStopsTitle) {
        lblCityStopsTitle->setText(QString("Trạm dừng · %1").arg(rIdStr));
    }
    if (lblCityStopsCount) {
        lblCityStopsCount->setText(QString("%1 trạm").arg(stops.size()));
    }
    if (lblCitySumDist) {
        lblCitySumDist->setText(formatDistanceVN(r->getDistanceKm()) + " km");
    }
    if (lblCitySumHours) {
        lblCitySumHours->setText(QString("%1 – %2")
                                     .arg(QString::fromStdString(r->getDepartureTime()), QString::fromStdString(r->getArrivalTime())));
    }
    if (lblCitySumCount) {
        lblCitySumCount->setText(QString("%1 trạm mỗi chiều").arg(stops.size()));
    }

    if (stops.empty()) {
        QLabel *emptyLbl = new QLabel("Chưa có dữ liệu trạm dừng cho chiều này.");
        emptyLbl->setStyleSheet("font-size: 13px; color: #46607c; font-style: italic; background: transparent; border: none;");
        cityStopsListLayout->addWidget(emptyLbl);
        return;
    }

    const LinkedList<Route>& allRoutes = routeMgr.getRouteList();
    int total = static_cast<int>(stops.size());
    for (int i = 0; i < total; i++) {
        QString stopName = QString::fromStdString(stops[i]);
        QString normTarget = normalizeStopBase(stopName);
        QStringList transferRoutes;

        for (int j = 0; j < allRoutes.size(); j++) {
            if (allRoutes[j].getRouteType() != BusType::CITY) continue;
            QString otherId = QString::fromStdString(allRoutes[j].getRouteId());
            if (otherId == rIdStr) continue;

            bool matched = false;
            for (const std::string& os : allRoutes[j].getOutboundStops()) {
                if (normalizeStopBase(QString::fromStdString(os)) == normTarget) {
                    matched = true;
                    break;
                }
            }
            if (!matched) {
                for (const std::string& rs : allRoutes[j].getReturnStops()) {
                    if (normalizeStopBase(QString::fromStdString(rs)) == normTarget) {
                        matched = true;
                        break;
                    }
                }
            }
            if (matched && !transferRoutes.contains(otherId)) {
                transferRoutes << otherId;
            }
        }

        cityStopsListLayout->addWidget(new RouteStopRowWidget(
            stopName, i, total, transferRoutes,
            [this](const QString& targetRouteId) {
                selectCityRouteById(targetRouteId);
            },
            cityStopsCard
        ));
    }
}

void MainWindow::updateCityOrderSummary() {
    if (!lblCityOrderSummary || !cbCityTicketType) return;
    int idx = cbCityTicketType->currentData().toInt();
    QString rId = cbCityRouteId ? cbCityRouteId->currentData().toString() : "";
    double discountRate = (currentAccount != nullptr) ? currentAccount->getDiscountRate() : 0.0;
    QString discountSuffix = (discountRate > 0.0) ? QString(" (-%1% Ưu tiên)").arg(static_cast<int>(discountRate * 100)) : "";

    double price = 200000.0;
    if (idx == 0) {
        price = 6000.0 * (1.0 - discountRate);
        if (lblCityOrderLeft) lblCityOrderLeft->setText(QString("1 vé lượt · %1%2").arg(rId, discountSuffix));
    } else if (idx == 1) {
        price = 130000.0 * (1.0 - discountRate);
        if (lblCityOrderLeft) lblCityOrderLeft->setText(QString("Vé tháng đơn tuyến · %1%2").arg(rId, discountSuffix));
    } else {
        price = 200000.0 * (1.0 - discountRate);
        if (lblCityOrderLeft) lblCityOrderLeft->setText(QString("Vé tháng liên tuyến%1").arg(discountSuffix));
    }
    lblCityOrderSummary->setText(formatCurrencyVN(price));
}

void MainWindow::updateCityBookButtonState() {
    if (!btnBookCity) return;
    bool hasName = txtCityName && txtCityName->text().trimmed().length() > 1;
    QString phone = txtCityPhone ? txtCityPhone->text().trimmed() : "";
    bool hasValidPhone = (phone.length() == 10 && phone.startsWith('0'));
    bool hasRoute = !cbCityRouteId || cbCityRouteId->count() > 0 || (cbCityTicketType && cbCityTicketType->currentData().toInt() == 2);
    bool ready = hasName && hasValidPhone && hasRoute;
    btnBookCity->setEnabled(ready);
    if (lblCityNeedHint) {
        lblCityNeedHint->setVisible(!ready);
    }
}

void MainWindow::onBookCityTicket() {
    std::string name = txtCityName->text().trimmed().toStdString();
    std::string phone = txtCityPhone->text().trimmed().toStdString();
    int typeIdx = cbCityTicketType->currentData().toInt();
    CityTicketType cType = static_cast<CityTicketType>(typeIdx);

    if (name.empty() || phone.empty() || (cType != CityTicketType::MONTHLY_INTER_ROUTE && cbCityRouteId->count() == 0)) {
        showModernAlert(this, ModernDialogTone::Warning, "Thiếu thông tin",
                        "Vui lòng nhập đầy đủ Họ tên và Số điện thoại hành khách trước khi đặt vé.");
        return;
    }

    std::string phoneErr;
    if (!Account::validatePhone(phone, &phoneErr)) {
        showModernAlert(this, ModernDialogTone::Warning, "Số điện thoại không hợp lệ",
                        QString::fromStdString(phoneErr));
        txtCityPhone->setFocus();
        return;
    }

    std::string routeId = "ALL";
    double basePrice = 200000.0;
    std::string depTime = "05:30";
    std::string arrTime = "21:00";

    if (cType != CityTicketType::MONTHLY_INTER_ROUTE) {
        routeId = cbCityRouteId->currentData().toString().toStdString();
        Route* r = routeMgr.findRoute(routeId);
        basePrice = (cType == CityTicketType::SINGLE_PASS) ? 6000.0 : 130000.0;
        if (r) {
            depTime = r->getDepartureTime();
            arrTime = r->getArrivalTime();
        }
    }

    double discountRate = 0.0;
    if (currentAccount != nullptr) {
        std::string myPhone = resolveCurrentUserPhone();
        bool isSelfBooking = (!myPhone.empty() && phone == myPhone) ||
                             (myPhone.empty() && name == currentAccount->getFullName());
        if (isSelfBooking) {
            discountRate = currentAccount->getDiscountRate();
        }
    }
    if (discountRate > 0.0) {
        basePrice = basePrice * (1.0 - discountRate);
    }

    std::string bookingDate = CityBusTicket::getCurrentDateStr();
    std::string expDate = CityBusTicket::calculateExpiryDate(bookingDate, cType);
    std::string tId = ticketMgr.getNextTicketId("TC_", 500);

    CityBusTicket* ticket = new CityBusTicket(tId, name, phone, bookingDate, basePrice, cType, routeId, expDate, depTime, arrTime, 0);
    ticketMgr.addTicket(ticket);
    saveData();

    QString ticketTypeLabel = QString::fromStdString(ticket->getTicketTypeLabel());
    QString routeLabel = (cType == CityTicketType::MONTHLY_INTER_ROUTE)
                         ? "Toàn bộ tuyến nội thành (Liên tuyến)"
                         : QString::fromStdString(routeId);
    QString expiryLabel = (cType == CityTicketType::SINGLE_PASS)
                          ? QString("%1 (Hết hạn 23:59 cuối ngày mua)").arg(QString::fromStdString(expDate))
                          : QString("%1 (Không giới hạn lượt trong 30 ngày)").arg(QString::fromStdString(expDate));

    QVector<QPair<QString, QString>> details = {
        {"Mã vé", QString::fromStdString(tId)},
        {"Hành khách", QString::fromStdString(name)},
        {"Số điện thoại", QString::fromStdString(phone)},
        {"Phạm vi tuyến", routeLabel},
        {"Giờ hoạt động", QString("%1 - %2").arg(QString::fromStdString(depTime), QString::fromStdString(arrTime))},
        {"Loại vé", ticketTypeLabel},
        {"Ngày mua", QString::fromStdString(bookingDate)},
        {"Hạn sử dụng", expiryLabel}
    };
    if (discountRate > 0.0) {
        details.append({"Ưu đãi", QString("%1 (Giảm %2%)")
                                      .arg(QString::fromStdString(currentAccount->getPriorityCategoryLabel()))
                                      .arg(static_cast<int>(discountRate * 100))});
    }
    showTicketReceiptDialog(
        this,
        "Đặt vé nội đô thành công!",
        "Vé xe bus DanaBus của bạn đã được xuất trên hệ thống.",
        details,
        QString("%1 VNĐ").arg(formatCurrencyVND(ticket->calculateFinalPrice()))
    );

    if (currentAccount && currentAccount->getRole() == UserRole::USER) {
        txtCityName->setText(QString::fromStdString(currentAccount->getFullName()));
        txtCityPhone->setText(QString::fromStdString(resolveCurrentUserPhone()));
    } else {
        txtCityName->clear();
        txtCityPhone->clear();
    }
    updateCityBookButtonState();
}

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

QWidget* MainWindow::createIntercityBusTab() {
    QWidget *tab = new QWidget();
    QVBoxLayout *tabRootLay = new QVBoxLayout(tab);
    tabRootLay->setContentsMargins(0, 0, 0, 0);
    tabRootLay->setSpacing(0);

    QScrollArea *pageScroll = new QScrollArea(tab);
    pageScroll->setWidgetResizable(true);
    pageScroll->setFrameShape(QFrame::NoFrame);
    pageScroll->setStyleSheet("QScrollArea { background: transparent; border: none; }");

    QWidget *pageContent = new QWidget(pageScroll);
    pageContent->setStyleSheet("background: transparent;");
    QVBoxLayout *pageContentLay = new QVBoxLayout(pageContent);
    pageContentLay->setContentsMargins(0, 0, 0, 0);
    pageContentLay->setSpacing(0);

    QHBoxLayout *mainLayout = new QHBoxLayout();
    mainLayout->setContentsMargins(28, 16, 28, 20);
    mainLayout->setSpacing(28);

    // Left column: 3-item strip, legend, vertical coach map
    QWidget *seatPane = new QWidget(pageContent);
    seatPane->setStyleSheet("background: transparent;");
    QVBoxLayout *seatBoxLay = new QVBoxLayout(seatPane);
    seatBoxLay->setContentsMargins(0, 0, 0, 0);
    seatBoxLay->setSpacing(14);

    // 3-item structured trip info card
    QFrame *bannerTrip = new QFrame(seatPane);
    bannerTrip->setObjectName("intercitySummaryStrip");
    bannerTrip->setStyleSheet("QFrame#intercitySummaryStrip { background-color: #ffffff; border: 1px solid #bcd3e8; border-radius: 16px; }");
    applyCardElevation(bannerTrip, 20, 4, 14);
    QHBoxLayout *bannerLay = new QHBoxLayout(bannerTrip);
    bannerLay->setContentsMargins(20, 14, 20, 14);
    bannerLay->setSpacing(28);

    auto makeTripInfoCol = [&](const QString& caption, QLabel*& valLbl, const QString& initText, const QString& colorHex, bool monoFont = false) {
        QVBoxLayout *col = new QVBoxLayout();
        col->setSpacing(2);
        QLabel *cap = new QLabel(caption, bannerTrip);
        cap->setStyleSheet("font-size: 11.5px; font-weight: 600; color: #46607c; background: transparent; border: none;");
        valLbl = new QLabel(initText, bannerTrip);
        valLbl->setStyleSheet(QString("font-size: 13.5px; font-weight: 700; color: %1; background: transparent; border: none;").arg(colorHex));
        if (monoFont) {
            QFont mono = QFontDatabase::systemFont(QFontDatabase::FixedFont);
            mono.setPointSize(10);
            mono.setWeight(QFont::DemiBold);
            valLbl->setFont(mono);
        }
        col->addWidget(cap);
        col->addWidget(valLbl);
        bannerLay->addLayout(col);
    };

    auto addBannerDivider = [&]() {
        QFrame *div = new QFrame(bannerTrip);
        div->setFixedWidth(1);
        div->setStyleSheet("background-color: #bcd3e8; border: none;");
        bannerLay->addWidget(div);
    };

    makeTripInfoCol("Tuyến & giờ khởi hành", lblTripRouteVal, "--", "#0c2340");
    addBannerDivider();
    makeTripInfoCol("Biển số xe", lblTripPlateVal, "--", "#46607c", true);
    addBannerDivider();
    makeTripInfoCol("Tình trạng chỗ", lblTripSeatsVal, "--", "#1d6fe0");
    bannerLay->addStretch(1);
    seatBoxLay->addWidget(bannerTrip);

    // Legend with 3 crisp swatches matching exact seat appearance, close above the coach
    QHBoxLayout *legendLay = new QHBoxLayout();
    legendLay->setContentsMargins(4, 2, 4, 0);
    legendLay->setSpacing(16);
    legendLay->addStretch(1);

    auto addLegendItem = [&](int mode, const QString& labelText) {
        QHBoxLayout *itemLay = new QHBoxLayout();
        itemLay->setSpacing(6);
        itemLay->addWidget(new SeatLegendSwatch(mode, seatPane));
        QLabel *lbl = new QLabel(labelText, seatPane);
        lbl->setStyleSheet("font-size: 12.5px; font-weight: 500; color: #0c2340;");
        itemLay->addWidget(lbl);
        legendLay->addLayout(itemLay);
    };

    addLegendItem(0, "Trống");
    addLegendItem(1, "Đã đặt");
    addLegendItem(2, "Đang chọn");
    legendLay->addStretch(1);
    seatBoxLay->addLayout(legendLay);

    VerticalBusWidget *busWidget = new VerticalBusWidget(seatPane);
    applyCardElevation(busWidget, 22, 6, 15);
    seatGridWidget = busWidget->seatsHost();
    seatLayout = new QGridLayout(seatGridWidget);
    seatLayout->setContentsMargins(0, 6, 0, 2);
    seatLayout->setHorizontalSpacing(14);
    seatLayout->setVerticalSpacing(12);
    seatLayout->setColumnMinimumWidth(2, 62); // Spacious open aisle

    seatBoxLay->addWidget(busWidget, 0, Qt::AlignHCenter);
    seatBoxLay->addStretch(1);

    mainLayout->addWidget(seatPane, 1);

    // Right pane: floating white booking card over sky canvas
    QFrame *boxForm = new QFrame(pageContent);
    boxForm->setObjectName("intercityBookingPanel");
    boxForm->setFixedWidth(360);
    boxForm->setStyleSheet(
        "QFrame#intercityBookingPanel {"
        "  background-color: #ffffff;"
        "  border: 1px solid #bcd3e8;"
        "  border-radius: 16px;"
        "}"
    );
    applyCardElevation(boxForm, 24, 8, 28);
    QVBoxLayout *formLay = new QVBoxLayout(boxForm);
    formLay->setContentsMargins(22, 22, 22, 22);
    formLay->setSpacing(10);

    QLabel *lblFormTitle = new QLabel("Thông tin đặt vé", boxForm);
    lblFormTitle->setStyleSheet("font-size: 16.5px; font-weight: 700; color: #0c2340;");
    formLay->addWidget(lblFormTitle);

    QLabel *lblPickedCap = new QLabel("Ghế đã chọn", boxForm);
    lblPickedCap->setStyleSheet("font-size: 13px; font-weight: 500; color: #0c2340; margin-top: 2px;");
    formLay->addWidget(lblPickedCap);

    seatChipsContainer = new QWidget(boxForm);
    seatChipsContainer->setStyleSheet("background: transparent; border: none;");
    seatChipsLayout = new QGridLayout(seatChipsContainer);
    seatChipsLayout->setContentsMargins(0, 0, 0, 2);
    seatChipsLayout->setHorizontalSpacing(6);
    seatChipsLayout->setVerticalSpacing(6);
    formLay->addWidget(seatChipsContainer);

    lblSelectedSeat = new QLabel("Chưa chọn ghế", boxForm);
    lblSelectedSeat->setWordWrap(true);
    lblSelectedSeat->setStyleSheet("font-size: 13px; color: #46607c; padding: 2px 0; background: transparent; border: none;");
    formLay->addWidget(lblSelectedSeat);

    QFrame *topSep = new QFrame(boxForm);
    topSep->setFixedHeight(1);
    topSep->setStyleSheet("background-color: #e6f1fd; border: none;");
    formLay->addWidget(topSep);

    QLabel *lblHovaten = new QLabel("Họ và tên <span style='color: #c2410c;'>*</span>", boxForm);
    lblHovaten->setTextFormat(Qt::RichText);
    lblHovaten->setStyleSheet("font-size: 13px; font-weight: 500; color: #0c2340;");
    formLay->addWidget(lblHovaten);

    txtInterName = new QLineEdit(boxForm);
    txtInterName->setPlaceholderText("Nguyễn Văn A");
    txtInterName->setStyleSheet("QLineEdit { height: 40px; border: 1px solid #bcd3e8; border-radius: 12px; padding: 0 12px; font-size: 13.5px; background-color: #ffffff; color: #0c2340; } QLineEdit:focus { border: 1.5px solid #3b8bf0; }");
    formLay->addWidget(txtInterName);

    QLabel *lblSdt = new QLabel("Số điện thoại <span style='color: #c2410c;'>*</span>", boxForm);
    lblSdt->setTextFormat(Qt::RichText);
    lblSdt->setStyleSheet("font-size: 13px; font-weight: 500; color: #0c2340;");
    formLay->addWidget(lblSdt);

    txtInterPhone = new QLineEdit(boxForm);
    txtInterPhone->setMaxLength(10);
    txtInterPhone->setValidator(new QRegularExpressionValidator(QRegularExpression("^[0-9]{0,10}$"), this));
    txtInterPhone->setPlaceholderText("0905123456");
    txtInterPhone->setStyleSheet("QLineEdit { height: 40px; border: 1px solid #bcd3e8; border-radius: 12px; padding: 0 12px; font-size: 13.5px; background-color: #ffffff; color: #0c2340; } QLineEdit:focus { border: 1.5px solid #3b8bf0; }");
    formLay->addWidget(txtInterPhone);

    QLabel *lblDiemdon = new QLabel("Điểm đón", boxForm);
    lblDiemdon->setStyleSheet("font-size: 13px; font-weight: 500; color: #0c2340;");
    formLay->addWidget(lblDiemdon);

    cbPickup = new QComboBox(boxForm);
    cbPickup->setFixedHeight(38);
    configureModernCombo(cbPickup, 38, 14);
    formLay->addWidget(cbPickup);

    // Swap row cleanly positioned between Điểm đón and Điểm trả
    QHBoxLayout *dropoffHeaderLay = new QHBoxLayout();
    QLabel *lblDiemtra = new QLabel("Điểm trả", boxForm);
    lblDiemtra->setStyleSheet("font-size: 13px; font-weight: 500; color: #0c2340;");
    dropoffHeaderLay->addWidget(lblDiemtra);
    dropoffHeaderLay->addStretch(1);

    btnSwapLocation = new QPushButton(boxForm);
    btnSwapLocation->setIcon(createSwapOutlineIcon(QColor("#1d6fe0")));
    btnSwapLocation->setIconSize(QSize(15, 15));
    btnSwapLocation->setFixedSize(30, 26);
    btnSwapLocation->setCursor(Qt::PointingHandCursor);
    btnSwapLocation->setToolTip("Hoán đổi Điểm đón và Điểm trả");
    btnSwapLocation->setStyleSheet(
        "QPushButton { background: #ffffff; color: #1d6fe0; border: 1px solid #bcd3e8; border-radius: 13px; font-size: 13px; font-weight: 700; }"
        "QPushButton:hover { background: #e6f1fd; border-color: #3b8bf0; }"
    );
    dropoffHeaderLay->addWidget(btnSwapLocation);
    formLay->addLayout(dropoffHeaderLay);

    cbDropoff = new QComboBox(boxForm);
    cbDropoff->setFixedHeight(38);
    configureModernCombo(cbDropoff, 38, 14);
    formLay->addWidget(cbDropoff);

    chkCustomLocation = new QCheckBox("Tự nhập địa điểm đón / trả khác", boxForm);
    chkCustomLocation->setStyleSheet("QCheckBox { font-size: 12.5px; color: #0c2340; margin-top: 2px; }");
    formLay->addWidget(chkCustomLocation);

    lblLocationHint = new QLabel("Gõ trực tiếp địa chỉ đón / trả tùy chỉnh vào hai ô phía trên.", boxForm);
    lblLocationHint->setStyleSheet("color: #1d6fe0; font-size: 11.5px;");
    lblLocationHint->setWordWrap(true);
    lblLocationHint->hide();
    formLay->addWidget(lblLocationHint);

    chkLuggage = new QCheckBox("Gửi thêm hành lý cồng kềnh (+20.000 ₫)", boxForm);
    chkLuggage->setStyleSheet("QCheckBox { font-size: 12.5px; color: #0c2340; margin-bottom: 4px; }");
    formLay->addWidget(chkLuggage);

    // Price summary block
    QFrame *priceBox = new QFrame(boxForm);
    priceBox->setObjectName("interPriceSummary");
    priceBox->setStyleSheet("QFrame#interPriceSummary { background-color: #e6f1fd; border: none; border-radius: 12px; }");
    QVBoxLayout *priceLay = new QVBoxLayout(priceBox);
    priceLay->setContentsMargins(14, 12, 14, 12);
    priceLay->setSpacing(6);

    QHBoxLayout *baseRow = new QHBoxLayout();
    lblInterPriceLabel = new QLabel("Giá vé 0 ₫ × 0", priceBox);
    lblInterPriceLabel->setStyleSheet("font-size: 13px; color: #0c2340; border: none; background: transparent;");
    lblInterTicketPrice = new QLabel("0 ₫", priceBox);
    lblInterTicketPrice->setStyleSheet("font-size: 13px; font-weight: 600; color: #0c2340; border: none; background: transparent;");
    baseRow->addWidget(lblInterPriceLabel);
    baseRow->addStretch(1);
    baseRow->addWidget(lblInterTicketPrice);
    priceLay->addLayout(baseRow);

    QHBoxLayout *totalRow = new QHBoxLayout();
    QLabel *lblTotalCap = new QLabel("Tổng thanh toán", priceBox);
    lblTotalCap->setStyleSheet("font-size: 14px; font-weight: 700; color: #1d6fe0; border: none; background: transparent;");
    lblInterTotalPrice = new QLabel("0 ₫", priceBox);
    lblInterTotalPrice->setStyleSheet("font-size: 17px; font-weight: 700; color: #1d6fe0; border: none; background: transparent;");
    totalRow->addWidget(lblTotalCap);
    totalRow->addStretch(1);
    totalRow->addWidget(lblInterTotalPrice);
    priceLay->addLayout(totalRow);
    formLay->addWidget(priceBox);

    btnBookIntercity = new QPushButton("Đặt ghế", boxForm);
    btnBookIntercity->setCursor(Qt::PointingHandCursor);
    btnBookIntercity->setEnabled(false);
    btnBookIntercity->setStyleSheet(
        "QPushButton {"
        "  background-color: #1d6fe0;"
        "  color: #ffffff;"
        "  font-weight: 600;"
        "  font-size: 14px;"
        "  height: 44px;"
        "  border-radius: 22px;"
        "  border: none;"
        "}"
        "QPushButton:hover:enabled { background-color: #185ec2; }"
        "QPushButton:pressed:enabled { background-color: #0f4799; }"
        "QPushButton:disabled { background-color: #c2cfdc; color: #4b5f75; }"
    );
    formLay->addWidget(btnBookIntercity);

    mainLayout->addWidget(boxForm, 0, Qt::AlignTop);

    pageContentLay->addLayout(mainLayout, 1);
    pageContentLay->addWidget(new CitySceneFooterWidget(pageContent));

    pageScroll->setWidget(pageContent);
    tabRootLay->addWidget(pageScroll);

    connect(btnSwapLocation, &QPushButton::clicked, [this]() {
        QString p = cbPickup->currentText();
        QString d = cbDropoff->currentText();
        if (cbPickup->findText(d) == -1) cbPickup->addItem(d);
        if (cbDropoff->findText(p) == -1) cbDropoff->addItem(p);
        cbPickup->setCurrentText(d);
        cbDropoff->setCurrentText(p);
    });

    connect(chkCustomLocation, &QCheckBox::toggled, [this](bool checked) {
        cbPickup->setEditable(checked);
        cbDropoff->setEditable(checked);

        if (checked) {
            if (cbPickup->lineEdit()) {
                cbPickup->lineEdit()->setPlaceholderText("VD: 120 Nguyễn Văn Linh, Đà Nẵng");
            }
            if (cbDropoff->lineEdit()) {
                cbDropoff->lineEdit()->setPlaceholderText("VD: 15 Lê Lợi, TP Huế");
            }
            lblLocationHint->show();
            cbPickup->setFocus();
        } else {
            lblLocationHint->hide();
        }
        updateIntercityBookButtonState();
    });

    connect(chkLuggage, &QCheckBox::toggled, [this](bool) {
        updateIntercityBookingSummary();
    });
    connect(txtInterName, &QLineEdit::textChanged, [this](const QString&) { updateIntercityBookButtonState(); });
    connect(txtInterPhone, &QLineEdit::textChanged, [this](const QString&) { updateIntercityBookButtonState(); });
    connect(cbPickup, &QComboBox::currentTextChanged, [this](const QString&) { updateIntercityBookButtonState(); });
    connect(cbDropoff, &QComboBox::currentTextChanged, [this](const QString&) { updateIntercityBookButtonState(); });

    if (cbIntercityTrips) {
        connect(cbIntercityTrips, QOverload<int>::of(&QComboBox::currentIndexChanged), this, &MainWindow::onTripSelectionChanged);
    }
    connect(btnBookIntercity, &QPushButton::clicked, this, &MainWindow::onBookIntercityTicket);

    refreshIntercityTripsCombo();

    return tab;
}

void MainWindow::refreshIntercityTripsCombo() {
    cbIntercityTrips->blockSignals(true);
    cbIntercityTrips->clear();

    QDate today = QDate::currentDate();
    const LinkedList<Trip>& list = tripMgr.getTripList();
    for (int i = 0; i < list.size(); i++) {
        QString dateStr = QString::fromStdString(list[i].getDepartureDate());
        QDate depDate = QDate::fromString(dateStr, "dd/MM/yyyy");
        if (depDate.isValid() && depDate < today) {
            continue; // Filter out past trips
        }

        Route* r = routeMgr.findRoute(list[i].getRouteId());
        QString routePath = r
            ? QString("%1 › %2").arg(QString::fromStdString(r->getDeparture()), QString::fromStdString(r->getDestination()))
            : QString::fromStdString(list[i].getRouteId());
        QString shortDate = depDate.isValid() ? depDate.toString("dd/MM") : dateStr;

        QString text = QString("%1, %2 · %3 · còn %4 ghế")
                           .arg(QString::fromStdString(list[i].getDepartureTime()))
                           .arg(shortDate)
                           .arg(routePath)
                           .arg(list[i].getAvailableSeatsCount());
        cbIntercityTrips->addItem(text, QString::fromStdString(list[i].getTripId()));
    }
    cbIntercityTrips->blockSignals(false);

    if (cbIntercityTrips->count() > 0) {
        onTripSelectionChanged(0);
    } else {
        if (lblTripRouteVal) lblTripRouteVal->setText("Không có chuyến sắp khởi hành");
        if (lblTripPlateVal) lblTripPlateVal->setText("--");
        if (lblTripSeatsVal) lblTripSeatsVal->setText("0 ghế");
        updateIntercityBookingSummary();
        updateIntercityBookButtonState();
    }
}

void MainWindow::onTripSelectionChanged(int index) {
    if (index < 0 || index >= cbIntercityTrips->count()) return;
    std::string tripId = cbIntercityTrips->currentData().toString().toStdString();
    refreshSeatMap(tripId);
    updatePickupDropoffList(tripId);
}

void MainWindow::updateIntercityBookingSummary() {
    std::string tripId = cbIntercityTrips ? cbIntercityTrips->currentData().toString().toStdString() : "";
    Trip* trip = tripId.empty() ? nullptr : tripMgr.findTrip(tripId);
    Route* r = trip ? routeMgr.findRoute(trip->getRouteId()) : nullptr;
    double basePrice = r ? r->getBasePrice() : 0.0;
    double unitPrice = basePrice;
    int seatCount = selectedSeats.size();
    double luggageFee = (seatCount > 0 && chkLuggage && chkLuggage->isChecked()) ? 20000.0 : 0.0;

    if (lblInterPriceLabel) {
        lblInterPriceLabel->setText(QString("Giá vé %1 × %2")
                                        .arg(unitPrice > 0.0 ? formatCurrencyVN(unitPrice) : "0 ₫")
                                        .arg(seatCount));
    }
    if (lblInterTicketPrice) {
        lblInterTicketPrice->setText(formatCurrencyVN(unitPrice * seatCount));
    }
    if (lblInterTotalPrice) {
        lblInterTotalPrice->setText(formatCurrencyVN(unitPrice * seatCount + luggageFee));
    }

    if (seatChipsLayout && seatChipsContainer) {
        QLayoutItem *chipChild;
        while ((chipChild = seatChipsLayout->takeAt(0)) != nullptr) {
            delete chipChild->widget();
            delete chipChild;
        }
        if (seatCount > 0) {
            if (lblSelectedSeat) lblSelectedSeat->hide();
            seatChipsContainer->show();
            QVector<int> sorted = selectedSeats;
            std::sort(sorted.begin(), sorted.end());
            const int perRow = 5;
            for (int i = 0; i < sorted.size(); i++) {
                int sNo = sorted[i];
                QPushButton *chip = new QPushButton(QString("%1").arg(sNo, 2, 10, QChar('0')), seatChipsContainer);
                chip->setFixedHeight(28);
                chip->setCursor(Qt::PointingHandCursor);
                chip->setToolTip(QString("Bấm để bỏ chọn ghế %1").arg(sNo, 2, 10, QChar('0')));
                chip->setStyleSheet(
                    "QPushButton { background-color: #1d6fe0; color: #ffffff; border: none; border-radius: 13px; padding: 0 12px; font-size: 12.5px; font-weight: 700; }"
                    "QPushButton:hover { background-color: #185ec2; }"
                );
                connect(chip, &QPushButton::clicked, [this, sNo]() {
                    selectedSeats.removeAll(sNo);
                    for (QPushButton* rawBtn : seatButtons) {
                        if (CoachSeatButton *sb = dynamic_cast<CoachSeatButton*>(rawBtn)) {
                            sb->setSelected(selectedSeats.contains(sb->property("seatNo").toInt()));
                        }
                    }
                    updateIntercityBookingSummary();
                    updateIntercityBookButtonState();
                });
                seatChipsLayout->addWidget(chip, i / perRow, i % perRow, Qt::AlignLeft);
            }
            seatChipsLayout->setColumnStretch(perRow, 1);
        } else {
            seatChipsContainer->hide();
            if (lblSelectedSeat) {
                lblSelectedSeat->setText("Chưa chọn ghế");
                lblSelectedSeat->show();
            }
        }
    }
}

void MainWindow::updateIntercityBookButtonState() {
    if (!btnBookIntercity) return;
    bool hasSeat = !selectedSeats.isEmpty();
    bool hasName = txtInterName && !txtInterName->text().trimmed().isEmpty();
    QString phone = txtInterPhone ? txtInterPhone->text().trimmed() : "";
    bool hasValidPhone = (phone.length() == 10 && phone.startsWith('0'));
    bool hasPickup = cbPickup && !cbPickup->currentText().trimmed().isEmpty();
    bool hasDropoff = cbDropoff && !cbDropoff->currentText().trimmed().isEmpty();
    btnBookIntercity->setEnabled(hasSeat && hasName && hasValidPhone && hasPickup && hasDropoff);
    if (selectedSeats.size() > 1) {
        btnBookIntercity->setText(QString("Đặt %1 ghế").arg(selectedSeats.size()));
    } else {
        btnBookIntercity->setText("Đặt ghế");
    }
}

void MainWindow::refreshSeatMap(const std::string& tripId) {
    selectedSeats.clear();

    QLayoutItem *child;
    while ((child = seatLayout->takeAt(0)) != nullptr) {
        delete child->widget();
        delete child;
    }
    seatButtons.clear();

    Trip* trip = tripMgr.findTrip(tripId);
    if (!trip) {
        updateIntercityBookingSummary();
        updateIntercityBookButtonState();
        return;
    }

    Route* r = routeMgr.findRoute(trip->getRouteId());
    QString routePath = r
        ? QString("%1 › %2").arg(QString::fromStdString(r->getDeparture()), QString::fromStdString(r->getDestination()))
        : QString::fromStdString(trip->getRouteId());
    QDate depDate = QDate::fromString(QString::fromStdString(trip->getDepartureDate()), "dd/MM/yyyy");
    QString shortDate = depDate.isValid() ? depDate.toString("dd/MM/yyyy") : QString::fromStdString(trip->getDepartureDate());

    if (lblTripRouteVal) {
        lblTripRouteVal->setText(QString("%1 · %2, %3").arg(routePath, QString::fromStdString(trip->getDepartureTime()), shortDate));
    }
    if (lblTripPlateVal) {
        lblTripPlateVal->setText(QString::fromStdString(trip->getBusPlate()));
    }
    if (lblTripSeatsVal) {
        lblTripSeatsVal->setText(QString("%1 / %2 ghế trống").arg(trip->getAvailableSeatsCount()).arg(trip->getTotalSeats()));
    }

    int totalSeats = trip->getTotalSeats();
    // Vertical top-down sequential numbering: 2 seats left | open aisle | 2 seats right
    for (int seatNum = 1; seatNum <= totalSeats; seatNum++) {
        bool isBooked = trip->isSeatBooked(seatNum);
        CoachSeatButton *btn = new CoachSeatButton(seatNum, isBooked, seatGridWidget);
        if (isBooked) {
            btn->setToolTip(QString("Ghế %1: Đã đặt").arg(seatNum, 2, 10, QChar('0')));
        } else {
            btn->setToolTip(QString("Ghế %1: Còn trống (Bấm để chọn / bỏ chọn)").arg(seatNum, 2, 10, QChar('0')));
            connect(btn, &QPushButton::clicked, this, &MainWindow::onSeatClicked);
        }

        int row = (seatNum - 1) / 4;
        int colIdx = (seatNum - 1) % 4;
        int gridCol = (colIdx < 2) ? colIdx : (colIdx + 1); // Column 2 is open center aisle

        seatLayout->addWidget(btn, row, gridCol, Qt::AlignCenter);
        seatButtons.append(btn);
    }

    updateIntercityBookingSummary();
    updateIntercityBookButtonState();
}

void MainWindow::onSeatClicked() {
    CoachSeatButton *clickedBtn = dynamic_cast<CoachSeatButton*>(sender());
    if (!clickedBtn) return;

    int seatNo = clickedBtn->property("seatNo").toInt();
    if (selectedSeats.contains(seatNo)) {
        selectedSeats.removeAll(seatNo);
    } else {
        selectedSeats.append(seatNo);
    }

    for (QPushButton* rawBtn : seatButtons) {
        if (CoachSeatButton *sb = dynamic_cast<CoachSeatButton*>(rawBtn)) {
            sb->setSelected(selectedSeats.contains(sb->property("seatNo").toInt()));
        }
    }

    updateIntercityBookingSummary();
    updateIntercityBookButtonState();
}

void MainWindow::updatePickupDropoffList(const std::string& tripId) {
    if (!cbPickup || !cbDropoff) return;

    Trip* trip = tripMgr.findTrip(tripId);
    if (!trip) return;
    Route* r = routeMgr.findRoute(trip->getRouteId());
    if (!r) return;

    std::string dep = r->getDeparture();
    std::string dest = r->getDestination();
    std::string rId = r->getRouteId();

    cbPickup->blockSignals(true);
    cbDropoff->blockSignals(true);

    cbPickup->clear();
    cbDropoff->clear();

    // Điểm đón chính theo lộ trình chuyến
    cbPickup->addItem(QString::fromStdString(dep) + " (Bến xe chính)");
    if (rId == "R_HUE") {
        cbPickup->addItem("Sân bay Quốc tế Đà Nẵng");
        cbPickup->addItem("Ngã Ba Huế (Đà Nẵng)");
        cbPickup->addItem("Cầu vượt Hòa Cầm (Đà Nẵng)");
        cbPickup->addItem("Đường Nguyễn Tất Thành (Đà Nẵng)");
    } else if (rId == "R_HOIAN") {
        cbPickup->addItem("Sân bay Quốc tế Đà Nẵng");
        cbPickup->addItem("Cầu Rồng (Đà Nẵng)");
        cbPickup->addItem("Danh thắng Ngũ Hành Sơn");
    } else if (rId == "R_TAMKY") {
        cbPickup->addItem("Cầu vượt Hòa Cầm (Đà Nẵng)");
        cbPickup->addItem("Ngã 3 Hòa Phước");
    } else if (rId == "R_DONGHA") {
        cbPickup->addItem("Ngã Ba Huế (Đà Nẵng)");
        cbPickup->addItem("KCN Hòa Khánh (Đà Nẵng)");
    } else if (rId == "R_NUITHANH") {
        cbPickup->addItem("Cầu vượt Hòa Cầm (Đà Nẵng)");
        cbPickup->addItem("Ngã 3 Hòa Phước");
    } else if (rId == "R_QUANGNGAI") {
        cbPickup->addItem("Bến xe Phía Nam Đà Nẵng");
        cbPickup->addItem("Cầu vượt Hòa Cầm");
    } else {
        cbPickup->addItem("Sân bay Đà Nẵng");
        cbPickup->addItem("Ngã Ba Huế");
    }

    // Điểm trả chính theo lộ trình chuyến
    cbDropoff->addItem(QString::fromStdString(dest) + " (Bến xe chính)");
    if (rId == "R_HUE") {
        cbDropoff->addItem("Bến xe Phía Bắc Huế");
        cbDropoff->addItem("Chợ An Cựu (TP Huế)");
        cbDropoff->addItem("Lăng Cô (Phú Lộc, TT Huế)");
        cbDropoff->addItem("Khách sạn Hương Giang (TP Huế)");
        cbDropoff->addItem("Ga đường sắt Huế");
    } else if (rId == "R_HOIAN") {
        cbDropoff->addItem("Phố Cổ Hội An (Quảng Nam)");
        cbDropoff->addItem("Bãi biển An Bàng (Hội An)");
        cbDropoff->addItem("Chợ Hội An");
    } else if (rId == "R_TAMKY") {
        cbDropoff->addItem("Ngã Ba Nam Phước (Duy Xuyên)");
        cbDropoff->addItem("Hà Lam (Thăng Bình)");
        cbDropoff->addItem("Bệnh viện Đa khoa Quảng Nam");
    } else if (rId == "R_DONGHA") {
        cbDropoff->addItem("Thị xã Quảng Trị");
        cbDropoff->addItem("Bến xe Cửa Tùng");
        cbDropoff->addItem("Ngã Ba Cam Lộ");
    } else if (rId == "R_NUITHANH") {
        cbDropoff->addItem("Khu kinh tế Chu Lai");
        cbDropoff->addItem("Cảng Kỳ Hà (Núi Thành)");
    } else if (rId == "R_QUANGNGAI") {
        cbDropoff->addItem("Bình Sơn (Quảng Ngãi)");
        cbDropoff->addItem("Sơn Tịnh (Quảng Ngãi)");
        cbDropoff->addItem("KCN VSIP Quảng Ngãi");
    } else {
        cbDropoff->addItem("Trung tâm thành phố");
        cbDropoff->addItem("Bến xe khách đích");
    }

    cbPickup->setCurrentIndex(0);
    cbDropoff->setCurrentIndex(0);

    cbPickup->blockSignals(false);
    cbDropoff->blockSignals(false);
}

void MainWindow::onBookIntercityTicket() {
    if (selectedSeats.isEmpty()) {
        showModernAlert(this, ModernDialogTone::Warning, "Chưa chọn ghế",
                        "Vui lòng chọn ít nhất một ghế còn trống trên sơ đồ xe trước khi xác nhận.");
        return;
    }

    std::string name = txtInterName->text().trimmed().toStdString();
    std::string phone = txtInterPhone->text().trimmed().toStdString();
    std::string pickup = cbPickup->currentText().trimmed().toStdString();
    std::string dropoff = cbDropoff->currentText().trimmed().toStdString();

    if (name.empty() || phone.empty() || pickup.empty() || dropoff.empty()) {
        showModernAlert(this, ModernDialogTone::Warning, "Thiếu thông tin",
                        "Vui lòng nhập đầy đủ Họ tên, Số điện thoại, Điểm đón và Điểm trả.");
        return;
    }

    std::string phoneErr;
    if (!Account::validatePhone(phone, &phoneErr)) {
        showModernAlert(this, ModernDialogTone::Warning, "Số điện thoại không hợp lệ",
                        QString::fromStdString(phoneErr));
        txtInterPhone->setFocus();
        return;
    }

    std::string tripId = cbIntercityTrips->currentData().toString().toStdString();
    Trip* trip = tripMgr.findTrip(tripId);
    if (!trip) {
        showModernAlert(this, ModernDialogTone::Error, "Không thể đặt ghế",
                        "Chuyến xe không tồn tại.");
        return;
    }

    QVector<int> seatsToBook = selectedSeats;
    std::sort(seatsToBook.begin(), seatsToBook.end());
    for (int sNo : seatsToBook) {
        if (trip->isSeatBooked(sNo)) {
            showModernAlert(this, ModernDialogTone::Error, "Không thể đặt ghế",
                            QString("Ghế số %1 đã có hành khách đặt. Vui lòng chọn lại.").arg(sNo, 2, 10, QChar('0')));
            return;
        }
    }

    QDate depDate = QDate::fromString(QString::fromStdString(trip->getDepartureDate()), "dd/MM/yyyy");
    if (depDate.isValid() && depDate < QDate::currentDate()) {
        showModernAlert(this, ModernDialogTone::Warning, "Chuyến xe đã khởi hành",
                        "Chuyến xe này đã qua ngày khởi hành. Vui lòng chọn chuyến khác.");
        return;
    }

    double luggageFee = chkLuggage->isChecked() ? 20000.0 : 0.0;
    Route* r = routeMgr.findRoute(trip->getRouteId());
    double basePrice = r ? r->getBasePrice() : 70000.0;
    double finalUnitBase = basePrice;
    std::string todayStr = CityBusTicket::getCurrentDateStr();

    QStringList bookedIds;
    QStringList bookedSeatLabels;
    double grandTotal = 0.0;

    for (int idx = 0; idx < seatsToBook.size(); idx++) {
        int sNo = seatsToBook[idx];
        trip->bookSeat(sNo);
        std::string tId = ticketMgr.getNextTicketId("TI_", 700);
        double seatLuggage = (idx == 0) ? luggageFee : 0.0;
        IntercityBusTicket* ticket = new IntercityBusTicket(tId, name, phone, todayStr, finalUnitBase, tripId, sNo, pickup, dropoff, seatLuggage);
        ticketMgr.addTicket(ticket);
        grandTotal += ticket->calculateFinalPrice();
        bookedIds << QString::fromStdString(tId);
        bookedSeatLabels << QString("%1").arg(sNo, 2, 10, QChar('0'));
    }
    saveData();

    QVector<QPair<QString, QString>> details = {
        {"Mã vé", bookedIds.join(", ")},
        {"Hành khách", QString::fromStdString(name)},
        {"Chuyến xe", QString("%1 · %2").arg(QString::fromStdString(trip->getDepartureTime()), QString::fromStdString(trip->getDepartureDate()))},
        {"Ghế đã đặt", QString("Ghế %1 (%2 ghế)").arg(bookedSeatLabels.join(", ")).arg(seatsToBook.size())},
        {"Lộ trình", QString("%1 \u203A %2").arg(QString::fromStdString(pickup), QString::fromStdString(dropoff))}
    };
    showTicketReceiptDialog(
        this,
        "Đặt ghế liên tỉnh thành công!",
        "Vé xe liên tỉnh của bạn đã được xác nhận và giữ chỗ.",
        details,
        formatCurrencyVN(grandTotal)
    );

    QString keptTripId = QString::fromStdString(tripId);
    refreshIntercityTripsCombo();
    int restoredIdx = cbIntercityTrips->findData(keptTripId);
    if (restoredIdx >= 0) {
        cbIntercityTrips->setCurrentIndex(restoredIdx);
    }

    if (currentAccount && currentAccount->getRole() == UserRole::USER) {
        txtInterName->setText(QString::fromStdString(currentAccount->getFullName()));
        txtInterPhone->setText(QString::fromStdString(resolveCurrentUserPhone()));
    } else {
        txtInterName->clear();
        txtInterPhone->clear();
    }
    if (chkCustomLocation->isChecked()) {
        chkCustomLocation->setChecked(false);
    }
    chkLuggage->setChecked(false);
    selectedSeats.clear();
    updateIntercityBookingSummary();
    updateIntercityBookButtonState();
}

QWidget* MainWindow::createLookupCancelTab() {
    QWidget *tab = new QWidget();
    QVBoxLayout *tabRootLay = new QVBoxLayout(tab);
    tabRootLay->setContentsMargins(0, 0, 0, 0);
    tabRootLay->setSpacing(0);

    QScrollArea *pageScroll = new QScrollArea(tab);
    pageScroll->setWidgetResizable(true);
    pageScroll->setFrameShape(QFrame::NoFrame);
    pageScroll->setStyleSheet("QScrollArea { background: transparent; border: none; }");

    QWidget *pageContent = new QWidget(pageScroll);
    pageContent->setStyleSheet("background: transparent;");
    QVBoxLayout *pageContentLay = new QVBoxLayout(pageContent);
    pageContentLay->setContentsMargins(0, 0, 0, 0);
    pageContentLay->setSpacing(0);

    QHBoxLayout *mainLayout = new QHBoxLayout();
    mainLayout->setContentsMargins(28, 16, 28, 20);
    mainLayout->setSpacing(28);

    // Left column: lookup table card, footer
    QWidget *leftPane = new QWidget(pageContent);
    leftPane->setStyleSheet("background: transparent;");
    QVBoxLayout *leftLay = new QVBoxLayout(leftPane);
    leftLay->setContentsMargins(0, 0, 0, 0);
    leftLay->setSpacing(14);

    tblLookupTickets = new QTableWidget(leftPane);
    tblLookupTickets->setMinimumHeight(420);
    installTableZoom(tblLookupTickets);
    applyCleanTableStyle(tblLookupTickets, 54);
    applyCardElevation(tblLookupTickets, 20, 4, 14);
    tblLookupTickets->setColumnCount(8);
    tblLookupTickets->setHorizontalHeaderLabels({"Mã vé", "Họ tên", "SĐT", "Loại vé", "Chi tiết & hạn dùng", "Thành tiền", "Trạng thái", "Hủy"});
    tblLookupTickets->horizontalHeader()->setSectionResizeMode(QHeaderView::Interactive);
    tblLookupTickets->setColumnWidth(0, 84);
    tblLookupTickets->horizontalHeader()->setSectionResizeMode(1, QHeaderView::Stretch);
    tblLookupTickets->setColumnWidth(2, 110);
    tblLookupTickets->setColumnWidth(3, 172);
    tblLookupTickets->horizontalHeader()->setSectionResizeMode(4, QHeaderView::Stretch);
    tblLookupTickets->setColumnWidth(5, 124);
    tblLookupTickets->setColumnWidth(6, 148);
    tblLookupTickets->setColumnWidth(7, 64);
    tblLookupTickets->horizontalHeader()->setSectionsClickable(true);
    tblLookupTickets->horizontalHeader()->setCursor(Qt::PointingHandCursor);
    if (cbLookupSort) {
        connect(cbLookupSort, QOverload<int>::of(&QComboBox::currentIndexChanged), [this](int) {
            onSearchPhone();
        });
    }
    connect(tblLookupTickets->horizontalHeader(), &QHeaderView::sectionClicked, [this](int logicalIdx) {
        if (!cbLookupSort) return;
        int curMode = cbLookupSort->currentData().toInt();
        int nextMode = curMode;
        if (logicalIdx == 3) {
            nextMode = (curMode == 3) ? 0 : 3;
        } else if (logicalIdx == 4) {
            nextMode = (curMode == 1) ? 2 : 1;
        } else if (logicalIdx == 6) {
            nextMode = (curMode == 4) ? 5 : 4;
        } else {
            return;
        }
        int idx = cbLookupSort->findData(nextMode);
        if (idx >= 0) {
            cbLookupSort->setCurrentIndex(idx);
        }
    });
    leftLay->addWidget(tblLookupTickets, 1);

    QHBoxLayout *lookupFooter = new QHBoxLayout();
    lblLookupFooter = new QLabel("Hiển thị 0 vé", leftPane);
    lblLookupFooter->setStyleSheet("color: #46607c; font-size: 12.5px; font-weight: 500;");
    lookupFooter->addWidget(lblLookupFooter);
    lookupFooter->addStretch();

    QPushButton *btnExpandLookup = createExpandTableButton(leftPane);
    connect(btnExpandLookup, &QPushButton::clicked, [this]() {
        showExpandedTableDialog(this, tblLookupTickets, "Danh sách vé xe tra cứu");
    });
    lookupFooter->addWidget(btnExpandLookup);
    leftLay->addLayout(lookupFooter);

    mainLayout->addWidget(leftPane, 1);

    // Right column: stacked Scan card & Cancel card matching HTML .side
    QWidget *sidePane = new QWidget(pageContent);
    sidePane->setFixedWidth(316);
    sidePane->setStyleSheet("background: transparent;");
    QVBoxLayout *sideLay = new QVBoxLayout(sidePane);
    sideLay->setContentsMargins(0, 0, 0, 0);
    sideLay->setSpacing(16);

    QFrame *boxScan = new QFrame(sidePane);
    boxScan->setObjectName("lookupScanCard");
    boxScan->setStyleSheet("QFrame#lookupScanCard { background-color: #ffffff; border: 1px solid #bcd3e8; border-radius: 16px; }");
    applyCardElevation(boxScan, 22, 6, 20);
    QVBoxLayout *scanLay = new QVBoxLayout(boxScan);
    scanLay->setContentsMargins(22, 20, 22, 20);
    scanLay->setSpacing(10);

    QLabel *lblScanHeading = new QLabel("Quét vé lên xe buýt nội thành", boxScan);
    lblScanHeading->setStyleSheet("font-size: 15.5px; font-weight: 700; color: #0c2340; background: transparent; border: none;");
    scanLay->addWidget(lblScanHeading);

    QLabel *lblMaVeQuet = new QLabel("Mã vé nội đô", boxScan);
    lblMaVeQuet->setStyleSheet("font-size: 13px; font-weight: 500; color: #0c2340; background: transparent; border: none;");
    scanLay->addWidget(lblMaVeQuet);

    txtScanTicketId = new QLineEdit(boxScan);
    txtScanTicketId->setPlaceholderText("VD: TC_104, TC_502...");
    txtScanTicketId->setStyleSheet("QLineEdit { height: 40px; border: 1px solid #bcd3e8; border-radius: 12px; padding: 0 12px; font-size: 13.5px; background-color: #ffffff; color: #0c2340; } QLineEdit:focus { border: 1.5px solid #3b8bf0; }");
    scanLay->addWidget(txtScanTicketId);

    QLabel *lblTuyenQuet = new QLabel("Tuyến đang lên", boxScan);
    lblTuyenQuet->setStyleSheet("font-size: 13px; font-weight: 500; color: #0c2340; background: transparent; border: none;");
    scanLay->addWidget(lblTuyenQuet);

    cbScanRouteId = new QComboBox(boxScan);
    configureModernCombo(cbScanRouteId, 40, 16);
    scanLay->addWidget(cbScanRouteId);

    btnScanTicket = new QPushButton("Quét vé lên xe", boxScan);
    btnScanTicket->setCursor(Qt::PointingHandCursor);
    btnScanTicket->setEnabled(false);
    btnScanTicket->setStyleSheet(
        "QPushButton {"
        "  background-color: #1d6fe0;"
        "  color: white;"
        "  font-weight: 600;"
        "  font-size: 13.5px;"
        "  height: 44px;"
        "  border-radius: 22px;"
        "  border: none;"
        "  margin-top: 4px;"
        "}"
        "QPushButton:hover:enabled { background-color: #185ec2; }"
        "QPushButton:disabled { background-color: #c2cfdc; color: #4b5f75; }"
    );
    scanLay->addWidget(btnScanTicket);

    lblScanStatus = new QLabel("", boxScan);
    lblScanStatus->setWordWrap(true);
    lblScanStatus->setStyleSheet("font-size: 12.5px; color: #46607c; background: transparent; border: none;");
    lblScanStatus->hide();
    scanLay->addWidget(lblScanStatus);
    sideLay->addWidget(boxScan);

    QFrame *boxCancel = new QFrame(sidePane);
    boxCancel->setObjectName("lookupCancelCard");
    boxCancel->setStyleSheet("QFrame#lookupCancelCard { background-color: #ffffff; border: 1px solid #bcd3e8; border-radius: 16px; }");
    applyCardElevation(boxCancel, 22, 6, 20);
    QVBoxLayout *cLay = new QVBoxLayout(boxCancel);
    cLay->setContentsMargins(22, 20, 22, 20);
    cLay->setSpacing(10);

    QLabel *lblCancelHeading = new QLabel("Yêu cầu hủy vé", boxCancel);
    lblCancelHeading->setStyleSheet("font-size: 15.5px; font-weight: 700; color: #0c2340; background: transparent; border: none;");
    cLay->addWidget(lblCancelHeading);

    QLabel *lblMaVeHuy = new QLabel("Mã vé cần hủy", boxCancel);
    lblMaVeHuy->setStyleSheet("font-size: 13px; font-weight: 500; color: #0c2340; background: transparent; border: none;");
    cLay->addWidget(lblMaVeHuy);

    txtCancelId = new QLineEdit(boxCancel);
    txtCancelId->setPlaceholderText("Ví dụ: TC_501, TI_701...");
    txtCancelId->setStyleSheet("QLineEdit { height: 40px; border: 1px solid #bcd3e8; border-radius: 12px; padding: 0 12px; font-size: 13.5px; background-color: #ffffff; color: #0c2340; } QLineEdit:focus { border: 1.5px solid #c2410c; }");
    cLay->addWidget(txtCancelId);

    btnCancelTicket = new QPushButton("Hủy vé này", boxCancel);
    btnCancelTicket->setCursor(Qt::PointingHandCursor);
    btnCancelTicket->setEnabled(false);
    btnCancelTicket->setStyleSheet(
        "QPushButton {"
        "  background-color: transparent;"
        "  color: #c2410c;"
        "  font-weight: 600;"
        "  font-size: 13.5px;"
        "  height: 44px;"
        "  border-radius: 22px;"
        "  border: 1px solid #c2410c;"
        "  margin-top: 4px;"
        "}"
        "QPushButton:hover:enabled { background: #fff7ed; }"
        "QPushButton:disabled { background-color: #c2cfdc; color: #4b5f75; border: none; }"
    );
    cLay->addWidget(btnCancelTicket);

    lblCancelStatus = new QLabel("", boxCancel);
    lblCancelStatus->setWordWrap(true);
    lblCancelStatus->setStyleSheet("font-size: 12.5px; color: #46607c; background: transparent; border: none;");
    lblCancelStatus->hide();
    cLay->addWidget(lblCancelStatus);
    sideLay->addWidget(boxCancel);

    sideLay->addStretch(1);
    mainLayout->addWidget(sidePane);

    pageContentLay->addLayout(mainLayout, 1);
    pageContentLay->addWidget(new CitySceneFooterWidget(pageContent));

    pageScroll->setWidget(pageContent);
    tabRootLay->addWidget(pageScroll);

    if (btnSearchPhone) connect(btnSearchPhone, &QPushButton::clicked, this, &MainWindow::onSearchPhone);
    connect(btnCancelTicket, &QPushButton::clicked, this, &MainWindow::onCancelTicket);
    connect(btnScanTicket, &QPushButton::clicked, this, &MainWindow::onScanCityTicket);
    if (txtSearchPhone) {
        connect(txtSearchPhone, &QLineEdit::returnPressed, this, &MainWindow::onSearchPhone);
        connect(txtSearchPhone, &QLineEdit::textChanged, [this](const QString&) { onSearchPhone(); });
    }
    connect(txtScanTicketId, &QLineEdit::textChanged, [this](const QString&) {
        if (lblScanStatus) lblScanStatus->hide();
        updateLookupActionButtons();
    });
    connect(txtCancelId, &QLineEdit::textChanged, [this](const QString&) {
        if (lblCancelStatus) lblCancelStatus->hide();
        updateLookupActionButtons();
    });
    connect(tblLookupTickets, &QTableWidget::cellClicked, [this](int row, int col) {
        Q_UNUSED(col);
        QTableWidgetItem *item = tblLookupTickets->item(row, 0);
        if (item) {
            if (txtCancelId) txtCancelId->setText(item->text());
            if (txtScanTicketId) txtScanTicketId->setText(item->text());
            updateLookupActionButtons();
        }
    });

    refreshScanRoutesCombo();
    onSearchPhone();
    updateLookupActionButtons();
    return tab;
}

void MainWindow::updateLookupActionButtons() {
    if (btnScanTicket) {
        btnScanTicket->setEnabled(txtScanTicketId && !txtScanTicketId->text().trimmed().isEmpty());
    }
    if (btnCancelTicket) {
        btnCancelTicket->setEnabled(txtCancelId && !txtCancelId->text().trimmed().isEmpty());
    }
}

void MainWindow::refreshScanRoutesCombo() {
    if (!cbScanRouteId) return;
    cbScanRouteId->clear();
    const LinkedList<Route>& list = routeMgr.getRouteList();
    for (int i = 0; i < list.size(); i++) {
        if (list[i].getRouteType() == BusType::CITY) {
            QString text = QString("%1 - %2")
                           .arg(QString::fromStdString(list[i].getRouteId()))
                           .arg(QString::fromStdString(list[i].getRouteName()));
            cbScanRouteId->addItem(text, QString::fromStdString(list[i].getRouteId()));
        }
    }
}

std::string MainWindow::resolveCurrentUserPhone() const {
    if (!currentAccount) return "";
    if (!currentAccount->getPhone().empty()) {
        return currentAccount->getPhone();
    }

    const std::string& fullName = currentAccount->getFullName();
    const std::string& username = currentAccount->getUsername();
    const LinkedList<Ticket*>& allTickets = const_cast<TicketManager&>(ticketMgr).getTicketList();
    for (int i = 0; i < allTickets.size(); i++) {
        if (allTickets[i]->getPassengerName() == fullName && !allTickets[i]->getPassengerPhone().empty()) {
            return allTickets[i]->getPassengerPhone();
        }
    }
    if (username == "khach_bao" || fullName == "Trần Quốc Bảo") return "0914987654";
    if (username == "khach_tuan" || fullName == "Phạm Văn Tuấn") return "0935112233";
    return "";
}

void MainWindow::onSearchPhone() {
    tblLookupTickets->setRowCount(0);

    bool isCustomer = (currentAccount && currentAccount->getRole() == UserRole::USER);
    std::string searchPhone = txtSearchPhone->text().trimmed().toStdString();

    // Đối với tài khoản khách hàng: Bắt buộc chỉ hiển thị vé của chính khách đó
    if (isCustomer) {
        std::string myPhone = resolveCurrentUserPhone();
        if (!myPhone.empty()) {
            searchPhone = myPhone;
            QString expectedText = QString::fromStdString(myPhone);
            if (txtSearchPhone->text() != expectedText) {
                QSignalBlocker blocker(txtSearchPhone);
                txtSearchPhone->setText(expectedText);
            }
        } else {
            searchPhone.clear();
        }

        // Nếu khách chưa có số điện thoại nào thì không hiển thị vé của ai khác
        if (searchPhone.empty()) {
            return;
        }
    }

    const LinkedList<Ticket*>& list = ticketMgr.getTicketList();
    std::vector<Ticket*> matched;
    matched.reserve(list.size());
    for (int i = 0; i < list.size(); i++) {
        bool match = false;
        if (isCustomer) {
            // Khách hàng: CHỈ hiển thị vé có SĐT khớp với tài khoản (chỉ fallback theo tên khi vé chưa có SĐT)
            const std::string& ticketPhone = list[i]->getPassengerPhone();
            if (!searchPhone.empty() && ticketPhone == searchPhone) {
                match = true;
            } else if (ticketPhone.empty() && list[i]->getPassengerName() == currentAccount->getFullName()) {
                match = true;
            }
        } else {
            // Quản trị viên / Nhân viên: Nếu để trống thì hiển thị toàn bộ vé, có nhập thì lọc theo chuỗi con SĐT
            if (searchPhone.empty() || list[i]->getPassengerPhone().find(searchPhone) != std::string::npos) {
                match = true;
            }
        }
        if (match) {
            matched.push_back(list[i]);
        }
    }

    int sortMode = cbLookupSort ? cbLookupSort->currentData().toInt() : 0;
    auto getTicketTypeRank = [](Ticket* t) -> int {
        if (CityBusTicket* ct = dynamic_cast<CityBusTicket*>(t)) {
            if (ct->getTicketType() == CityTicketType::SINGLE_PASS) return 0;
            if (ct->getTicketType() == CityTicketType::MONTHLY_SINGLE_ROUTE) return 1;
            return 2;
        }
        return 3;
    };
    auto getTicketExpiryDate = [this](Ticket* t) -> QDate {
        if (CityBusTicket* ct = dynamic_cast<CityBusTicket*>(t)) {
            QString s = QString::fromStdString(ct->getExpiryDate().empty() ? ct->getBookingDate() : ct->getExpiryDate());
            return QDate::fromString(s, "dd/MM/yyyy");
        }
        if (IntercityBusTicket* it = dynamic_cast<IntercityBusTicket*>(t)) {
            if (Trip* tr = tripMgr.findTrip(it->getTripId())) {
                QDate d = QDate::fromString(QString::fromStdString(tr->getDepartureDate()), "dd/MM/yyyy");
                if (d.isValid()) return d;
            }
        }
        return QDate::fromString(QString::fromStdString(t->getBookingDate()), "dd/MM/yyyy");
    };

    if (sortMode == 1 || sortMode == 2) {
        bool asc = (sortMode == 1);
        std::stable_sort(matched.begin(), matched.end(), [&](Ticket* a, Ticket* b) {
            QDate da = getTicketExpiryDate(a);
            QDate db = getTicketExpiryDate(b);
            if (da.isValid() != db.isValid()) return da.isValid();
            if (da == db) return false;
            return asc ? (da < db) : (da > db);
        });
    } else if (sortMode == 3) {
        std::stable_sort(matched.begin(), matched.end(), [&](Ticket* a, Ticket* b) {
            return getTicketTypeRank(a) < getTicketTypeRank(b);
        });
    } else if (sortMode == 4 || sortMode == 5) {
        bool paidFirst = (sortMode == 4);
        std::stable_sort(matched.begin(), matched.end(), [&](Ticket* a, Ticket* b) {
            bool pa = (a->getStatus() == TicketStatus::PAID);
            bool pb = (b->getStatus() == TicketStatus::PAID);
            if (pa == pb) return false;
            return paidFirst ? pa : !pa;
        });
    }

    if (tblLookupTickets->horizontalHeader()) {
        if (sortMode == 1) {
            tblLookupTickets->horizontalHeader()->setSortIndicatorShown(true);
            tblLookupTickets->horizontalHeader()->setSortIndicator(4, Qt::AscendingOrder);
        } else if (sortMode == 2) {
            tblLookupTickets->horizontalHeader()->setSortIndicatorShown(true);
            tblLookupTickets->horizontalHeader()->setSortIndicator(4, Qt::DescendingOrder);
        } else if (sortMode == 3) {
            tblLookupTickets->horizontalHeader()->setSortIndicatorShown(true);
            tblLookupTickets->horizontalHeader()->setSortIndicator(3, Qt::AscendingOrder);
        } else if (sortMode == 4) {
            tblLookupTickets->horizontalHeader()->setSortIndicatorShown(true);
            tblLookupTickets->horizontalHeader()->setSortIndicator(6, Qt::AscendingOrder);
        } else if (sortMode == 5) {
            tblLookupTickets->horizontalHeader()->setSortIndicatorShown(true);
            tblLookupTickets->horizontalHeader()->setSortIndicator(6, Qt::DescendingOrder);
        } else {
            tblLookupTickets->horizontalHeader()->setSortIndicatorShown(false);
        }
    }

    int row = 0;
    for (int i = 0; i < static_cast<int>(matched.size()); i++) {
        Ticket* curTicket = matched[i];
        tblLookupTickets->insertRow(row);

        QTableWidgetItem *item0 = new QTableWidgetItem(QString::fromStdString(curTicket->getTicketId()));
        applyMonoCodeStyle(item0);
        item0->setTextAlignment(Qt::AlignCenter);
        tblLookupTickets->setItem(row, 0, item0);

        tblLookupTickets->setItem(row, 1, new QTableWidgetItem(QString::fromStdString(curTicket->getPassengerName())));
        tblLookupTickets->setItem(row, 2, new QTableWidgetItem(QString::fromStdString(curTicket->getPassengerPhone())));
        QString typeLabel = "Liên tỉnh";
        bool isMonthly = false;
        QString detail = "Bus nội đô DanaBus";
        CityBusTicket* ct = dynamic_cast<CityBusTicket*>(curTicket);
        if (ct) {
            QString expStr = QString::fromStdString(ct->getExpiryDate().empty() ? ct->getBookingDate() : ct->getExpiryDate());
            QDate expDate = QDate::fromString(expStr, "dd/MM/yyyy");
            bool isExpired = expDate.isValid() && expDate < QDate::currentDate();
            QString expSuffix = isExpired ? QString(" (hết hạn %1)").arg(expStr) : QString(" · HSD %1").arg(expStr);

            if (ct->getTicketType() == CityTicketType::SINGLE_PASS) {
                typeLabel = "Vé lượt";
                detail = QString("Tuyến %1 · Lượt %2/1%3")
                         .arg(QString::fromStdString(ct->getRouteId()))
                         .arg(ct->isSingleRideUsed() ? 1 : 0)
                         .arg(expSuffix);
            } else if (ct->getTicketType() == CityTicketType::MONTHLY_SINGLE_ROUTE) {
                typeLabel = "Tháng đơn tuyến";
                isMonthly = true;
                detail = QString("Tuyến %1 · Quét %2 lần%3")
                         .arg(QString::fromStdString(ct->getRouteId()))
                         .arg(ct->getScanCount())
                         .arg(expSuffix);
            } else {
                typeLabel = "Tháng liên tuyến";
                isMonthly = true;
                detail = QString("Toàn hệ thống · Quét %1 lần%2")
                         .arg(ct->getScanCount())
                         .arg(expSuffix);
            }
        }
        IntercityBusTicket* it = dynamic_cast<IntercityBusTicket*>(curTicket);
        if (it) {
            typeLabel = "Liên tỉnh";
            detail = QString("Ghế %1 (%2)").arg(it->getSeatNumber(), 2, 10, QChar('0')).arg(QString::fromStdString(it->getTripId()));
        }
        tblLookupTickets->setCellWidget(
            row, 3,
            createBadgeWidget(typeLabel, isMonthly ? "#f5b83d" : "#c9e0fb", isMonthly ? "#3b2a00" : "#1d6fe0")
        );
        QTableWidgetItem *detailItem = new QTableWidgetItem(detail);
        if (detail.contains("hết hạn")) {
            detailItem->setForeground(QColor("#c2410c"));
        }
        tblLookupTickets->setItem(row, 4, detailItem);

        QTableWidgetItem *pItem = new QTableWidgetItem(formatCurrencyVN(curTicket->calculateFinalPrice()));
        pItem->setTextAlignment(Qt::AlignRight | Qt::AlignVCenter);
        pItem->setForeground(QColor("#0f172a"));
        QFont fp = pItem->font(); fp.setWeight(QFont::DemiBold); pItem->setFont(fp);
        tblLookupTickets->setItem(row, 5, pItem);

        bool isPaid = (curTicket->getStatus() == TicketStatus::PAID);
        if (isPaid) {
            tblLookupTickets->setCellWidget(row, 6, createDotStatusWidget("Đã thanh toán", "#10b981", "#334155"));

            QWidget *w = new QWidget();
            QHBoxLayout *lay = new QHBoxLayout(w);
            lay->setContentsMargins(4, 2, 4, 2);
            lay->setAlignment(Qt::AlignCenter);
            QPushButton *btnRowCancel = new HoverIconButton(
                createTrashOutlineIcon(QColor("#64748b")),
                createTrashOutlineIcon(QColor("#dc2626")),
                "#fef2f2",
                w
            );
            btnRowCancel->setToolTip("Hủy vé");
            lay->addWidget(btnRowCancel);
            tblLookupTickets->setCellWidget(row, 7, w);

            std::string currentTId = curTicket->getTicketId();
            connect(btnRowCancel, &QPushButton::clicked, [this, currentTId]() {
                txtCancelId->setText(QString::fromStdString(currentTId));
                onCancelTicket();
            });
        } else {
            tblLookupTickets->setCellWidget(row, 6, createDotStatusWidget("Đã hủy", "#dc2626", "#64748b"));
            QTableWidgetItem *emptyAct = new QTableWidgetItem("--");
            emptyAct->setTextAlignment(Qt::AlignCenter);
            emptyAct->setForeground(QColor("#94a3b8"));
            tblLookupTickets->setItem(row, 7, emptyAct);
        }
        row++;
    }
    if (lblLookupFooter) {
        lblLookupFooter->setText(QString("Hiển thị %1 / %2 vé").arg(row).arg(list.size()));
    }
}

void MainWindow::onCancelTicket() {
    std::string tId = txtCancelId->text().trimmed().toStdString();
    if (tId.empty()) {
        showModernAlert(this, ModernDialogTone::Warning, "Chưa nhập mã vé",
                        "Vui lòng nhập hoặc chọn một mã vé trong bảng để hủy.");
        return;
    }

    if (currentAccount && currentAccount->getRole() == UserRole::USER) {
        if (Ticket* target = ticketMgr.findTicket(tId)) {
            std::string myPhone = resolveCurrentUserPhone();
            const std::string& tPhone = target->getPassengerPhone();
            bool isOwner = (!myPhone.empty() && tPhone == myPhone) ||
                           (tPhone.empty() && target->getPassengerName() == currentAccount->getFullName());
            if (!isOwner) {
                showModernAlert(this, ModernDialogTone::Error, "Không có quyền hủy vé",
                                "Bạn chỉ có thể hủy vé thuộc tài khoản / số điện thoại của mình.");
                return;
            }
        }
    }

    if (!showModernConfirm(this, ModernDialogTone::Danger, "Xác nhận hủy vé",
                           QString("Bạn có chắc chắn muốn hủy vé mã %1? Ghế đã đặt (nếu có) sẽ được mở lại.").arg(QString::fromStdString(tId)),
                           "Xác nhận hủy", "Quay lại")) {
        return;
    }

    if (ticketMgr.cancelTicket(tId, &tripMgr)) {
        saveData();
        onSearchPhone();
        txtCancelId->clear();
        updateLookupActionButtons();
        if (lblCancelStatus) {
            lblCancelStatus->setText(QString("Đã hủy vé %1 thành công.").arg(QString::fromStdString(tId)));
            lblCancelStatus->setStyleSheet("font-size: 12.5px; color: #1f9d6b; font-weight: 500; background: transparent; border: none;");
            lblCancelStatus->show();
        }
        showModernAlert(this, ModernDialogTone::Success, "Hủy vé thành công",
                        "Vé đã được hủy khỏi hệ thống và chỗ ngồi đã được mở lại.");
    } else {
        if (lblCancelStatus) {
            lblCancelStatus->setText("Không thể hủy (vé không tồn tại, đã hủy, đã sử dụng hoặc đã quá hạn / khởi hành).");
            lblCancelStatus->setStyleSheet("font-size: 12.5px; color: #c2410c; font-weight: 500; background: transparent; border: none;");
            lblCancelStatus->show();
        }
        showModernAlert(this, ModernDialogTone::Error, "Không thể hủy vé",
                        "Không tìm thấy mã vé hoặc vé đã hủy, đã quét sử dụng hoặc đã quá hạn / ngày khởi hành.");
    }
}

void MainWindow::onScanCityTicket() {
    if (currentAccount && currentAccount->getRole() == UserRole::USER) {
        showModernAlert(this, ModernDialogTone::Warning, "Phân quyền",
                        "Chỉ Nhân viên hoặc Quản trị viên mới có quyền quét vé lên xe.");
        return;
    }
    std::string tId = txtScanTicketId ? txtScanTicketId->text().trimmed().toStdString() : "";
    if (tId.empty()) {
        showModernAlert(this, ModernDialogTone::Warning, "Chưa nhập mã vé",
                        "Vui lòng nhập hoặc chọn một mã vé nội đô trong bảng để quét lên xe.");
        return;
    }
    if (!cbScanRouteId || cbScanRouteId->count() == 0) {
        showModernAlert(this, ModernDialogTone::Warning, "Không có tuyến nội thành",
                        "Hệ thống hiện chưa có tuyến buýt nội thành nào để quét vé.");
        return;
    }

    std::string routeId = cbScanRouteId->currentData().toString().toStdString();
    ScanTicketResult res = ticketMgr.scanCityTicket(tId, routeId, &routeMgr);
    if (res.success) {
        saveData();
        onSearchPhone();
        if (lblScanStatus) {
            lblScanStatus->setText(QString("Hợp lệ: %1").arg(QString::fromStdString(res.message)));
            lblScanStatus->setStyleSheet("font-size: 12.5px; color: #1f9d6b; font-weight: 500; background: transparent; border: none;");
            lblScanStatus->show();
        }
        showModernAlert(this, ModernDialogTone::Success, "Quét vé hợp lệ!",
                        QString::fromStdString(res.message));
    } else {
        if (lblScanStatus) {
            lblScanStatus->setText(QString::fromStdString(res.message));
            lblScanStatus->setStyleSheet("font-size: 12.5px; color: #c2410c; font-weight: 500; background: transparent; border: none;");
            lblScanStatus->show();
        }
        showModernAlert(this, ModernDialogTone::Error, "Từ chối quét vé",
                        QString::fromStdString(res.message));
    }
}

QWidget* MainWindow::createAdminManageTab() {
    QWidget *tab = new QWidget();
    QVBoxLayout *tabRootLay = new QVBoxLayout(tab);
    tabRootLay->setContentsMargins(0, 0, 0, 0);
    tabRootLay->setSpacing(0);

    QScrollArea *pageScroll = new QScrollArea(tab);
    pageScroll->setWidgetResizable(true);
    pageScroll->setFrameShape(QFrame::NoFrame);
    pageScroll->setStyleSheet("QScrollArea { background: transparent; border: none; }");

    QWidget *pageContent = new QWidget(pageScroll);
    pageContent->setStyleSheet("background: transparent;");
    QVBoxLayout *pageContentLay = new QVBoxLayout(pageContent);
    pageContentLay->setContentsMargins(0, 0, 0, 0);
    pageContentLay->setSpacing(0);

    QVBoxLayout *layout = new QVBoxLayout();
    layout->setContentsMargins(28, 16, 28, 20);
    layout->setSpacing(14);

    stackAdmin = new QStackedWidget();
    stackAdmin->setMinimumHeight(410);

    QWidget *pageR = new QWidget();
    QVBoxLayout *rLay = new QVBoxLayout(pageR);
    rLay->setContentsMargins(0, 0, 0, 0);
    tblAdminRoutes = new QTableWidget();
    installTableZoom(tblAdminRoutes);
    applyCleanTableStyle(tblAdminRoutes, 44);
    applyCardElevation(tblAdminRoutes, 20, 4, 14);
    tblAdminRoutes->setColumnCount(9);
    tblAdminRoutes->setHorizontalHeaderLabels({"STT", "Mã tuyến", "Điểm đi", "Điểm đến", "Giờ chạy", "Cự ly (km)", "Giá sàn", "Loại tuyến", "Thao tác"});
    tblAdminRoutes->horizontalHeader()->setSectionResizeMode(QHeaderView::Interactive);
    tblAdminRoutes->horizontalHeader()->setSectionResizeMode(0, QHeaderView::Fixed);
    tblAdminRoutes->setColumnWidth(0, 60);
    tblAdminRoutes->setColumnWidth(1, 100);
    tblAdminRoutes->horizontalHeader()->setSectionResizeMode(2, QHeaderView::Stretch);
    tblAdminRoutes->horizontalHeader()->setSectionResizeMode(3, QHeaderView::Stretch);
    tblAdminRoutes->setColumnWidth(4, 130);
    tblAdminRoutes->setColumnWidth(5, 100);
    tblAdminRoutes->setColumnWidth(6, 105);
    tblAdminRoutes->setColumnWidth(7, 176);
    tblAdminRoutes->setColumnWidth(8, 84);
    rLay->addWidget(tblAdminRoutes, 1);
    stackAdmin->addWidget(pageR);

    QWidget *pageB = new QWidget();
    QVBoxLayout *bLay = new QVBoxLayout(pageB);
    bLay->setContentsMargins(0, 0, 0, 0);
    tblAdminBuses = new QTableWidget();
    installTableZoom(tblAdminBuses);
    applyCleanTableStyle(tblAdminBuses, 44);
    applyCardElevation(tblAdminBuses, 20, 4, 14);
    tblAdminBuses->setColumnCount(7);
    tblAdminBuses->setHorizontalHeaderLabels({"STT", "Biển số xe", "Họ tên tài xế", "Sức chứa", "Phân loại xe", "Thông số chi tiết", "Thao tác"});
    tblAdminBuses->horizontalHeader()->setSectionResizeMode(QHeaderView::Interactive);
    tblAdminBuses->horizontalHeader()->setSectionResizeMode(0, QHeaderView::Fixed);
    tblAdminBuses->setColumnWidth(0, 60);
    tblAdminBuses->setColumnWidth(1, 120);
    tblAdminBuses->horizontalHeader()->setSectionResizeMode(2, QHeaderView::Stretch);
    tblAdminBuses->setColumnWidth(3, 105);
    tblAdminBuses->setColumnWidth(4, 176);
    tblAdminBuses->horizontalHeader()->setSectionResizeMode(5, QHeaderView::Stretch);
    tblAdminBuses->setColumnWidth(6, 84);
    bLay->addWidget(tblAdminBuses, 1);
    stackAdmin->addWidget(pageB);

    QWidget *pageD = new QWidget();
    QVBoxLayout *dLay = new QVBoxLayout(pageD);
    dLay->setContentsMargins(0, 0, 0, 0);
    tblAdminDrivers = new QTableWidget();
    installTableZoom(tblAdminDrivers);
    applyCleanTableStyle(tblAdminDrivers, 44);
    applyCardElevation(tblAdminDrivers, 20, 4, 14);
    tblAdminDrivers->setColumnCount(5);
    tblAdminDrivers->setHorizontalHeaderLabels({"STT", "Họ và tên tài xế", "Biển số xe", "Loại phương tiện", "Trạng thái"});
    tblAdminDrivers->horizontalHeader()->setSectionResizeMode(QHeaderView::Interactive);
    tblAdminDrivers->horizontalHeader()->setSectionResizeMode(0, QHeaderView::Fixed);
    tblAdminDrivers->setColumnWidth(0, 56);
    tblAdminDrivers->horizontalHeader()->setSectionResizeMode(1, QHeaderView::Stretch);
    tblAdminDrivers->setColumnWidth(2, 160);
    tblAdminDrivers->setColumnWidth(3, 175);
    tblAdminDrivers->setColumnWidth(4, 155);
    dLay->addWidget(tblAdminDrivers, 1);
    stackAdmin->addWidget(pageD);

    QWidget *pageA = new QWidget();
    QVBoxLayout *aLay = new QVBoxLayout(pageA);
    aLay->setContentsMargins(0, 0, 0, 0);
    tblAdminAccounts = new QTableWidget();
    installTableZoom(tblAdminAccounts);
    applyCleanTableStyle(tblAdminAccounts, 44);
    applyCardElevation(tblAdminAccounts, 20, 4, 14);
    tblAdminAccounts->setColumnCount(9);
    tblAdminAccounts->setHorizontalHeaderLabels({"STT", "Tên đăng nhập", "Họ và tên", "Giới tính", "Ngày sinh", "SĐT", "Vai trò", "Mật khẩu", "Thao tác"});
    tblAdminAccounts->horizontalHeader()->setSectionResizeMode(QHeaderView::Interactive);
    tblAdminAccounts->horizontalHeader()->setSectionResizeMode(0, QHeaderView::Fixed);
    tblAdminAccounts->setColumnWidth(0, 58);
    tblAdminAccounts->setColumnWidth(1, 130);
    tblAdminAccounts->horizontalHeader()->setSectionResizeMode(2, QHeaderView::Stretch);
    tblAdminAccounts->setColumnWidth(3, 80);
    tblAdminAccounts->setColumnWidth(4, 105);
    tblAdminAccounts->setColumnWidth(5, 115);
    tblAdminAccounts->setColumnWidth(6, 170);
    tblAdminAccounts->setColumnWidth(7, 90);
    tblAdminAccounts->setColumnWidth(8, 84);
    aLay->addWidget(tblAdminAccounts, 1);
    stackAdmin->addWidget(pageA);

    QWidget *pageP = new QWidget();
    QVBoxLayout *pLay = new QVBoxLayout(pageP);
    pLay->setContentsMargins(0, 0, 0, 0);
    tblAdminPriority = new QTableWidget();
    installTableZoom(tblAdminPriority);
    applyCleanTableStyle(tblAdminPriority, 44);
    applyCardElevation(tblAdminPriority, 20, 4, 14);
    tblAdminPriority->setColumnCount(8);
    tblAdminPriority->setHorizontalHeaderLabels({"STT", "Tên đăng nhập", "Họ và tên", "SĐT", "Đối tượng ưu tiên", "Ngày hết hạn", "Trạng thái", "Thao tác"});
    tblAdminPriority->horizontalHeader()->setSectionResizeMode(QHeaderView::Interactive);
    tblAdminPriority->horizontalHeader()->setSectionResizeMode(0, QHeaderView::Fixed);
    tblAdminPriority->setColumnWidth(0, 58);
    tblAdminPriority->setColumnWidth(1, 125);
    tblAdminPriority->horizontalHeader()->setSectionResizeMode(2, QHeaderView::Stretch);
    tblAdminPriority->setColumnWidth(3, 115);
    tblAdminPriority->setColumnWidth(4, 165);
    tblAdminPriority->setColumnWidth(5, 115);
    tblAdminPriority->setColumnWidth(6, 145);
    tblAdminPriority->setColumnWidth(7, 130);
    pLay->addWidget(tblAdminPriority, 1);
    stackAdmin->addWidget(pageP);

    layout->addWidget(stackAdmin, 1);

    QHBoxLayout *footerLay = new QHBoxLayout();
    lblAdminFooter = new QLabel("Tổng: 0 tuyến");
    lblAdminFooter->setStyleSheet("color: #46607c; font-size: 12.5px; font-weight: 500;");
    footerLay->addWidget(lblAdminFooter);
    footerLay->addStretch();

    QPushButton *btnExpandAdmin = createExpandTableButton(pageContent);
    connect(btnExpandAdmin, &QPushButton::clicked, [this]() {
        QTableWidget *activeTbl = tblAdminRoutes;
        QString title = "Danh sách tuyến xe";
        if (currentAdminTab == 1) { activeTbl = tblAdminBuses; title = "Danh sách xe bus"; }
        else if (currentAdminTab == 2) { activeTbl = tblAdminDrivers; title = "Danh sách tài xế"; }
        else if (currentAdminTab == 3) { activeTbl = tblAdminAccounts; title = "Danh sách tài khoản"; }
        else if (currentAdminTab == 4) { activeTbl = tblAdminPriority; title = "Xác minh đối tượng ưu tiên"; }
        showExpandedTableDialog(this, activeTbl, title);
    });
    footerLay->addWidget(btnExpandAdmin);

    layout->addLayout(footerLay);

    pageContentLay->addLayout(layout, 1);
    pageContentLay->addWidget(new CitySceneFooterWidget(pageContent));

    pageScroll->setWidget(pageContent);
    tabRootLay->addWidget(pageScroll);

    if (btnNavRoutes) connect(btnNavRoutes, &QPushButton::clicked, [this]() { setAdminSubTab(0); });
    if (btnNavBuses) connect(btnNavBuses, &QPushButton::clicked, [this]() { setAdminSubTab(1); });
    if (btnNavDrivers) connect(btnNavDrivers, &QPushButton::clicked, [this]() { setAdminSubTab(2); });
    if (btnNavAccounts) connect(btnNavAccounts, &QPushButton::clicked, [this]() { setAdminSubTab(3); });
    if (btnNavPriority) connect(btnNavPriority, &QPushButton::clicked, [this]() { setAdminSubTab(4); });

    if (txtSearchAdmin) connect(txtSearchAdmin, &QLineEdit::textChanged, this, &MainWindow::onFilterAdminTable);

    connect(tblAdminRoutes, &QTableWidget::itemChanged, [this](QTableWidgetItem *it) {
        if (it && it->column() == 0) updateBatchDeleteButton();
    });
    connect(tblAdminBuses, &QTableWidget::itemChanged, [this](QTableWidgetItem *it) {
        if (it && it->column() == 0) updateBatchDeleteButton();
    });
    connect(tblAdminAccounts, &QTableWidget::itemChanged, [this](QTableWidgetItem *it) {
        if (it && it->column() == 0) updateBatchDeleteButton();
    });

    if (btnAddAdmin) {
        connect(btnAddAdmin, &QPushButton::clicked, [this]() {
            if (currentAdminTab == 0) onAddRoute();
            else if (currentAdminTab == 1) onAddBus();
            else if (currentAdminTab == 3) onAddAccount();
        });
    }
    if (btnRemoveAdmin) connect(btnRemoveAdmin, &QPushButton::clicked, this, &MainWindow::onBatchRemoveSelected);

    setAdminSubTab(0);
    return tab;
}

void MainWindow::setAdminSubTab(int tabIndex) {
    currentAdminTab = tabIndex;
    stackAdmin->setCurrentIndex(tabIndex);
    animateAdminSubTabTransition(tabIndex);

    QString activeStyle = "QPushButton { background-color: #1d6fe0; color: #ffffff; font-weight: 600; font-size: 13px; min-height: 32px; padding: 0 16px; border-radius: 16px; border: none; }";
    QString inactiveStyle = "QPushButton { background-color: transparent; color: #46607c; font-weight: 500; font-size: 13px; min-height: 32px; padding: 0 16px; border-radius: 16px; border: none; } QPushButton:hover { background-color: #c9e0fb; color: #0c2340; }";

    if (btnNavRoutes) btnNavRoutes->setStyleSheet(tabIndex == 0 ? activeStyle : inactiveStyle);
    if (btnNavBuses) btnNavBuses->setStyleSheet(tabIndex == 1 ? activeStyle : inactiveStyle);
    if (btnNavDrivers) btnNavDrivers->setStyleSheet(tabIndex == 2 ? activeStyle : inactiveStyle);
    if (btnNavAccounts) btnNavAccounts->setStyleSheet(tabIndex == 3 ? activeStyle : inactiveStyle);
    if (btnNavPriority) btnNavPriority->setStyleSheet(tabIndex == 4 ? activeStyle : inactiveStyle);

    bool isStaff = (currentAccount && currentAccount->getRole() == UserRole::STAFF);

    if (tabIndex == 0) {
        txtSearchAdmin->setPlaceholderText("Tìm kiếm tuyến xe...");
        btnAddAdmin->setText("+ Thêm tuyến");
        btnAddAdmin->setVisible(!isStaff);
    } else if (tabIndex == 1) {
        txtSearchAdmin->setPlaceholderText("Tìm kiếm xe bus...");
        btnAddAdmin->setText("+ Thêm xe");
        btnAddAdmin->setVisible(!isStaff);
    } else if (tabIndex == 2) {
        txtSearchAdmin->setPlaceholderText("Tìm kiếm tài xế...");
        btnAddAdmin->hide();
    } else if (tabIndex == 3) {
        txtSearchAdmin->setPlaceholderText("Tìm kiếm tài khoản...");
        btnAddAdmin->setText("+ Thêm tài khoản");
        btnAddAdmin->setVisible(!isStaff);
    } else if (tabIndex == 4) {
        txtSearchAdmin->setPlaceholderText("Tìm kiếm hồ sơ ưu tiên...");
        btnAddAdmin->hide();
    }

    txtSearchAdmin->clear();
    refreshAdminData();
    updateBatchDeleteButton();
}

void MainWindow::updateBatchDeleteButton() {
    if (!btnRemoveAdmin) return;
    bool isStaff = (currentAccount && currentAccount->getRole() == UserRole::STAFF);
    if (isStaff || currentAdminTab == 2) {
        btnRemoveAdmin->hide();
        return;
    }

    QTableWidget *tbl = (currentAdminTab == 0) ? tblAdminRoutes : (currentAdminTab == 1) ? tblAdminBuses : tblAdminAccounts;
    if (!tbl) {
        btnRemoveAdmin->hide();
        return;
    }

    int checkedCount = 0;
    for (int r = 0; r < tbl->rowCount(); r++) {
        QTableWidgetItem *it = tbl->item(r, 0);
        if (it && it->checkState() == Qt::Checked) {
            checkedCount++;
        }
    }

    if (checkedCount > 0) {
        btnRemoveAdmin->setText(QString("Xóa đã chọn (%1)").arg(checkedCount));
        btnRemoveAdmin->show();
    } else {
        btnRemoveAdmin->hide();
    }
}

void MainWindow::onBatchRemoveSelected() {
    if (currentAccount && currentAccount->getRole() == UserRole::STAFF) return;
    QTableWidget *tbl = (currentAdminTab == 0) ? tblAdminRoutes : (currentAdminTab == 1) ? tblAdminBuses : (currentAdminTab == 3) ? tblAdminAccounts : nullptr;
    if (!tbl) return;

    QStringList ids;
    for (int r = 0; r < tbl->rowCount(); r++) {
        QTableWidgetItem *chk = tbl->item(r, 0);
        QTableWidgetItem *idIt = tbl->item(r, 1);
        if (chk && chk->checkState() == Qt::Checked && idIt) {
            QString val = idIt->data(Qt::UserRole).toString();
            ids.append(val.isEmpty() ? idIt->text() : val);
        }
    }
    if (ids.isEmpty()) return;

    QString noun = (currentAdminTab == 0) ? "tuyến xe" : (currentAdminTab == 1) ? "xe bus" : "tài khoản";
    if (!showModernConfirm(this, ModernDialogTone::Danger, "Xác nhận xóa hàng loạt",
                           QString("Bạn có chắc chắn muốn xóa %1 %2 đã chọn khỏi hệ thống?").arg(ids.size()).arg(noun),
                           "Xóa đã chọn", "Hủy")) {
        return;
    }

    int deleted = 0;
    int skippedInUse = 0;
    for (const QString& id : ids) {
        std::string s = id.toStdString();
        if (currentAdminTab == 0) {
            bool inUse = false;
            const LinkedList<Trip>& trips = tripMgr.getTripList();
            for (int i = 0; i < trips.size(); i++) if (trips[i].getRouteId() == s) { inUse = true; break; }
            if (!inUse) {
                const LinkedList<Ticket*>& tickets = ticketMgr.getTicketList();
                for (int i = 0; i < tickets.size(); i++) {
                    if (tickets[i]->getStatus() == TicketStatus::PAID) {
                        if (CityBusTicket* ct = dynamic_cast<CityBusTicket*>(tickets[i])) {
                            if (ct->getRouteId() == s) { inUse = true; break; }
                        }
                    }
                }
            }
            if (!inUse) {
                const LinkedList<Bus*>& buses = busMgr.getBusList();
                for (int i = 0; i < buses.size(); i++) {
                    if (CityBus* cb = dynamic_cast<CityBus*>(buses[i])) {
                        if (cb->getRouteId() == s) { inUse = true; break; }
                    }
                }
            }
            if (inUse) { skippedInUse++; continue; }
            if (routeMgr.removeRoute(s)) deleted++;
        } else if (currentAdminTab == 1) {
            bool inUse = false;
            const LinkedList<Trip>& trips = tripMgr.getTripList();
            for (int i = 0; i < trips.size(); i++) if (trips[i].getBusPlate() == s) { inUse = true; break; }
            if (inUse) { skippedInUse++; continue; }
            if (busMgr.removeBus(s)) deleted++;
        } else if (currentAdminTab == 3) {
            if (currentAccount && currentAccount->getUsername() == s) continue;
            if (accMgr.removeAccount(s)) deleted++;
        }
    }

    if (deleted > 0) {
        saveData();
        refreshAdminData();
        updateBatchDeleteButton();
        QString msg = QString("Đã xóa %1 %2 khỏi hệ thống.").arg(deleted).arg(noun);
        if (skippedInUse > 0) {
            msg += QString("\n(Đã bỏ qua %1 mục đang có chuyến/vé/xe hoạt động.)").arg(skippedInUse);
        }
        showModernAlert(this, ModernDialogTone::Success, "Đã xóa hoàn tất", msg);
    } else if (skippedInUse > 0) {
        showModernAlert(this, ModernDialogTone::Warning, "Không thể xóa",
                        QString("Các %1 đã chọn đều đang có chuyến xe, xe hoặc vé hoạt động.").arg(noun));
    } else {
        showModernAlert(this, ModernDialogTone::Warning, "Không thể xóa",
                        "Không có mục hợp lệ nào được xóa (lưu ý không thể tự xóa tài khoản đang đăng nhập).");
    }
}

void MainWindow::refreshAdminData() {
    bool isStaff = (currentAccount && currentAccount->getRole() == UserRole::STAFF);
    if (tblAdminRoutes) tblAdminRoutes->setColumnHidden(8, isStaff);
    if (tblAdminBuses) tblAdminBuses->setColumnHidden(6, isStaff);
    if (tblAdminAccounts) tblAdminAccounts->setColumnHidden(8, isStaff);

    if (tblAdminRoutes) {
        tblAdminRoutes->blockSignals(true);
        tblAdminRoutes->setRowCount(0);
    }
    const LinkedList<Route>& rList = routeMgr.getRouteList();
    for (int i = 0; i < rList.size(); i++) {
        tblAdminRoutes->insertRow(i);

        QTableWidgetItem *sttItem = new QTableWidgetItem(QString::number(i + 1));
        sttItem->setTextAlignment(Qt::AlignCenter);
        if (!isStaff) {
            sttItem->setFlags(sttItem->flags() | Qt::ItemIsUserCheckable);
            sttItem->setCheckState(Qt::Unchecked);
        }
        tblAdminRoutes->setItem(i, 0, sttItem);

        bool isCity = (rList[i].getRouteType() == BusType::CITY);
        QString rIdStr = QString::fromStdString(rList[i].getRouteId());
        QTableWidgetItem *rIdItem = new QTableWidgetItem("");
        rIdItem->setData(Qt::UserRole, rIdStr);
        tblAdminRoutes->setItem(i, 1, rIdItem);
        tblAdminRoutes->setCellWidget(i, 1, createRoutePlateWidget(rIdStr, isCity));

        tblAdminRoutes->setItem(i, 2, new QTableWidgetItem(QString::fromStdString(rList[i].getDeparture())));
        tblAdminRoutes->setItem(i, 3, new QTableWidgetItem(QString::fromStdString(rList[i].getDestination())));

        // Giờ chạy hoạt động
        QString routeTimeStr = QString::fromStdString(rList[i].getDepartureTime()) + " - " + QString::fromStdString(rList[i].getArrivalTime());
        QTableWidgetItem *timeItem = new QTableWidgetItem(routeTimeStr);
        timeItem->setTextAlignment(Qt::AlignCenter);
        timeItem->setForeground(QColor("#475569"));
        tblAdminRoutes->setItem(i, 4, timeItem);

        QTableWidgetItem *distItem = new QTableWidgetItem(formatDistanceVN(rList[i].getDistanceKm()));
        distItem->setTextAlignment(Qt::AlignRight | Qt::AlignVCenter);
        tblAdminRoutes->setItem(i, 5, distItem);

        QTableWidgetItem *priceItem = new QTableWidgetItem(formatCurrencyVN(rList[i].getBasePrice()));
        priceItem->setTextAlignment(Qt::AlignRight | Qt::AlignVCenter);
        tblAdminRoutes->setItem(i, 6, priceItem);

        tblAdminRoutes->setItem(i, 7, new QTableWidgetItem(""));
        tblAdminRoutes->setCellWidget(i, 7, createDotStatusWidget(isCity ? "Nội đô DanaBus" : "Liên tỉnh", isCity ? "#0ea5e9" : "#64748b"));

        tblAdminRoutes->setItem(i, 8, new QTableWidgetItem(""));
        tblAdminRoutes->setCellWidget(i, 8, createActionWidget(rIdStr, true));
    }
    if (tblAdminRoutes) tblAdminRoutes->blockSignals(false);

    if (tblAdminBuses) {
        tblAdminBuses->blockSignals(true);
        tblAdminBuses->setRowCount(0);
    }
    tblAdminDrivers->setRowCount(0);
    const LinkedList<Bus*>& bList = busMgr.getBusList();
    for (int i = 0; i < bList.size(); i++) {
        tblAdminBuses->insertRow(i);

        QTableWidgetItem *sttItem = new QTableWidgetItem(QString::number(i + 1));
        sttItem->setTextAlignment(Qt::AlignCenter);
        if (!isStaff) {
            sttItem->setFlags(sttItem->flags() | Qt::ItemIsUserCheckable);
            sttItem->setCheckState(Qt::Unchecked);
        }
        tblAdminBuses->setItem(i, 0, sttItem);

        QTableWidgetItem *plateItem = new QTableWidgetItem(QString::fromStdString(bList[i]->getBusPlate()));
        applyMonoCodeStyle(plateItem);
        tblAdminBuses->setItem(i, 1, plateItem);

        tblAdminBuses->setItem(i, 2, new QTableWidgetItem(QString::fromStdString(bList[i]->getDriverName())));

        QTableWidgetItem *capItem = new QTableWidgetItem(QString("%1 chỗ").arg(bList[i]->getTotalCapacity()));
        capItem->setTextAlignment(Qt::AlignRight | Qt::AlignVCenter);
        tblAdminBuses->setItem(i, 3, capItem);

        bool isCity = (bList[i]->getType() == BusType::CITY);
        tblAdminBuses->setItem(i, 4, new QTableWidgetItem(""));
        tblAdminBuses->setCellWidget(i, 4, createDotStatusWidget(isCity ? "Nội đô DanaBus" : "Xe khách liên tỉnh", isCity ? "#0ea5e9" : "#64748b"));

        QString detail = "Tiêu chuẩn";
        CityBus* cb = dynamic_cast<CityBus*>(bList[i]);
        if (cb) {
            detail = QString("Ngồi %1, Đứng %2 (Tuyến %3)").arg(cb->getSeatingSeats()).arg(cb->getStandingSpaces()).arg(QString::fromStdString(cb->getRouteId()));
        }
        tblAdminBuses->setItem(i, 5, new QTableWidgetItem(detail));

        tblAdminBuses->setItem(i, 6, new QTableWidgetItem(""));
        tblAdminBuses->setCellWidget(i, 6, createActionWidget(QString::fromStdString(bList[i]->getBusPlate()), false));

        tblAdminDrivers->insertRow(i);
        QTableWidgetItem *dStt = new QTableWidgetItem(QString::number(i + 1));
        dStt->setTextAlignment(Qt::AlignCenter);
        tblAdminDrivers->setItem(i, 0, dStt);
        tblAdminDrivers->setItem(i, 1, new QTableWidgetItem(QString::fromStdString(bList[i]->getDriverName())));
        QTableWidgetItem *dPlate = new QTableWidgetItem(QString::fromStdString(bList[i]->getBusPlate()));
        applyMonoCodeStyle(dPlate);
        tblAdminDrivers->setItem(i, 2, dPlate);

        tblAdminDrivers->setItem(i, 3, new QTableWidgetItem(""));
        tblAdminDrivers->setCellWidget(i, 3, createDotStatusWidget(isCity ? "Bus nội đô" : "Xe khách liên tỉnh", isCity ? "#0ea5e9" : "#64748b"));

        tblAdminDrivers->setItem(i, 4, new QTableWidgetItem(""));
        tblAdminDrivers->setCellWidget(i, 4, createDotStatusWidget("Đang hoạt động", "#10b981"));
    }
    if (tblAdminBuses) tblAdminBuses->blockSignals(false);

    const LinkedList<Account>& accList = accMgr.getAccountList();
    if (tblAdminAccounts) {
        tblAdminAccounts->blockSignals(true);
        tblAdminAccounts->setRowCount(0);
        for (int i = 0; i < accList.size(); i++) {
            tblAdminAccounts->insertRow(i);

            QTableWidgetItem *sttItem = new QTableWidgetItem(QString::number(i + 1));
            sttItem->setTextAlignment(Qt::AlignCenter);
            if (!isStaff) {
                sttItem->setFlags(sttItem->flags() | Qt::ItemIsUserCheckable);
                sttItem->setCheckState(Qt::Unchecked);
            }
            tblAdminAccounts->setItem(i, 0, sttItem);

            QTableWidgetItem *uItem = new QTableWidgetItem(QString::fromStdString(accList[i].getUsername()));
            applyMonoCodeStyle(uItem);
            tblAdminAccounts->setItem(i, 1, uItem);

            tblAdminAccounts->setItem(i, 2, new QTableWidgetItem(QString::fromStdString(accList[i].getFullName())));

            QTableWidgetItem *genderItem = new QTableWidgetItem(QString::fromStdString(accList[i].getGender().empty() ? "-" : accList[i].getGender()));
            genderItem->setTextAlignment(Qt::AlignCenter);
            tblAdminAccounts->setItem(i, 3, genderItem);

            QTableWidgetItem *dobItem = new QTableWidgetItem(QString::fromStdString(accList[i].getBirthDate().empty() ? "-" : accList[i].getBirthDate()));
            dobItem->setTextAlignment(Qt::AlignCenter);
            tblAdminAccounts->setItem(i, 4, dobItem);

            QTableWidgetItem *phoneItem = new QTableWidgetItem(QString::fromStdString(accList[i].getPhone().empty() ? "-" : accList[i].getPhone()));
            phoneItem->setTextAlignment(Qt::AlignCenter);
            tblAdminAccounts->setItem(i, 5, phoneItem);

            tblAdminAccounts->setItem(i, 6, new QTableWidgetItem(""));
            UserRole role = accList[i].getRole();
            if (role == UserRole::ADMIN) {
                tblAdminAccounts->setCellWidget(i, 6, createDotStatusWidget("Quản trị viên", "#dc2626"));
            } else if (role == UserRole::STAFF) {
                tblAdminAccounts->setCellWidget(i, 6, createDotStatusWidget("Nhân viên", "#0ea5e9"));
            } else {
                tblAdminAccounts->setCellWidget(i, 6, createDotStatusWidget("Hành khách", "#64748b"));
            }

            QTableWidgetItem *pwdItem = new QTableWidgetItem("••••••••");
            pwdItem->setTextAlignment(Qt::AlignCenter);
            pwdItem->setToolTip("Mật khẩu đã được bảo mật");
            tblAdminAccounts->setItem(i, 7, pwdItem);

            tblAdminAccounts->setItem(i, 8, new QTableWidgetItem(""));
            tblAdminAccounts->setCellWidget(i, 8, createAccountActionWidget(QString::fromStdString(accList[i].getUsername())));
        }
        tblAdminAccounts->blockSignals(false);
    }

    int pendingPriorityCount = 0;
    int totalPriorityCount = 0;
    if (tblAdminPriority) {
        tblAdminPriority->blockSignals(true);
        tblAdminPriority->setRowCount(0);

        std::vector<int> priorityIndices;
        for (int i = 0; i < accList.size(); i++) {
            if (accList[i].getRole() == UserRole::USER && accList[i].getPriorityStatus() != PriorityStatus::NONE) {
                priorityIndices.push_back(i);
                if (accList[i].getPriorityStatus() == PriorityStatus::PENDING) {
                    pendingPriorityCount++;
                }
            }
        }
        std::stable_sort(priorityIndices.begin(), priorityIndices.end(), [&accList](int a, int b) {
            bool aPend = (accList[a].getPriorityStatus() == PriorityStatus::PENDING);
            bool bPend = (accList[b].getPriorityStatus() == PriorityStatus::PENDING);
            return aPend && !bPend;
        });

        totalPriorityCount = static_cast<int>(priorityIndices.size());
        for (int row = 0; row < totalPriorityCount; row++) {
            const Account& acc = accList[priorityIndices[row]];
            tblAdminPriority->insertRow(row);

            QTableWidgetItem *sttItem = new QTableWidgetItem(QString::number(row + 1));
            sttItem->setTextAlignment(Qt::AlignCenter);
            tblAdminPriority->setItem(row, 0, sttItem);

            QTableWidgetItem *uItem = new QTableWidgetItem(QString::fromStdString(acc.getUsername()));
            applyMonoCodeStyle(uItem);
            tblAdminPriority->setItem(row, 1, uItem);

            tblAdminPriority->setItem(row, 2, new QTableWidgetItem(QString::fromStdString(acc.getFullName())));

            QTableWidgetItem *phoneItem = new QTableWidgetItem(QString::fromStdString(acc.getPhone().empty() ? "-" : acc.getPhone()));
            phoneItem->setTextAlignment(Qt::AlignCenter);
            tblAdminPriority->setItem(row, 3, phoneItem);

            tblAdminPriority->setItem(row, 4, new QTableWidgetItem(QString::fromStdString(acc.getPriorityCategoryLabel())));

            QTableWidgetItem *expItem = new QTableWidgetItem(
                acc.getPriorityExpiryDate().empty() ? QString("—") : QString::fromStdString(acc.getPriorityExpiryDate())
            );
            expItem->setTextAlignment(Qt::AlignCenter);
            tblAdminPriority->setItem(row, 5, expItem);

            tblAdminPriority->setItem(row, 6, new QTableWidgetItem(""));
            PriorityStatus pSt = acc.getPriorityStatus();
            if (pSt == PriorityStatus::PENDING) {
                tblAdminPriority->setCellWidget(row, 6, createDotStatusWidget("Chờ duyệt", "#d97706"));
            } else if (pSt == PriorityStatus::APPROVED) {
                if (acc.isPriorityExpired()) {
                    tblAdminPriority->setCellWidget(row, 6, createDotStatusWidget("Hết hạn", "#dc2626"));
                } else {
                    tblAdminPriority->setCellWidget(row, 6, createDotStatusWidget("Đã duyệt (-50%)", "#10b981"));
                }
            } else {
                tblAdminPriority->setCellWidget(row, 6, createDotStatusWidget("Từ chối", "#dc2626"));
            }

            tblAdminPriority->setItem(row, 7, new QTableWidgetItem(""));
            QWidget *actCell = new QWidget();
            QHBoxLayout *actLay = new QHBoxLayout(actCell);
            actLay->setContentsMargins(4, 2, 4, 2);
            actLay->setAlignment(Qt::AlignCenter);
            QPushButton *btnInspect = new QPushButton(pSt == PriorityStatus::PENDING ? "Xem & Duyệt" : "Chi tiết", actCell);
            btnInspect->setCursor(Qt::PointingHandCursor);
            btnInspect->setFixedHeight(28);
            btnInspect->setStyleSheet(
                pSt == PriorityStatus::PENDING
                ? "QPushButton { background-color: #1d6fe0; color: #ffffff; border: none; border-radius: 6px; padding: 0 12px; font-size: 12px; font-weight: 600; }"
                  "QPushButton:hover { background-color: #185ec2; }"
                : "QPushButton { background-color: #eef5fc; color: #0c2340; border: 1px solid #bcd3e8; border-radius: 6px; padding: 0 12px; font-size: 12px; font-weight: 600; }"
                  "QPushButton:hover { background-color: #dcebfc; }"
            );
            QString uStr = QString::fromStdString(acc.getUsername());
            connect(btnInspect, &QPushButton::clicked, [this, uStr]() {
                onVerifyPriorityAccount(uStr);
            });
            actLay->addWidget(btnInspect);
            tblAdminPriority->setCellWidget(row, 7, actCell);
        }
        tblAdminPriority->blockSignals(false);
    }

    if (btnNavPriority) {
        btnNavPriority->setText(pendingPriorityCount > 0
                                ? QString("Xác minh ưu tiên (%1)").arg(pendingPriorityCount)
                                : "Xác minh ưu tiên");
    }

    if (currentAdminTab == 0) {
        lblAdminFooter->setText(QString("Tổng: %1 tuyến").arg(rList.size()));
    } else if (currentAdminTab == 1) {
        lblAdminFooter->setText(QString("Tổng: %1 xe bus").arg(bList.size()));
    } else if (currentAdminTab == 2) {
        lblAdminFooter->setText(QString("Tổng: %1 tài xế").arg(bList.size()));
    } else if (currentAdminTab == 3) {
        lblAdminFooter->setText(QString("Tổng: %1 tài khoản").arg(accList.size()));
    } else {
        lblAdminFooter->setText(QString("Tổng: %1 hồ sơ (%2 chờ duyệt)").arg(totalPriorityCount).arg(pendingPriorityCount));
    }
    updateBatchDeleteButton();
}

void MainWindow::onEditRouteDirect(const QString& routeId) {
    if (currentAccount && currentAccount->getRole() == UserRole::STAFF) {
        showModernAlert(this, ModernDialogTone::Warning, "Phân quyền",
                        "Tài khoản Nhân viên chỉ có quyền Tra cứu / Xem thông tin, không thể sửa.");
        return;
    }
    Route* r = routeMgr.findRoute(routeId.toStdString());
    if (!r) return;

    ModernDialogBase dlg(this, 450);
    dlg.addHeaderBadgeAndTitle(ModernDialogTone::Info, "Chỉnh sửa tuyến xe",
                               QString("Cập nhật thông tin cho tuyến %1").arg(routeId));

    QVBoxLayout *lay = dlg.bodyLayout();
    lay->addSpacing(18);

    auto makeFieldLabel = [&](const QString &text) {
        QLabel *lbl = new QLabel(text, dlg.cardWidget());
        lbl->setStyleSheet("font-size: 12.5px; font-weight: 600; color: #334155; background: transparent; border: none;");
        return lbl;
    };

    QLineEdit *txtName = new QLineEdit(QString::fromStdString(r->getRouteName()), dlg.cardWidget());
    txtName->setStyleSheet(modernDialogInputStyle());

    QLineEdit *txtDep = new QLineEdit(QString::fromStdString(r->getDeparture()), dlg.cardWidget());
    txtDep->setStyleSheet(modernDialogInputStyle());

    QLineEdit *txtDest = new QLineEdit(QString::fromStdString(r->getDestination()), dlg.cardWidget());
    txtDest->setStyleSheet(modernDialogInputStyle());

    ModernNumberInput *spDist = new ModernNumberInput("km", dlg.cardWidget());
    spDist->configureDouble(1.0, 500.0, 1, r->getDistanceKm());

    ModernNumberInput *spPrice = new ModernNumberInput("VNĐ", dlg.cardWidget());
    spPrice->configureDouble(1000.0, 500000.0, 0, r->getBasePrice());

    QLineEdit *txtDepTime = new QLineEdit(QString::fromStdString(r->getDepartureTime()), dlg.cardWidget());
    txtDepTime->setPlaceholderText("VD: 05:30");
    txtDepTime->setStyleSheet(modernDialogInputStyle());

    QLineEdit *txtArrTime = new QLineEdit(QString::fromStdString(r->getArrivalTime()), dlg.cardWidget());
    txtArrTime->setPlaceholderText("VD: 21:00");
    txtArrTime->setStyleSheet(modernDialogInputStyle());

    QLabel *lblErr = new QLabel(dlg.cardWidget());
    lblErr->setAlignment(Qt::AlignCenter);
    lblErr->setWordWrap(true);
    lblErr->setStyleSheet("color: #dc2626; background-color: #fef2f2; border: 1px solid #fecaca; border-radius: 8px; padding: 6px 10px; font-size: 12px; font-weight: 600;");
    lblErr->hide();

    lay->addWidget(makeFieldLabel("Tên tuyến"));
    lay->addSpacing(4);
    lay->addWidget(txtName);
    lay->addSpacing(10);

    QHBoxLayout *locRow = new QHBoxLayout();
    locRow->setSpacing(10);
    QVBoxLayout *depCol = new QVBoxLayout();
    depCol->setSpacing(4);
    depCol->addWidget(makeFieldLabel("Điểm đi"));
    depCol->addWidget(txtDep);
    QVBoxLayout *destCol = new QVBoxLayout();
    destCol->setSpacing(4);
    destCol->addWidget(makeFieldLabel("Điểm đến"));
    destCol->addWidget(txtDest);
    locRow->addLayout(depCol, 1);
    locRow->addLayout(destCol, 1);
    lay->addLayout(locRow);
    lay->addSpacing(10);

    QHBoxLayout *timeRow = new QHBoxLayout();
    timeRow->setSpacing(10);
    QVBoxLayout *depTimeCol = new QVBoxLayout();
    depTimeCol->setSpacing(4);
    depTimeCol->addWidget(makeFieldLabel("Giờ khởi hành (hh:mm)"));
    depTimeCol->addWidget(txtDepTime);
    QVBoxLayout *arrTimeCol = new QVBoxLayout();
    arrTimeCol->setSpacing(4);
    arrTimeCol->addWidget(makeFieldLabel("Giờ kết thúc (hh:mm)"));
    arrTimeCol->addWidget(txtArrTime);
    timeRow->addLayout(depTimeCol, 1);
    timeRow->addLayout(arrTimeCol, 1);
    lay->addLayout(timeRow);
    lay->addSpacing(10);

    QHBoxLayout *numRow = new QHBoxLayout();
    numRow->setSpacing(10);
    QVBoxLayout *distCol = new QVBoxLayout();
    distCol->setSpacing(4);
    distCol->addWidget(makeFieldLabel("Cự ly"));
    distCol->addWidget(spDist);
    QVBoxLayout *priceCol = new QVBoxLayout();
    priceCol->setSpacing(4);
    priceCol->addWidget(makeFieldLabel("Giá vé sàn"));
    priceCol->addWidget(spPrice);
    numRow->addLayout(distCol, 1);
    numRow->addLayout(priceCol, 1);
    lay->addLayout(numRow);

    lay->addSpacing(10);
    lay->addWidget(lblErr);
    lay->addSpacing(12);

    QHBoxLayout *btnRow = new QHBoxLayout();
    btnRow->setSpacing(10);
    QPushButton *btnCancel = new QPushButton("Hủy bỏ", dlg.cardWidget());
    btnCancel->setFixedHeight(42);
    btnCancel->setAutoDefault(false);
    btnCancel->setCursor(Qt::PointingHandCursor);
    btnCancel->setStyleSheet(modernDialogSecondaryBtnStyle());

    QPushButton *btnSave = new QPushButton("Lưu thay đổi", dlg.cardWidget());
    btnSave->setFixedHeight(42);
    btnSave->setCursor(Qt::PointingHandCursor);
    btnSave->setStyleSheet(modernDialogPrimaryBtnStyle());
    btnSave->setDefault(true);

    btnRow->addWidget(btnCancel, 1);
    btnRow->addWidget(btnSave, 1);
    lay->addLayout(btnRow);

    double parsedDist = r->getDistanceKm();
    double parsedPrice = r->getBasePrice();

    QObject::connect(btnCancel, &QPushButton::clicked, &dlg, &QDialog::reject);
    QObject::connect(btnSave, &QPushButton::clicked, [&]() {
        if (txtName->text().trimmed().isEmpty() || txtDep->text().trimmed().isEmpty() || txtDest->text().trimmed().isEmpty()) {
            lblErr->setText("Vui lòng nhập đầy đủ Tên tuyến, Điểm đi và Điểm đến.");
            lblErr->show();
            return;
        }
        if (!spDist->parseDouble(parsedDist)) {
            lblErr->setText("Cự ly hợp lệ phải từ 1.0 đến 500.0 km.");
            lblErr->show();
            return;
        }
        if (!spPrice->parseDouble(parsedPrice)) {
            lblErr->setText("Giá vé sàn hợp lệ phải từ 1.000 đến 500.000 VNĐ.");
            lblErr->show();
            return;
        }
        dlg.accept();
    });

    if (dlg.exec() != QDialog::Accepted) return;

    r->setRouteName(txtName->text().trimmed().toStdString());
    r->setDeparture(txtDep->text().trimmed().toStdString());
    r->setDestination(txtDest->text().trimmed().toStdString());
    r->setDistanceKm(parsedDist);
    r->setBasePrice(parsedPrice);

    std::string dTime = txtDepTime->text().trimmed().toStdString();
    std::string aTime = txtArrTime->text().trimmed().toStdString();
    if (!dTime.empty()) r->setDepartureTime(dTime);
    if (!aTime.empty()) r->setArrivalTime(aTime);

    saveData();
    refreshAdminData();
    showModernAlert(this, ModernDialogTone::Success, "Cập nhật thành công",
                    QString("Thông tin tuyến %1 đã được lưu lại.").arg(routeId));
}

static bool canDeleteRouteSafe(TripManager& tripMgr, TicketManager& ticketMgr, BusManager& busMgr,
                               const std::string& routeId, QString& reason) {
    const LinkedList<Trip>& trips = tripMgr.getTripList();
    for (int i = 0; i < trips.size(); i++) {
        if (trips[i].getRouteId() == routeId) {
            reason = QString("Tuyến %1 đang có chuyến xe liên tỉnh gắn với nó.").arg(QString::fromStdString(routeId));
            return false;
        }
    }
    const LinkedList<Ticket*>& tickets = ticketMgr.getTicketList();
    for (int i = 0; i < tickets.size(); i++) {
        if (tickets[i]->getStatus() == TicketStatus::PAID) {
            if (CityBusTicket* ct = dynamic_cast<CityBusTicket*>(tickets[i])) {
                if (ct->getRouteId() == routeId) {
                    reason = QString("Tuyến %1 đang có vé xe buýt nội đô đã thanh toán.").arg(QString::fromStdString(routeId));
                    return false;
                }
            }
        }
    }
    const LinkedList<Bus*>& buses = busMgr.getBusList();
    for (int i = 0; i < buses.size(); i++) {
        if (CityBus* cb = dynamic_cast<CityBus*>(buses[i])) {
            if (cb->getRouteId() == routeId) {
                reason = QString("Tuyến %1 đang có xe buýt nội đô phân công chạy.").arg(QString::fromStdString(routeId));
                return false;
            }
        }
    }
    return true;
}

static bool canDeleteBusSafe(TripManager& tripMgr, const std::string& busPlate, QString& reason) {
    const LinkedList<Trip>& trips = tripMgr.getTripList();
    for (int i = 0; i < trips.size(); i++) {
        if (trips[i].getBusPlate() == busPlate) {
            reason = QString("Xe %1 đang được phân công chạy chuyến liên tỉnh.").arg(QString::fromStdString(busPlate));
            return false;
        }
    }
    return true;
}

void MainWindow::onDeleteRouteDirect(const QString& routeId) {
    if (currentAccount && currentAccount->getRole() == UserRole::STAFF) {
        showModernAlert(this, ModernDialogTone::Warning, "Phân quyền",
                        "Tài khoản Nhân viên chỉ có quyền Tra cứu / Xem thông tin, không thể xóa.");
        return;
    }
    QString blockReason;
    if (!canDeleteRouteSafe(tripMgr, ticketMgr, busMgr, routeId.toStdString(), blockReason)) {
        showModernAlert(this, ModernDialogTone::Warning, "Không thể xóa tuyến", blockReason);
        return;
    }
    if (!showModernConfirm(this, ModernDialogTone::Danger, "Xác nhận xóa tuyến",
                           QString("Bạn có chắc chắn muốn xóa tuyến %1 khỏi hệ thống?").arg(routeId),
                           "Xóa tuyến", "Hủy bỏ")) {
        return;
    }

    if (routeMgr.removeRoute(routeId.toStdString())) {
        saveData();
        refreshAdminData();
        showModernAlert(this, ModernDialogTone::Success, "Đã xóa tuyến",
                        QString("Tuyến %1 đã được xóa khỏi hệ thống.").arg(routeId));
    } else {
        showModernAlert(this, ModernDialogTone::Error, "Không thể xóa",
                        "Không thể xóa tuyến xe đã chọn.");
    }
}

void MainWindow::onEditBusDirect(const QString& busPlate) {
    if (currentAccount && currentAccount->getRole() == UserRole::STAFF) {
        showModernAlert(this, ModernDialogTone::Warning, "Phân quyền",
                        "Tài khoản Nhân viên chỉ có quyền Tra cứu / Xem thông tin, không thể sửa.");
        return;
    }
    Bus* b = busMgr.findBus(busPlate.toStdString());
    if (!b) return;

    bool ok = false;
    QString newDriver = showSingleTextPromptDialog(
        this,
        "Chỉnh sửa thông tin xe",
        QString("Biển số xe: %1").arg(busPlate),
        "Họ tên tài xế phụ trách",
        "Nhập họ tên tài xế...",
        QString::fromStdString(b->getDriverName()),
        false,
        &ok
    );
    if (!ok || newDriver.trimmed().isEmpty()) return;

    b->setDriverName(newDriver.trimmed().toStdString());
    saveData();
    refreshAdminData();
    showModernAlert(this, ModernDialogTone::Success, "Cập nhật thành công",
                    QString("Đã cập nhật tài xế cho xe %1.").arg(busPlate));
}

void MainWindow::onDeleteBusDirect(const QString& busPlate) {
    if (currentAccount && currentAccount->getRole() == UserRole::STAFF) {
        showModernAlert(this, ModernDialogTone::Warning, "Phân quyền",
                        "Tài khoản Nhân viên chỉ có quyền Tra cứu / Xem thông tin, không thể xóa.");
        return;
    }
    QString blockReason;
    if (!canDeleteBusSafe(tripMgr, busPlate.toStdString(), blockReason)) {
        showModernAlert(this, ModernDialogTone::Warning, "Không thể xóa xe", blockReason);
        return;
    }
    if (!showModernConfirm(this, ModernDialogTone::Danger, "Xác nhận xóa xe",
                           QString("Bạn có chắc chắn muốn xóa xe biển số %1 khỏi hệ thống?").arg(busPlate),
                           "Xóa xe", "Hủy bỏ")) {
        return;
    }

    if (busMgr.removeBus(busPlate.toStdString())) {
        saveData();
        refreshAdminData();
        showModernAlert(this, ModernDialogTone::Success, "Đã xóa xe",
                        QString("Xe biển số %1 đã được xóa khỏi hệ thống.").arg(busPlate));
    } else {
        showModernAlert(this, ModernDialogTone::Error, "Không thể xóa",
                        "Không thể xóa xe đã chọn.");
    }
}

void MainWindow::onFilterAdminTable(const QString& query) {
    QString q = query.trimmed().toLower();
    QTableWidget *currentTable = nullptr;
    if (currentAdminTab == 0) currentTable = tblAdminRoutes;
    else if (currentAdminTab == 1) currentTable = tblAdminBuses;
    else if (currentAdminTab == 2) currentTable = tblAdminDrivers;
    else if (currentAdminTab == 3) currentTable = tblAdminAccounts;
    else if (currentAdminTab == 4) currentTable = tblAdminPriority;

    if (!currentTable) return;
    int visibleCount = 0;
    for (int r = 0; r < currentTable->rowCount(); r++) {
        bool match = false;
        if (q.isEmpty()) {
            match = true;
        } else {
            for (int c = 0; c < currentTable->columnCount(); c++) {
                QTableWidgetItem *item = currentTable->item(r, c);
                QString txt = item ? item->text() : "";
                if (txt.isEmpty() && item) {
                    txt = item->data(Qt::UserRole).toString();
                }
                if (txt.isEmpty()) {
                    if (QWidget *cw = currentTable->cellWidget(r, c)) {
                        if (QLabel *lbl = cw->findChild<QLabel*>()) {
                            txt = lbl->text();
                        }
                    }
                }
                if (!txt.isEmpty() && txt.toLower().contains(q)) {
                    match = true;
                    break;
                }
            }
        }
        currentTable->setRowHidden(r, !match);
        if (match) visibleCount++;
    }

    QString itemTypeName = (currentAdminTab == 0) ? "tuyến"
                         : (currentAdminTab == 1) ? "xe bus"
                         : (currentAdminTab == 2) ? "tài xế"
                         : (currentAdminTab == 3) ? "tài khoản"
                         : "hồ sơ ưu tiên";
    if (visibleCount == currentTable->rowCount()) {
        lblAdminFooter->setText(QString("Tổng: %1 %2").arg(visibleCount).arg(itemTypeName));
    } else {
        lblAdminFooter->setText(QString("Hiển thị %1 / %2 %3").arg(visibleCount).arg(currentTable->rowCount()).arg(itemTypeName));
    }
}

void MainWindow::onAddRoute() {
    if (currentAccount && currentAccount->getRole() == UserRole::STAFF) {
        showModernAlert(this, ModernDialogTone::Warning, "Phân quyền",
                        "Tài khoản Nhân viên chỉ có quyền Tra cứu / Xem thông tin, không thể thêm tuyến mới.");
        return;
    }

    ModernDialogBase dlg(this, 460);
    dlg.addHeaderBadgeAndTitle(ModernDialogTone::Info, "Thêm tuyến xe mới",
                               "Nhập đầy đủ thông tin tuyến xe để đưa vào khai thác");

    QVBoxLayout *lay = dlg.bodyLayout();
    lay->addSpacing(18);

    auto makeFieldLabel = [&](const QString &text) {
        QLabel *lbl = new QLabel(text, dlg.cardWidget());
        lbl->setStyleSheet("font-size: 12.5px; font-weight: 600; color: #334155; background: transparent; border: none;");
        return lbl;
    };

    QLineEdit *txtId = new QLineEdit(dlg.cardWidget());
    txtId->setPlaceholderText("VD: R25");
    txtId->setStyleSheet(modernDialogInputStyle());

    QComboBox *cbType = new QComboBox(dlg.cardWidget());
    cbType->addItem("Nội đô DanaBus", 0);
    cbType->addItem("Liên tỉnh liền kề", 1);
    cbType->setStyleSheet(modernDialogComboStyle());

    QLineEdit *txtName = new QLineEdit(dlg.cardWidget());
    txtName->setPlaceholderText("VD: Bến xe Trung Tâm - Hội An");
    txtName->setStyleSheet(modernDialogInputStyle());

    QLineEdit *txtDep = new QLineEdit("BX Đà Nẵng", dlg.cardWidget());
    txtDep->setStyleSheet(modernDialogInputStyle());

    QLineEdit *txtDest = new QLineEdit(dlg.cardWidget());
    txtDest->setPlaceholderText("Nhập điểm đến...");
    txtDest->setStyleSheet(modernDialogInputStyle());

    ModernNumberInput *spDist = new ModernNumberInput("km", dlg.cardWidget());
    spDist->configureDouble(1.0, 500.0, 1, 20.0);

    ModernNumberInput *spPrice = new ModernNumberInput("VNĐ", dlg.cardWidget());
    spPrice->configureDouble(1000.0, 500000.0, 0, 6000.0);

    QLineEdit *txtDepTime = new QLineEdit("05:30", dlg.cardWidget());
    txtDepTime->setPlaceholderText("VD: 05:30");
    txtDepTime->setStyleSheet(modernDialogInputStyle());

    QLineEdit *txtArrTime = new QLineEdit("21:00", dlg.cardWidget());
    txtArrTime->setPlaceholderText("VD: 21:00");
    txtArrTime->setStyleSheet(modernDialogInputStyle());

    QLabel *lblErr = new QLabel(dlg.cardWidget());
    lblErr->setAlignment(Qt::AlignCenter);
    lblErr->setWordWrap(true);
    lblErr->setStyleSheet("color: #dc2626; background-color: #fef2f2; border: 1px solid #fecaca; border-radius: 8px; padding: 6px 10px; font-size: 12px; font-weight: 600;");
    lblErr->hide();

    QHBoxLayout *topRow = new QHBoxLayout();
    topRow->setSpacing(10);
    QVBoxLayout *idCol = new QVBoxLayout();
    idCol->setSpacing(4);
    idCol->addWidget(makeFieldLabel("Mã tuyến (*)"));
    idCol->addWidget(txtId);
    QVBoxLayout *typeCol = new QVBoxLayout();
    typeCol->setSpacing(4);
    typeCol->addWidget(makeFieldLabel("Loại tuyến (*)"));
    typeCol->addWidget(cbType);
    topRow->addLayout(idCol, 2);
    topRow->addLayout(typeCol, 3);
    lay->addLayout(topRow);
    lay->addSpacing(10);

    lay->addWidget(makeFieldLabel("Tên tuyến (*)"));
    lay->addSpacing(4);
    lay->addWidget(txtName);
    lay->addSpacing(10);

    QHBoxLayout *locRow = new QHBoxLayout();
    locRow->setSpacing(10);
    QVBoxLayout *depCol = new QVBoxLayout();
    depCol->setSpacing(4);
    depCol->addWidget(makeFieldLabel("Điểm đi"));
    depCol->addWidget(txtDep);
    QVBoxLayout *destCol = new QVBoxLayout();
    destCol->setSpacing(4);
    destCol->addWidget(makeFieldLabel("Điểm đến"));
    destCol->addWidget(txtDest);
    locRow->addLayout(depCol, 1);
    locRow->addLayout(destCol, 1);
    lay->addLayout(locRow);
    lay->addSpacing(10);

    QHBoxLayout *timeRow = new QHBoxLayout();
    timeRow->setSpacing(10);
    QVBoxLayout *depTimeCol = new QVBoxLayout();
    depTimeCol->setSpacing(4);
    depTimeCol->addWidget(makeFieldLabel("Giờ khởi hành (hh:mm)"));
    depTimeCol->addWidget(txtDepTime);
    QVBoxLayout *arrTimeCol = new QVBoxLayout();
    arrTimeCol->setSpacing(4);
    arrTimeCol->addWidget(makeFieldLabel("Giờ kết thúc (hh:mm)"));
    arrTimeCol->addWidget(txtArrTime);
    timeRow->addLayout(depTimeCol, 1);
    timeRow->addLayout(arrTimeCol, 1);
    lay->addLayout(timeRow);
    lay->addSpacing(10);

    QHBoxLayout *numRow = new QHBoxLayout();
    numRow->setSpacing(10);
    QVBoxLayout *distCol = new QVBoxLayout();
    distCol->setSpacing(4);
    distCol->addWidget(makeFieldLabel("Cự ly"));
    distCol->addWidget(spDist);
    QVBoxLayout *priceCol = new QVBoxLayout();
    priceCol->setSpacing(4);
    priceCol->addWidget(makeFieldLabel("Giá vé sàn"));
    priceCol->addWidget(spPrice);
    numRow->addLayout(distCol, 1);
    numRow->addLayout(priceCol, 1);
    lay->addLayout(numRow);

    lay->addSpacing(10);
    lay->addWidget(lblErr);
    lay->addSpacing(12);

    QHBoxLayout *btnRow = new QHBoxLayout();
    btnRow->setSpacing(10);
    QPushButton *btnCancel = new QPushButton("Hủy bỏ", dlg.cardWidget());
    btnCancel->setFixedHeight(42);
    btnCancel->setAutoDefault(false);
    btnCancel->setCursor(Qt::PointingHandCursor);
    btnCancel->setStyleSheet(modernDialogSecondaryBtnStyle());

    QPushButton *btnAdd = new QPushButton("Thêm tuyến xe", dlg.cardWidget());
    btnAdd->setFixedHeight(42);
    btnAdd->setCursor(Qt::PointingHandCursor);
    btnAdd->setStyleSheet(modernDialogPrimaryBtnStyle());
    btnAdd->setDefault(true);

    btnRow->addWidget(btnCancel, 1);
    btnRow->addWidget(btnAdd, 1);
    lay->addLayout(btnRow);

    double parsedDist = 20.0;
    double parsedPrice = 6000.0;

    QObject::connect(btnCancel, &QPushButton::clicked, &dlg, &QDialog::reject);
    QObject::connect(btnAdd, &QPushButton::clicked, [&]() {
        QString rId = txtId->text().trimmed();
        QString rName = txtName->text().trimmed();
        QString dep = txtDep->text().trimmed();
        QString dest = txtDest->text().trimmed();
        if (rId.isEmpty() || rName.isEmpty() || dep.isEmpty() || dest.isEmpty()) {
            lblErr->setText("Vui lòng nhập đầy đủ Mã tuyến, Tên tuyến, Điểm đi và Điểm đến.");
            lblErr->show();
            return;
        }
        if (routeMgr.findRoute(rId.toStdString()) != nullptr) {
            lblErr->setText("Mã tuyến này đã tồn tại. Vui lòng chọn mã khác.");
            lblErr->show();
            return;
        }
        if (!spDist->parseDouble(parsedDist)) {
            lblErr->setText("Cự ly hợp lệ phải từ 1.0 đến 500.0 km.");
            lblErr->show();
            return;
        }
        if (!spPrice->parseDouble(parsedPrice)) {
            lblErr->setText("Giá vé sàn hợp lệ phải từ 1.000 đến 500.000 VNĐ.");
            lblErr->show();
            return;
        }
        dlg.accept();
    });

    if (dlg.exec() != QDialog::Accepted) return;

    BusType bType = (cbType->currentData().toInt() == 0) ? BusType::CITY : BusType::INTERCITY;
    std::string depTime = txtDepTime->text().trimmed().toStdString();
    std::string arrTime = txtArrTime->text().trimmed().toStdString();
    if (depTime.empty()) depTime = (bType == BusType::CITY ? "05:30" : "06:00");
    if (arrTime.empty()) arrTime = (bType == BusType::CITY ? "21:00" : "18:00");

    routeMgr.addRoute(Route(
        txtId->text().trimmed().toStdString(),
        txtName->text().trimmed().toStdString(),
        txtDep->text().trimmed().toStdString(),
        txtDest->text().trimmed().toStdString(),
        parsedDist,
        parsedPrice,
        bType,
        depTime,
        arrTime
    ));
    saveData();
    refreshAdminData();
    showModernAlert(this, ModernDialogTone::Success, "Thành công",
                    QString("Đã thêm tuyến xe %1 vào hệ thống.").arg(txtId->text().trimmed()));
}

void MainWindow::onRemoveRoute() {
    if (currentAccount && currentAccount->getRole() == UserRole::STAFF) {
        showModernAlert(this, ModernDialogTone::Warning, "Phân quyền",
                        "Tài khoản Nhân viên chỉ có quyền Tra cứu / Xem thông tin, không thể xóa tuyến.");
        return;
    }
    bool ok = false;
    QString rId = showSingleTextPromptDialog(
        this,
        "Xóa tuyến xe",
        "Nhập mã tuyến muốn gỡ khỏi hệ thống",
        "Mã tuyến cần xóa (*)",
        "Ví dụ: R25...",
        "",
        true,
        &ok
    );
    rId = rId.trimmed();
    if (!ok || rId.isEmpty()) return;

    QString blockReason;
    if (!canDeleteRouteSafe(tripMgr, ticketMgr, busMgr, rId.toStdString(), blockReason)) {
        showModernAlert(this, ModernDialogTone::Warning, "Không thể xóa tuyến", blockReason);
        return;
    }

    if (routeMgr.removeRoute(rId.toStdString())) {
        saveData();
        refreshAdminData();
        showModernAlert(this, ModernDialogTone::Success, "Đã xóa tuyến",
                        QString("Đã xóa tuyến %1 thành công.").arg(rId));
    } else {
        showModernAlert(this, ModernDialogTone::Error, "Không tìm thấy",
                        "Không tìm thấy mã tuyến đã nhập trong hệ thống.");
    }
}

void MainWindow::onAddBus() {
    if (currentAccount && currentAccount->getRole() == UserRole::STAFF) {
        showModernAlert(this, ModernDialogTone::Warning, "Phân quyền",
                        "Tài khoản Nhân viên chỉ có quyền Tra cứu / Xem thông tin, không thể thêm xe mới.");
        return;
    }

    ModernDialogBase dlg(this, 450);
    dlg.addHeaderBadgeAndTitle(ModernDialogTone::Info, "Thêm xe bus mới",
                               "Khai báo thông tin phương tiện và tài xế phụ trách");

    QVBoxLayout *lay = dlg.bodyLayout();
    lay->addSpacing(18);

    auto makeFieldLabel = [&](const QString &text) {
        QLabel *lbl = new QLabel(text, dlg.cardWidget());
        lbl->setStyleSheet("font-size: 12.5px; font-weight: 600; color: #334155; background: transparent; border: none;");
        return lbl;
    };

    QLineEdit *txtPlate = new QLineEdit(dlg.cardWidget());
    txtPlate->setPlaceholderText("VD: 43B-099.99");
    txtPlate->setStyleSheet(modernDialogInputStyle());

    QLineEdit *txtDriver = new QLineEdit(dlg.cardWidget());
    txtDriver->setPlaceholderText("Nhập họ tên tài xế...");
    txtDriver->setStyleSheet(modernDialogInputStyle());

    QComboBox *cbType = new QComboBox(dlg.cardWidget());
    cbType->addItem("Xe bus nội đô DanaBus", 0);
    cbType->addItem("Xe bus liên tỉnh liền kề", 1);
    cbType->setStyleSheet(modernDialogComboStyle());

    QWidget *cityFields = new QWidget(dlg.cardWidget());
    QVBoxLayout *cityLay = new QVBoxLayout(cityFields);
    cityLay->setContentsMargins(0, 0, 0, 0);
    cityLay->setSpacing(10);

    ModernNumberInput *spCitySeats = new ModernNumberInput("ghế", cityFields);
    spCitySeats->configureInt(10, 50, 20);

    ModernNumberInput *spCityStands = new ModernNumberInput("chỗ", cityFields);
    spCityStands->configureInt(0, 50, 20);

    QLineEdit *txtRouteId = new QLineEdit("R05", cityFields);
    txtRouteId->setPlaceholderText("VD: R05");
    txtRouteId->setStyleSheet(modernDialogInputStyle());

    QHBoxLayout *cityCapRow = new QHBoxLayout();
    cityCapRow->setSpacing(10);
    QVBoxLayout *cSeatCol = new QVBoxLayout();
    cSeatCol->setSpacing(4);
    cSeatCol->addWidget(makeFieldLabel("Số ghế ngồi"));
    cSeatCol->addWidget(spCitySeats);
    QVBoxLayout *cStandCol = new QVBoxLayout();
    cStandCol->setSpacing(4);
    cStandCol->addWidget(makeFieldLabel("Số chỗ đứng"));
    cStandCol->addWidget(spCityStands);
    cityCapRow->addLayout(cSeatCol, 1);
    cityCapRow->addLayout(cStandCol, 1);
    cityLay->addLayout(cityCapRow);

    QVBoxLayout *cRouteCol = new QVBoxLayout();
    cRouteCol->setSpacing(4);
    cRouteCol->addWidget(makeFieldLabel("Mã tuyến phục vụ"));
    cRouteCol->addWidget(txtRouteId);
    cityLay->addLayout(cRouteCol);

    QWidget *interFields = new QWidget(dlg.cardWidget());
    QVBoxLayout *interLay = new QVBoxLayout(interFields);
    interLay->setContentsMargins(0, 0, 0, 0);
    interLay->setSpacing(4);
    ModernNumberInput *spInterSeats = new ModernNumberInput("ghế", interFields);
    spInterSeats->configureInt(16, 50, 32);
    interLay->addWidget(makeFieldLabel("Tổng số ghế"));
    interLay->addWidget(spInterSeats);
    interFields->hide();

    QLabel *lblErr = new QLabel(dlg.cardWidget());
    lblErr->setAlignment(Qt::AlignCenter);
    lblErr->setWordWrap(true);
    lblErr->setStyleSheet("color: #dc2626; background-color: #fef2f2; border: 1px solid #fecaca; border-radius: 8px; padding: 6px 10px; font-size: 12px; font-weight: 600;");
    lblErr->hide();

    lay->addWidget(makeFieldLabel("Biển số xe (*)"));
    lay->addSpacing(4);
    lay->addWidget(txtPlate);
    lay->addSpacing(10);

    lay->addWidget(makeFieldLabel("Họ tên tài xế (*)"));
    lay->addSpacing(4);
    lay->addWidget(txtDriver);
    lay->addSpacing(10);

    lay->addWidget(makeFieldLabel("Loại xe (*)"));
    lay->addSpacing(4);
    lay->addWidget(cbType);
    lay->addSpacing(10);

    lay->addWidget(cityFields);
    lay->addWidget(interFields);
    lay->addSpacing(10);
    lay->addWidget(lblErr);
    lay->addSpacing(12);

    QHBoxLayout *btnRow = new QHBoxLayout();
    btnRow->setSpacing(10);
    QPushButton *btnCancel = new QPushButton("Hủy bỏ", dlg.cardWidget());
    btnCancel->setFixedHeight(42);
    btnCancel->setAutoDefault(false);
    btnCancel->setCursor(Qt::PointingHandCursor);
    btnCancel->setStyleSheet(modernDialogSecondaryBtnStyle());

    QPushButton *btnAdd = new QPushButton("Thêm xe bus", dlg.cardWidget());
    btnAdd->setFixedHeight(42);
    btnAdd->setCursor(Qt::PointingHandCursor);
    btnAdd->setStyleSheet(modernDialogPrimaryBtnStyle());
    btnAdd->setDefault(true);

    btnRow->addWidget(btnCancel, 1);
    btnRow->addWidget(btnAdd, 1);
    lay->addLayout(btnRow);

    QObject::connect(cbType, QOverload<int>::of(&QComboBox::currentIndexChanged), [&](int idx) {
        bool isCity = (cbType->itemData(idx).toInt() == 0);
        cityFields->setVisible(isCity);
        interFields->setVisible(!isCity);
        dlg.adjustSize();
    });

    int parsedCitySeats = 20, parsedCityStands = 20, parsedInterSeats = 32;

    QObject::connect(btnCancel, &QPushButton::clicked, &dlg, &QDialog::reject);
    QObject::connect(btnAdd, &QPushButton::clicked, [&]() {
        QString plate = txtPlate->text().trimmed();
        QString driver = txtDriver->text().trimmed();
        if (plate.isEmpty() || driver.isEmpty()) {
            lblErr->setText("Vui lòng nhập đầy đủ Biển số xe và Họ tên tài xế.");
            lblErr->show();
            return;
        }
        if (busMgr.findBus(plate.toStdString()) != nullptr) {
            lblErr->setText("Biển số xe này đã tồn tại trong hệ thống.");
            lblErr->show();
            return;
        }
        if (cbType->currentData().toInt() == 0) {
            if (!spCitySeats->parseInt(parsedCitySeats) || !spCityStands->parseInt(parsedCityStands)) {
                lblErr->setText("Số ghế ngồi (10-50) và số chỗ đứng (0-50) phải là số nguyên hợp lệ.");
                lblErr->show();
                return;
            }
            if (txtRouteId->text().trimmed().isEmpty()) {
                lblErr->setText("Vui lòng nhập Mã tuyến phục vụ cho xe nội đô.");
                lblErr->show();
                return;
            }
        } else {
            if (!spInterSeats->parseInt(parsedInterSeats)) {
                lblErr->setText("Tổng số ghế xe liên tỉnh hợp lệ phải từ 16 đến 50 ghế.");
                lblErr->show();
                return;
            }
        }
        dlg.accept();
    });

    if (dlg.exec() != QDialog::Accepted) return;

    std::string plateStr = txtPlate->text().trimmed().toStdString();
    std::string driverStr = txtDriver->text().trimmed().toStdString();
    if (cbType->currentData().toInt() == 0) {
        busMgr.addBus(new CityBus(plateStr, driverStr, parsedCitySeats, parsedCityStands, txtRouteId->text().trimmed().toStdString()));
    } else {
        busMgr.addBus(new IntercityBus(plateStr, driverStr, parsedInterSeats, true, true));
    }

    saveData();
    refreshAdminData();
    showModernAlert(this, ModernDialogTone::Success, "Thành công",
                    QString("Đã thêm xe bus biển số %1 vào hệ thống.").arg(QString::fromStdString(plateStr)));
}

void MainWindow::onRemoveBus() {
    if (currentAccount && currentAccount->getRole() == UserRole::STAFF) {
        showModernAlert(this, ModernDialogTone::Warning, "Phân quyền",
                        "Tài khoản Nhân viên chỉ có quyền Tra cứu / Xem thông tin, không thể xóa xe.");
        return;
    }
    bool ok = false;
    QString plate = showSingleTextPromptDialog(
        this,
        "Xóa xe bus",
        "Nhập biển số xe muốn gỡ khỏi hệ thống",
        "Biển số xe cần xóa (*)",
        "Ví dụ: 43B-099.99...",
        "",
        true,
        &ok
    );
    plate = plate.trimmed();
    if (!ok || plate.isEmpty()) return;

    QString blockReason;
    if (!canDeleteBusSafe(tripMgr, plate.toStdString(), blockReason)) {
        showModernAlert(this, ModernDialogTone::Warning, "Không thể xóa xe", blockReason);
        return;
    }

    if (busMgr.removeBus(plate.toStdString())) {
        saveData();
        refreshAdminData();
        showModernAlert(this, ModernDialogTone::Success, "Đã xóa xe",
                        QString("Đã xóa xe biển số %1 thành công.").arg(plate));
    } else {
        showModernAlert(this, ModernDialogTone::Error, "Không tìm thấy",
                        "Không tìm thấy biển số xe đã nhập trong hệ thống.");
    }
}

void MainWindow::onAddAccount() {
    if (!currentAccount || (currentAccount->getRole() != UserRole::ADMIN && currentAccount->getRole() != UserRole::STAFF)) {
        showModernAlert(this, ModernDialogTone::Warning, "Phân quyền", "Chỉ Quản trị viên và Nhân viên mới có quyền thêm tài khoản mới.");
        return;
    }

    bool isAdmin = (currentAccount->getRole() == UserRole::ADMIN);

    ModernDialogBase dlg(this, 500);
    dlg.addHeaderBadgeAndTitle(ModernDialogTone::Info, "Thêm tài khoản mới",
                               isAdmin ? "Tạo tài khoản người dùng, nhân viên hoặc quản trị viên"
                                       : "Nhân viên tạo tài khoản mới cho Hành khách");

    QVBoxLayout *lay = dlg.bodyLayout();
    lay->addSpacing(14);

    QLineEdit *txtUser = new QLineEdit(dlg.cardWidget());
    txtUser->setFixedHeight(40);
    txtUser->setPlaceholderText("Tên đăng nhập (viết liền không dấu)");
    txtUser->addAction(createUserOutlineIcon(), QLineEdit::LeadingPosition);
    txtUser->setStyleSheet(modernDialogInputStyle());

    QLineEdit *txtName = new QLineEdit(dlg.cardWidget());
    txtName->setFixedHeight(40);
    txtName->setPlaceholderText("VD: Nguyễn Văn An");
    txtName->addAction(createUserOutlineIcon(), QLineEdit::LeadingPosition);
    txtName->setStyleSheet(modernDialogInputStyle());

    QRadioButton *rbMale = nullptr;
    QRadioButton *rbFemale = nullptr;
    QHBoxLayout *genderRow = createGenderRadioRow(dlg.cardWidget(), "Nam", rbMale, rbFemale);

    QHBoxLayout *dobPhoneRow = new QHBoxLayout();
    dobPhoneRow->setSpacing(10);
    QVBoxLayout *dobCol = new QVBoxLayout();
    dobCol->setSpacing(4);
    QLineEdit *txtDob = new QLineEdit(dlg.cardWidget());
    txtDob->setFixedHeight(40);
    txtDob->setStyleSheet(modernDialogInputStyle());
    attachDobAutoFormat(txtDob);
    dobCol->addWidget(createRequiredFieldLabel("Ngày sinh", dlg.cardWidget()));
    dobCol->addWidget(txtDob);

    QVBoxLayout *phoneCol = new QVBoxLayout();
    phoneCol->setSpacing(4);
    QLineEdit *txtPhone = new QLineEdit(dlg.cardWidget());
    txtPhone->setFixedHeight(40);
    txtPhone->setPlaceholderText("10 chữ số (VD: 0905123456)");
    txtPhone->setStyleSheet(modernDialogInputStyle());
    attachPhoneInputFilter(txtPhone);
    phoneCol->addWidget(createRequiredFieldLabel("Số điện thoại", dlg.cardWidget()));
    phoneCol->addWidget(txtPhone);

    dobPhoneRow->addLayout(dobCol, 1);
    dobPhoneRow->addLayout(phoneCol, 1);

    QHBoxLayout *passRow = new QHBoxLayout();
    passRow->setSpacing(10);
    QVBoxLayout *passCol = new QVBoxLayout();
    passCol->setSpacing(4);
    QLineEdit *txtPass = createPasswordInput(dlg.cardWidget(), "Mật khẩu", 40);
    passCol->addWidget(createRequiredFieldLabel("Mật khẩu", dlg.cardWidget()));
    passCol->addWidget(txtPass);

    QVBoxLayout *passConfCol = new QVBoxLayout();
    passConfCol->setSpacing(4);
    QLineEdit *txtPassConfirm = createPasswordInput(dlg.cardWidget(), "Xác nhận mật khẩu", 40);
    passConfCol->addWidget(createRequiredFieldLabel("Xác nhận mật khẩu", dlg.cardWidget()));
    passConfCol->addWidget(txtPassConfirm);

    passRow->addLayout(passCol, 1);
    passRow->addLayout(passConfCol, 1);

    QComboBox *cbRole = nullptr;
    QLineEdit *txtRole = nullptr;
    if (isAdmin) {
        cbRole = new QComboBox(dlg.cardWidget());
        cbRole->setFixedHeight(40);
        cbRole->addItem("Nhân viên điều hành (STAFF)", "STAFF");
        cbRole->addItem("Khách hàng (USER)", "USER");
        cbRole->addItem("Quản trị viên (ADMIN)", "ADMIN");
        cbRole->setStyleSheet(modernDialogComboStyle());
    } else {
        txtRole = new QLineEdit(dlg.cardWidget());
        txtRole->setFixedHeight(40);
        txtRole->setReadOnly(true);
        txtRole->setText("Vai trò: Khách hàng (USER) [Nhân viên tạo]");
        txtRole->setToolTip("Nhân viên chỉ có quyền tạo tài khoản cho Hành khách. Chỉ Quản trị viên mới được tạo tài khoản Staff.");
        txtRole->setStyleSheet(
            "QLineEdit {"
            "  background-color: #f8fafc; color: #334155; border: 1.5px solid #cbd5e1; border-radius: 8px; padding: 0 12px; font-weight: 600; font-size: 13.5px;"
            "}"
        );
    }

    QLabel *lblErr = new QLabel(dlg.cardWidget());
    lblErr->setAlignment(Qt::AlignCenter);
    lblErr->setWordWrap(true);
    lblErr->setStyleSheet("color: #dc2626; background-color: #fef2f2; border: 1px solid #fecaca; border-radius: 8px; padding: 6px 10px; font-size: 12px; font-weight: 600;");
    lblErr->hide();

    lay->addWidget(createRequiredFieldLabel("Tên đăng nhập", dlg.cardWidget()));
    lay->addSpacing(4);
    lay->addWidget(txtUser);
    lay->addSpacing(8);
    lay->addWidget(createRequiredFieldLabel("Họ và tên", dlg.cardWidget()));
    lay->addSpacing(4);
    lay->addWidget(txtName);
    lay->addSpacing(10);
    lay->addLayout(genderRow);
    lay->addSpacing(8);
    lay->addLayout(dobPhoneRow);
    lay->addSpacing(8);
    lay->addLayout(passRow);
    lay->addSpacing(8);
    if (isAdmin && cbRole) lay->addWidget(cbRole);
    else if (txtRole) lay->addWidget(txtRole);
    lay->addSpacing(8);
    lay->addWidget(lblErr);
    lay->addSpacing(10);

    QHBoxLayout *btnLayout = new QHBoxLayout();
    btnLayout->setSpacing(10);

    QPushButton *btnCancel = new QPushButton("Hủy bỏ", dlg.cardWidget());
    btnCancel->setFixedHeight(40);
    btnCancel->setAutoDefault(false);
    btnCancel->setCursor(Qt::PointingHandCursor);
    btnCancel->setStyleSheet(modernDialogSecondaryBtnStyle());

    QPushButton *btnSubmit = new QPushButton("Xác nhận tạo tài khoản", dlg.cardWidget());
    btnSubmit->setFixedHeight(40);
    btnSubmit->setCursor(Qt::PointingHandCursor);
    btnSubmit->setStyleSheet(modernDialogPrimaryBtnStyle());
    btnSubmit->setDefault(true);

    btnLayout->addWidget(btnCancel, 1);
    btnLayout->addWidget(btnSubmit, 1);
    lay->addLayout(btnLayout);

    QObject::connect(btnCancel, &QPushButton::clicked, &dlg, &QDialog::reject);

    QObject::connect(btnSubmit, &QPushButton::clicked, [&]() {
        std::string u = txtUser->text().trimmed().toStdString();
        std::string p = txtPass->text().toStdString();
        std::string pConf = txtPassConfirm->text().toStdString();
        std::string name = txtName->text().trimmed().toStdString();
        std::string gender = rbMale->isChecked() ? "Nam" : "Nữ";
        std::string dobRaw = txtDob->text().trimmed().toStdString();
        std::string dobErr;
        std::string phone = txtPhone->text().trimmed().toStdString();
        std::string phoneErr;

        if (u.empty() || name.empty() || dobRaw.empty() || phone.empty() || p.empty() || pConf.empty()) {
            lblErr->setText("Vui lòng điền đầy đủ tất cả các trường bắt buộc (*).");
            lblErr->show();
            return;
        }

        if (!Account::validateBirthDate(dobRaw, &dobErr)) {
            lblErr->setText(QString::fromStdString(dobErr));
            lblErr->show();
            txtDob->setFocus();
            return;
        }

        if (!Account::validatePhone(phone, &phoneErr)) {
            lblErr->setText(QString::fromStdString(phoneErr));
            lblErr->show();
            txtPhone->setFocus();
            return;
        }

        if (p != pConf) {
            lblErr->setText("Mật khẩu xác nhận không khớp với mật khẩu đã nhập.");
            lblErr->show();
            txtPassConfirm->setFocus();
            return;
        }

        if (accMgr.findAccount(u) != nullptr) {
            lblErr->setText(QString("Tên đăng nhập '%1' đã tồn tại trong hệ thống.").arg(QString::fromStdString(u)));
            lblErr->show();
            return;
        }

        if (accMgr.isPhoneUsed(phone)) {
            lblErr->setText("Số điện thoại này đã được đăng ký cho một tài khoản khác.");
            lblErr->show();
            txtPhone->setFocus();
            return;
        }

        UserRole role = UserRole::USER;
        if (isAdmin) {
            std::string roleStr = cbRole->currentData().toString().toStdString();
            role = Account::parseRole(roleStr);
        }

        if (accMgr.registerAccount(u, p, role, name, gender, dobRaw, phone)) {
            saveData();
            refreshAdminData();
            dlg.accept();
            QString roleDesc = (role == UserRole::STAFF) ? "Nhân viên điều hành (STAFF)" :
                               (role == UserRole::ADMIN) ? "Quản trị viên (ADMIN)" :
                                                           "Hành khách (USER)";
            showModernAlert(this, ModernDialogTone::Success, "Tạo tài khoản thành công",
                            QString("Đã thêm thành công tài khoản '%1' (%2) - Vai trò: %3.")
                            .arg(QString::fromStdString(u), QString::fromStdString(name), roleDesc));
        } else {
            lblErr->setText("Không thể tạo tài khoản. Vui lòng thử lại.");
            lblErr->show();
        }
    });

    dlg.exec();
}

void MainWindow::onEditAccountDirect(const QString& username) {
    if (currentAccount && currentAccount->getRole() != UserRole::ADMIN) {
        showModernAlert(this, ModernDialogTone::Warning, "Phân quyền", "Chỉ Quản trị viên mới có quyền chỉnh sửa tài khoản.");
        return;
    }

    Account* acc = accMgr.findAccount(username.toStdString());
    if (!acc) {
        showModernAlert(this, ModernDialogTone::Error, "Lỗi", "Không tìm thấy tài khoản cần chỉnh sửa.");
        return;
    }

    ModernDialogBase dlg(this, 480);
    dlg.addHeaderBadgeAndTitle(ModernDialogTone::Info, "Chỉnh sửa tài khoản",
                               QString("Cập nhật thông tin tài khoản: %1").arg(username));

    QVBoxLayout *lay = dlg.bodyLayout();
    lay->addSpacing(14);

    QLineEdit *txtUser = new QLineEdit(dlg.cardWidget());
    txtUser->setFixedHeight(40);
    txtUser->setText(username);
    txtUser->setReadOnly(true);
    txtUser->addAction(createUserOutlineIcon(), QLineEdit::LeadingPosition);
    txtUser->setStyleSheet(modernDialogInputStyle() + "QLineEdit { background-color: #f1f5f9; color: #64748b; }");

    QLineEdit *txtName = new QLineEdit(dlg.cardWidget());
    txtName->setFixedHeight(40);
    txtName->setText(QString::fromStdString(acc->getFullName()));
    txtName->setPlaceholderText("Họ và tên đầy đủ");
    txtName->addAction(createUserOutlineIcon(), QLineEdit::LeadingPosition);
    txtName->setStyleSheet(modernDialogInputStyle());

    QRadioButton *rbMale = nullptr;
    QRadioButton *rbFemale = nullptr;
    QHBoxLayout *genderRow = createGenderRadioRow(dlg.cardWidget(), QString::fromStdString(acc->getGender()), rbMale, rbFemale);

    QHBoxLayout *dobPhoneRow = new QHBoxLayout();
    dobPhoneRow->setSpacing(10);
    QVBoxLayout *dobCol = new QVBoxLayout();
    dobCol->setSpacing(4);
    QLineEdit *txtDob = new QLineEdit(dlg.cardWidget());
    txtDob->setFixedHeight(40);
    txtDob->setText(QString::fromStdString(acc->getBirthDate()));
    txtDob->setStyleSheet(modernDialogInputStyle());
    attachDobAutoFormat(txtDob);
    dobCol->addWidget(createRequiredFieldLabel("Ngày sinh", dlg.cardWidget()));
    dobCol->addWidget(txtDob);

    QVBoxLayout *phoneCol = new QVBoxLayout();
    phoneCol->setSpacing(4);
    QLineEdit *txtPhone = new QLineEdit(dlg.cardWidget());
    txtPhone->setFixedHeight(40);
    txtPhone->setText(QString::fromStdString(acc->getPhone()));
    txtPhone->setPlaceholderText("10 chữ số");
    txtPhone->setStyleSheet(modernDialogInputStyle());
    attachPhoneInputFilter(txtPhone);
    phoneCol->addWidget(createRequiredFieldLabel("Số điện thoại", dlg.cardWidget()));
    phoneCol->addWidget(txtPhone);
    dobPhoneRow->addLayout(dobCol, 1);
    dobPhoneRow->addLayout(phoneCol, 1);

    QLineEdit *txtPass = createPasswordInput(dlg.cardWidget(), "Mật khẩu mới (để trống nếu giữ nguyên)", 40);

    QComboBox *cbRole = new QComboBox(dlg.cardWidget());
    cbRole->addItem("Khách hàng (USER)", "USER");
    cbRole->addItem("Nhân viên điều hành (STAFF)", "STAFF");
    cbRole->addItem("Quản trị viên (ADMIN)", "ADMIN");
    cbRole->setStyleSheet(modernDialogComboStyle());

    if (acc->getRole() == UserRole::ADMIN) cbRole->setCurrentIndex(2);
    else if (acc->getRole() == UserRole::STAFF) cbRole->setCurrentIndex(1);
    else cbRole->setCurrentIndex(0);

    bool isSelf = (currentAccount && currentAccount->getUsername() == username.toStdString());
    if (isSelf) {
        cbRole->setEnabled(false);
        cbRole->setToolTip("Không thể tự thay đổi quyền hạn của tài khoản quản trị đang đăng nhập");
    }

    QLabel *lblErr = new QLabel(dlg.cardWidget());
    lblErr->setAlignment(Qt::AlignCenter);
    lblErr->setWordWrap(true);
    lblErr->setStyleSheet("color: #dc2626; background-color: #fef2f2; border: 1px solid #fecaca; border-radius: 8px; padding: 6px 10px; font-size: 12px; font-weight: 600;");
    lblErr->hide();

    lay->addWidget(txtUser);
    lay->addSpacing(8);
    lay->addWidget(createRequiredFieldLabel("Họ và tên", dlg.cardWidget()));
    lay->addSpacing(4);
    lay->addWidget(txtName);
    lay->addSpacing(10);
    lay->addLayout(genderRow);
    lay->addSpacing(8);
    lay->addLayout(dobPhoneRow);
    lay->addSpacing(8);
    lay->addWidget(txtPass);
    lay->addSpacing(8);
    lay->addWidget(cbRole);
    lay->addSpacing(8);
    lay->addWidget(lblErr);
    lay->addSpacing(10);

    QHBoxLayout *btnLayout = new QHBoxLayout();
    btnLayout->setSpacing(10);

    QPushButton *btnCancel = new QPushButton("Hủy bỏ", dlg.cardWidget());
    btnCancel->setFixedHeight(40);
    btnCancel->setAutoDefault(false);
    btnCancel->setCursor(Qt::PointingHandCursor);
    btnCancel->setStyleSheet(modernDialogSecondaryBtnStyle());

    QPushButton *btnSubmit = new QPushButton("Lưu thay đổi", dlg.cardWidget());
    btnSubmit->setFixedHeight(40);
    btnSubmit->setCursor(Qt::PointingHandCursor);
    btnSubmit->setStyleSheet(modernDialogPrimaryBtnStyle());
    btnSubmit->setDefault(true);

    btnLayout->addWidget(btnCancel, 1);
    btnLayout->addWidget(btnSubmit, 1);
    lay->addLayout(btnLayout);

    QObject::connect(btnCancel, &QPushButton::clicked, &dlg, &QDialog::reject);

    QObject::connect(btnSubmit, &QPushButton::clicked, [&]() {
        std::string newName = txtName->text().trimmed().toStdString();
        std::string newGender = rbMale->isChecked() ? "Nam" : "Nữ";
        std::string newDobRaw = txtDob->text().trimmed().toStdString();
        std::string dobErr;
        std::string newPhone = txtPhone->text().trimmed().toStdString();
        std::string phoneErr;
        std::string newPass = txtPass->text().toStdString();
        std::string roleStr = cbRole->currentData().toString().toStdString();

        if (newName.empty()) {
            lblErr->setText("Họ và tên không được để trống.");
            lblErr->show();
            return;
        }
        if (!newDobRaw.empty() && !Account::validateBirthDate(newDobRaw, &dobErr)) {
            lblErr->setText(QString::fromStdString(dobErr));
            lblErr->show();
            txtDob->setFocus();
            return;
        }
        if (!newPhone.empty() && !Account::validatePhone(newPhone, &phoneErr)) {
            lblErr->setText(QString::fromStdString(phoneErr));
            lblErr->show();
            txtPhone->setFocus();
            return;
        }
        if (!newPhone.empty() && accMgr.isPhoneUsed(newPhone, username.toStdString())) {
            lblErr->setText("Số điện thoại này đã được đăng ký cho một tài khoản khác.");
            lblErr->show();
            txtPhone->setFocus();
            return;
        }

        acc->setFullName(newName);
        acc->setGender(newGender);
        if (!newDobRaw.empty()) acc->setBirthDate(newDobRaw);
        if (!newPhone.empty()) acc->setPhone(newPhone);
        if (!newPass.empty()) {
            acc->setPassword(newPass);
        }
        if (!isSelf) {
            acc->setRole(Account::parseRole(roleStr));
        }

        saveData();
        refreshAdminData();
        dlg.accept();
        showModernAlert(this, ModernDialogTone::Success, "Cập nhật thành công",
                        QString("Đã cập nhật thông tin cho tài khoản '%1'.").arg(username));
    });

    dlg.exec();
}

void MainWindow::onDeleteAccountDirect(const QString& username) {
    if (currentAccount && currentAccount->getRole() != UserRole::ADMIN) {
        showModernAlert(this, ModernDialogTone::Warning, "Phân quyền", "Chỉ Quản trị viên mới có quyền xóa tài khoản.");
        return;
    }

    if (currentAccount && currentAccount->getUsername() == username.toStdString()) {
        showModernAlert(this, ModernDialogTone::Warning, "Không thể xóa",
                        "Bạn không thể xóa tài khoản Quản trị viên đang đăng nhập hiện tại.");
        return;
    }

    Account* acc = accMgr.findAccount(username.toStdString());
    if (!acc) {
        showModernAlert(this, ModernDialogTone::Error, "Lỗi", "Không tìm thấy tài khoản cần xóa.");
        return;
    }

    if (acc->getRole() == UserRole::ADMIN) {
        int adminCount = 0;
        const LinkedList<Account>& accList = accMgr.getAccountList();
        for (int i = 0; i < accList.size(); i++) {
            if (accList[i].getRole() == UserRole::ADMIN) adminCount++;
        }
        if (adminCount <= 1) {
            showModernAlert(this, ModernDialogTone::Warning, "Không thể xóa",
                            "Không thể xóa tài khoản Quản trị viên duy nhất còn lại trong hệ thống.");
            return;
        }
    }

    bool confirmed = showModernConfirm(
        this, ModernDialogTone::Danger, "Xác nhận xóa tài khoản",
        QString("Bạn có chắc chắn muốn xóa vĩnh viễn tài khoản <b>[%1]</b> (%2) khỏi hệ thống không?<br/><br/>"
                "<span style='color: #dc2626;'>Lưu ý: Thao tác này không thể hoàn tác!</span>")
        .arg(username, QString::fromStdString(acc->getFullName())),
        "Xác nhận xóa", "Hủy bỏ"
    );

    if (confirmed) {
        if (accMgr.removeAccount(username.toStdString())) {
            saveData();
            refreshAdminData();
            showModernAlert(this, ModernDialogTone::Success, "Xóa thành công",
                            QString("Đã xóa vĩnh viễn tài khoản '%1' khỏi hệ thống.").arg(username));
        } else {
            showModernAlert(this, ModernDialogTone::Error, "Lỗi", "Không thể xóa tài khoản. Vui lòng thử lại.");
        }
    }
}

void MainWindow::onRemoveAccount() {
    if (!tblAdminAccounts) return;
    int row = tblAdminAccounts->currentRow();
    if (row < 0 || row >= tblAdminAccounts->rowCount()) {
        showModernAlert(this, ModernDialogTone::Warning, "Chưa chọn tài khoản",
                        "Vui lòng bấm chọn một dòng tài khoản trong bảng trước khi xóa.");
        return;
    }

    QTableWidgetItem *item = tblAdminAccounts->item(row, 1);
    if (!item) return;
    onDeleteAccountDirect(item->text());
}

QWidget* MainWindow::createAdminStatsTab() {
    QWidget *tab = new QWidget();
    QVBoxLayout *rootLay = new QVBoxLayout(tab);
    rootLay->setContentsMargins(0, 0, 0, 0);
    rootLay->setSpacing(0);

    QScrollArea *scroll = new QScrollArea(tab);
    scroll->setWidgetResizable(true);
    scroll->setFrameShape(QFrame::NoFrame);
    scroll->setStyleSheet("QScrollArea { background: transparent; border: none; }");

    QWidget *content = new QWidget(scroll);
    content->setStyleSheet("background: transparent;");
    QVBoxLayout *contentRootLay = new QVBoxLayout(content);
    contentRootLay->setContentsMargins(0, 0, 0, 0);
    contentRootLay->setSpacing(0);

    QVBoxLayout *layout = new QVBoxLayout();
    layout->setContentsMargins(28, 16, 28, 22);
    layout->setSpacing(20);

    // 3 KPI Cards matching HTML .grid.g3
    QHBoxLayout *kpiRow = new QHBoxLayout();
    kpiRow->setSpacing(20);

    QFrame *kpiRevCard = new QFrame(content);
    kpiRevCard->setObjectName("kpiRevCard");
    kpiRevCard->setStyleSheet("QFrame#kpiRevCard { background-color: #ffffff; border: 1px solid #bcd3e8; border-radius: 16px; }");
    applyCardElevation(kpiRevCard, 22, 5, 16);
    QVBoxLayout *kpiRevLay = new QVBoxLayout(kpiRevCard);
    kpiRevLay->setContentsMargins(20, 18, 20, 18);
    kpiRevLay->setSpacing(6);
    QLabel *capRev = new QLabel("Tổng doanh thu", kpiRevCard);
    capRev->setStyleSheet("font-size: 13px; color: #46607c; background: transparent; border: none;");
    lblTotalRevenue = new QLabel("0 ₫", kpiRevCard);
    lblTotalRevenue->setStyleSheet("font-size: 28px; font-weight: 700; color: #1d6fe0; background: transparent; border: none;");
    QLabel *lblRevNote = new QLabel("Doanh thu ghi nhận từ toàn bộ vé đã thanh toán", kpiRevCard);
    lblRevNote->setWordWrap(true);
    lblRevNote->setStyleSheet("font-size: 12px; color: #46607c; background: transparent; border: none;");
    kpiRevLay->addWidget(capRev);
    kpiRevLay->addWidget(lblTotalRevenue);
    kpiRevLay->addWidget(lblRevNote);
    kpiRevLay->addStretch(1);
    kpiRow->addWidget(kpiRevCard, 1);

    QFrame *kpiCustCard = new QFrame(content);
    kpiCustCard->setObjectName("kpiCustCard");
    kpiCustCard->setStyleSheet("QFrame#kpiCustCard { background-color: #ffffff; border: 1px solid #bcd3e8; border-radius: 16px; }");
    applyCardElevation(kpiCustCard, 22, 5, 16);
    QVBoxLayout *kpiCustLay = new QVBoxLayout(kpiCustCard);
    kpiCustLay->setContentsMargins(20, 18, 20, 18);
    kpiCustLay->setSpacing(6);
    QLabel *capCust = new QLabel("Khách hàng tiêu biểu", kpiCustCard);
    capCust->setStyleSheet("font-size: 13px; color: #46607c; background: transparent; border: none;");
    lblTopCustomer = new QLabel("Chưa có dữ liệu", kpiCustCard);
    lblTopCustomer->setTextFormat(Qt::RichText);
    lblTopCustomer->setWordWrap(true);
    lblTopCustomer->setStyleSheet("font-size: 13.5px; color: #0c2340; background: transparent; border: none;");
    kpiCustLay->addWidget(capCust);
    kpiCustLay->addWidget(lblTopCustomer);
    kpiCustLay->addStretch(1);
    kpiRow->addWidget(kpiCustCard, 1);

    QFrame *kpiTripCard = new QFrame(content);
    kpiTripCard->setObjectName("kpiTripCard");
    kpiTripCard->setStyleSheet("QFrame#kpiTripCard { background-color: #ffffff; border: 1px solid #bcd3e8; border-radius: 16px; }");
    applyCardElevation(kpiTripCard, 22, 5, 16);
    QVBoxLayout *kpiTripLay = new QVBoxLayout(kpiTripCard);
    kpiTripLay->setContentsMargins(20, 18, 20, 18);
    kpiTripLay->setSpacing(6);
    QLabel *capTrip = new QLabel("Chuyến xe nổi bật", kpiTripCard);
    capTrip->setStyleSheet("font-size: 13px; color: #46607c; background: transparent; border: none;");
    lblTripStats = new QLabel("--", kpiTripCard);
    lblTripStats->setTextFormat(Qt::RichText);
    lblTripStats->setWordWrap(true);
    lblTripStats->setStyleSheet("font-size: 13.5px; color: #0c2340; background: transparent; border: none;");
    kpiTripLay->addWidget(capTrip);
    kpiTripLay->addWidget(lblTripStats);
    kpiTripLay->addStretch(1);
    kpiRow->addWidget(kpiTripCard, 1);

    layout->addLayout(kpiRow);

    // 2 Visual Chart Cards side-by-side: Donut Revenue Share + Interactive Bar Chart
    QHBoxLayout *chartsRow = new QHBoxLayout();
    chartsRow->setSpacing(20);

    QFrame *donutCard = new QFrame(content);
    donutCard->setObjectName("chartDonutCard");
    donutCard->setStyleSheet("QFrame#chartDonutCard { background-color: #ffffff; border: 1px solid #bcd3e8; border-radius: 16px; }");
    applyCardElevation(donutCard, 22, 5, 16);
    QVBoxLayout *donutLay = new QVBoxLayout(donutCard);
    donutLay->setContentsMargins(20, 18, 20, 18);
    donutLay->setSpacing(8);
    QLabel *lblDonutTitle = new QLabel("Cơ cấu doanh thu theo loại vé", donutCard);
    lblDonutTitle->setStyleSheet("font-size: 15px; font-weight: 700; color: #0c2340; background: transparent; border: none;");
    donutLay->addWidget(lblDonutTitle);
    chartRevShare = new AnalyticsDonutChartWidget(donutCard);
    donutLay->addWidget(chartRevShare, 1);
    chartsRow->addWidget(donutCard, 1);

    QFrame *barCard = new QFrame(content);
    barCard->setObjectName("chartBarCard");
    barCard->setStyleSheet("QFrame#chartBarCard { background-color: #ffffff; border: 1px solid #bcd3e8; border-radius: 16px; }");
    applyCardElevation(barCard, 22, 5, 16);
    QVBoxLayout *barLay = new QVBoxLayout(barCard);
    barLay->setContentsMargins(20, 18, 20, 18);
    barLay->setSpacing(8);

    QHBoxLayout *barHdrLay = new QHBoxLayout();
    barHdrLay->setSpacing(8);
    QLabel *lblBarTitle = new QLabel("Top tuyến xe doanh thu cao", barCard);
    lblBarTitle->setStyleSheet("font-size: 15px; font-weight: 700; color: #0c2340; background: transparent; border: none;");
    barHdrLay->addWidget(lblBarTitle);
    barHdrLay->addStretch(1);

    QPushButton *btnBarModeRev = new QPushButton("Doanh thu", barCard);
    QPushButton *btnBarModeOcc = new QPushButton("Lấp đầy", barCard);
    btnBarModeRev->setCursor(Qt::PointingHandCursor);
    btnBarModeOcc->setCursor(Qt::PointingHandCursor);
    const QString miniOn = "QPushButton { background-color: #1d6fe0; color: #ffffff; border: none; border-radius: 13px; min-height: 26px; padding: 0 12px; font-size: 12px; font-weight: 600; }";
    const QString miniOff = "QPushButton { background-color: #e6f1fd; color: #46607c; border: none; border-radius: 13px; min-height: 26px; padding: 0 12px; font-size: 12px; font-weight: 500; } QPushButton:hover { color: #0c2340; }";
    btnBarModeRev->setStyleSheet(miniOn);
    btnBarModeOcc->setStyleSheet(miniOff);
    barHdrLay->addWidget(btnBarModeRev);
    barHdrLay->addWidget(btnBarModeOcc);
    barLay->addLayout(barHdrLay);

    chartTopRoutes = new AnalyticsBarChartWidget(barCard);
    chartTopRoutes->setProperty("barMode", 0);
    barLay->addWidget(chartTopRoutes, 1);

    connect(btnBarModeRev, &QPushButton::clicked, [this, lblBarTitle, btnBarModeRev, btnBarModeOcc, miniOn, miniOff]() {
        chartTopRoutes->setProperty("barMode", 0);
        lblBarTitle->setText("Top tuyến xe doanh thu cao");
        btnBarModeRev->setStyleSheet(miniOn);
        btnBarModeOcc->setStyleSheet(miniOff);
        refreshAnalyticsData();
    });
    connect(btnBarModeOcc, &QPushButton::clicked, [this, lblBarTitle, btnBarModeRev, btnBarModeOcc, miniOn, miniOff]() {
        chartTopRoutes->setProperty("barMode", 1);
        lblBarTitle->setText("Tỷ lệ lấp đầy chuyến xe");
        btnBarModeRev->setStyleSheet(miniOff);
        btnBarModeOcc->setStyleSheet(miniOn);
        refreshAnalyticsData();
    });

    chartsRow->addWidget(barCard, 1);
    layout->addLayout(chartsRow);

    // Floating segmented pill bar (.seg) switching the 4 analytics tables
    QHBoxLayout *segRow = new QHBoxLayout();
    QFrame *segContainer = new QFrame(content);
    segContainer->setObjectName("statsSegBar");
    segContainer->setStyleSheet("QFrame#statsSegBar { background-color: #ffffff; border: 1px solid #bcd3e8; border-radius: 20px; }");
    applyCardElevation(segContainer, 16, 3, 12);
    QHBoxLayout *segLay = new QHBoxLayout(segContainer);
    segLay->setContentsMargins(4, 4, 4, 4);
    segLay->setSpacing(4);

    statsSegButtons.clear();
    const QStringList segNames = {"Top 10 khách hàng", "Top 10 tuyến xe", "Top 10 xe bus", "Tỷ lệ lấp đầy"};
    const QString segOn = "QPushButton { background-color: #1d6fe0; color: #ffffff; font-weight: 600; font-size: 13px; min-height: 32px; padding: 0 16px; border-radius: 16px; border: none; }";
    const QString segOff = "QPushButton { background-color: transparent; color: #46607c; font-weight: 500; font-size: 13px; min-height: 32px; padding: 0 16px; border-radius: 16px; border: none; } QPushButton:hover { background-color: #e6f1fd; color: #0c2340; }";

    statsStack = new QStackedWidget(content);
    for (int i = 0; i < segNames.size(); i++) {
        QPushButton *sb = new QPushButton(segNames[i], segContainer);
        sb->setCursor(Qt::PointingHandCursor);
        sb->setStyleSheet(i == 0 ? segOn : segOff);
        connect(sb, &QPushButton::clicked, [this, i, segOn, segOff]() {
            if (statsStack) {
                statsStack->setCurrentIndex(i);
                applyFadeInAnimation(statsStack->widget(i), 220, 0.2);
            }
            for (int j = 0; j < statsSegButtons.size(); j++) {
                statsSegButtons[j]->setStyleSheet(j == i ? segOn : segOff);
            }
        });
        statsSegButtons.append(sb);
        segLay->addWidget(sb);
    }
    segRow->addWidget(segContainer);
    segRow->addStretch(1);
    layout->addLayout(segRow);

    auto makeSubPageWidget = [this](QTableWidget *table, const QString &infoText, const QString &expandTitle) -> QWidget* {
        installTableZoom(table);
        applyCardElevation(table, 20, 4, 14);
        table->setMinimumHeight(390);
        QWidget *w = new QWidget();
        w->setStyleSheet("background: transparent;");
        QVBoxLayout *l = new QVBoxLayout(w);
        l->setContentsMargins(0, 0, 0, 0);
        l->setSpacing(10);
        l->addWidget(table, 1);

        QHBoxLayout *footer = new QHBoxLayout();
        footer->setContentsMargins(2, 2, 2, 2);
        QLabel *lblInfo = new QLabel(infoText);
        lblInfo->setStyleSheet("color: #46607c; font-size: 12.5px; font-weight: 500;");
        footer->addWidget(lblInfo);
        footer->addStretch();

        QPushButton *btnExpand = createExpandTableButton(w);
        QObject::connect(btnExpand, &QPushButton::clicked, [this, table, expandTitle]() {
            showExpandedTableDialog(this, table, expandTitle);
        });
        footer->addWidget(btnExpand);

        l->addLayout(footer);
        return w;
    };

    tblTopCustomers = new QTableWidget();
    applyCleanTableStyle(tblTopCustomers, 48);
    tblTopCustomers->setColumnCount(6);
    tblTopCustomers->setHorizontalHeaderLabels({"Hạng", "Khách hàng", "Số điện thoại", "Mức chi tiêu", "Số vé", "Tổng chi tiêu"});
    tblTopCustomers->setItemDelegateForColumn(0, new RankMedalDelegate(tblTopCustomers));
    tblTopCustomers->setItemDelegateForColumn(3, new MetricBarDelegate(tblTopCustomers));
    tblTopCustomers->horizontalHeader()->setSectionResizeMode(QHeaderView::Interactive);
    tblTopCustomers->setColumnWidth(0, 72);
    tblTopCustomers->horizontalHeader()->setSectionResizeMode(1, QHeaderView::Stretch);
    tblTopCustomers->setColumnWidth(2, 125);
    tblTopCustomers->setColumnWidth(3, 190);
    tblTopCustomers->setColumnWidth(4, 90);
    tblTopCustomers->setColumnWidth(5, 140);
    statsStack->addWidget(makeSubPageWidget(tblTopCustomers, "Top 10 khách hàng chi tiêu nhiều nhất", "Top 10 khách hàng"));

    tblTopRoutes = new QTableWidget();
    applyCleanTableStyle(tblTopRoutes, 48);
    tblTopRoutes->setColumnCount(7);
    tblTopRoutes->setHorizontalHeaderLabels({"Hạng", "Mã tuyến", "Tên tuyến", "Loại tuyến", "Tỷ trọng doanh thu", "Số vé", "Tổng doanh thu"});
    tblTopRoutes->setItemDelegateForColumn(0, new RankMedalDelegate(tblTopRoutes));
    tblTopRoutes->setItemDelegateForColumn(4, new MetricBarDelegate(tblTopRoutes));
    tblTopRoutes->horizontalHeader()->setSectionResizeMode(QHeaderView::Interactive);
    tblTopRoutes->setColumnWidth(0, 72);
    tblTopRoutes->setColumnWidth(1, 96);
    tblTopRoutes->horizontalHeader()->setSectionResizeMode(2, QHeaderView::Stretch);
    tblTopRoutes->setColumnWidth(3, 172);
    tblTopRoutes->setColumnWidth(4, 175);
    tblTopRoutes->setColumnWidth(5, 85);
    tblTopRoutes->setColumnWidth(6, 138);
    statsStack->addWidget(makeSubPageWidget(tblTopRoutes, "Top 10 tuyến xe có doanh thu cao nhất", "Top 10 tuyến xe"));

    tblTopBuses = new QTableWidget();
    applyCleanTableStyle(tblTopBuses, 48);
    tblTopBuses->setColumnCount(7);
    tblTopBuses->setHorizontalHeaderLabels({"Hạng", "Biển số xe", "Tài xế phụ trách", "Loại xe", "Tỷ trọng doanh thu", "Số vé", "Tổng doanh thu"});
    tblTopBuses->setItemDelegateForColumn(0, new RankMedalDelegate(tblTopBuses));
    tblTopBuses->setItemDelegateForColumn(4, new MetricBarDelegate(tblTopBuses));
    tblTopBuses->horizontalHeader()->setSectionResizeMode(QHeaderView::Interactive);
    tblTopBuses->setColumnWidth(0, 72);
    tblTopBuses->setColumnWidth(1, 120);
    tblTopBuses->horizontalHeader()->setSectionResizeMode(2, QHeaderView::Stretch);
    tblTopBuses->setColumnWidth(3, 172);
    tblTopBuses->setColumnWidth(4, 175);
    tblTopBuses->setColumnWidth(5, 85);
    tblTopBuses->setColumnWidth(6, 138);
    statsStack->addWidget(makeSubPageWidget(tblTopBuses, "Top 10 xe bus có doanh thu phục vụ cao nhất", "Top 10 xe bus"));

    tblOccupancy = new QTableWidget();
    applyCleanTableStyle(tblOccupancy, 46);
    tblOccupancy->setColumnCount(7);
    tblOccupancy->setHorizontalHeaderLabels({"Mã chuyến", "Mã tuyến", "Ngày khởi hành", "Giờ chạy", "Tổng ghế", "Đã đặt", "Tỷ lệ lấp đầy"});
    tblOccupancy->setItemDelegateForColumn(6, new MetricBarDelegate(tblOccupancy));
    tblOccupancy->horizontalHeader()->setSectionResizeMode(QHeaderView::Interactive);
    tblOccupancy->setColumnWidth(0, 125);
    tblOccupancy->setColumnWidth(1, 100);
    tblOccupancy->setColumnWidth(2, 120);
    tblOccupancy->setColumnWidth(3, 95);
    tblOccupancy->setColumnWidth(4, 95);
    tblOccupancy->setColumnWidth(5, 95);
    tblOccupancy->horizontalHeader()->setSectionResizeMode(6, QHeaderView::Stretch);
    statsStack->addWidget(makeSubPageWidget(tblOccupancy, "Tỷ lệ lấp đầy các chuyến xe liên tỉnh", "Tỷ lệ lấp đầy chuyến xe"));

    layout->addWidget(statsStack);

    contentRootLay->addLayout(layout, 1);
    contentRootLay->addWidget(new CitySceneFooterWidget(content));

    scroll->setWidget(content);
    rootLay->addWidget(scroll);

    if (btnRefreshAnalytics) {
        connect(btnRefreshAnalytics, &QPushButton::clicked, this, &MainWindow::onRefreshStats);
    }

    refreshAnalyticsData();
    return tab;
}

void MainWindow::onRefreshStats() {
    refreshAnalyticsData();
}

void MainWindow::refreshAnalyticsData() {
    auto makeRankItem = [](int idx) -> QTableWidgetItem* {
        QTableWidgetItem *it = new QTableWidgetItem("");
        it->setData(Qt::UserRole, idx + 1);
        it->setTextAlignment(Qt::AlignCenter);
        return it;
    };

    if (lblStatsDate) {
        lblStatsDate->setText(QString("Số liệu tính đến hôm nay, %1.").arg(QDate::currentDate().toString("dd/MM/yyyy")));
    }

    long long rev = (long long)ticketMgr.calculateTotalRevenue();
    lblTotalRevenue->setText(formatCurrencyVN(rev));

    // Aggregate ticket type breakdown for the Donut Chart
    int singleCount = 0, monthlyCount = 0, interCount = 0;
    double singleRev = 0.0, monthlyRev = 0.0, interRev = 0.0;
    const LinkedList<Ticket*>& allTickets = ticketMgr.getTicketList();
    for (int i = 0; i < allTickets.size(); i++) {
        if (allTickets[i]->getStatus() != TicketStatus::PAID) continue;
        double price = allTickets[i]->calculateFinalPrice();
        if (CityBusTicket* ct = dynamic_cast<CityBusTicket*>(allTickets[i])) {
            if (ct->getTicketType() == CityTicketType::SINGLE_PASS) {
                singleCount++;
                singleRev += price;
            } else {
                monthlyCount++;
                monthlyRev += price;
            }
        } else {
            interCount++;
            interRev += price;
        }
    }
    if (chartRevShare) {
        QVector<AnalyticsSliceItem> slices = {
            {"Vé liên tỉnh", interCount, interRev, QColor("#1d6fe0")},
            {"Vé tháng nội đô", monthlyCount, monthlyRev, QColor("#f5b83d")},
            {"Vé lượt nội đô", singleCount, singleRev, QColor("#3b8bf0")}
        };
        chartRevShare->setData(slices, singleCount + monthlyCount + interCount, singleRev + monthlyRev + interRev);
    }

    std::vector<CustomerStat> custs = ticketMgr.getTopCustomerStats();
    if (!custs.empty()) {
        lblTopCustomer->setText(QString("<div style='font-size:20px; font-weight:700; color:#0c2340; margin-bottom:4px;'>%1</div>"
                                        "<div style='color:#46607c; margin-bottom:2px;'>%2</div>"
                                        "<div><b>%3 vé</b> · <b>%4</b></div>")
                                .arg(QString::fromStdString(custs[0].name))
                                .arg(QString::fromStdString(custs[0].phone))
                                .arg(custs[0].ticketCount)
                                .arg(formatCurrencyVN(custs[0].totalSpent)));
    } else {
        lblTopCustomer->setText("Chưa có dữ liệu khách hàng đặt vé.");
    }

    tblTopCustomers->setRowCount(0);
    int topCustLimit = (static_cast<int>(custs.size()) < 10) ? static_cast<int>(custs.size()) : 10;
    double maxCustSpent = (!custs.empty() && custs[0].totalSpent > 0.0) ? custs[0].totalSpent : 1.0;
    for (int i = 0; i < topCustLimit; i++) {
        tblTopCustomers->insertRow(i);
        tblTopCustomers->setItem(i, 0, makeRankItem(i));
        tblTopCustomers->setItem(i, 1, new QTableWidgetItem(QString::fromStdString(custs[i].name)));
        tblTopCustomers->setItem(i, 2, new QTableWidgetItem(QString::fromStdString(custs[i].phone)));

        QTableWidgetItem *barItem = new QTableWidgetItem("");
        barItem->setData(Qt::UserRole, custs[i].totalSpent / maxCustSpent);
        tblTopCustomers->setItem(i, 3, barItem);

        QTableWidgetItem *itemCount = new QTableWidgetItem(QString::number(custs[i].ticketCount));
        itemCount->setTextAlignment(Qt::AlignRight | Qt::AlignVCenter);
        tblTopCustomers->setItem(i, 4, itemCount);

        QTableWidgetItem *itemSpent = new QTableWidgetItem(formatCurrencyVN(custs[i].totalSpent));
        itemSpent->setTextAlignment(Qt::AlignRight | Qt::AlignVCenter);
        itemSpent->setForeground(QColor("#12304f"));
        QFont font = itemSpent->font();
        font.setWeight(QFont::DemiBold);
        itemSpent->setFont(font);
        tblTopCustomers->setItem(i, 5, itemSpent);
    }

    std::vector<RouteStat> routeStats = ticketMgr.getTopRouteStats(routeMgr, tripMgr);
    tblTopRoutes->setRowCount(0);
    int topRouteLimit = (static_cast<int>(routeStats.size()) < 10) ? static_cast<int>(routeStats.size()) : 10;
    double maxRouteRev = (!routeStats.empty() && routeStats[0].totalRev > 0.0) ? routeStats[0].totalRev : 1.0;
    for (int i = 0; i < topRouteLimit; i++) {
        tblTopRoutes->insertRow(i);
        tblTopRoutes->setItem(i, 0, makeRankItem(i));

        bool isCityRoute = (routeStats[i].routeType == "Nội thành");
        QString rIdStr = QString::fromStdString(routeStats[i].routeId);
        tblTopRoutes->setItem(i, 1, new QTableWidgetItem(""));
        tblTopRoutes->setCellWidget(i, 1, createRoutePlateWidget(rIdStr, isCityRoute));

        tblTopRoutes->setItem(i, 2, new QTableWidgetItem(QString::fromStdString(routeStats[i].routeName)));

        tblTopRoutes->setCellWidget(i, 3, createDotStatusWidget(isCityRoute ? "Nội đô DanaBus" : "Liên tỉnh", isCityRoute ? "#0ea5e9" : "#64748b"));

        QTableWidgetItem *barItem = new QTableWidgetItem("");
        barItem->setData(Qt::UserRole, routeStats[i].totalRev / maxRouteRev);
        tblTopRoutes->setItem(i, 4, barItem);

        QTableWidgetItem *itemCount = new QTableWidgetItem(QString::number(routeStats[i].ticketCount));
        itemCount->setTextAlignment(Qt::AlignRight | Qt::AlignVCenter);
        tblTopRoutes->setItem(i, 5, itemCount);

        QTableWidgetItem *itemRev = new QTableWidgetItem(formatCurrencyVN(routeStats[i].totalRev));
        itemRev->setTextAlignment(Qt::AlignRight | Qt::AlignVCenter);
        itemRev->setForeground(QColor("#12304f"));
        QFont font = itemRev->font();
        font.setWeight(QFont::DemiBold);
        itemRev->setFont(font);
        tblTopRoutes->setItem(i, 6, itemRev);
    }

    std::vector<BusStat> busStats = ticketMgr.getTopBusStats(busMgr, tripMgr);
    tblTopBuses->setRowCount(0);
    int topBusLimit = (static_cast<int>(busStats.size()) < 10) ? static_cast<int>(busStats.size()) : 10;
    double maxBusRev = (!busStats.empty() && busStats[0].totalRev > 0.0) ? busStats[0].totalRev : 1.0;
    for (int i = 0; i < topBusLimit; i++) {
        tblTopBuses->insertRow(i);
        tblTopBuses->setItem(i, 0, makeRankItem(i));

        QTableWidgetItem *bPlate = new QTableWidgetItem(QString::fromStdString(busStats[i].busPlate));
        applyMonoCodeStyle(bPlate);
        tblTopBuses->setItem(i, 1, bPlate);

        tblTopBuses->setItem(i, 2, new QTableWidgetItem(QString::fromStdString(busStats[i].driverName)));

        bool isCityBus = (busStats[i].busType == "Xe bus nội thành");
        tblTopBuses->setCellWidget(i, 3, createDotStatusWidget(isCityBus ? "Nội đô DanaBus" : "Xe liên tỉnh", isCityBus ? "#0ea5e9" : "#64748b"));

        QTableWidgetItem *barItem = new QTableWidgetItem("");
        barItem->setData(Qt::UserRole, busStats[i].totalRev / maxBusRev);
        tblTopBuses->setItem(i, 4, barItem);

        QTableWidgetItem *itemCount = new QTableWidgetItem(QString::number(busStats[i].ticketCount));
        itemCount->setTextAlignment(Qt::AlignRight | Qt::AlignVCenter);
        tblTopBuses->setItem(i, 5, itemCount);

        QTableWidgetItem *itemRev = new QTableWidgetItem(formatCurrencyVN(busStats[i].totalRev));
        itemRev->setTextAlignment(Qt::AlignRight | Qt::AlignVCenter);
        itemRev->setForeground(QColor("#12304f"));
        QFont font = itemRev->font();
        font.setWeight(QFont::DemiBold);
        itemRev->setFont(font);
        tblTopBuses->setItem(i, 6, itemRev);
    }

    Trip* most = tripMgr.getMostBookedTrip();
    Trip* least = tripMgr.getLeastBookedTrip();
    double maxRate = 0.0, minRate = 0.0;
    Trip* high = tripMgr.getHighestOccupancyTrip(maxRate);
    Trip* low = tripMgr.getLowestOccupancyTrip(minRate);

    QString tripStr;
    if (most) {
        tripStr += QString("Đặt nhiều nhất: <b>%1</b> (%2 ghế)<br/>").arg(QString::fromStdString(most->getTripId())).arg(most->getTotalSeats() - most->getAvailableSeatsCount());
    }
    if (least) {
        tripStr += QString("Đặt ít nhất: <b>%1</b> (%2 ghế)<br/>").arg(QString::fromStdString(least->getTripId())).arg(least->getTotalSeats() - least->getAvailableSeatsCount());
    }
    if (high) {
        tripStr += QString("Lấp đầy cao nhất: <b>%1</b> (%2%)<br/>").arg(QString::fromStdString(high->getTripId())).arg(QString::number(maxRate, 'f', 1).replace('.', ','));
    }
    if (low) {
        tripStr += QString("Lấp đầy thấp nhất: <b>%1</b> (%2%)").arg(QString::fromStdString(low->getTripId())).arg(QString::number(minRate, 'f', 1).replace('.', ','));
    }
    lblTripStats->setText(tripStr.isEmpty() ? "--" : tripStr);

    tblOccupancy->setRowCount(0);
    const LinkedList<Trip>& tripList = tripMgr.getTripList();
    QVector<AnalyticsBarItem> occBars;
    for (int i = 0; i < tripList.size(); i++) {
        tblOccupancy->insertRow(i);
        int total = tripList[i].getTotalSeats();
        int booked = total - tripList[i].getAvailableSeatsCount();
        double rate = (total > 0) ? ((double)booked / total * 100.0) : 0.0;
        QString rateStr = QString::number(rate, 'f', 1).replace('.', ',') + "%";

        QTableWidgetItem *it0 = new QTableWidgetItem(QString::fromStdString(tripList[i].getTripId()));
        applyMonoCodeStyle(it0);
        it0->setTextAlignment(Qt::AlignCenter);
        tblOccupancy->setItem(i, 0, it0);

        QTableWidgetItem *it1 = new QTableWidgetItem(QString::fromStdString(tripList[i].getRouteId()));
        applyMonoCodeStyle(it1);
        it1->setTextAlignment(Qt::AlignCenter);
        tblOccupancy->setItem(i, 1, it1);

        QTableWidgetItem *it2 = new QTableWidgetItem(QString::fromStdString(tripList[i].getDepartureDate()));
        it2->setTextAlignment(Qt::AlignCenter);
        tblOccupancy->setItem(i, 2, it2);

        QTableWidgetItem *it3 = new QTableWidgetItem(QString::fromStdString(tripList[i].getDepartureTime()));
        it3->setTextAlignment(Qt::AlignCenter);
        tblOccupancy->setItem(i, 3, it3);

        QTableWidgetItem *it4 = new QTableWidgetItem(QString::number(total));
        it4->setTextAlignment(Qt::AlignRight | Qt::AlignVCenter);
        tblOccupancy->setItem(i, 4, it4);

        QTableWidgetItem *it5 = new QTableWidgetItem(QString::number(booked));
        it5->setTextAlignment(Qt::AlignRight | Qt::AlignVCenter);
        tblOccupancy->setItem(i, 5, it5);

        QTableWidgetItem *it6 = new QTableWidgetItem("");
        it6->setData(Qt::UserRole, rate / 100.0);
        it6->setData(Qt::UserRole + 1, rateStr);
        tblOccupancy->setItem(i, 6, it6);

        occBars.append({
            QString::fromStdString(tripList[i].getTripId()),
            QString::fromStdString(tripList[i].getRouteId()),
            rate,
            rateStr
        });
    }

    if (chartTopRoutes) {
        int barMode = chartTopRoutes->property("barMode").toInt();
        if (barMode == 1) {
            std::sort(occBars.begin(), occBars.end(), [](const AnalyticsBarItem& a, const AnalyticsBarItem& b) {
                return a.value > b.value;
            });
            chartTopRoutes->setData(occBars, 100.0);
        } else {
            QVector<AnalyticsBarItem> routeBars;
            int lim = qMin(6, static_cast<int>(routeStats.size()));
            for (int i = 0; i < lim; i++) {
                routeBars.append({
                    QString::fromStdString(routeStats[i].routeId),
                    QString::fromStdString(routeStats[i].routeName),
                    routeStats[i].totalRev,
                    formatCurrencyVN(routeStats[i].totalRev)
                });
            }
            chartTopRoutes->setData(routeBars, maxRouteRev);
        }
    }
}

void MainWindow::handleLoginAction() {
    std::string u = txtLoginUser->text().trimmed().toStdString();
    std::string p = txtLoginPass->text().toStdString();

    if (u.empty() || p.empty()) {
        lblLoginError->setText("Vui lòng nhập đầy đủ tên đăng nhập và mật khẩu.");
        lblLoginError->show();
        return;
    }

    Account* acc = accMgr.authenticate(u, p);
    if (acc != nullptr) {
        currentAccount = acc;
        lblLoginError->hide();
        txtLoginPass->clear();
        updateUIPermissions();
        animateRootPageTransition(pageMainApp);
    } else {
        lblLoginError->setText("Sai tên đăng nhập hoặc mật khẩu. Vui lòng thử lại.");
        lblLoginError->show();
    }
}

void MainWindow::showRegisterDialog() {
    bool isAdmin = (currentAccount && currentAccount->getRole() == UserRole::ADMIN);
    bool isStaff = (currentAccount && currentAccount->getRole() == UserRole::STAFF);

    ModernDialogBase regDlg(this, 500);
    regDlg.addHeaderBadgeAndTitle(
        ModernDialogTone::Info,
        "Đăng ký tài khoản",
        isAdmin ? "Đăng ký tài khoản mới (Nhân viên, Khách hàng hoặc Quản trị viên)" :
        isStaff ? "Nhân viên hỗ trợ đăng ký tài khoản cho Hành khách" :
                  "Điền đầy đủ thông tin cá nhân để tạo tài khoản đặt vé"
    );

    QVBoxLayout *lay = regDlg.bodyLayout();
    lay->addSpacing(14);

    // 1. Họ và Tên (Họ* + Tên* rõ ràng như mẫu)
    QHBoxLayout *nameRow = new QHBoxLayout();
    nameRow->setSpacing(10);

    QVBoxLayout *hoCol = new QVBoxLayout();
    hoCol->setSpacing(4);
    QLineEdit *txtLastName = new QLineEdit(regDlg.cardWidget());
    txtLastName->setFixedHeight(40);
    txtLastName->setPlaceholderText("VD: Nguyễn Văn");
    txtLastName->setStyleSheet(modernDialogInputStyle());
    hoCol->addWidget(createRequiredFieldLabel("Họ", regDlg.cardWidget()));
    hoCol->addWidget(txtLastName);

    QVBoxLayout *tenCol = new QVBoxLayout();
    tenCol->setSpacing(4);
    QLineEdit *txtFirstName = new QLineEdit(regDlg.cardWidget());
    txtFirstName->setFixedHeight(40);
    txtFirstName->setPlaceholderText("VD: An");
    txtFirstName->setStyleSheet(modernDialogInputStyle());
    tenCol->addWidget(createRequiredFieldLabel("Tên", regDlg.cardWidget()));
    tenCol->addWidget(txtFirstName);

    nameRow->addLayout(hoCol, 3);
    nameRow->addLayout(tenCol, 2);

    // 2. Giới tính* (Nam / Nữ)
    QRadioButton *rbMale = nullptr;
    QRadioButton *rbFemale = nullptr;
    QHBoxLayout *genderRow = createGenderRadioRow(regDlg.cardWidget(), "Nam", rbMale, rbFemale);

    // 3. Ngày sinh* (DD/MM/YYYY) + Số điện thoại* (10 chữ số)
    QHBoxLayout *dobPhoneRow = new QHBoxLayout();
    dobPhoneRow->setSpacing(10);

    QVBoxLayout *dobCol = new QVBoxLayout();
    dobCol->setSpacing(4);
    QLineEdit *txtDob = new QLineEdit(regDlg.cardWidget());
    txtDob->setFixedHeight(40);
    txtDob->setStyleSheet(modernDialogInputStyle());
    attachDobAutoFormat(txtDob);
    dobCol->addWidget(createRequiredFieldLabel("Ngày sinh", regDlg.cardWidget()));
    dobCol->addWidget(txtDob);

    QVBoxLayout *phoneCol = new QVBoxLayout();
    phoneCol->setSpacing(4);
    QLineEdit *txtPhone = new QLineEdit(regDlg.cardWidget());
    txtPhone->setFixedHeight(40);
    txtPhone->setPlaceholderText("10 số (VD: 0905123456)");
    txtPhone->setStyleSheet(modernDialogInputStyle());
    attachPhoneInputFilter(txtPhone);
    phoneCol->addWidget(createRequiredFieldLabel("Số điện thoại", regDlg.cardWidget()));
    phoneCol->addWidget(txtPhone);

    dobPhoneRow->addLayout(dobCol, 1);
    dobPhoneRow->addLayout(phoneCol, 1);

    // 4. Tên đăng nhập*
    QLineEdit *txtUser = new QLineEdit(regDlg.cardWidget());
    txtUser->setFixedHeight(40);
    txtUser->setPlaceholderText("Tên đăng nhập (viết liền không dấu)");
    txtUser->addAction(createUserOutlineIcon(), QLineEdit::LeadingPosition);
    txtUser->setStyleSheet(modernDialogInputStyle());

    // 5. Mật khẩu* + Xác nhận mật khẩu*
    QHBoxLayout *passRow = new QHBoxLayout();
    passRow->setSpacing(10);

    QVBoxLayout *passCol = new QVBoxLayout();
    passCol->setSpacing(4);
    QLineEdit *txtPass = createPasswordInput(regDlg.cardWidget(), "Mật khẩu", 40);
    passCol->addWidget(createRequiredFieldLabel("Mật khẩu", regDlg.cardWidget()));
    passCol->addWidget(txtPass);

    QVBoxLayout *confCol = new QVBoxLayout();
    confCol->setSpacing(4);
    QLineEdit *txtPassConfirm = createPasswordInput(regDlg.cardWidget(), "Xác nhận mật khẩu", 40);
    confCol->addWidget(createRequiredFieldLabel("Xác nhận mật khẩu", regDlg.cardWidget()));
    confCol->addWidget(txtPassConfirm);

    passRow->addLayout(passCol, 1);
    passRow->addLayout(confCol, 1);

    // 6. Vai trò
    QComboBox *cbRole = nullptr;
    QLineEdit *txtRole = nullptr;
    if (isAdmin) {
        cbRole = new QComboBox(regDlg.cardWidget());
        cbRole->setFixedHeight(40);
        cbRole->addItem("Nhân viên bán vé (STAFF)", "STAFF");
        cbRole->addItem("Khách hàng (USER)", "USER");
        cbRole->addItem("Quản trị viên (ADMIN)", "ADMIN");
        cbRole->setStyleSheet(modernDialogComboStyle());
    } else {
        txtRole = new QLineEdit(regDlg.cardWidget());
        txtRole->setFixedHeight(40);
        txtRole->setReadOnly(true);
        txtRole->setText(isStaff ? "Vai trò: Hành khách (USER) [Nhân viên tạo]"
                                 : "Vai trò: Hành khách (USER) [Mặc định]");
        txtRole->setToolTip(isStaff ? "Nhân viên chỉ có quyền đăng ký tài khoản cho Hành khách. Chỉ Admin mới có quyền tạo Staff."
                                    : "Tài khoản tự đăng ký tại màn hình đăng nhập mặc định có vai trò là Hành khách (USER)");
        txtRole->setStyleSheet(
            "QLineEdit {"
            "  background-color: #f8fafc;"
            "  color: #334155;"
            "  border: 1.5px solid #cbd5e1;"
            "  border-radius: 8px;"
            "  padding: 0 12px;"
            "  font-weight: 600;"
            "  font-size: 13px;"
            "}"
        );
    }

    // 6.5. Đăng ký đối tượng ưu tiên (tùy chọn cho Hành khách)
    QCheckBox *chkPriorityReg = new QCheckBox("Đăng ký đối tượng ưu tiên (giảm 50% khi được Admin duyệt)", regDlg.cardWidget());
    chkPriorityReg->setStyleSheet("QCheckBox { font-size: 12.5px; font-weight: 600; color: #0c2340; }");

    QFrame *priorityBox = new QFrame(regDlg.cardWidget());
    priorityBox->setStyleSheet("QFrame { background-color: #f8fbff; border: 1px solid #d5e5f6; border-radius: 10px; }");
    QVBoxLayout *priLay = new QVBoxLayout(priorityBox);
    priLay->setContentsMargins(12, 10, 12, 10);
    priLay->setSpacing(8);

    QComboBox *cbPriorityCat = new QComboBox(priorityBox);
    cbPriorityCat->setFixedHeight(36);
    cbPriorityCat->addItem("Học sinh / Sinh viên (Giảm 50%)", static_cast<int>(PassengerCategory::STUDENT));
    cbPriorityCat->addItem("Người cao tuổi (Giảm 50%)", static_cast<int>(PassengerCategory::ELDERLY));
    cbPriorityCat->setStyleSheet(modernDialogComboStyle());
    priLay->addWidget(cbPriorityCat);

    QString regFrontPath;
    QString regBackPath;
    auto makeUploadRow = [&](const QString& btnText, QString& pathStorage) {
        QHBoxLayout *r = new QHBoxLayout();
        r->setSpacing(8);
        QPushButton *btnPick = new QPushButton(btnText, priorityBox);
        btnPick->setFixedHeight(32);
        btnPick->setCursor(Qt::PointingHandCursor);
        btnPick->setStyleSheet(
            "QPushButton { background-color: #eef5fc; color: #1d6fe0; font-weight: 600; font-size: 12px; border: 1px solid #bcd3e8; border-radius: 8px; padding: 0 10px; }"
            "QPushButton:hover { background-color: #dcebfc; }"
        );
        QLabel *lblFile = new QLabel("Chưa chọn ảnh", priorityBox);
        lblFile->setStyleSheet("font-size: 12px; color: #64748b; border: none; background: transparent;");
        lblFile->setWordWrap(false);
        QObject::connect(btnPick, &QPushButton::clicked, [&, lblFile]() {
            QString f = QFileDialog::getOpenFileName(&regDlg, btnText, QString(), "Ảnh (*.png *.jpg *.jpeg *.webp *.bmp)");
            if (!f.isEmpty()) {
                pathStorage = f;
                lblFile->setText(QFileInfo(f).fileName());
                lblFile->setStyleSheet("font-size: 12px; color: #047857; font-weight: 600; border: none; background: transparent;");
            }
        });
        r->addWidget(btnPick);
        r->addWidget(lblFile, 1);
        priLay->addLayout(r);
    };
    makeUploadRow("Chọn ảnh mặt trước thẻ", regFrontPath);
    makeUploadRow("Chọn ảnh mặt sau thẻ", regBackPath);
    priorityBox->hide();

    auto syncPriorityVisibility = [&]() {
        bool targetIsUser = (!isAdmin) || (cbRole && cbRole->currentData().toString() == "USER");
        chkPriorityReg->setVisible(targetIsUser);
        if (!targetIsUser) {
            chkPriorityReg->setChecked(false);
        }
        priorityBox->setVisible(targetIsUser && chkPriorityReg->isChecked());
        regDlg.adjustSize();
    };
    QObject::connect(chkPriorityReg, &QCheckBox::toggled, [&](bool) {
        syncPriorityVisibility();
    });
    if (isAdmin && cbRole) {
        QObject::connect(cbRole, QOverload<int>::of(&QComboBox::currentIndexChanged), [&](int) {
            syncPriorityVisibility();
        });
    }
    syncPriorityVisibility();

    QLabel *lblErr = new QLabel(regDlg.cardWidget());
    lblErr->setAlignment(Qt::AlignCenter);
    lblErr->setWordWrap(true);
    lblErr->setStyleSheet("color: #dc2626; background-color: #fef2f2; border: 1px solid #fecaca; border-radius: 8px; padding: 6px 10px; font-size: 12px; font-weight: 600;");
    lblErr->hide();

    lay->addLayout(nameRow);
    lay->addSpacing(10);
    lay->addLayout(genderRow);
    lay->addSpacing(8);
    lay->addLayout(dobPhoneRow);
    lay->addSpacing(8);
    lay->addWidget(createRequiredFieldLabel("Tên đăng nhập", regDlg.cardWidget()));
    lay->addSpacing(4);
    lay->addWidget(txtUser);
    lay->addSpacing(8);
    lay->addLayout(passRow);
    lay->addSpacing(8);
    if (isAdmin && cbRole) lay->addWidget(cbRole);
    else if (txtRole) lay->addWidget(txtRole);
    lay->addSpacing(6);
    lay->addWidget(chkPriorityReg);
    lay->addWidget(priorityBox);
    lay->addSpacing(8);
    lay->addWidget(lblErr);
    lay->addSpacing(10);

    QHBoxLayout *btnLayout = new QHBoxLayout();
    btnLayout->setSpacing(10);

    QPushButton *btnCancel = new QPushButton("Đóng", regDlg.cardWidget());
    btnCancel->setFixedHeight(42);
    btnCancel->setAutoDefault(false);
    btnCancel->setCursor(Qt::PointingHandCursor);
    btnCancel->setStyleSheet(modernDialogSecondaryBtnStyle());

    QPushButton *btnSubmit = new QPushButton("Đăng ký", regDlg.cardWidget());
    btnSubmit->setFixedHeight(42);
    btnSubmit->setCursor(Qt::PointingHandCursor);
    btnSubmit->setStyleSheet(modernDialogPrimaryBtnStyle());
    btnSubmit->setDefault(true);

    btnLayout->addWidget(btnCancel, 1);
    btnLayout->addWidget(btnSubmit, 1);
    lay->addLayout(btnLayout);

    QObject::connect(btnCancel, &QPushButton::clicked, &regDlg, &QDialog::reject);

    QObject::connect(btnSubmit, &QPushButton::clicked, [&]() {
        QString ho = txtLastName->text().trimmed();
        QString ten = txtFirstName->text().trimmed();
        std::string fullName = (ho + " " + ten).trimmed().toStdString();
        std::string gender = rbMale->isChecked() ? "Nam" : "Nữ";
        std::string dobRaw = txtDob->text().trimmed().toStdString();
        std::string dobErr;
        std::string phone = txtPhone->text().trimmed().toStdString();
        std::string phoneErr;
        std::string u = txtUser->text().trimmed().toStdString();
        std::string p = txtPass->text().toStdString();
        std::string pConf = txtPassConfirm->text().toStdString();

        if (ho.isEmpty() || ten.isEmpty() || dobRaw.empty() || phone.empty() || u.empty() || p.empty() || pConf.empty()) {
            lblErr->setText("Vui lòng điền đầy đủ tất cả các thông tin bắt buộc (*).");
            lblErr->show();
            return;
        }

        if (!Account::validateBirthDate(dobRaw, &dobErr)) {
            lblErr->setText(QString::fromStdString(dobErr));
            lblErr->show();
            txtDob->setFocus();
            return;
        }

        if (!Account::validatePhone(phone, &phoneErr)) {
            lblErr->setText(QString::fromStdString(phoneErr));
            lblErr->show();
            txtPhone->setFocus();
            return;
        }

        if (p != pConf) {
            lblErr->setText("Mật khẩu xác nhận không khớp với mật khẩu đã nhập.");
            lblErr->show();
            txtPassConfirm->setFocus();
            return;
        }

        if (accMgr.findAccount(u) != nullptr) {
            lblErr->setText("Tên đăng nhập này đã có người sử dụng. Vui lòng chọn tên khác.");
            lblErr->show();
            txtUser->setFocus();
            return;
        }

        if (accMgr.isPhoneUsed(phone)) {
            lblErr->setText("Số điện thoại này đã được đăng ký cho một tài khoản khác.");
            lblErr->show();
            txtPhone->setFocus();
            return;
        }

        UserRole role = UserRole::USER;
        if (isAdmin && cbRole) {
            std::string roleCode = cbRole->currentData().toString().toStdString();
            role = Account::parseRole(roleCode);
        }

        bool wantPriority = (role == UserRole::USER && chkPriorityReg->isChecked());
        if (wantPriority) {
            if (regFrontPath.isEmpty() || regBackPath.isEmpty() ||
                !QFile::exists(regFrontPath) || !QFile::exists(regBackPath)) {
                lblErr->setText("Vui lòng chọn đầy đủ ảnh mặt trước và ảnh mặt sau thẻ ưu tiên.");
                lblErr->show();
                return;
            }
        }

        bool ok = accMgr.registerAccount(u, p, role, fullName, gender, dobRaw, phone);
        if (ok) {
            if (wantPriority) {
                if (Account* newAcc = accMgr.findAccount(u)) {
                    QFileInfo accInfo(QString::fromStdString(accountFile));
                    QString docsDirPath = accInfo.absoluteDir().filePath("priority_docs");
                    QDir().mkpath(docsDirPath);
                    auto copyToDocs = [&](const QString& srcPath, const QString& side) -> std::string {
                        QString ext = QFileInfo(srcPath).suffix();
                        if (ext.isEmpty()) ext = "png";
                        QString fileName = QString("%1_%2.%3").arg(QString::fromStdString(u), side, ext);
                        QString destAbs = QDir(docsDirPath).filePath(fileName);
                        if (QFileInfo(srcPath).absoluteFilePath() != QFileInfo(destAbs).absoluteFilePath()) {
                            QFile::remove(destAbs);
                            QFile::copy(srcPath, destAbs);
                        }
                        return QString("data/priority_docs/%1").arg(fileName).toStdString();
                    };
                    newAcc->setPriorityCategory(static_cast<PassengerCategory>(cbPriorityCat->currentData().toInt()));
                    newAcc->setFrontImagePath(copyToDocs(regFrontPath, "front"));
                    newAcc->setBackImagePath(copyToDocs(regBackPath, "back"));
                    newAcc->setPriorityStatus(PriorityStatus::PENDING);
                    newAcc->setPriorityExpiryDate("");
                }
            }
            FileManager::saveAccounts(accMgr, accountFile);
            FileManager::saveAccounts(accMgr, accountAltFile);
            refreshAdminData();

            QString roleDesc = (role == UserRole::STAFF) ? "Nhân viên (STAFF)" :
                               (role == UserRole::ADMIN) ? "Quản trị viên (ADMIN)" :
                                                           "Hành khách (USER)";
            QString extraMsg = wantPriority
                ? "<br>Hồ sơ <b>đối tượng ưu tiên</b> đã được gửi và đang chờ Admin duyệt."
                : "";

            showModernAlert(&regDlg, ModernDialogTone::Success, "Đăng ký thành công!",
                            QString("Tài khoản <b>%1</b> (%2)<br>Họ tên: <b>%3</b> | Giới tính: %4 | Ngày sinh: %5 | SĐT: %6%7")
                                .arg(QString::fromStdString(u), roleDesc,
                                     QString::fromStdString(fullName), QString::fromStdString(gender),
                                     QString::fromStdString(dobRaw), QString::fromStdString(phone), extraMsg));

            if (!currentAccount) {
                txtLoginUser->setText(QString::fromStdString(u));
                txtLoginPass->setText(QString::fromStdString(p));
            }
            regDlg.accept();
        } else {
            lblErr->setText("Không thể tạo tài khoản. Vui lòng thử lại.");
            lblErr->show();
        }
    });

    regDlg.exec();
}

void MainWindow::showForgotPasswordDialog() {
    ModernDialogBase dlg(this, 450);
    dlg.addHeaderBadgeAndTitle(ModernDialogTone::Info, "Khôi phục mật khẩu",
                               "Xác minh họ tên, số điện thoại và ngày sinh để đặt lại mật khẩu");

    QVBoxLayout *lay = dlg.bodyLayout();
    lay->addSpacing(18);

    QLineEdit *txtUser = new QLineEdit(dlg.cardWidget());
    txtUser->setFixedHeight(42);
    txtUser->setPlaceholderText("Tên đăng nhập");
    txtUser->setText(txtLoginUser->text().trimmed());
    txtUser->addAction(createUserOutlineIcon(), QLineEdit::LeadingPosition);
    txtUser->setStyleSheet(modernDialogInputStyle());

    QLineEdit *txtFullName = new QLineEdit(dlg.cardWidget());
    txtFullName->setFixedHeight(42);
    txtFullName->setPlaceholderText("Họ và tên đã đăng ký");
    txtFullName->addAction(createUserOutlineIcon(), QLineEdit::LeadingPosition);
    txtFullName->setStyleSheet(modernDialogInputStyle());

    QHBoxLayout *verifyRow = new QHBoxLayout();
    verifyRow->setSpacing(10);

    QLineEdit *txtPhone = new QLineEdit(dlg.cardWidget());
    txtPhone->setFixedHeight(42);
    attachPhoneInputFilter(txtPhone);
    txtPhone->setPlaceholderText("Số điện thoại (10 số)");
    txtPhone->setStyleSheet(modernDialogInputStyle());

    QLineEdit *txtDob = new QLineEdit(dlg.cardWidget());
    txtDob->setFixedHeight(42);
    attachDobAutoFormat(txtDob);
    txtDob->setPlaceholderText("Ngày sinh (DD/MM/YYYY)");
    txtDob->setStyleSheet(modernDialogInputStyle());

    verifyRow->addWidget(txtPhone, 1);
    verifyRow->addWidget(txtDob, 1);

    QLineEdit *txtNewPass = createPasswordInput(dlg.cardWidget(), "Mật khẩu mới", 42);
    QLineEdit *txtConfirmPass = createPasswordInput(dlg.cardWidget(), "Xác nhận mật khẩu mới", 42);

    QLabel *lblErr = new QLabel(dlg.cardWidget());
    lblErr->setAlignment(Qt::AlignCenter);
    lblErr->setWordWrap(true);
    lblErr->setStyleSheet("color: #dc2626; background-color: #fef2f2; border: 1px solid #fecaca; border-radius: 8px; padding: 6px 10px; font-size: 12px; font-weight: 600;");
    lblErr->hide();

    lay->addWidget(txtUser);
    lay->addSpacing(10);
    lay->addWidget(txtFullName);
    lay->addSpacing(10);
    lay->addLayout(verifyRow);
    lay->addSpacing(10);
    lay->addWidget(txtNewPass);
    lay->addSpacing(10);
    lay->addWidget(txtConfirmPass);
    lay->addSpacing(10);
    lay->addWidget(lblErr);
    lay->addSpacing(12);

    QHBoxLayout *btnLayout = new QHBoxLayout();
    btnLayout->setSpacing(10);

    QPushButton *btnCancel = new QPushButton("Hủy bỏ", dlg.cardWidget());
    btnCancel->setFixedHeight(42);
    btnCancel->setAutoDefault(false);
    btnCancel->setCursor(Qt::PointingHandCursor);
    btnCancel->setStyleSheet(modernDialogSecondaryBtnStyle());

    QPushButton *btnReset = new QPushButton("Cập nhật mật khẩu", dlg.cardWidget());
    btnReset->setFixedHeight(42);
    btnReset->setCursor(Qt::PointingHandCursor);
    btnReset->setStyleSheet(modernDialogPrimaryBtnStyle());
    btnReset->setDefault(true);

    btnLayout->addWidget(btnCancel, 1);
    btnLayout->addWidget(btnReset, 1);
    lay->addLayout(btnLayout);

    QObject::connect(btnCancel, &QPushButton::clicked, &dlg, &QDialog::reject);
    QObject::connect(btnReset, &QPushButton::clicked, [&]() {
        std::string u = txtUser->text().trimmed().toStdString();
        QString fullNameInput = txtFullName->text().trimmed();
        std::string phoneInput = txtPhone->text().trimmed().toStdString();
        std::string dobInput = txtDob->text().trimmed().toStdString();
        std::string newPass = txtNewPass->text().toStdString();
        std::string confPass = txtConfirmPass->text().toStdString();

        if (u.empty() || fullNameInput.isEmpty() || phoneInput.empty() || dobInput.empty() || newPass.empty() || confPass.empty()) {
            lblErr->setText("Vui lòng điền đầy đủ tất cả các trường.");
            lblErr->show();
            return;
        }

        std::string phoneErr;
        if (!Account::validatePhone(phoneInput, &phoneErr)) {
            lblErr->setText(QString::fromStdString(phoneErr));
            lblErr->show();
            txtPhone->setFocus();
            return;
        }

        std::string dobErr;
        if (!Account::validateBirthDate(dobInput, &dobErr)) {
            lblErr->setText(QString::fromStdString(dobErr));
            lblErr->show();
            txtDob->setFocus();
            return;
        }
        std::string normalizedDob;
        Account::isValidBirthDate(dobInput, &normalizedDob);
        if (normalizedDob.empty()) normalizedDob = dobInput;

        if (newPass != confPass) {
            lblErr->setText("Mật khẩu xác nhận không khớp với mật khẩu mới.");
            lblErr->show();
            return;
        }

        Account *acc = accMgr.findAccount(u);
        if (!acc) {
            lblErr->setText("Tên đăng nhập không tồn tại trong hệ thống.");
            lblErr->show();
            return;
        }

        QString storedName = QString::fromStdString(acc->getFullName()).trimmed();
        std::string storedPhone = QString::fromStdString(acc->getPhone()).trimmed().toStdString();
        std::string storedDob;
        Account::isValidBirthDate(acc->getBirthDate(), &storedDob);
        if (storedDob.empty()) storedDob = acc->getBirthDate();

        if (storedName.compare(fullNameInput, Qt::CaseInsensitive) != 0 ||
            storedPhone != phoneInput ||
            (!storedDob.empty() && storedDob != normalizedDob)) {
            lblErr->setText("Thông tin xác minh (họ tên, số điện thoại hoặc ngày sinh) không khớp với tài khoản đã đăng ký.");
            lblErr->show();
            return;
        }

        acc->setPassword(newPass);
        FileManager::saveAccounts(accMgr, accountFile);
        FileManager::saveAccounts(accMgr, accountAltFile);

        showModernAlert(&dlg, ModernDialogTone::Success, "Đổi mật khẩu thành công",
                        "Mật khẩu của bạn đã được cập nhật. Bạn có thể đăng nhập bằng mật khẩu mới.");
        txtLoginUser->setText(QString::fromStdString(u));
        txtLoginPass->clear();
        txtLoginPass->setFocus();
        dlg.accept();
    });

    dlg.exec();
}

QString MainWindow::resolvePriorityImagePath(const std::string& storedPath) const {
    if (storedPath.empty()) return "";
    QString raw = QString::fromStdString(storedPath);
    if (QFile::exists(raw)) return raw;

    QFileInfo accInfo(QString::fromStdString(accountFile));
    QDir dataDir = accInfo.absoluteDir();
    QDir rootDir(dataDir.absolutePath() + "/..");
    QString candidate = rootDir.filePath(raw);
    if (QFile::exists(candidate)) return candidate;

    QString inData = dataDir.filePath(raw);
    if (QFile::exists(inData)) return inData;

    return raw;
}

void MainWindow::updatePriorityButtonState() {
    if (!btnPriority) return;
    if (!currentAccount || currentAccount->getRole() != UserRole::USER) {
        btnPriority->hide();
        return;
    }
    btnPriority->show();
    PriorityStatus st = currentAccount->getPriorityStatus();
    if (st == PriorityStatus::APPROVED) {
        if (currentAccount->isPriorityExpired()) {
            btnPriority->setText("Ưu tiên: Hết hạn");
            btnPriority->setStyleSheet(
                "QPushButton { background-color: #fef2f2; color: #b91c1c; font-weight: 600; font-size: 13px; min-height: 32px; padding: 0 15px; border-radius: 16px; border: 1px solid #fecaca; }"
                "QPushButton:hover { background-color: #fee2e2; }"
            );
        } else {
            btnPriority->setText("Ưu tiên: Đã duyệt (-50%)");
            btnPriority->setStyleSheet(
                "QPushButton { background-color: #ecfdf5; color: #047857; font-weight: 600; font-size: 13px; min-height: 32px; padding: 0 15px; border-radius: 16px; border: 1px solid #a7f3d0; }"
                "QPushButton:hover { background-color: #d1fae5; }"
            );
        }
    } else if (st == PriorityStatus::PENDING) {
        btnPriority->setText("Ưu tiên: Chờ duyệt");
        btnPriority->setStyleSheet(
            "QPushButton { background-color: #fffbeb; color: #b45309; font-weight: 600; font-size: 13px; min-height: 32px; padding: 0 15px; border-radius: 16px; border: 1px solid #fde68a; }"
            "QPushButton:hover { background-color: #fef3c7; }"
        );
    } else if (st == PriorityStatus::REJECTED) {
        btnPriority->setText("Ưu tiên: Bị từ chối");
        btnPriority->setStyleSheet(
            "QPushButton { background-color: #fef2f2; color: #b91c1c; font-weight: 600; font-size: 13px; min-height: 32px; padding: 0 15px; border-radius: 16px; border: 1px solid #fecaca; }"
            "QPushButton:hover { background-color: #fee2e2; }"
        );
    } else {
        btnPriority->setText("Đăng ký đối tượng ưu tiên");
        btnPriority->setStyleSheet(
            "QPushButton { background-color: transparent; color: #0c2340; font-weight: 500; font-size: 13px; min-height: 32px; padding: 0 15px; border-radius: 16px; border: 1px solid #bcd3e8; }"
            "QPushButton:hover { background-color: #e6f1fd; border-color: #bcd3e8; color: #0c2340; }"
        );
    }
}

void MainWindow::onOpenPriorityDialog() {
    if (!currentAccount || currentAccount->getRole() != UserRole::USER) return;

    QDialog dlg(this);
    dlg.setWindowTitle("Đối tượng ưu tiên - Xác minh giảm giá 50%");
    dlg.setModal(true);
    dlg.resize(620, 560);
    dlg.setStyleSheet("QDialog { background-color: #f8fbff; }");

    QVBoxLayout *root = new QVBoxLayout(&dlg);
    root->setContentsMargins(24, 22, 24, 20);
    root->setSpacing(14);

    QLabel *lblTitle = new QLabel("Đăng ký Đối tượng ưu tiên", &dlg);
    lblTitle->setStyleSheet("font-size: 19px; font-weight: 700; color: #0c2340;");
    root->addWidget(lblTitle);

    QString expText = currentAccount->getPriorityExpiryDate().empty()
        ? QString()
        : QString("  ·  Ngày hết hạn: %1").arg(QString::fromStdString(currentAccount->getPriorityExpiryDate()));
    QLabel *lblSub = new QLabel(
        QString("Tải lên ảnh 2 mặt thẻ (Học sinh/Sinh viên hoặc CCCD người cao tuổi) để Admin xác minh. "
                "Sau khi được duyệt, bạn sẽ được giảm 50% khi đặt vé xe buýt nội đô.\nTrạng thái hiện tại: %1 (%2)%3")
            .arg(QString::fromStdString(currentAccount->getPriorityStatusLabel()),
                 QString::fromStdString(currentAccount->getPriorityCategoryLabel()),
                 expText),
        &dlg);
    lblSub->setWordWrap(true);
    lblSub->setStyleSheet("font-size: 13px; color: #46607c;");
    root->addWidget(lblSub);

    QHBoxLayout *catRow = new QHBoxLayout();
    QLabel *lblCat = new QLabel("Loại đối tượng:", &dlg);
    lblCat->setStyleSheet("font-weight: 600; color: #0c2340; font-size: 13.5px;");
    QComboBox *cbCat = new QComboBox(&dlg);
    cbCat->addItem("Học sinh / Sinh viên (Giảm 50%)", static_cast<int>(PassengerCategory::STUDENT));
    cbCat->addItem("Người cao tuổi (Giảm 50%)", static_cast<int>(PassengerCategory::ELDERLY));
    cbCat->setMinimumHeight(36);
    if (currentAccount->getPriorityCategory() == PassengerCategory::ELDERLY) {
        cbCat->setCurrentIndex(1);
    }
    catRow->addWidget(lblCat);
    catRow->addWidget(cbCat, 1);
    root->addLayout(catRow);

    QString selectedFront = resolvePriorityImagePath(currentAccount->getFrontImagePath());
    QString selectedBack = resolvePriorityImagePath(currentAccount->getBackImagePath());

    QHBoxLayout *cardsLay = new QHBoxLayout();
    cardsLay->setSpacing(14);

    auto makeImageCard = [&](const QString& titleText, QString& pathRef, QLabel*& previewOut, QLabel*& pathLblOut) {
        QFrame *card = new QFrame(&dlg);
        card->setStyleSheet("QFrame { background-color: #ffffff; border: 1px solid #d5e5f6; border-radius: 12px; }");
        QVBoxLayout *cLay = new QVBoxLayout(card);
        cLay->setContentsMargins(12, 12, 12, 12);
        cLay->setSpacing(8);

        QLabel *tLbl = new QLabel(titleText, card);
        tLbl->setStyleSheet("font-weight: 700; font-size: 13px; color: #0c2340; border: none;");
        cLay->addWidget(tLbl);

        previewOut = new QLabel("Chưa chọn ảnh", card);
        previewOut->setAlignment(Qt::AlignCenter);
        previewOut->setMinimumSize(240, 160);
        previewOut->setMaximumHeight(180);
        previewOut->setStyleSheet("QLabel { background-color: #f1f6fc; border: 1px dashed #9cc0e6; border-radius: 8px; color: #64748b; font-size: 12px; }");
        cLay->addWidget(previewOut, 1);

        pathLblOut = new QLabel(pathRef.isEmpty() ? "Chưa có tệp" : QFileInfo(pathRef).fileName(), card);
        pathLblOut->setStyleSheet("font-size: 11.5px; color: #46607c; border: none;");
        pathLblOut->setWordWrap(true);
        cLay->addWidget(pathLblOut);

        QPushButton *btnPick = new QPushButton("Chọn ảnh...", card);
        btnPick->setCursor(Qt::PointingHandCursor);
        btnPick->setMinimumHeight(32);
        btnPick->setStyleSheet(
            "QPushButton { background-color: #e6f1fd; color: #1d6fe0; font-weight: 600; font-size: 12.5px; border: 1px solid #bcd3e8; border-radius: 8px; }"
            "QPushButton:hover { background-color: #d4e8fc; }"
        );
        cLay->addWidget(btnPick);

        auto refreshPreview = [&]() {
            if (!pathRef.isEmpty() && QFile::exists(pathRef)) {
                QPixmap px(pathRef);
                if (!px.isNull()) {
                    previewOut->setPixmap(px.scaled(240, 160, Qt::KeepAspectRatio, Qt::SmoothTransformation));
                    previewOut->setText("");
                    pathLblOut->setText(QFileInfo(pathRef).fileName());
                    return;
                }
            }
            previewOut->setPixmap(QPixmap());
            previewOut->setText(pathRef.isEmpty() ? "Chưa chọn ảnh" : "Không tải được ảnh");
        };
        refreshPreview();

        connect(btnPick, &QPushButton::clicked, [&, refreshPreview]() {
            QString f = QFileDialog::getOpenFileName(&dlg, "Chọn ảnh giấy tờ", "", "Hình ảnh (*.png *.jpg *.jpeg *.bmp *.webp)");
            if (!f.isEmpty()) {
                pathRef = f;
                refreshPreview();
            }
        });

        cardsLay->addWidget(card, 1);
    };

    QLabel *frontPrev = nullptr, *frontLbl = nullptr;
    QLabel *backPrev = nullptr, *backLbl = nullptr;
    makeImageCard("Ảnh mặt trước", selectedFront, frontPrev, frontLbl);
    makeImageCard("Ảnh mặt sau", selectedBack, backPrev, backLbl);
    root->addLayout(cardsLay, 1);

    QHBoxLayout *btnRow = new QHBoxLayout();
    btnRow->addStretch();
    QPushButton *btnCancel = new QPushButton("Đóng", &dlg);
    btnCancel->setMinimumHeight(36);
    btnCancel->setCursor(Qt::PointingHandCursor);
    btnCancel->setStyleSheet(
        "QPushButton { background-color: #ffffff; color: #46607c; font-weight: 600; padding: 0 18px; border: 1px solid #cbd5e1; border-radius: 10px; }"
        "QPushButton:hover { background-color: #f1f5f9; }"
    );
    QPushButton *btnSubmit = new QPushButton("Gửi xác minh", &dlg);
    btnSubmit->setMinimumHeight(36);
    btnSubmit->setCursor(Qt::PointingHandCursor);
    btnSubmit->setStyleSheet(
        "QPushButton { background-color: #1d6fe0; color: #ffffff; font-weight: 600; padding: 0 22px; border: none; border-radius: 10px; }"
        "QPushButton:hover { background-color: #185ec2; }"
    );
    btnRow->addWidget(btnCancel);
    btnRow->addWidget(btnSubmit);
    root->addLayout(btnRow);

    connect(btnCancel, &QPushButton::clicked, &dlg, &QDialog::reject);
    connect(btnSubmit, &QPushButton::clicked, [&]() {
        if (selectedFront.isEmpty() || selectedBack.isEmpty() ||
            !QFile::exists(selectedFront) || !QFile::exists(selectedBack)) {
            showModernAlert(&dlg, ModernDialogTone::Warning, "Thiếu ảnh xác minh",
                            "Vui lòng chọn đầy đủ ảnh mặt trước và ảnh mặt sau hợp lệ trước khi gửi.");
            return;
        }

        QFileInfo accInfo(QString::fromStdString(accountFile));
        QDir dataDir = accInfo.absoluteDir();
        QString docsDirPath = dataDir.filePath("priority_docs");
        QDir().mkpath(docsDirPath);

        auto copyToDocs = [&](const QString& srcPath, const QString& side) -> std::string {
            QString ext = QFileInfo(srcPath).suffix();
            if (ext.isEmpty()) ext = "png";
            QString fileName = QString("%1_%2.%3").arg(QString::fromStdString(currentAccount->getUsername()), side, ext);
            QString destAbs = QDir(docsDirPath).filePath(fileName);
            if (QFileInfo(srcPath).absoluteFilePath() != QFileInfo(destAbs).absoluteFilePath()) {
                QFile::remove(destAbs);
                QFile::copy(srcPath, destAbs);
            }
            return QString("data/priority_docs/%1").arg(fileName).toStdString();
        };

        std::string savedFront = copyToDocs(selectedFront, "front");
        std::string savedBack = copyToDocs(selectedBack, "back");

        PassengerCategory chosenCat = static_cast<PassengerCategory>(cbCat->currentData().toInt());
        currentAccount->setPriorityCategory(chosenCat);
        currentAccount->setFrontImagePath(savedFront);
        currentAccount->setBackImagePath(savedBack);
        currentAccount->setPriorityStatus(PriorityStatus::PENDING);
        currentAccount->setPriorityExpiryDate("");

        FileManager::saveAccounts(accMgr, accountFile);
        FileManager::saveAccounts(accMgr, accountAltFile);
        updatePriorityButtonState();
        updateCityOrderSummary();
        updateIntercityBookingSummary();

        showModernAlert(&dlg, ModernDialogTone::Success, "Đã gửi hồ sơ ưu tiên",
                        "Ảnh 2 mặt của bạn đã được tải lên. Vui lòng đợi Admin xác minh để áp dụng giảm giá 50%.");
        dlg.accept();
    });

    dlg.exec();
}

void MainWindow::onVerifyPriorityAccount(const QString& username) {
    Account* target = accMgr.findAccount(username.toStdString());
    if (!target) return;

    QDialog dlg(this);
    dlg.setWindowTitle(QString("Xác minh Đối tượng ưu tiên - %1").arg(username));
    dlg.setModal(true);
    dlg.resize(660, 580);
    dlg.setStyleSheet("QDialog { background-color: #f8fbff; }");

    QVBoxLayout *root = new QVBoxLayout(&dlg);
    root->setContentsMargins(24, 22, 24, 20);
    root->setSpacing(14);

    QLabel *lblTitle = new QLabel(QString("Hồ sơ ưu tiên: %1").arg(QString::fromStdString(target->getFullName())), &dlg);
    lblTitle->setStyleSheet("font-size: 18px; font-weight: 700; color: #0c2340;");
    root->addWidget(lblTitle);

    QString curExpText = target->getPriorityExpiryDate().empty()
        ? QString("Chưa thiết lập")
        : QString::fromStdString(target->getPriorityExpiryDate());
    QLabel *lblMeta = new QLabel(
        QString("Tài khoản: %1  ·  SĐT: %2  ·  Đối tượng: %3  ·  Trạng thái: %4  ·  Hết hạn: %5")
            .arg(username,
                 QString::fromStdString(target->getPhone()),
                 QString::fromStdString(target->getPriorityCategoryLabel()),
                 QString::fromStdString(target->getPriorityStatusLabel()),
                 curExpText),
        &dlg);
    lblMeta->setWordWrap(true);
    lblMeta->setStyleSheet("font-size: 13px; color: #46607c;");
    root->addWidget(lblMeta);

    QHBoxLayout *imgRow = new QHBoxLayout();
    imgRow->setSpacing(14);

    auto addViewer = [&](const QString& label, const std::string& storedPath) {
        QFrame *card = new QFrame(&dlg);
        card->setStyleSheet("QFrame { background-color: #ffffff; border: 1px solid #d5e5f6; border-radius: 12px; }");
        QVBoxLayout *cLay = new QVBoxLayout(card);
        cLay->setContentsMargins(12, 12, 12, 12);
        cLay->setSpacing(8);

        QLabel *t = new QLabel(label, card);
        t->setStyleSheet("font-weight: 700; font-size: 13px; color: #0c2340; border: none;");
        cLay->addWidget(t);

        QLabel *imgLbl = new QLabel(card);
        imgLbl->setAlignment(Qt::AlignCenter);
        imgLbl->setMinimumSize(270, 210);
        imgLbl->setStyleSheet("QLabel { background-color: #f1f6fc; border: 1px solid #e2e8f0; border-radius: 8px; color: #64748b; }");

        QString resolved = resolvePriorityImagePath(storedPath);
        QPixmap px(resolved);
        if (!px.isNull()) {
            imgLbl->setPixmap(px.scaled(270, 210, Qt::KeepAspectRatio, Qt::SmoothTransformation));
        } else {
            imgLbl->setText(storedPath.empty() ? "Không có ảnh" : QString("Không mở được ảnh:\n%1").arg(QString::fromStdString(storedPath)));
            imgLbl->setWordWrap(true);
        }
        cLay->addWidget(imgLbl, 1);
        imgRow->addWidget(card, 1);
    };

    addViewer("Ảnh mặt trước", target->getFrontImagePath());
    addViewer("Ảnh mặt sau", target->getBackImagePath());
    root->addLayout(imgRow, 1);

    QHBoxLayout *expRow = new QHBoxLayout();
    expRow->setSpacing(10);
    QLabel *lblExp = new QLabel("Ngày hết hạn áp dụng ưu tiên:", &dlg);
    lblExp->setStyleSheet("font-size: 13.5px; font-weight: 600; color: #0c2340;");
    QDateEdit *dtPriorityExpiry = new QDateEdit(&dlg);
    dtPriorityExpiry->setDisplayFormat("dd/MM/yyyy");
    dtPriorityExpiry->setCalendarPopup(true);
    dtPriorityExpiry->setMinimumDate(QDate::currentDate());
    dtPriorityExpiry->setMinimumHeight(34);
    dtPriorityExpiry->setMinimumWidth(160);
    QDate initExp = QDate::fromString(QString::fromStdString(target->getPriorityExpiryDate()), "dd/MM/yyyy");
    if (!initExp.isValid() || initExp < QDate::currentDate()) {
        initExp = QDate::currentDate().addYears(1);
    }
    dtPriorityExpiry->setDate(initExp);
    expRow->addWidget(lblExp);
    expRow->addWidget(dtPriorityExpiry);
    expRow->addStretch();
    root->addLayout(expRow);

    QHBoxLayout *btnRow = new QHBoxLayout();
    btnRow->addStretch();

    QPushButton *btnReject = new QPushButton("Từ chối", &dlg);
    btnReject->setMinimumHeight(36);
    btnReject->setCursor(Qt::PointingHandCursor);
    btnReject->setStyleSheet(
        "QPushButton { background-color: #fef2f2; color: #dc2626; font-weight: 600; padding: 0 18px; border: 1px solid #fecaca; border-radius: 10px; }"
        "QPushButton:hover { background-color: #fee2e2; }"
    );

    QPushButton *btnApprove = new QPushButton("Duyệt (Áp dụng -50%)", &dlg);
    btnApprove->setMinimumHeight(36);
    btnApprove->setCursor(Qt::PointingHandCursor);
    btnApprove->setStyleSheet(
        "QPushButton { background-color: #10b981; color: #ffffff; font-weight: 600; padding: 0 20px; border: none; border-radius: 10px; }"
        "QPushButton:hover { background-color: #059669; }"
    );

    QPushButton *btnClose = new QPushButton("Đóng", &dlg);
    btnClose->setMinimumHeight(36);
    btnClose->setCursor(Qt::PointingHandCursor);
    btnClose->setStyleSheet(
        "QPushButton { background-color: #ffffff; color: #46607c; font-weight: 600; padding: 0 16px; border: 1px solid #cbd5e1; border-radius: 10px; }"
        "QPushButton:hover { background-color: #f1f5f9; }"
    );

    btnRow->addWidget(btnClose);
    btnRow->addWidget(btnReject);
    btnRow->addWidget(btnApprove);
    root->addLayout(btnRow);

    connect(btnClose, &QPushButton::clicked, &dlg, &QDialog::reject);
    connect(btnApprove, &QPushButton::clicked, [&]() {
        QString expiryStr = dtPriorityExpiry->date().toString("dd/MM/yyyy");
        target->setPriorityStatus(PriorityStatus::APPROVED);
        target->setPriorityExpiryDate(expiryStr.toStdString());
        FileManager::saveAccounts(accMgr, accountFile);
        FileManager::saveAccounts(accMgr, accountAltFile);
        refreshAdminData();
        showModernAlert(&dlg, ModernDialogTone::Success, "Đã duyệt ưu tiên",
                        QString("Tài khoản %1 đã được duyệt giảm giá 50% đến hết ngày %2.").arg(username, expiryStr));
        dlg.accept();
    });
    connect(btnReject, &QPushButton::clicked, [&]() {
        target->setPriorityStatus(PriorityStatus::REJECTED);
        target->setPriorityExpiryDate("");
        FileManager::saveAccounts(accMgr, accountFile);
        FileManager::saveAccounts(accMgr, accountAltFile);
        refreshAdminData();
        showModernAlert(&dlg, ModernDialogTone::Info, "Đã từ chối",
                        QString("Đã từ chối hồ sơ ưu tiên của tài khoản %1.").arg(username));
        dlg.accept();
    });

    dlg.exec();
}

void MainWindow::updateUIPermissions() {
    if (!currentAccount) return;

    QString name = QString::fromStdString(currentAccount->getFullName());
    UserRole role = currentAccount->getRole();
    QString shortRole = (role == UserRole::ADMIN) ? "Admin" : (role == UserRole::STAFF) ? "Nhân viên" : "Hành khách";

    lblUserInfo->setText(
        QString("<span style='color:#0c2340; font-weight:600;'>%1</span> <span style='color:#46607c;'>· %2</span>")
            .arg(name, shortRole)
    );

    auto syncNavVis = [this](bool t0, bool t1, bool t2, bool t3, bool t4, const QString& label3) {
        bool vis[5] = {t0, t1, t2, t3, t4};
        for (int i = 0; i < 5 && i < topNavButtons.size(); i++) {
            if (topNavButtons[i]) {
                topNavButtons[i]->setVisible(vis[i]);
                if (i == 3 && !label3.isEmpty()) {
                    topNavButtons[i]->setText(label3);
                }
            }
        }
    };

    if (role == UserRole::ADMIN) {
        mainTabs->setTabText(3, "Quản trị");
        syncNavVis(true, true, true, true, true, "Quản trị");
        mainTabs->setTabVisible(0, true);
        mainTabs->setTabVisible(1, true);
        mainTabs->setTabVisible(2, true);
        mainTabs->setTabVisible(3, true);
        mainTabs->setTabVisible(4, true);

        mainTabs->setTabEnabled(0, true);
        mainTabs->setTabEnabled(1, true);
        mainTabs->setTabEnabled(2, true);
        mainTabs->setTabEnabled(3, true);
        mainTabs->setTabEnabled(4, true);

        if (btnNavAccounts) btnNavAccounts->show();
        if (btnNavPriority) btnNavPriority->show();
        if (btnPriority) btnPriority->hide();
        if (tblAdminRoutes) tblAdminRoutes->setColumnHidden(8, false);
        if (tblAdminBuses) tblAdminBuses->setColumnHidden(6, false);
        if (tblAdminAccounts) tblAdminAccounts->setColumnHidden(8, false);

        if (txtSearchPhone) {
            txtSearchPhone->setReadOnly(false);
            txtSearchPhone->clear();
            txtSearchPhone->setPlaceholderText("Nhập số điện thoại (để trống xem tất cả)...");
        }

        btnRegisterAcc->show();
        mainTabs->setCurrentIndex(3);
        syncTopNavSelection(3);
        if (skyHeroStack) skyHeroStack->setCurrentIndex(3);
        setAdminSubTab(0);
        refreshAdminData();
    } else if (role == UserRole::STAFF) {
        mainTabs->setTabText(3, "Tra cứu hệ thống");
        syncNavVis(true, true, true, true, false, "Tra cứu hệ thống");
        mainTabs->setTabVisible(0, true);
        mainTabs->setTabVisible(1, true);
        mainTabs->setTabVisible(2, true);
        mainTabs->setTabVisible(3, true);
        mainTabs->setTabVisible(4, false);

        mainTabs->setTabEnabled(0, true);
        mainTabs->setTabEnabled(1, true);
        mainTabs->setTabEnabled(2, true);
        mainTabs->setTabEnabled(3, true);
        mainTabs->setTabEnabled(4, false);

        if (btnNavAccounts) btnNavAccounts->hide();
        if (btnNavPriority) btnNavPriority->hide();
        if (btnPriority) btnPriority->hide();
        if (tblAdminRoutes) tblAdminRoutes->setColumnHidden(8, true);
        if (tblAdminBuses) tblAdminBuses->setColumnHidden(6, true);
        if (tblAdminAccounts) tblAdminAccounts->setColumnHidden(8, true);
        if (btnAddAdmin) btnAddAdmin->hide();
        if (btnRemoveAdmin) btnRemoveAdmin->hide();

        if (txtSearchPhone) {
            txtSearchPhone->setReadOnly(false);
            txtSearchPhone->clear();
            txtSearchPhone->setPlaceholderText("Nhập số điện thoại (để trống xem tất cả)...");
        }

        btnRegisterAcc->show();
        mainTabs->setCurrentIndex(0);
        syncTopNavSelection(0);
        if (skyHeroStack) skyHeroStack->setCurrentIndex(0);
        refreshCityRoutesTable();
    } else {
        syncNavVis(true, true, true, false, false, "");
        mainTabs->setTabVisible(0, true);
        mainTabs->setTabVisible(1, true);
        mainTabs->setTabVisible(2, true);
        mainTabs->setTabVisible(3, false);
        mainTabs->setTabVisible(4, false);

        mainTabs->setTabEnabled(0, true);
        mainTabs->setTabEnabled(1, true);
        mainTabs->setTabEnabled(2, true);
        mainTabs->setTabEnabled(3, false);
        mainTabs->setTabEnabled(4, false);

        std::string myPhone = resolveCurrentUserPhone();
        std::string fullName = currentAccount->getFullName();

        if (txtSearchPhone) {
            txtSearchPhone->setText(QString::fromStdString(myPhone));
            txtSearchPhone->setReadOnly(true);
            txtSearchPhone->setPlaceholderText("Số điện thoại tài khoản của bạn");
        }

        if (txtCityName) txtCityName->setText(QString::fromStdString(fullName));
        if (txtCityPhone) txtCityPhone->setText(QString::fromStdString(myPhone));
        if (txtInterName) txtInterName->setText(QString::fromStdString(fullName));
        if (txtInterPhone) txtInterPhone->setText(QString::fromStdString(myPhone));

        btnRegisterAcc->hide();
        updatePriorityButtonState();
        updateCityOrderSummary();
        updateIntercityBookingSummary();
        mainTabs->setCurrentIndex(0);
        syncTopNavSelection(0);
        if (skyHeroStack) skyHeroStack->setCurrentIndex(0);
        refreshCityRoutesTable();
    }
}

void MainWindow::onLogout() {
    currentAccount = nullptr;
    updatePriorityButtonState();
    updateCityOrderSummary();
    updateIntercityBookingSummary();
    lblLoginError->hide();
    txtLoginPass->clear();
    animateRootPageTransition(pageLogin);
}

void MainWindow::onOpenRegisterDialog() {
    showRegisterDialog();
}

void MainWindow::animateTabTransition(int index) {
    applyFadeInAnimation(mainTabs->widget(index), 240, 0.15);
}

void MainWindow::animateAdminSubTabTransition(int tabIndex) {
    applyFadeInAnimation(stackAdmin->widget(tabIndex), 220, 0.2);
}

void MainWindow::animateRootPageTransition(QWidget *targetPage) {
    if (!targetPage) return;
    rootStack->setCurrentWidget(targetPage);
    applyFadeInAnimation(targetPage, 280, 0.1);
}
