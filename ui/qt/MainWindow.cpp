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
#include <QFile>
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
    drawFrontBusVector(p, QRectF(1, 1, size - 2, size - 2), QColor("#3b82f6"));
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

static QIcon createGlyphIcon(const QString &glyph, const QColor &color = QColor("#64748b"), int size = 22) {
    QPixmap pix(size, size);
    pix.fill(Qt::transparent);
    QPainter p(&pix);
    p.setRenderHint(QPainter::Antialiasing);
    p.setRenderHint(QPainter::TextAntialiasing);
    QFont f("Segoe UI Emoji", 11);
    p.setFont(f);
    p.setPen(color);
    p.drawText(pix.rect(), Qt::AlignCenter, glyph);
    p.end();
    return QIcon(pix);
}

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
        "  border: 1.5px solid #cbd5e1;"
        "  border-radius: 8px;"
        "  padding: 0 34px 0 10px;"
        "  font-size: 13px;"
        "  background-color: #ffffff;"
        "  color: #1e293b;"
        "}"
        "QComboBox:focus, QComboBox:on {"
        "  border: 1.5px solid #0284c7;"
        "}"
        "QComboBox::drop-down {"
        "  subcontrol-origin: padding;"
        "  subcontrol-position: top right;"
        "  width: 32px;"
        "  border: none;"
        "  background: transparent;"
        "  border-top-right-radius: 8px;"
        "  border-bottom-right-radius: 8px;"
        "}"
        "QComboBox::drop-down:hover {"
        "  background-color: #f1f5f9;"
        "}"
        "QComboBox::down-arrow {"
        "  image: url(:/assets/chevron_down.png);"
        "  width: 13px;"
        "  height: 13px;"
        "}"
        "QComboBox QAbstractItemView {"
        "  background-color: #ffffff;"
        "  border: 1px solid #cbd5e1;"
        "  border-radius: 8px;"
        "  selection-background-color: #e0f2fe;"
        "  selection-color: #0369a1;"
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
    tbl->setStyleSheet(QString(
        "QTableWidget {"
        "  background-color: #ffffff;"
        "  alternate-background-color: #f0f9ff;"
        "  gridline-color: #f1f5f9;"
        "  border: 1px solid #e2e8f0;"
        "  border-radius: 8px;"
        "  font-size: %1px;"
        "  color: #1e293b;"
        "  selection-background-color: #e0f2fe;"
        "  selection-color: #0369a1;"
        "}"
        "QHeaderView::section {"
        "  background-color: #f8fafc;"
        "  color: #334155;"
        "  font-weight: 700;"
        "  font-size: %2px;"
        "  border: none;"
        "  border-bottom: 2px solid #e2e8f0;"
        "  padding: 9px 12px;"
        "}"
        "QTableWidget::item {"
        "  padding: 7px 10px;"
        "  border-bottom: 1px solid #f1f5f9;"
        "}"
    ).arg(px).arg(qMax(10, px - 1)));
    tbl->resizeRowsToContents();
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
    QPushButton *btn = new QPushButton("⛶ Phóng to bảng", parent);
    btn->setCursor(Qt::PointingHandCursor);
    btn->setToolTip("Mở bảng ở cửa sổ lớn (có thể phóng to toàn màn hình và chỉnh cỡ chữ)");
    btn->setStyleSheet(
        "QPushButton {"
        "  background-color: #eff6ff;"
        "  color: #0284c7;"
        "  border: 1px solid #bae6fd;"
        "  border-radius: 6px;"
        "  font-size: 12px;"
        "  font-weight: 600;"
        "  padding: 5px 12px;"
        "}"
        "QPushButton:hover { background-color: #dbeafe; border-color: #7dd3fc; }"
    );
    return btn;
}

static void showExpandedTableDialog(QWidget *parent, QTableWidget *sourceTable, const QString &title) {
    if (!sourceTable) return;

    QDialog dlg(parent);
    dlg.setWindowTitle(title + " - Chế độ xem phóng to");
    dlg.setWindowFlags(Qt::Window | Qt::WindowMinimizeButtonHint | Qt::WindowMaximizeButtonHint | Qt::WindowCloseButtonHint);
    dlg.resize(1180, 720);
    dlg.setStyleSheet("QDialog { background-color: #f8fafc; }");

    QVBoxLayout *mainLay = new QVBoxLayout(&dlg);
    mainLay->setContentsMargins(16, 14, 16, 14);
    mainLay->setSpacing(10);

    // Thanh công cụ trên cùng
    QHBoxLayout *topBar = new QHBoxLayout();
    topBar->setSpacing(8);

    QLabel *lblTitle = new QLabel("📋 " + title, &dlg);
    lblTitle->setStyleSheet("font-size: 16px; font-weight: 700; color: #0f172a;");
    topBar->addWidget(lblTitle);
    topBar->addStretch(1);

    QLineEdit *txtFilter = new QLineEdit(&dlg);
    txtFilter->setPlaceholderText("🔍 Lọc nhanh trong bảng...");
    txtFilter->setFixedWidth(250);
    txtFilter->setStyleSheet("QLineEdit { height: 32px; padding: 0 10px; border: 1.5px solid #cbd5e1; border-radius: 6px; background: #ffffff; font-size: 13px; } QLineEdit:focus { border-color: #0284c7; }");
    topBar->addWidget(txtFilter);

    QString zoomBtnStyle =
        "QPushButton { background-color: #ffffff; color: #334155; border: 1.5px solid #cbd5e1; border-radius: 6px; font-weight: 700; font-size: 12px; padding: 5px 11px; }"
        "QPushButton:hover { background-color: #f1f5f9; border-color: #94a3b8; }";

    QPushButton *btnZoomOut = new QPushButton("A-", &dlg);
    btnZoomOut->setCursor(Qt::PointingHandCursor);
    btnZoomOut->setStyleSheet(zoomBtnStyle);

    QPushButton *btnZoomReset = new QPushButton("100%", &dlg);
    btnZoomReset->setCursor(Qt::PointingHandCursor);
    btnZoomReset->setStyleSheet(zoomBtnStyle);

    QPushButton *btnZoomIn = new QPushButton("A+", &dlg);
    btnZoomIn->setCursor(Qt::PointingHandCursor);
    btnZoomIn->setStyleSheet(zoomBtnStyle);

    QPushButton *btnMaximize = new QPushButton("⛶ Toàn màn hình", &dlg);
    btnMaximize->setCursor(Qt::PointingHandCursor);
    btnMaximize->setStyleSheet(
        "QPushButton { background-color: #0284c7; color: #ffffff; border: none; border-radius: 6px; font-weight: 700; font-size: 12px; padding: 6px 14px; }"
        "QPushButton:hover { background-color: #0369a1; }"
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
    zoomTbl->verticalHeader()->setVisible(false);
    zoomTbl->setEditTriggers(QAbstractItemView::NoEditTriggers);
    zoomTbl->setSelectionBehavior(QAbstractItemView::SelectRows);
    zoomTbl->setAlternatingRowColors(true);
    zoomTbl->setWordWrap(true);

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

    int destRow = 0;
    for (int r = 0; r < sourceTable->rowCount(); r++) {
        if (sourceTable->isRowHidden(r)) continue;
        zoomTbl->insertRow(destRow);
        for (int dc = 0; dc < colMap.size(); dc++) {
            int sc = colMap[dc];
            QTableWidgetItem *srcItem = sourceTable->item(r, sc);
            QTableWidgetItem *newItem = nullptr;
            if (srcItem && !srcItem->text().isEmpty()) {
                newItem = new QTableWidgetItem(srcItem->text());
                newItem->setTextAlignment(static_cast<Qt::Alignment>(srcItem->textAlignment()));
                newItem->setFont(srcItem->font());
                newItem->setForeground(srcItem->foreground());
            } else if (QWidget *cw = sourceTable->cellWidget(r, sc)) {
                QLabel *badgeLbl = cw->findChild<QLabel*>();
                if (badgeLbl) {
                    newItem = new QTableWidgetItem(badgeLbl->text());
                    newItem->setTextAlignment(Qt::AlignCenter);
                    QFont f = newItem->font();
                    f.setBold(true);
                    newItem->setFont(f);
                } else {
                    newItem = new QTableWidgetItem("");
                }
            } else {
                newItem = new QTableWidgetItem("");
            }
            zoomTbl->setItem(destRow, dc, newItem);
        }
        destRow++;
    }

    applyTableFontSize(zoomTbl, 15);
    installTableZoom(zoomTbl);
    zoomTbl->horizontalHeader()->setSectionResizeMode(QHeaderView::Interactive);
    zoomTbl->resizeColumnsToContents();
    if (zoomTbl->columnCount() > 1) {
        zoomTbl->horizontalHeader()->setStretchLastSection(true);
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
        zoomTbl->resizeColumnsToContents();
    });
    QObject::connect(btnZoomReset, &QPushButton::clicked, [zoomTbl]() {
        applyTableFontSize(zoomTbl, 15);
        zoomTbl->resizeColumnsToContents();
    });
    QObject::connect(btnZoomIn, &QPushButton::clicked, [zoomTbl]() {
        applyTableFontSize(zoomTbl, zoomTbl->property("zoomFontPx").toInt() + 2);
        zoomTbl->resizeColumnsToContents();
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
        setFont(QFont("Segoe UI", 10));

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

QWidget* MainWindow::createActionWidget(const QString& itemId, bool isRoute) {
    QWidget *w = new QWidget();
    QHBoxLayout *lay = new QHBoxLayout(w);
    lay->setContentsMargins(4, 2, 4, 2);
    lay->setSpacing(6);
    lay->setAlignment(Qt::AlignCenter);

    QPushButton *btnEdit = new QPushButton("✏️", w);
    btnEdit->setToolTip("Chỉnh sửa");
    btnEdit->setCursor(Qt::PointingHandCursor);
    btnEdit->setFixedSize(28, 28);
    btnEdit->setStyleSheet("QPushButton { background-color: #fff7ed; border: 1px solid #fed7aa; border-radius: 4px; font-size: 12px; } QPushButton:hover { background-color: #ffedd5; }");

    QPushButton *btnDel = new QPushButton("🗑️", w);
    btnDel->setToolTip("Xóa");
    btnDel->setCursor(Qt::PointingHandCursor);
    btnDel->setFixedSize(28, 28);
    btnDel->setStyleSheet("QPushButton { background-color: #fef2f2; border: 1px solid #fecaca; border-radius: 4px; font-size: 12px; } QPushButton:hover { background-color: #fee2e2; }");

    lay->addWidget(btnEdit);
    lay->addWidget(btnDel);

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
    QWidget *w = new QWidget();
    QHBoxLayout *lay = new QHBoxLayout(w);
    lay->setContentsMargins(4, 2, 4, 2);
    lay->setSpacing(6);
    lay->setAlignment(Qt::AlignCenter);

    QPushButton *btnEdit = new QPushButton("✏️", w);
    btnEdit->setToolTip("Chỉnh sửa tài khoản");
    btnEdit->setCursor(Qt::PointingHandCursor);
    btnEdit->setFixedSize(28, 28);
    btnEdit->setStyleSheet("QPushButton { background-color: #fff7ed; border: 1px solid #fed7aa; border-radius: 4px; font-size: 12px; } QPushButton:hover { background-color: #ffedd5; }");

    QPushButton *btnDel = new QPushButton("🗑️", w);
    btnDel->setToolTip("Xóa tài khoản");
    btnDel->setCursor(Qt::PointingHandCursor);
    btnDel->setFixedSize(28, 28);
    btnDel->setStyleSheet("QPushButton { background-color: #fef2f2; border: 1px solid #fecaca; border-radius: 4px; font-size: 12px; } QPushButton:hover { background-color: #fee2e2; }");

    lay->addWidget(btnEdit);
    lay->addWidget(btnDel);

    connect(btnEdit, &QPushButton::clicked, [this, username]() { onEditAccountDirect(username); });
    connect(btnDel, &QPushButton::clicked, [this, username]() { onDeleteAccountDirect(username); });

    return w;
}

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent), currentAccount(nullptr), selectedSeat(-1),
      lblCityTicketRule(nullptr), txtScanTicketId(nullptr), cbScanRouteId(nullptr), btnScanTicket(nullptr),
      tblAdminAccounts(nullptr), currentAdminTab(0),
      btnNavRoutes(nullptr), btnNavBuses(nullptr), btnNavDrivers(nullptr), btnNavAccounts(nullptr),
      txtSearchAdmin(nullptr), btnAddAdmin(nullptr), btnRemoveAdmin(nullptr),
      stackAdmin(nullptr), lblAdminFooter(nullptr) {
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
        "font-size: 23px; font-weight: 700; color: #0e3a67; "
        "border: none; background: transparent;"
    );
    formLay->addWidget(lblFormTitle);

    formLay->addSpacing(6);

    QLabel *lblSubtitle = new QLabel("Vui lòng nhập thông tin tài khoản của bạn", card);
    lblSubtitle->setAlignment(Qt::AlignCenter);
    lblSubtitle->setStyleSheet(
        "font-size: 13px; font-weight: 400; color: #64748b; "
        "border: none; background: transparent;"
    );
    formLay->addWidget(lblSubtitle);

    formLay->addSpacing(26);

    const QString inputStyle =
        "QLineEdit {"
        "  padding: 0px 10px;"
        "  font-size: 14px;"
        "  border: 1.5px solid #dbe4f0;"
        "  border-radius: 10px;"
        "  background-color: #ffffff;"
        "  color: #1e293b;"
        "}"
        "QLineEdit:focus {"
        "  border: 1.5px solid #4b91ea;"
        "  background-color: #ffffff;"
        "}";

    txtLoginUser = new QLineEdit(card);
    txtLoginUser->setFixedHeight(46);
    txtLoginUser->setPlaceholderText("Tên đăng nhập");
    txtLoginUser->addAction(createUserOutlineIcon(), QLineEdit::LeadingPosition);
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
        "border-radius: 8px; padding: 7px 10px; font-weight: 600; font-size: 12px; margin-bottom: 4px;"
    );
    lblLoginError->hide();
    formLay->addWidget(lblLoginError);

    formLay->addSpacing(8);

    QPushButton *btnLogin = new QPushButton(QString::fromUtf8("Đăng nhập  \u2192"), card);
    btnLogin->setFixedHeight(46);
    btnLogin->setCursor(Qt::PointingHandCursor);
    btnLogin->setStyleSheet(
        "QPushButton {"
        "  background: qlineargradient(x1:0, y1:0, x2:1, y2:0, stop:0 #4b91ea, stop:1 #5ea3f8);"
        "  color: #ffffff;"
        "  font-size: 15px;"
        "  font-weight: 700;"
        "  border-radius: 10px;"
        "  border: none;"
        "}"
        "QPushButton:hover {"
        "  background: qlineargradient(x1:0, y1:0, x2:1, y2:0, stop:0 #3b82f6, stop:1 #4f96f2);"
        "}"
        "QPushButton:pressed { background: #2563eb; }"
    );
    formLay->addWidget(btnLogin);

    formLay->addSpacing(16);

    QHBoxLayout *linkRow = new QHBoxLayout();
    linkRow->setContentsMargins(0, 0, 0, 0);
    linkRow->setSpacing(10);
    linkRow->addStretch(1);

    const QString linkStyle =
        "QPushButton { background: transparent; border: none; color: #3b82f6; font-size: 13px; font-weight: 500; padding: 2px 4px; }"
        "QPushButton:hover { color: #1d4ed8; text-decoration: underline; }";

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
    LoginBackgroundWidget *page = new LoginBackgroundWidget(this);
    QVBoxLayout *outerLayout = new QVBoxLayout(page);
    outerLayout->setContentsMargins(12, 10, 12, 10);

    QFrame *cardContainer = new QFrame(page);
    cardContainer->setObjectName("mainCardContainer");
    cardContainer->setStyleSheet(
        "QFrame#mainCardContainer {"
        "  background-color: rgba(255, 255, 255, 0.96);"
        "  border: 1px solid #bfdbfe;"
        "  border-radius: 12px;"
        "}"
    );

    QGraphicsDropShadowEffect *cardShadow = new QGraphicsDropShadowEffect(cardContainer);
    cardShadow->setBlurRadius(24);
    cardShadow->setOffset(0, 4);
    cardShadow->setColor(QColor(15, 23, 42, 50));
    cardContainer->setGraphicsEffect(cardShadow);

    QVBoxLayout *mainLayout = new QVBoxLayout(cardContainer);
    mainLayout->setContentsMargins(14, 10, 14, 12);
    mainLayout->setSpacing(8);

    QLabel *headerLabel = new QLabel("DANABUS - HỆ THỐNG QUẢN LÝ VÀ ĐẶT VÉ XE BUS ĐÀ NẴNG (PBL2)", cardContainer);
    headerLabel->setAlignment(Qt::AlignCenter);
    headerLabel->setStyleSheet("font-size: 16px; font-weight: 800; color: #0f172a; padding: 4px; background: transparent; letter-spacing: 0.5px;");
    mainLayout->addWidget(headerLabel);

    lblMenuBanner = new QLabel(cardContainer);
    lblMenuBanner->setAlignment(Qt::AlignCenter);
    lblMenuBanner->setStyleSheet("font-size: 13px; font-weight: bold; padding: 7px 14px; border-radius: 6px; border: 1px solid #fecaca; background: #fee2e2; color: #dc2626;");
    mainLayout->addWidget(lblMenuBanner);

    QFrame *userBarFrame = new QFrame(cardContainer);
    userBarFrame->setStyleSheet("QFrame { background-color: #ffffff; border: 1px solid #e2e8f0; border-radius: 8px; }");
    QHBoxLayout *userBarLayout = new QHBoxLayout(userBarFrame);
    userBarLayout->setContentsMargins(14, 7, 14, 7);
    userBarLayout->setSpacing(10);

    lblUserInfo = new QLabel("Chưa đăng nhập", userBarFrame);
    lblUserInfo->setStyleSheet("font-size: 13px; color: #334155; border: none; background: transparent;");

    btnRegisterAcc = new QPushButton("Đăng ký tài khoản", userBarFrame);
    btnRegisterAcc->setCursor(Qt::PointingHandCursor);
    btnRegisterAcc->setStyleSheet("QPushButton { background: qlineargradient(x1:0, y1:0, x2:1, y2:0, stop:0 #10b981, stop:1 #059669); color: white; font-weight: bold; font-size: 12px; padding: 7px 16px; border-radius: 6px; border: none; } QPushButton:hover { background: #047857; }");

    btnLogout = new QPushButton("Đăng xuất (Về đăng nhập)", userBarFrame);
    btnLogout->setCursor(Qt::PointingHandCursor);
    btnLogout->setStyleSheet("QPushButton { background: qlineargradient(x1:0, y1:0, x2:1, y2:0, stop:0 #f97316, stop:1 #ea580c); color: white; font-weight: bold; font-size: 12px; padding: 7px 16px; border-radius: 6px; border: none; } QPushButton:hover { background: #c2410c; }");

    userBarLayout->addWidget(lblUserInfo, 1);
    userBarLayout->addWidget(btnRegisterAcc);
    userBarLayout->addWidget(btnLogout);
    mainLayout->addWidget(userBarFrame);

    connect(btnRegisterAcc, &QPushButton::clicked, this, &MainWindow::onOpenRegisterDialog);
    connect(btnLogout, &QPushButton::clicked, this, &MainWindow::onLogout);

    mainTabs = new QTabWidget(cardContainer);
    mainTabs->setStyleSheet(
        "QTabWidget::pane {"
        "  border: 1px solid #e2e8f0;"
        "  background: #ffffff;"
        "  border-radius: 8px;"
        "  top: -1px;"
        "}"
        "QTabBar::tab {"
        "  background: #f8fafc;"
        "  color: #475569;"
        "  font-size: 13px;"
        "  font-weight: bold;"
        "  padding: 9px 18px;"
        "  margin-right: 4px;"
        "  border: 1px solid #e2e8f0;"
        "  border-bottom: none;"
        "  border-top-left-radius: 6px;"
        "  border-top-right-radius: 6px;"
        "}"
        "QTabBar::tab:selected {"
        "  background: #0284c7;"
        "  color: #ffffff;"
        "  border: 1px solid #0284c7;"
        "  border-bottom: none;"
        "}"
        "QTabBar::tab:hover:!selected {"
        "  background: #eff6ff;"
        "  color: #0284c7;"
        "}"
    );

    mainTabs->addTab(createCityBusTab(), "1. Xe Bus Nội Đô (DanaBus)");
    mainTabs->addTab(createIntercityBusTab(), "2. Xe Bus Liên Tỉnh (Chọn Ghế)");
    mainTabs->addTab(createLookupCancelTab(), "3. Tra Cứu - Quét & Hủy Vé");
    mainTabs->addTab(createAdminManageTab(), "4. Quản Trị - Tuyến, Xe, Tài Xế");
    mainTabs->addTab(createAdminStatsTab(), "5. Quản Trị - Thống Kê, Báo Cáo");

    mainLayout->addWidget(mainTabs, 1);

    connect(mainTabs, &QTabWidget::currentChanged, [this](int index) {
        if (index == 0) refreshCityRoutesTable();
        else if (index == 1) refreshIntercityTripsCombo();
        else if (index == 2) {
            refreshScanRoutesCombo();
            onSearchPhone();
        }
        else if (index == 3) refreshAdminData();
        else if (index == 4) refreshAnalyticsData();

        animateTabTransition(index);
    });

    outerLayout->addWidget(cardContainer);
    return page;
}

QWidget* MainWindow::createCityBusTab() {
    QWidget *tab = new QWidget();
    QHBoxLayout *layout = new QHBoxLayout(tab);
    layout->setContentsMargins(16, 12, 16, 16);
    layout->setSpacing(16);

    QGroupBox *boxRoutes = new QGroupBox("Danh sách tuyến xe bus nội đô (Trợ giá DanaBus)");
    boxRoutes->setStyleSheet(
        "QGroupBox {"
        "  background-color: #ffffff;"
        "  border: 1px solid #e2e8f0;"
        "  border-radius: 10px;"
        "  font-size: 14px;"
        "  font-weight: bold;"
        "  color: #1e293b;"
        "  margin-top: 10px;"
        "  padding-top: 14px;"
        "}"
        "QGroupBox::title {"
        "  subcontrol-origin: margin;"
        "  subcontrol-position: top left;"
        "  left: 14px;"
        "  padding: 0 4px;"
        "}"
    );
    QVBoxLayout *routeLayout = new QVBoxLayout(boxRoutes);
    routeLayout->setContentsMargins(14, 16, 14, 14);
    routeLayout->setSpacing(10);

    QHBoxLayout *routeTopLay = new QHBoxLayout();
    txtSearchCityRoute = new QLineEdit();
    txtSearchCityRoute->setPlaceholderText("Tìm kiếm tuyến nội đô... 🔍");
    txtSearchCityRoute->setStyleSheet("QLineEdit { padding: 7px 12px; font-size: 13px; border: 1.5px solid #cbd5e1; border-radius: 6px; background-color: #ffffff; color: #1e293b; } QLineEdit:focus { border-color: #0284c7; }");
    routeTopLay->addWidget(txtSearchCityRoute, 1);

    QLabel *lblDanaBadge = new QLabel("🚌 8 Tuyến Trợ Giá DanaBus");
    lblDanaBadge->setStyleSheet("background-color: #e0f2fe; color: #0284c7; font-weight: bold; font-size: 12px; padding: 6px 14px; border-radius: 12px;");
    routeTopLay->addWidget(lblDanaBadge);

    QPushButton *btnExpandCityRoutes = createExpandTableButton(boxRoutes);
    connect(btnExpandCityRoutes, &QPushButton::clicked, [this]() {
        showExpandedTableDialog(this, tblCityRoutes, "Danh sách tuyến xe bus nội đô (DanaBus)");
    });
    routeTopLay->addWidget(btnExpandCityRoutes);
    routeLayout->addLayout(routeTopLay);

    tblCityRoutes = new QTableWidget();
    installTableZoom(tblCityRoutes);
    tblCityRoutes->verticalHeader()->setVisible(false);
    tblCityRoutes->setColumnCount(8);
    tblCityRoutes->setHorizontalHeaderLabels({"Mã tuyến", "Tên tuyến", "Điểm đi", "Điểm đến", "Giờ khởi hành", "Giờ kết thúc", "Cự ly", "Giá vé niêm yết"});
    tblCityRoutes->setTextElideMode(Qt::ElideNone);
    tblCityRoutes->setWordWrap(true);
    tblCityRoutes->setEditTriggers(QAbstractItemView::NoEditTriggers);
    tblCityRoutes->setSelectionBehavior(QAbstractItemView::SelectRows);
    tblCityRoutes->setAlternatingRowColors(true);
    tblCityRoutes->setStyleSheet(
        "QTableWidget {"
        "  background-color: #ffffff;"
        "  alternate-background-color: #f0f9ff;"
        "  gridline-color: #f1f5f9;"
        "  border: 1px solid #e2e8f0;"
        "  border-radius: 8px;"
        "  font-size: 13px;"
        "  color: #1e293b;"
        "  selection-background-color: #e0f2fe;"
        "  selection-color: #0369a1;"
        "}"
        "QHeaderView::section {"
        "  background-color: #f8fafc;"
        "  color: #334155;"
        "  font-weight: 700;"
        "  font-size: 12px;"
        "  border: none;"
        "  border-bottom: 2px solid #e2e8f0;"
        "  padding: 10px 12px;"
        "}"
        "QTableWidget::item {"
        "  padding: 8px 10px;"
        "  border-bottom: 1px solid #f1f5f9;"
        "}"
    );
    tblCityRoutes->horizontalHeader()->setSectionResizeMode(QHeaderView::Interactive);
    tblCityRoutes->setColumnWidth(0, 90);
    tblCityRoutes->horizontalHeader()->setSectionResizeMode(1, QHeaderView::Stretch);
    tblCityRoutes->horizontalHeader()->setSectionResizeMode(2, QHeaderView::Stretch);
    tblCityRoutes->horizontalHeader()->setSectionResizeMode(3, QHeaderView::Stretch);
    tblCityRoutes->setColumnWidth(4, 125);
    tblCityRoutes->setColumnWidth(5, 125);
    tblCityRoutes->setColumnWidth(6, 85);
    tblCityRoutes->setColumnWidth(7, 135);
    routeLayout->addWidget(tblCityRoutes, 1);

    QHBoxLayout *routeFooter = new QHBoxLayout();
    QLabel *lblRouteFooter = new QLabel("Hiển thị các tuyến xe buýt nội thành Đà Nẵng");
    lblRouteFooter->setStyleSheet("color: #64748b; font-size: 12px; font-weight: 500;");
    routeFooter->addWidget(lblRouteFooter);
    routeFooter->addStretch();
    QPushButton *btnPPrev = new QPushButton("<");
    btnPPrev->setFixedSize(26, 26);
    btnPPrev->setStyleSheet("QPushButton { background-color: #ffffff; border: 1px solid #cbd5e1; border-radius: 4px; color: #64748b; font-weight: bold; } QPushButton:hover { background-color: #f1f5f9; }");
    QPushButton *btnP1 = new QPushButton("1");
    btnP1->setFixedSize(26, 26);
    btnP1->setStyleSheet("QPushButton { background-color: #0284c7; border: 1px solid #0284c7; border-radius: 4px; color: #ffffff; font-weight: bold; }");
    QPushButton *btnPNext = new QPushButton(">");
    btnPNext->setFixedSize(26, 26);
    btnPNext->setStyleSheet("QPushButton { background-color: #ffffff; border: 1px solid #cbd5e1; border-radius: 4px; color: #64748b; font-weight: bold; } QPushButton:hover { background-color: #f1f5f9; }");
    routeFooter->addWidget(btnPPrev);
    routeFooter->addWidget(btnP1);
    routeFooter->addWidget(btnPNext);
    routeLayout->addLayout(routeFooter);

    layout->addWidget(boxRoutes, 1);

    QGroupBox *boxBooking = new QGroupBox("Thông tin đặt vé nội đô");
    boxBooking->setMinimumWidth(380);
    boxBooking->setMaximumWidth(430);
    boxBooking->setStyleSheet(
        "QGroupBox {"
        "  background-color: #ffffff;"
        "  border: 1px solid #cbd5e1;"
        "  border-radius: 10px;"
        "  font-size: 14px;"
        "  font-weight: bold;"
        "  color: #0f172a;"
        "  margin-top: 10px;"
        "  padding-top: 14px;"
        "}"
        "QGroupBox::title {"
        "  subcontrol-origin: margin;"
        "  subcontrol-position: top left;"
        "  left: 14px;"
        "  padding: 0 4px;"
        "}"
    );
    QVBoxLayout *boxBookingOuterLay = new QVBoxLayout(boxBooking);
    boxBookingOuterLay->setContentsMargins(6, 10, 6, 6);
    QScrollArea *bookScroll = new QScrollArea(boxBooking);
    bookScroll->setWidgetResizable(true);
    bookScroll->setFrameShape(QFrame::NoFrame);
    bookScroll->setStyleSheet("QScrollArea { background: transparent; border: none; }");
    QWidget *bookContent = new QWidget();
    bookContent->setStyleSheet("background: transparent;");
    QVBoxLayout *bookLayout = new QVBoxLayout(bookContent);
    bookLayout->setContentsMargins(12, 8, 12, 12);
    bookLayout->setSpacing(10);
    bookScroll->setWidget(bookContent);
    boxBookingOuterLay->addWidget(bookScroll);

    lblCityPriceBanner = new QLabel("Giá vé áp dụng: 6.000 VNĐ / Lượt (Đồng giá)");
    lblCityPriceBanner->setWordWrap(true);
    lblCityPriceBanner->setAlignment(Qt::AlignCenter);
    lblCityPriceBanner->setStyleSheet(
        "font-size: 14px; font-weight: bold; color: #b45309; padding: 10px 12px; "
        "background: qlineargradient(x1:0, y1:0, x2:1, y2:0, stop:0 #fffbeb, stop:1 #fef3c7); border: 1.5px solid #fde68a; border-radius: 8px;"
    );
    bookLayout->addWidget(lblCityPriceBanner);

    QLabel *lblRoute = new QLabel("Chọn mã tuyến xe:");
    lblRoute->setStyleSheet("font-size: 13px; font-weight: 500; color: #334155;");
    bookLayout->addWidget(lblRoute);

    cbCityRouteId = new QComboBox();
    configureModernCombo(cbCityRouteId, 36, 14);
    bookLayout->addWidget(cbCityRouteId);

    QHBoxLayout *layCityTimes = new QHBoxLayout();
    layCityTimes->setSpacing(10);

    QVBoxLayout *layCityDep = new QVBoxLayout();
    layCityDep->setSpacing(4);
    QLabel *lblCityDep = new QLabel("Giờ khởi hành:");
    lblCityDep->setStyleSheet("font-size: 12.5px; font-weight: 600; color: #334155;");
    txtCityDepTime = new QLineEdit("05:30");
    txtCityDepTime->setPlaceholderText("VD: 05:30");
    txtCityDepTime->addAction(createGlyphIcon("🕒"), QLineEdit::LeadingPosition);
    txtCityDepTime->setStyleSheet("QLineEdit { height: 38px; border: 1.5px solid #cbd5e1; border-radius: 6px; padding: 0 8px; font-size: 13px; font-weight: bold; background-color: #ffffff; color: #1d4ed8; } QLineEdit:focus { border-color: #0284c7; }");
    layCityDep->addWidget(lblCityDep);
    layCityDep->addWidget(txtCityDepTime);

    QVBoxLayout *layCityArr = new QVBoxLayout();
    layCityArr->setSpacing(4);
    QLabel *lblCityArr = new QLabel("Giờ kết thúc:");
    lblCityArr->setStyleSheet("font-size: 12.5px; font-weight: 600; color: #334155;");
    txtCityArrTime = new QLineEdit("21:00");
    txtCityArrTime->setPlaceholderText("VD: 21:00");
    txtCityArrTime->addAction(createGlyphIcon("🏁"), QLineEdit::LeadingPosition);
    txtCityArrTime->setStyleSheet("QLineEdit { height: 38px; border: 1.5px solid #cbd5e1; border-radius: 6px; padding: 0 8px; font-size: 13px; font-weight: bold; background-color: #ffffff; color: #b45309; } QLineEdit:focus { border-color: #0284c7; }");
    layCityArr->addWidget(lblCityArr);
    layCityArr->addWidget(txtCityArrTime);

    layCityTimes->addLayout(layCityDep);
    layCityTimes->addLayout(layCityArr);
    bookLayout->addLayout(layCityTimes);

    QLabel *lblType = new QLabel("Loại vé xe bus (Theo thời hạn sử dụng):");
    lblType->setStyleSheet("font-size: 13px; font-weight: 500; color: #334155;");
    bookLayout->addWidget(lblType);

    cbCityTicketType = new QComboBox();
    cbCityTicketType->addItem("🎫 Vé lượt (6.000 đ | 1 lượt)", 0);
    cbCityTicketType->addItem("📅 Vé tháng đơn tuyến (130.000 đ | 30 ngày)", 1);
    cbCityTicketType->addItem("🌐 Vé tháng liên tuyến (200.000 đ | 30 ngày)", 2);
    configureModernCombo(cbCityTicketType, 36, 14);
    bookLayout->addWidget(cbCityTicketType);

    lblCityTicketRule = new QLabel("ℹ️ Đồng giá 6.000 VNĐ bất kể trạm lên/xuống. Có giá trị 1 lần lên xe trên tuyến đã chọn và hết hạn cuối ngày mua.");
    lblCityTicketRule->setWordWrap(true);
    lblCityTicketRule->setStyleSheet(
        "background-color: #f0f9ff; color: #0369a1; border: 1px solid #bae6fd; "
        "border-radius: 6px; padding: 7px 10px; font-size: 11.5px; font-weight: 500;"
    );
    bookLayout->addWidget(lblCityTicketRule);

    QLabel *lblName = new QLabel("Họ và tên hành khách:");
    lblName->setStyleSheet("font-size: 13px; font-weight: 500; color: #334155;");
    bookLayout->addWidget(lblName);

    txtCityName = new QLineEdit();
    txtCityName->setPlaceholderText("Nhập họ và tên hành khách...");
    txtCityName->addAction(createGlyphIcon("👤"), QLineEdit::LeadingPosition);
    txtCityName->setStyleSheet("QLineEdit { height: 38px; border: 1.5px solid #cbd5e1; border-radius: 6px; padding: 0 8px; font-size: 13px; background-color: #ffffff; } QLineEdit:focus { border-color: #0284c7; }");
    bookLayout->addWidget(txtCityName);

    QLabel *lblPhone = new QLabel("Số điện thoại liên hệ (* 10 chữ số):");
    lblPhone->setStyleSheet("font-size: 13px; font-weight: 500; color: #334155;");
    bookLayout->addWidget(lblPhone);

    txtCityPhone = new QLineEdit();
    txtCityPhone->setMaxLength(10);
    txtCityPhone->setValidator(new QRegularExpressionValidator(QRegularExpression("^[0-9]{0,10}$"), this));
    txtCityPhone->setPlaceholderText("Nhập số điện thoại (10 chữ số, VD: 0905123456)...");
    txtCityPhone->addAction(createGlyphIcon("📞"), QLineEdit::LeadingPosition);
    txtCityPhone->setStyleSheet("QLineEdit { height: 38px; border: 1.5px solid #cbd5e1; border-radius: 6px; padding: 0 8px; font-size: 13px; background-color: #ffffff; } QLineEdit:focus { border-color: #0284c7; }");
    bookLayout->addWidget(txtCityPhone);

    btnBookCity = new QPushButton("🎫  XÁC NHẬN ĐẶT VÉ NỘI ĐÔ");
    btnBookCity->setCursor(Qt::PointingHandCursor);
    btnBookCity->setStyleSheet(
        "QPushButton {"
        "  background: qlineargradient(x1:0, y1:0, x2:1, y2:0, stop:0 #0284c7, stop:1 #0369a1);"
        "  color: #ffffff;"
        "  font-weight: bold;"
        "  font-size: 14px;"
        "  height: 44px;"
        "  border-radius: 7px;"
        "  border: none;"
        "}"
        "QPushButton:hover { background: #0369a1; }"
        "QPushButton:pressed { background: #075985; }"
    );
    bookLayout->addWidget(btnBookCity);
    bookLayout->addStretch();

    layout->addWidget(boxBooking);

    connect(cbCityTicketType, QOverload<int>::of(&QComboBox::currentIndexChanged), [this](int idx) {
        if (idx == 0) {
            lblCityPriceBanner->setText("Giá vé áp dụng: 6.000 VNĐ / Lượt (Đồng giá)");
            if (lblCityTicketRule) {
                lblCityTicketRule->setText("ℹ️ Đồng giá 6.000 VNĐ bất kể trạm lên/xuống. Có giá trị 1 lần lên xe trên tuyến đã chọn và hết hạn cuối ngày mua.");
            }
            cbCityRouteId->setEnabled(true);
            if (txtCityDepTime) txtCityDepTime->setEnabled(true);
            if (txtCityArrTime) txtCityArrTime->setEnabled(true);
            updateCityRouteHoursDisplay(cbCityRouteId->currentData().toString().toStdString());
        } else if (idx == 1) {
            lblCityPriceBanner->setText("Giá vé áp dụng: 130.000 VNĐ / 30 ngày (Đơn tuyến)");
            if (lblCityTicketRule) {
                lblCityTicketRule->setText("ℹ️ Không giới hạn số lượt trong 30 ngày. Chỉ quét được trên đúng 1 mã tuyến cố định mà khách đã đăng ký.");
            }
            cbCityRouteId->setEnabled(true);
            if (txtCityDepTime) txtCityDepTime->setEnabled(true);
            if (txtCityArrTime) txtCityArrTime->setEnabled(true);
            updateCityRouteHoursDisplay(cbCityRouteId->currentData().toString().toStdString());
        } else if (idx == 2) {
            lblCityPriceBanner->setText("Giá vé áp dụng: 200.000 VNĐ / 30 ngày (Liên tuyến)");
            if (lblCityTicketRule) {
                lblCityTicketRule->setText("ℹ️ Không giới hạn số lượt trong 30 ngày. Quét được trên toàn bộ các tuyến buýt nội thành thuộc hệ thống.");
            }
            cbCityRouteId->setEnabled(false);
            if (txtCityDepTime) { txtCityDepTime->setText("05:30"); txtCityDepTime->setEnabled(false); }
            if (txtCityArrTime) { txtCityArrTime->setText("21:00"); txtCityArrTime->setEnabled(false); }
        }
    });

    connect(cbCityRouteId, QOverload<int>::of(&QComboBox::currentIndexChanged), [this](int idx) {
        if (idx < 0) return;
        updateCityRouteHoursDisplay(cbCityRouteId->currentData().toString().toStdString());
    });

    connect(txtSearchCityRoute, &QLineEdit::textChanged, [this](const QString& q) {
        QString query = q.trimmed().toLower();
        for (int i = 0; i < tblCityRoutes->rowCount(); i++) {
            bool match = false;
            for (int j = 0; j < tblCityRoutes->columnCount(); j++) {
                QTableWidgetItem *item = tblCityRoutes->item(i, j);
                if (item && item->text().toLower().contains(query)) {
                    match = true;
                    break;
                }
            }
            tblCityRoutes->setRowHidden(i, !match);
        }
    });

    connect(btnBookCity, &QPushButton::clicked, this, &MainWindow::onBookCityTicket);
    refreshCityRoutesTable();

    return tab;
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

            QTableWidgetItem *item0 = new QTableWidgetItem(QString::fromStdString(list[i].getRouteId()));
            QFont f = item0->font(); f.setBold(true); item0->setFont(f);
            item0->setTextAlignment(Qt::AlignCenter);
            tblCityRoutes->setItem(row, 0, item0);

            tblCityRoutes->setItem(row, 1, new QTableWidgetItem(QString::fromStdString(list[i].getRouteName())));
            tblCityRoutes->setItem(row, 2, new QTableWidgetItem(QString::fromStdString(list[i].getDeparture())));
            tblCityRoutes->setItem(row, 3, new QTableWidgetItem(QString::fromStdString(list[i].getDestination())));

            // Giờ khởi hành
            tblCityRoutes->setCellWidget(row, 4, createBadgeWidget("🕒 " + QString::fromStdString(list[i].getDepartureTime()), "#eff6ff", "#1d4ed8"));

            // Giờ kết thúc
            tblCityRoutes->setCellWidget(row, 5, createBadgeWidget("🏁 " + QString::fromStdString(list[i].getArrivalTime()), "#fef3c7", "#b45309"));

            QTableWidgetItem *itemDist = new QTableWidgetItem(QString("%1 km").arg(list[i].getDistanceKm()));
            itemDist->setTextAlignment(Qt::AlignCenter);
            tblCityRoutes->setItem(row, 6, itemDist);

            tblCityRoutes->setCellWidget(row, 7, createBadgeWidget(QString("%1 đ").arg(formatCurrencyVND(list[i].getBasePrice())), "#dcfce7", "#15803d"));

            QString comboText = QString("%1 - %2")
                                .arg(QString::fromStdString(list[i].getRouteId()))
                                .arg(QString::fromStdString(list[i].getRouteName()));
            cbCityRouteId->addItem(comboText, QString::fromStdString(list[i].getRouteId()));
            row++;
        }
    }
    cbCityRouteId->blockSignals(false);
    tblCityRoutes->resizeRowsToContents();

    if (cbCityRouteId->count() > 0) {
        updateCityRouteHoursDisplay(cbCityRouteId->currentData().toString().toStdString());
    }
}

void MainWindow::updateCityRouteHoursDisplay(const std::string& routeId) {
    Route* r = routeMgr.findRoute(routeId);
    if (!r) return;
    if (txtCityDepTime) txtCityDepTime->setText(QString::fromStdString(r->getDepartureTime()));
    if (txtCityArrTime) txtCityArrTime->setText(QString::fromStdString(r->getArrivalTime()));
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
        bool isPassenger = (currentAccount && currentAccount->getRole() == UserRole::USER);
        if (isPassenger && r) {
            depTime = r->getDepartureTime();
            arrTime = r->getArrivalTime();
        } else {
            depTime = txtCityDepTime ? txtCityDepTime->text().trimmed().toStdString() : "05:30";
            arrTime = txtCityArrTime ? txtCityArrTime->text().trimmed().toStdString() : "21:00";
            if (depTime.empty()) depTime = (r ? r->getDepartureTime() : "05:30");
            if (arrTime.empty()) arrTime = (r ? r->getArrivalTime() : "21:00");
        }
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
    showTicketReceiptDialog(
        this,
        "Đặt vé nội đô thành công!",
        "Vé xe bus DanaBus của bạn đã được xuất trên hệ thống.",
        details,
        QString("%1 VNĐ").arg(formatCurrencyVND(ticket->calculateFinalPrice()))
    );

    txtCityName->clear();
    txtCityPhone->clear();
}

class HorizontalBusWidget : public QWidget {
public:
    explicit HorizontalBusWidget(QWidget *parent = nullptr) : QWidget(parent) {
        setAttribute(Qt::WA_StyledBackground, true);
        setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);
        setFixedHeight(260);
    }

protected:
    void paintEvent(QPaintEvent *event) override {
        Q_UNUSED(event);
        QPainter p(this);
        p.setRenderHint(QPainter::Antialiasing, true);
        p.setRenderHint(QPainter::SmoothPixmapTransform, true);

        const qreal w = width();
        const qreal h = height();
        const qreal margin = 6;

        QRectF bus(margin + 4, margin + 4, w - (margin * 2) - 8, h - (margin * 2) - 8);

        // 1. Side mirrors
        p.setPen(QPen(QColor("#1e293b"), 3));
        p.setBrush(QColor("#0284c7"));
        p.drawLine(bus.right() - 28, bus.top() + 8, bus.right() + 6, bus.top() - 6);
        p.drawRoundedRect(QRectF(bus.right() - 2, bus.top() - 12, 18, 9), 3, 3);

        p.drawLine(bus.right() - 28, bus.bottom() - 8, bus.right() + 6, bus.bottom() + 6);
        p.drawRoundedRect(QRectF(bus.right() - 2, bus.bottom() + 3, 18, 9), 3, 3);

        // 2. Bus body outer hull
        QPainterPath bodyPath;
        qreal rearRadius = 24.0;
        qreal noseRadius = 42.0;

        bodyPath.moveTo(bus.left() + rearRadius, bus.top());
        bodyPath.lineTo(bus.right() - noseRadius, bus.top());
        bodyPath.quadTo(bus.right(), bus.top(), bus.right(), bus.top() + noseRadius);
        bodyPath.lineTo(bus.right(), bus.bottom() - noseRadius);
        bodyPath.quadTo(bus.right(), bus.bottom(), bus.right() - noseRadius, bus.bottom());
        bodyPath.lineTo(bus.left() + rearRadius, bus.bottom());
        bodyPath.quadTo(bus.left(), bus.bottom(), bus.left(), bus.bottom() - rearRadius);
        bodyPath.lineTo(bus.left(), bus.top() + rearRadius);
        bodyPath.quadTo(bus.left(), bus.top(), bus.left() + rearRadius, bus.top());
        bodyPath.closeSubpath();

        QLinearGradient bodyGrad(bus.left(), bus.top(), bus.right(), bus.bottom());
        bodyGrad.setColorAt(0.0, QColor("#e0f2fe"));
        bodyGrad.setColorAt(0.5, QColor("#bae6fd"));
        bodyGrad.setColorAt(1.0, QColor("#7dd3fc"));
        p.fillPath(bodyPath, bodyGrad);

        p.setPen(QPen(QColor("#0284c7"), 3.5));
        p.drawPath(bodyPath);

        // 3. Front Windshield & Headlights
        QRectF windshield(bus.right() - 34, bus.top() + 18, 26, bus.height() - 36);
        QPainterPath windPath;
        windPath.moveTo(windshield.left(), windshield.top());
        windPath.lineTo(windshield.right() - 10, windshield.top());
        windPath.quadTo(windshield.right(), windshield.top() + 10, windshield.right(), windshield.top() + 24);
        windPath.lineTo(windshield.right(), windshield.bottom() - 24);
        windPath.quadTo(windshield.right(), windshield.bottom() - 10, windshield.right() - 10, windshield.bottom());
        windPath.lineTo(windshield.left(), windshield.bottom());
        windPath.closeSubpath();

        QLinearGradient glassGrad(windshield.left(), windshield.top(), windshield.right(), windshield.bottom());
        glassGrad.setColorAt(0.0, QColor(255, 255, 255, 220));
        glassGrad.setColorAt(0.5, QColor("#93c5fd"));
        glassGrad.setColorAt(1.0, QColor("#3b82f6"));
        p.fillPath(windPath, glassGrad);
        p.setPen(QPen(QColor("#1d4ed8"), 1.8));
        p.drawPath(windPath);

        p.setBrush(QColor("#fef08a"));
        p.setPen(QPen(QColor("#eab308"), 1.5));
        p.drawRoundedRect(QRectF(bus.right() - 9, bus.top() + 26, 7, 16), 3, 3);
        p.drawRoundedRect(QRectF(bus.right() - 9, bus.bottom() - 42, 7, 16), 3, 3);

        // 4. Passenger floor
        qreal cabinRight = bus.right() - 38;
        qreal cockpitWidth = 105;
        qreal passengerRight = cabinRight - cockpitWidth;

        QRectF passengerArea(bus.left() + 8, bus.top() + 8, passengerRight - bus.left(), bus.height() - 16);
        p.setPen(QPen(QColor("#bfdbfe"), 1.2));
        p.setBrush(QColor("#f0f9ff"));
        p.drawRoundedRect(passengerArea, 14, 14);

        qreal aisleY = passengerArea.center().y();
        p.setPen(QPen(QColor("#cbd5e1"), 1.5, Qt::DashLine));
        p.drawLine(passengerArea.left() + 10, aisleY, passengerArea.right() - 6, aisleY);

        // 5. Driver cockpit
        qreal cockpitLeft = passengerRight + 6;
        QRectF cockpitArea(cockpitLeft, bus.top() + 8, cockpitWidth - 6, bus.height() - 16);
        p.setPen(QPen(QColor("#bfdbfe"), 1));
        p.setBrush(QColor("#f8fafc"));
        p.drawRoundedRect(cockpitArea, 10, 10);

        qreal seatX = cockpitLeft + 8;
        qreal seatY = bus.top() + 38;

        p.setBrush(QColor("#1d4ed8"));
        p.setPen(QPen(QColor("#1e3a8a"), 1.5));
        p.drawRoundedRect(QRectF(seatX - 3, seatY + 2, 32, 6), 3, 3);
        p.drawRoundedRect(QRectF(seatX - 3, seatY + 44, 32, 6), 3, 3);

        p.setBrush(QColor("#2563eb"));
        p.drawRoundedRect(QRectF(seatX, seatY + 6, 26, 40), 6, 6);
        p.setBrush(QColor("#1d4ed8"));
        p.drawRoundedRect(QRectF(seatX - 9, seatY + 13, 8, 26), 4, 4);

        qreal dashX = seatX + 32;
        qreal dashY = seatY + 4;
        p.setBrush(QColor("#334155"));
        p.setPen(QPen(QColor("#1e293b"), 1.5));
        p.drawRoundedRect(QRectF(dashX + 10, dashY - 6, 18, 54), 4, 4);

        p.setBrush(QColor("#0284c7"));
        p.drawRect(QRectF(dashX + 14, dashY + 10, 10, 22));

        p.setPen(QPen(QColor("#1e293b"), 4));
        p.drawLine(dashX + 10, dashY + 21, dashX + 1, dashY + 21);
        p.setBrush(Qt::NoBrush);
        p.setPen(QPen(QColor("#0f172a"), 4.5));
        p.drawEllipse(QPointF(dashX - 3, dashY + 21), 16, 16);
        p.setBrush(QColor("#334155"));
        p.setPen(Qt::NoPen);
        p.drawEllipse(QPointF(dashX - 3, dashY + 21), 5, 5);
        p.setPen(QPen(QColor("#64748b"), 2));
        p.drawLine(dashX - 15, dashY + 21, dashX + 9, dashY + 21);
        p.drawLine(dashX - 3, dashY + 9, dashX - 3, dashY + 33);
    }
};

QWidget* MainWindow::createIntercityBusTab() {
    QWidget *tab = new QWidget();
    QHBoxLayout *mainLayout = new QHBoxLayout(tab);
    mainLayout->setContentsMargins(16, 12, 16, 16);
    mainLayout->setSpacing(16);

    QGroupBox *boxSeatMap = new QGroupBox("Sơ đồ chỗ ngồi chuyến xe");
    boxSeatMap->setStyleSheet(
        "QGroupBox {"
        "  background-color: #ffffff;"
        "  border: 1px solid #e2e8f0;"
        "  border-radius: 10px;"
        "  font-size: 14px;"
        "  font-weight: bold;"
        "  color: #1e293b;"
        "  margin-top: 10px;"
        "  padding-top: 14px;"
        "}"
        "QGroupBox::title {"
        "  subcontrol-origin: margin;"
        "  subcontrol-position: top left;"
        "  left: 14px;"
        "  padding: 0 4px;"
        "}"
    );
    QVBoxLayout *seatBoxLay = new QVBoxLayout(boxSeatMap);
    seatBoxLay->setContentsMargins(18, 16, 18, 16);
    seatBoxLay->setSpacing(10);

    QHBoxLayout *topLay = new QHBoxLayout();
    QLabel *lblChooseTrip = new QLabel("Chọn chuyến xe:");
    lblChooseTrip->setStyleSheet("font-size: 13px; font-weight: 500; color: #334155;");
    topLay->addWidget(lblChooseTrip);

    cbIntercityTrips = new QComboBox();
    configureModernCombo(cbIntercityTrips, 36, 20);
    topLay->addWidget(cbIntercityTrips, 1);
    seatBoxLay->addLayout(topLay);

    QFrame *bannerTrip = new QFrame();
    bannerTrip->setStyleSheet(
        "QFrame {"
        "  background-color: #dbeafe;"
        "  border: 1px solid #bfdbfe;"
        "  border-radius: 8px;"
        "}"
    );
    QHBoxLayout *bannerLay = new QHBoxLayout(bannerTrip);
    bannerLay->setContentsMargins(12, 8, 14, 8);
    bannerLay->setSpacing(10);

    QLabel *lblBusIcon = new QLabel("🚌");
    lblBusIcon->setStyleSheet("font-size: 22px;");
    bannerLay->addWidget(lblBusIcon);

    lblTripDetail = new QLabel("Chuyến: -- | Biển số: -- | Còn trống: --/-- ghế");
    lblTripDetail->setWordWrap(true);
    lblTripDetail->setStyleSheet("font-size: 13px; font-weight: bold; color: #1e3a8a;");
    bannerLay->addWidget(lblTripDetail, 1);

    QLabel *lblTicketIcon = new QLabel("🎫");
    lblTicketIcon->setStyleSheet("font-size: 24px; color: #0284c7;");
    bannerLay->addWidget(lblTicketIcon);

    seatBoxLay->addWidget(bannerTrip);

    QLabel *lblLegend = new QLabel(
        "<span style='color: #10b981; font-weight: bold;'>[ Xanh: Trống ]</span> "
        "<span style='color: #94a3b8; font-weight: bold;'>|</span> "
        "<span style='color: #ef4444; font-weight: bold;'>[ Đỏ: Đã đặt ]</span> "
        "<span style='color: #94a3b8; font-weight: bold;'>|</span> "
        "<span style='color: #f59e0b; font-weight: bold;'>[ Vàng: Đang chọn ]</span>"
    );
    lblLegend->setStyleSheet("font-size: 12px; margin-top: 2px; margin-bottom: 2px;");
    seatBoxLay->addWidget(lblLegend);

    HorizontalBusWidget *busWidget = new HorizontalBusWidget();
    QHBoxLayout *busInnerLay = new QHBoxLayout(busWidget);
    busInnerLay->setContentsMargins(18, 14, 120, 14);

    seatGridWidget = new QWidget();
    seatLayout = new QGridLayout(seatGridWidget);
    seatLayout->setContentsMargins(4, 2, 4, 2);
    seatLayout->setHorizontalSpacing(6);
    seatLayout->setVerticalSpacing(6);
    busInnerLay->addWidget(seatGridWidget);

    QWidget *cabinCenterContainer = new QWidget();
    QHBoxLayout *centerHBox = new QHBoxLayout(cabinCenterContainer);
    centerHBox->setContentsMargins(0, 4, 0, 4);
    centerHBox->addWidget(busWidget);

    QScrollArea *scrollArea = new QScrollArea();
    scrollArea->setWidget(cabinCenterContainer);
    scrollArea->setWidgetResizable(true);
    scrollArea->setFrameShape(QFrame::NoFrame);
    scrollArea->setStyleSheet("background: transparent;");

    seatBoxLay->addWidget(scrollArea, 1);

    mainLayout->addWidget(boxSeatMap, 5);

    QGroupBox *boxForm = new QGroupBox("Thông tin đặt vé");
    boxForm->setMinimumWidth(380);
    boxForm->setStyleSheet(
        "QGroupBox {"
        "  background-color: #ffffff;"
        "  border: 1px solid #cbd5e1;"
        "  border-radius: 10px;"
        "  font-size: 14px;"
        "  font-weight: bold;"
        "  color: #0f172a;"
        "  margin-top: 10px;"
        "  padding-top: 14px;"
        "}"
        "QGroupBox::title {"
        "  subcontrol-origin: margin;"
        "  subcontrol-position: top left;"
        "  left: 14px;"
        "  padding: 0 4px;"
        "}"
    );
    QVBoxLayout *formOuterLay = new QVBoxLayout(boxForm);
    formOuterLay->setContentsMargins(6, 10, 6, 6);
    QScrollArea *formScroll = new QScrollArea(boxForm);
    formScroll->setWidgetResizable(true);
    formScroll->setFrameShape(QFrame::NoFrame);
    formScroll->setStyleSheet("QScrollArea { background: transparent; border: none; }");
    QWidget *formContent = new QWidget();
    formContent->setStyleSheet("background: transparent;");
    QVBoxLayout *formLay = new QVBoxLayout(formContent);
    formLay->setContentsMargins(14, 10, 14, 14);
    formLay->setSpacing(10);
    formScroll->setWidget(formContent);
    formOuterLay->addWidget(formScroll);

    lblSelectedSeat = new QLabel("Ghế đang chọn: CHƯA CHỌN");
    lblSelectedSeat->setWordWrap(true);
    lblSelectedSeat->setAlignment(Qt::AlignCenter);
    lblSelectedSeat->setStyleSheet(
        "font-size: 17px; font-weight: bold; color: #b45309; padding: 14px 16px; "
        "background: qlineargradient(x1:0, y1:0, x2:1, y2:0, stop:0 #fffbeb, stop:1 #fef3c7); border: 1.5px solid #fde68a; border-radius: 8px;"
    );
    formLay->addWidget(lblSelectedSeat);

    QLabel *lblHovaten = new QLabel("Họ và tên:");
    lblHovaten->setStyleSheet("font-size: 13px; font-weight: 500; color: #334155;");
    formLay->addWidget(lblHovaten);

    txtInterName = new QLineEdit();
    txtInterName->setPlaceholderText("Nhập họ và tên hành khách...");
    txtInterName->addAction(createGlyphIcon("👤"), QLineEdit::LeadingPosition);
    txtInterName->setStyleSheet("QLineEdit { height: 38px; border: 1.5px solid #cbd5e1; border-radius: 6px; padding: 0 8px; font-size: 13px; background-color: #ffffff; } QLineEdit:focus { border-color: #0284c7; }");
    formLay->addWidget(txtInterName);

    QLabel *lblSdt = new QLabel("Số điện thoại (* 10 chữ số):");
    lblSdt->setStyleSheet("font-size: 13px; font-weight: 500; color: #334155;");
    formLay->addWidget(lblSdt);

    txtInterPhone = new QLineEdit();
    txtInterPhone->setMaxLength(10);
    txtInterPhone->setValidator(new QRegularExpressionValidator(QRegularExpression("^[0-9]{0,10}$"), this));
    txtInterPhone->setPlaceholderText("Nhập số điện thoại liên hệ (10 chữ số, VD: 0905123456)...");
    txtInterPhone->addAction(createGlyphIcon("📞"), QLineEdit::LeadingPosition);
    txtInterPhone->setStyleSheet("QLineEdit { height: 38px; border: 1.5px solid #cbd5e1; border-radius: 6px; padding: 0 8px; font-size: 13px; background-color: #ffffff; } QLineEdit:focus { border-color: #0284c7; }");
    formLay->addWidget(txtInterPhone);

    QHBoxLayout *pickupHeaderLay = new QHBoxLayout();
    QLabel *lblDiemdon = new QLabel("Điểm đón khách:");
    lblDiemdon->setStyleSheet("font-size: 13px; font-weight: 500; color: #334155;");
    pickupHeaderLay->addWidget(lblDiemdon);
    pickupHeaderLay->addStretch();

    btnSwapLocation = new QPushButton("⇄ Đổi chiều đón - trả");
    btnSwapLocation->setCursor(Qt::PointingHandCursor);
    btnSwapLocation->setToolTip("Hoán đổi giữa Điểm đón và Điểm trả");
    btnSwapLocation->setStyleSheet(
        "QPushButton {"
        "  background: #f0f9ff;"
        "  color: #0284c7;"
        "  border: 1px solid #bae6fd;"
        "  border-radius: 4px;"
        "  padding: 3px 8px;"
        "  font-size: 11.5px;"
        "  font-weight: 600;"
        "}"
        "QPushButton:hover { background: #e0f2fe; color: #0369a1; }"
        "QPushButton:pressed { background: #bae6fd; }"
    );
    pickupHeaderLay->addWidget(btnSwapLocation);
    formLay->addLayout(pickupHeaderLay);

    cbPickup = new QComboBox();
    cbPickup->setFixedHeight(38);
    configureModernCombo(cbPickup, 38, 14);
    formLay->addWidget(cbPickup);

    QLabel *lblDiemtra = new QLabel("Điểm trả khách:");
    lblDiemtra->setStyleSheet("font-size: 13px; font-weight: 500; color: #334155;");
    formLay->addWidget(lblDiemtra);

    cbDropoff = new QComboBox();
    cbDropoff->setFixedHeight(38);
    configureModernCombo(cbDropoff, 38, 14);
    formLay->addWidget(cbDropoff);

    chkCustomLocation = new QCheckBox("Đổi nơi đón / trả khác nếu khách cần (tự nhập)");
    chkCustomLocation->setStyleSheet("QCheckBox { font-size: 13px; font-weight: 600; color: #0284c7; margin-top: 4px; margin-bottom: 2px; }");
    formLay->addWidget(chkCustomLocation);

    lblLocationHint = new QLabel("💡 <i>Đã bật chế độ nhập: Bạn có thể tự gõ địa chỉ đón/trả tùy chỉnh hoặc chọn từ danh sách.</i>");
    lblLocationHint->setStyleSheet("color: #0284c7; font-size: 11.5px; margin-bottom: 4px;");
    lblLocationHint->setWordWrap(true);
    lblLocationHint->hide();
    formLay->addWidget(lblLocationHint);

    chkLuggage = new QCheckBox("Gửi thêm hành lý cồng kềnh (+20.000 VNĐ)");
    chkLuggage->setStyleSheet("QCheckBox { font-size: 13px; color: #334155; margin-top: 2px; margin-bottom: 6px; }");
    formLay->addWidget(chkLuggage);

    btnBookIntercity = new QPushButton("🎫  XÁC NHẬN ĐẶT GHẾ");
    btnBookIntercity->setCursor(Qt::PointingHandCursor);
    btnBookIntercity->setStyleSheet(
        "QPushButton {"
        "  background: qlineargradient(x1:0, y1:0, x2:1, y2:0, stop:0 #0284c7, stop:1 #0369a1);"
        "  color: #ffffff;"
        "  font-weight: bold;"
        "  font-size: 14px;"
        "  height: 44px;"
        "  border-radius: 7px;"
        "  border: none;"
        "}"
        "QPushButton:hover { background: #0369a1; }"
        "QPushButton:pressed { background: #075985; }"
    );
    formLay->addWidget(btnBookIntercity);
    formLay->addStretch();

    mainLayout->addWidget(boxForm, 4);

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
                cbPickup->lineEdit()->setPlaceholderText("Gõ địa chỉ đón cụ thể (VD: 120 Nguyễn Văn Linh, KS Novotel...)...");
            }
            if (cbDropoff->lineEdit()) {
                cbDropoff->lineEdit()->setPlaceholderText("Gõ địa chỉ trả cụ thể (VD: KS Hương Giang, 15 Lê Lợi Huế...)...");
            }
            lblLocationHint->show();
        } else {
            lblLocationHint->hide();
        }
    });

    connect(cbIntercityTrips, QOverload<int>::of(&QComboBox::currentIndexChanged), this, &MainWindow::onTripSelectionChanged);
    connect(btnBookIntercity, &QPushButton::clicked, this, &MainWindow::onBookIntercityTicket);

    refreshIntercityTripsCombo();

    return tab;
}

void MainWindow::refreshIntercityTripsCombo() {
    cbIntercityTrips->blockSignals(true);
    cbIntercityTrips->clear();

    const LinkedList<Trip>& list = tripMgr.getTripList();
    for (int i = 0; i < list.size(); i++) {
        QString text = QString::fromStdString(list[i].getTripId()) + " [" +
                       QString::fromStdString(list[i].getRouteId()) + "] " +
                       QString::fromStdString(list[i].getDepartureDate()) + " " +
                       QString::fromStdString(list[i].getDepartureTime());
        cbIntercityTrips->addItem(text, QString::fromStdString(list[i].getTripId()));
    }
    cbIntercityTrips->blockSignals(false);

    if (cbIntercityTrips->count() > 0) {
        onTripSelectionChanged(0);
    }
}

void MainWindow::onTripSelectionChanged(int index) {
    if (index < 0 || index >= cbIntercityTrips->count()) return;
    std::string tripId = cbIntercityTrips->currentData().toString().toStdString();
    refreshSeatMap(tripId);
    updatePickupDropoffList(tripId);
}

void MainWindow::refreshSeatMap(const std::string& tripId) {
    selectedSeat = -1;
    lblSelectedSeat->setText("Ghế đang chọn: CHƯA CHỌN");

    QLayoutItem *child;
    while ((child = seatLayout->takeAt(0)) != nullptr) {
        delete child->widget();
        delete child;
    }
    seatButtons.clear();

    Trip* trip = tripMgr.findTrip(tripId);
    if (!trip) return;

    lblTripDetail->setText(QString("Chuyến: %1 | Biển số: %2 | Còn trống: %3/%4 ghế")
                           .arg(QString::fromStdString(trip->getTripId()))
                           .arg(QString::fromStdString(trip->getBusPlate()))
                           .arg(trip->getAvailableSeatsCount())
                           .arg(trip->getTotalSeats()));

    int totalSeats = trip->getTotalSeats();

    // Sơ đồ ghế xe bus nằm ngang chuẩn theo mẫu giao diện:
    // 4 hàng ghế (Row 0, 1 phía trên, hàng trống làm lối đi giữa, Row 2, 3 phía dưới)
    // 6 cột bố trí thành 3 cụm ghế đôi (Cặp 1, Cặp 2, Cặp 3)
    static const int seatMapLayout[4][6] = {
        {  1,  2,     5,  6,     3,  4 },
        {  9, 10,    11, 12,     7,  8 },
        { 13, 20,    21, 22,    23, 24 },
        { 27, 28,    29, 30,    31, 32 }
    };

    for (int r = 0; r < 4; r++) {
        for (int c = 0; c < 6; c++) {
            int seatNum = seatMapLayout[r][c];
            if (seatNum > totalSeats) continue;

            QPushButton *btn = new QPushButton(QString("%1").arg(seatNum, 2, 10, QChar('0')));
            btn->setProperty("seatNo", seatNum);
            btn->setFixedSize(38, 30);
            btn->setCursor(Qt::PointingHandCursor);

            if (trip->isSeatBooked(seatNum)) {
                btn->setEnabled(false);
                btn->setToolTip(QString("Ghế %1: Đã có khách đặt").arg(seatNum, 2, 10, QChar('0')));
                btn->setStyleSheet("QPushButton { background: qlineargradient(x1:0, y1:0, x2:0, y2:1, stop:0 #f87171, stop:0.5 #ef4444, stop:1 #dc2626); color: white; font-weight: bold; font-size: 11px; border-radius: 7px; border: 1.5px solid #b91c1c; }");
            } else {
                btn->setToolTip(QString("Ghế %1: Còn trống (Bấm để chọn)").arg(seatNum, 2, 10, QChar('0')));
                btn->setStyleSheet("QPushButton { background: qlineargradient(x1:0, y1:0, x2:0, y2:1, stop:0 #34d399, stop:0.5 #10b981, stop:1 #059669); color: white; font-weight: bold; font-size: 11px; border-radius: 7px; border: 1.5px solid #047857; }"
                                   "QPushButton:hover { background: #047857; }");
                connect(btn, &QPushButton::clicked, this, &MainWindow::onSeatClicked);
            }

            int gridRow = (r < 2) ? r : (r + 1); // Row 2 là lối đi ngang ở giữa
            int gridCol = c;
            if (c >= 2) gridCol++; // Khoảng cách giữa Cặp 1 và Cặp 2
            if (c >= 4) gridCol++; // Khoảng cách giữa Cặp 2 và Cặp 3

            seatLayout->addWidget(btn, gridRow, gridCol, Qt::AlignCenter);
            seatButtons.append(btn);
        }
    }
}

void MainWindow::onSeatClicked() {
    QPushButton *clickedBtn = qobject_cast<QPushButton*>(sender());
    if (!clickedBtn) return;

    int seatNo = clickedBtn->property("seatNo").toInt();

    for (QPushButton* btn : seatButtons) {
        if (btn->isEnabled()) {
            btn->setStyleSheet("QPushButton { background: qlineargradient(x1:0, y1:0, x2:0, y2:1, stop:0 #34d399, stop:0.5 #10b981, stop:1 #059669); color: white; font-weight: bold; font-size: 11px; border-radius: 7px; border: 1.5px solid #047857; }"
                               "QPushButton:hover { background: #047857; }");
        }
    }

    selectedSeat = seatNo;
    clickedBtn->setStyleSheet("QPushButton { background: qlineargradient(x1:0, y1:0, x2:0, y2:1, stop:0 #fde047, stop:0.5 #f59e0b, stop:1 #d97706); color: white; font-weight: bold; font-size: 11px; border-radius: 7px; border: 2px solid #b45309; }");
    lblSelectedSeat->setText(QString("Ghế đang chọn: SỐ %1").arg(seatNo, 2, 10, QChar('0')));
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
    if (selectedSeat <= 0) {
        showModernAlert(this, ModernDialogTone::Warning, "Chưa chọn ghế",
                        "Vui lòng chọn 1 ghế màu xanh còn trống trên sơ đồ xe trước khi xác nhận.");
        return;
    }

    std::string name = txtInterName->text().trimmed().toStdString();
    std::string phone = txtInterPhone->text().trimmed().toStdString();
    std::string pickup = cbPickup->currentText().trimmed().toStdString();
    std::string dropoff = cbDropoff->currentText().trimmed().toStdString();

    if (name.empty() || phone.empty() || pickup.empty() || dropoff.empty()) {
        showModernAlert(this, ModernDialogTone::Warning, "Thiếu thông tin",
                        "Vui lòng nhập đầy đủ Họ tên, Số điện thoại, Điểm đón và Điểm trả khách.");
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
    if (!trip || trip->isSeatBooked(selectedSeat)) {
        showModernAlert(this, ModernDialogTone::Error, "Không thể đặt ghế",
                        "Ghế này đã có hành khách đặt hoặc chuyến xe không tồn tại.");
        return;
    }

    trip->bookSeat(selectedSeat);

    double luggageFee = chkLuggage->isChecked() ? 20000.0 : 0.0;
    Route* r = routeMgr.findRoute(trip->getRouteId());
    double basePrice = r ? r->getBasePrice() : 70000.0;

    std::string tId = ticketMgr.getNextTicketId("TI_", 700);

    IntercityBusTicket* ticket = new IntercityBusTicket(tId, name, phone, CityBusTicket::getCurrentDateStr(), basePrice, tripId, selectedSeat, pickup, dropoff, luggageFee);
    ticketMgr.addTicket(ticket);
    saveData();

    QVector<QPair<QString, QString>> details = {
        {"Mã vé", QString::fromStdString(tId)},
        {"Hành khách", QString::fromStdString(name)},
        {"Chuyến xe", QString::fromStdString(tripId)},
        {"Ghế đã đặt", QString("Ghế số %1").arg(selectedSeat, 2, 10, QChar('0'))},
        {"Lộ trình", QString("%1 \u2192 %2").arg(QString::fromStdString(pickup), QString::fromStdString(dropoff))}
    };
    showTicketReceiptDialog(
        this,
        "Đặt ghế liên tỉnh thành công!",
        "Vé xe liên tỉnh của bạn đã được xác nhận và giữ chỗ.",
        details,
        QString("%1 VNĐ").arg(formatCurrencyVND(ticket->calculateFinalPrice()))
    );

    refreshSeatMap(tripId);
    txtInterName->clear();
    txtInterPhone->clear();
    if (chkCustomLocation->isChecked()) {
        chkCustomLocation->setChecked(false);
    }
    updatePickupDropoffList(tripId);
    chkLuggage->setChecked(false);
    lblSelectedSeat->setText("Ghế đang chọn: CHƯA CHỌN");
    selectedSeat = -1;
}

QWidget* MainWindow::createLookupCancelTab() {
    QWidget *tab = new QWidget();
    QVBoxLayout *layout = new QVBoxLayout(tab);
    layout->setContentsMargins(16, 12, 16, 14);
    layout->setSpacing(12);

    QGroupBox *boxSearch = new QGroupBox("Tra cứu vé theo số điện thoại");
    boxSearch->setStyleSheet(
        "QGroupBox {"
        "  background-color: #ffffff;"
        "  border: 1px solid #e2e8f0;"
        "  border-radius: 10px;"
        "  font-size: 14px;"
        "  font-weight: bold;"
        "  color: #1e293b;"
        "  margin-top: 10px;"
        "  padding-top: 14px;"
        "}"
        "QGroupBox::title {"
        "  subcontrol-origin: margin;"
        "  subcontrol-position: top left;"
        "  left: 14px;"
        "  padding: 0 4px;"
        "}"
    );
    QHBoxLayout *sLay = new QHBoxLayout(boxSearch);
    sLay->setContentsMargins(14, 14, 14, 14);
    sLay->setSpacing(10);

    QLabel *lblSdtSearch = new QLabel("Nhập Số điện thoại (10 chữ số):");
    lblSdtSearch->setStyleSheet("font-size: 13px; font-weight: 500; color: #334155;");
    sLay->addWidget(lblSdtSearch);

    txtSearchPhone = new QLineEdit();
    txtSearchPhone->setMaxLength(10);
    txtSearchPhone->setValidator(new QRegularExpressionValidator(QRegularExpression("^[0-9]{0,10}$"), this));
    txtSearchPhone->setPlaceholderText("Nhập số điện thoại hành khách cần tra cứu (10 số)...");
    txtSearchPhone->addAction(createGlyphIcon("🔍"), QLineEdit::LeadingPosition);
    txtSearchPhone->setStyleSheet("QLineEdit { height: 38px; border: 1.5px solid #cbd5e1; border-radius: 6px; padding: 0 8px; font-size: 13px; background-color: #ffffff; } QLineEdit:focus { border-color: #0284c7; }");
    sLay->addWidget(txtSearchPhone, 1);

    btnSearchPhone = new QPushButton("🔍  Tra Cứu Vé");
    btnSearchPhone->setCursor(Qt::PointingHandCursor);
    btnSearchPhone->setStyleSheet(
        "QPushButton {"
        "  background: qlineargradient(x1:0, y1:0, x2:1, y2:0, stop:0 #0284c7, stop:1 #0369a1);"
        "  color: white;"
        "  font-weight: bold;"
        "  font-size: 13px;"
        "  padding: 9px 20px;"
        "  border-radius: 6px;"
        "  border: none;"
        "}"
        "QPushButton:hover { background: #0369a1; }"
    );
    sLay->addWidget(btnSearchPhone);
    layout->addWidget(boxSearch);

    tblLookupTickets = new QTableWidget();
    installTableZoom(tblLookupTickets);
    tblLookupTickets->verticalHeader()->setVisible(false);
    tblLookupTickets->setColumnCount(8);
    tblLookupTickets->setHorizontalHeaderLabels({"Mã vé", "Họ tên hành khách", "Số điện thoại", "Ngày đặt", "Loại vé / Vị trí ghế", "Thành tiền", "Trạng thái vé", "Thao tác"});
    tblLookupTickets->setTextElideMode(Qt::ElideNone);
    tblLookupTickets->setWordWrap(true);
    tblLookupTickets->setEditTriggers(QAbstractItemView::NoEditTriggers);
    tblLookupTickets->setSelectionBehavior(QAbstractItemView::SelectRows);
    tblLookupTickets->setAlternatingRowColors(true);
    tblLookupTickets->setStyleSheet(
        "QTableWidget {"
        "  background-color: #ffffff;"
        "  alternate-background-color: #f0f9ff;"
        "  gridline-color: #f1f5f9;"
        "  border: 1px solid #e2e8f0;"
        "  border-radius: 8px;"
        "  font-size: 13px;"
        "  color: #1e293b;"
        "  selection-background-color: #e0f2fe;"
        "  selection-color: #0369a1;"
        "}"
        "QHeaderView::section {"
        "  background-color: #f8fafc;"
        "  color: #334155;"
        "  font-weight: 700;"
        "  font-size: 12px;"
        "  border: none;"
        "  border-bottom: 2px solid #e2e8f0;"
        "  padding: 10px 12px;"
        "}"
        "QTableWidget::item {"
        "  padding: 8px 10px;"
        "  border-bottom: 1px solid #f1f5f9;"
        "}"
    );
    tblLookupTickets->horizontalHeader()->setSectionResizeMode(QHeaderView::Interactive);
    tblLookupTickets->setColumnWidth(0, 95);
    tblLookupTickets->horizontalHeader()->setSectionResizeMode(1, QHeaderView::Stretch);
    tblLookupTickets->setColumnWidth(2, 130);
    tblLookupTickets->setColumnWidth(3, 110);
    tblLookupTickets->horizontalHeader()->setSectionResizeMode(4, QHeaderView::Stretch);
    tblLookupTickets->setColumnWidth(5, 120);
    tblLookupTickets->setColumnWidth(6, 150);
    tblLookupTickets->setColumnWidth(7, 100);
    layout->addWidget(tblLookupTickets, 1);

    QHBoxLayout *lookupFooter = new QHBoxLayout();
    lblLookupFooter = new QLabel("Hiển thị 0 vé");
    lblLookupFooter->setStyleSheet("color: #64748b; font-size: 12px; font-weight: 500;");
    lookupFooter->addWidget(lblLookupFooter);
    lookupFooter->addStretch();

    QPushButton *btnExpandLookup = createExpandTableButton(tab);
    connect(btnExpandLookup, &QPushButton::clicked, [this]() {
        showExpandedTableDialog(this, tblLookupTickets, "Danh sách vé xe tra cứu");
    });
    lookupFooter->addWidget(btnExpandLookup);
    QPushButton *btnPrev = new QPushButton("<");
    btnPrev->setFixedSize(26, 26);
    btnPrev->setStyleSheet("QPushButton { background-color: #ffffff; border: 1px solid #cbd5e1; border-radius: 4px; color: #64748b; font-weight: bold; }");
    QPushButton *btnP1 = new QPushButton("1");
    btnP1->setFixedSize(26, 26);
    btnP1->setStyleSheet("QPushButton { background-color: #0284c7; border: 1px solid #0284c7; border-radius: 4px; color: #ffffff; font-weight: bold; }");
    QPushButton *btnNext = new QPushButton(">");
    btnNext->setFixedSize(26, 26);
    btnNext->setStyleSheet("QPushButton { background-color: #ffffff; border: 1px solid #cbd5e1; border-radius: 4px; color: #64748b; font-weight: bold; }");
    lookupFooter->addWidget(btnPrev);
    lookupFooter->addWidget(btnP1);
    lookupFooter->addWidget(btnNext);
    layout->addLayout(lookupFooter);

    QGroupBox *boxScan = new QGroupBox("Quét vé lên xe buýt nội thành");
    boxScan->setStyleSheet(
        "QGroupBox {"
        "  background-color: #ffffff;"
        "  border: 1px solid #bae6fd;"
        "  border-radius: 10px;"
        "  font-size: 14px;"
        "  font-weight: bold;"
        "  color: #0369a1;"
        "  margin-top: 10px;"
        "  padding-top: 14px;"
        "}"
        "QGroupBox::title {"
        "  subcontrol-origin: margin;"
        "  subcontrol-position: top left;"
        "  left: 14px;"
        "  padding: 0 4px;"
        "}"
    );
    QHBoxLayout *scanLay = new QHBoxLayout(boxScan);
    scanLay->setContentsMargins(14, 14, 14, 14);
    scanLay->setSpacing(10);

    QLabel *lblMaVeQuet = new QLabel("Mã vé nội đô:");
    lblMaVeQuet->setStyleSheet("font-size: 13px; font-weight: 500; color: #334155;");
    scanLay->addWidget(lblMaVeQuet);

    txtScanTicketId = new QLineEdit();
    txtScanTicketId->setPlaceholderText("VD: TC_104, TC_502...");
    txtScanTicketId->addAction(createGlyphIcon("📲"), QLineEdit::LeadingPosition);
    txtScanTicketId->setStyleSheet("QLineEdit { height: 38px; border: 1.5px solid #cbd5e1; border-radius: 6px; padding: 0 8px; font-size: 13px; background-color: #ffffff; } QLineEdit:focus { border-color: #0284c7; }");
    scanLay->addWidget(txtScanTicketId, 1);

    QLabel *lblTuyenQuet = new QLabel("Tuyến đang lên:");
    lblTuyenQuet->setStyleSheet("font-size: 13px; font-weight: 500; color: #334155;");
    scanLay->addWidget(lblTuyenQuet);

    cbScanRouteId = new QComboBox();
    cbScanRouteId->setMinimumWidth(220);
    configureModernCombo(cbScanRouteId, 38, 16);
    scanLay->addWidget(cbScanRouteId, 1);

    btnScanTicket = new QPushButton("📲  Quét Vé Lên Xe");
    btnScanTicket->setCursor(Qt::PointingHandCursor);
    btnScanTicket->setStyleSheet(
        "QPushButton {"
        "  background: qlineargradient(x1:0, y1:0, x2:1, y2:0, stop:0 #10b981, stop:1 #059669);"
        "  color: white;"
        "  font-weight: bold;"
        "  font-size: 13px;"
        "  padding: 9px 20px;"
        "  border-radius: 6px;"
        "  border: none;"
        "}"
        "QPushButton:hover { background: #047857; }"
    );
    scanLay->addWidget(btnScanTicket);
    layout->addWidget(boxScan);

    QGroupBox *boxCancel = new QGroupBox("Yêu cầu hủy vé");
    boxCancel->setStyleSheet(
        "QGroupBox {"
        "  background-color: #ffffff;"
        "  border: 1px solid #e2e8f0;"
        "  border-radius: 10px;"
        "  font-size: 14px;"
        "  font-weight: bold;"
        "  color: #1e293b;"
        "  margin-top: 10px;"
        "  padding-top: 14px;"
        "}"
        "QGroupBox::title {"
        "  subcontrol-origin: margin;"
        "  subcontrol-position: top left;"
        "  left: 14px;"
        "  padding: 0 4px;"
        "}"
    );
    QHBoxLayout *cLay = new QHBoxLayout(boxCancel);
    cLay->setContentsMargins(14, 14, 14, 14);
    cLay->setSpacing(10);

    QLabel *lblMaVeHuy = new QLabel("Nhập Mã vé cần hủy:");
    lblMaVeHuy->setStyleSheet("font-size: 13px; font-weight: 500; color: #334155;");
    cLay->addWidget(lblMaVeHuy);

    txtCancelId = new QLineEdit();
    txtCancelId->setPlaceholderText("Ví dụ: TC_501, TI_701...");
    txtCancelId->addAction(createGlyphIcon("🎫"), QLineEdit::LeadingPosition);
    txtCancelId->setStyleSheet("QLineEdit { height: 38px; border: 1.5px solid #cbd5e1; border-radius: 6px; padding: 0 8px; font-size: 13px; background-color: #ffffff; } QLineEdit:focus { border-color: #ef4444; }");
    cLay->addWidget(txtCancelId, 1);

    btnCancelTicket = new QPushButton("🗑️  Xác Nhận Hủy Vé");
    btnCancelTicket->setCursor(Qt::PointingHandCursor);
    btnCancelTicket->setStyleSheet(
        "QPushButton {"
        "  background: qlineargradient(x1:0, y1:0, x2:1, y2:0, stop:0 #ef4444, stop:1 #dc2626);"
        "  color: white;"
        "  font-weight: bold;"
        "  font-size: 13px;"
        "  padding: 9px 20px;"
        "  border-radius: 6px;"
        "  border: none;"
        "}"
        "QPushButton:hover { background: #b91c1c; }"
    );
    cLay->addWidget(btnCancelTicket);
    layout->addWidget(boxCancel);

    connect(btnSearchPhone, &QPushButton::clicked, this, &MainWindow::onSearchPhone);
    connect(btnCancelTicket, &QPushButton::clicked, this, &MainWindow::onCancelTicket);
    connect(btnScanTicket, &QPushButton::clicked, this, &MainWindow::onScanCityTicket);
    connect(txtSearchPhone, &QLineEdit::returnPressed, this, &MainWindow::onSearchPhone);
    connect(tblLookupTickets, &QTableWidget::cellClicked, [this](int row, int col) {
        Q_UNUSED(col);
        QTableWidgetItem *item = tblLookupTickets->item(row, 0);
        if (item) {
            if (txtCancelId) txtCancelId->setText(item->text());
            if (txtScanTicketId) txtScanTicketId->setText(item->text());
        }
    });

    refreshScanRoutesCombo();
    onSearchPhone();
    return tab;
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
        std::string myPhone = searchPhone.empty() ? resolveCurrentUserPhone() : searchPhone;
        if (!myPhone.empty()) {
            searchPhone = myPhone;
            txtSearchPhone->setText(QString::fromStdString(myPhone));
        }

        // Nếu khách chưa có số điện thoại nào thì không hiển thị vé của ai khác
        if (searchPhone.empty()) {
            return;
        }
    }

    const LinkedList<Ticket*>& list = ticketMgr.getTicketList();
    int row = 0;
    for (int i = 0; i < list.size(); i++) {
        bool match = false;
        if (isCustomer) {
            // Khách hàng: CHỈ hiển thị vé có SĐT khớp hoặc Tên khớp với tài khoản
            if (!searchPhone.empty() && list[i]->getPassengerPhone() == searchPhone) {
                match = true;
            } else if (list[i]->getPassengerName() == currentAccount->getFullName()) {
                match = true;
            }
        } else {
            // Quản trị viên / Nhân viên: Nếu để trống thì hiển thị toàn bộ vé, có nhập thì lọc theo SĐT
            if (searchPhone.empty() || list[i]->getPassengerPhone() == searchPhone) {
                match = true;
            }
        }

        if (match) {
            tblLookupTickets->insertRow(row);

            QTableWidgetItem *item0 = new QTableWidgetItem(QString::fromStdString(list[i]->getTicketId()));
            QFont f = item0->font(); f.setBold(true); item0->setFont(f);
            item0->setTextAlignment(Qt::AlignCenter);
            tblLookupTickets->setItem(row, 0, item0);

            tblLookupTickets->setItem(row, 1, new QTableWidgetItem(QString::fromStdString(list[i]->getPassengerName())));
            tblLookupTickets->setItem(row, 2, new QTableWidgetItem(QString::fromStdString(list[i]->getPassengerPhone())));
            tblLookupTickets->setItem(row, 3, new QTableWidgetItem(QString::fromStdString(list[i]->getBookingDate())));

            QString detail = "Bus nội đô DanaBus";
            CityBusTicket* ct = dynamic_cast<CityBusTicket*>(list[i]);
            if (ct) {
                QString expStr = QString::fromStdString(ct->getExpiryDate().empty() ? ct->getBookingDate() : ct->getExpiryDate());
                if (ct->getTicketType() == CityTicketType::SINGLE_PASS) {
                    detail = QString("Vé lượt [%1] | Lượt: %2/1 | HSD: %3")
                             .arg(QString::fromStdString(ct->getRouteId()))
                             .arg(ct->isSingleRideUsed() ? 1 : 0)
                             .arg(expStr);
                } else if (ct->getTicketType() == CityTicketType::MONTHLY_SINGLE_ROUTE) {
                    detail = QString("Tháng đơn tuyến [%1] | Quét: %2 | HSD: %3")
                             .arg(QString::fromStdString(ct->getRouteId()))
                             .arg(ct->getScanCount())
                             .arg(expStr);
                } else {
                    detail = QString("Tháng liên tuyến [Toàn hệ thống] | Quét: %1 | HSD: %2")
                             .arg(ct->getScanCount())
                             .arg(expStr);
                }
            }
            IntercityBusTicket* it = dynamic_cast<IntercityBusTicket*>(list[i]);
            if (it) {
                detail = QString("Ghế %1 (%2)").arg(it->getSeatNumber(), 2, 10, QChar('0')).arg(QString::fromStdString(it->getTripId()));
            }
            tblLookupTickets->setItem(row, 4, new QTableWidgetItem(detail));

            QTableWidgetItem *pItem = new QTableWidgetItem(QString("%1 đ").arg(formatCurrencyVND(list[i]->calculateFinalPrice())));
            pItem->setTextAlignment(Qt::AlignRight | Qt::AlignVCenter);
            pItem->setForeground(QColor("#059669"));
            QFont fp = pItem->font(); fp.setBold(true); pItem->setFont(fp);
            tblLookupTickets->setItem(row, 5, pItem);

            bool isPaid = (list[i]->getStatus() == TicketStatus::PAID);
            if (isPaid) {
                tblLookupTickets->setCellWidget(row, 6, createBadgeWidget("✓ Đã thanh toán", "#dcfce7", "#15803d"));

                QWidget *w = new QWidget();
                QHBoxLayout *lay = new QHBoxLayout(w);
                lay->setContentsMargins(4, 2, 4, 2);
                lay->setAlignment(Qt::AlignCenter);
                QPushButton *btnRowCancel = new QPushButton("🗑️ Hủy", w);
                btnRowCancel->setCursor(Qt::PointingHandCursor);
                btnRowCancel->setStyleSheet("QPushButton { background-color: #fef2f2; color: #dc2626; border: 1px solid #fecaca; border-radius: 4px; font-weight: bold; font-size: 11px; padding: 4px 8px; } QPushButton:hover { background-color: #fee2e2; }");
                lay->addWidget(btnRowCancel);
                tblLookupTickets->setCellWidget(row, 7, w);

                std::string currentTId = list[i]->getTicketId();
                connect(btnRowCancel, &QPushButton::clicked, [this, currentTId]() {
                    txtCancelId->setText(QString::fromStdString(currentTId));
                    onCancelTicket();
                });
            } else {
                tblLookupTickets->setCellWidget(row, 6, createBadgeWidget("✕ Đã hủy vé", "#fee2e2", "#b91c1c"));
                tblLookupTickets->setCellWidget(row, 7, createBadgeWidget("--", "#f8fafc", "#94a3b8"));
            }
            row++;
        }
    }
    tblLookupTickets->resizeRowsToContents();
    if (lblLookupFooter) {
        lblLookupFooter->setText(QString("Hiển thị %1 vé được tìm thấy").arg(row));
    }
}

void MainWindow::onCancelTicket() {
    std::string tId = txtCancelId->text().trimmed().toStdString();
    if (tId.empty()) {
        showModernAlert(this, ModernDialogTone::Warning, "Chưa nhập mã vé",
                        "Vui lòng nhập hoặc chọn một mã vé trong bảng để hủy.");
        return;
    }

    if (!showModernConfirm(this, ModernDialogTone::Danger, "Xác nhận hủy vé",
                           QString("Bạn có chắc chắn muốn hủy vé mã %1? Ghế đã đặt (nếu có) sẽ được mở lại.").arg(QString::fromStdString(tId)),
                           "Xác nhận hủy", "Quay lại")) {
        return;
    }

    if (ticketMgr.cancelTicket(tId, &tripMgr)) {
        saveData();
        showModernAlert(this, ModernDialogTone::Success, "Hủy vé thành công",
                        "Vé đã được hủy khỏi hệ thống và chỗ ngồi đã được mở lại.");
        onSearchPhone();
        txtCancelId->clear();
    } else {
        showModernAlert(this, ModernDialogTone::Error, "Không thể hủy vé",
                        "Không tìm thấy mã vé hoặc vé này đã bị hủy trước đó.");
    }
}

void MainWindow::onScanCityTicket() {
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
        showModernAlert(this, ModernDialogTone::Success, "Quét vé hợp lệ!",
                        QString::fromStdString(res.message));
    } else {
        showModernAlert(this, ModernDialogTone::Error, "Từ chối quét vé",
                        QString::fromStdString(res.message));
    }
}

QWidget* MainWindow::createAdminManageTab() {
    QWidget *tab = new QWidget();
    QVBoxLayout *layout = new QVBoxLayout(tab);
    layout->setContentsMargins(14, 12, 14, 12);
    layout->setSpacing(10);

    QHBoxLayout *topBar = new QHBoxLayout();
    topBar->setSpacing(8);

    btnNavRoutes = new QPushButton("Quản lý Tuyến xe");
    btnNavRoutes->setCursor(Qt::PointingHandCursor);

    btnNavBuses = new QPushButton("Quản lý Xe Bus");
    btnNavBuses->setCursor(Qt::PointingHandCursor);

    btnNavDrivers = new QPushButton("Danh sách Tài xế");
    btnNavDrivers->setCursor(Qt::PointingHandCursor);

    btnNavAccounts = new QPushButton("Danh sách Tài khoản");
    btnNavAccounts->setCursor(Qt::PointingHandCursor);

    topBar->addWidget(btnNavRoutes);
    topBar->addWidget(btnNavBuses);
    topBar->addWidget(btnNavDrivers);
    topBar->addWidget(btnNavAccounts);
    topBar->addStretch(1);

    txtSearchAdmin = new QLineEdit();
    txtSearchAdmin->setPlaceholderText("Tìm kiếm tuyến xe... 🔍");
    txtSearchAdmin->setFixedWidth(240);
    txtSearchAdmin->setStyleSheet("QLineEdit { padding: 7px 12px; font-size: 13px; border: 1.5px solid #cbd5e1; border-radius: 6px; background-color: #ffffff; color: #1e293b; } QLineEdit:focus { border-color: #0284c7; }");
    topBar->addWidget(txtSearchAdmin);

    btnAddAdmin = new QPushButton("+ Thêm Tuyến Mới");
    btnAddAdmin->setCursor(Qt::PointingHandCursor);
    btnAddAdmin->setStyleSheet("QPushButton { background: qlineargradient(x1:0, y1:0, x2:1, y2:0, stop:0 #0284c7, stop:1 #0369a1); color: white; font-weight: bold; font-size: 13px; padding: 8px 18px; border-radius: 6px; border: none; } QPushButton:hover { background: #0369a1; }");
    topBar->addWidget(btnAddAdmin);

    btnRemoveAdmin = new QPushButton("🗑️ Xóa Tuyến");
    btnRemoveAdmin->setCursor(Qt::PointingHandCursor);
    btnRemoveAdmin->setStyleSheet("QPushButton { background-color: #fef2f2; color: #dc2626; font-weight: bold; font-size: 13px; padding: 8px 18px; border-radius: 6px; border: 1.5px solid #fecaca; } QPushButton:hover { background-color: #fee2e2; }");
    topBar->addWidget(btnRemoveAdmin);

    layout->addLayout(topBar);

    QString tblStyle =
        "QTableWidget {"
        "  background-color: #ffffff;"
        "  alternate-background-color: #f0f9ff;"
        "  gridline-color: #f1f5f9;"
        "  font-size: 13px;"
        "  color: #1e293b;"
        "  border: 1px solid #e2e8f0;"
        "  border-radius: 8px;"
        "  selection-background-color: #e0f2fe;"
        "  selection-color: #0369a1;"
        "}"
        "QHeaderView::section {"
        "  background-color: #f8fafc;"
        "  color: #475569;"
        "  font-weight: 700;"
        "  font-size: 12px;"
        "  padding: 10px 10px;"
        "  border: none;"
        "  border-bottom: 2px solid #e2e8f0;"
        "}"
        "QTableWidget::item {"
        "  padding: 8px 10px;"
        "  border-bottom: 1px solid #f1f5f9;"
        "}"
        "QTableWidget::item:hover {"
        "  background-color: #f8fafc;"
        "}";

    stackAdmin = new QStackedWidget();

    QWidget *pageR = new QWidget();
    QVBoxLayout *rLay = new QVBoxLayout(pageR);
    rLay->setContentsMargins(0, 4, 0, 0);
    tblAdminRoutes = new QTableWidget();
    installTableZoom(tblAdminRoutes);
    tblAdminRoutes->verticalHeader()->setVisible(false);
    tblAdminRoutes->setColumnCount(10);
    tblAdminRoutes->setHorizontalHeaderLabels({"STT", "Mã tuyến", "Tên tuyến", "Điểm đi", "Điểm đến", "Giờ chạy (HĐ)", "Cự ly (km)", "Giá sàn (đ)", "Loại tuyến", "Thao tác"});
    tblAdminRoutes->setTextElideMode(Qt::ElideNone);
    tblAdminRoutes->setWordWrap(true);
    tblAdminRoutes->setEditTriggers(QAbstractItemView::NoEditTriggers);
    tblAdminRoutes->setSelectionBehavior(QAbstractItemView::SelectRows);
    tblAdminRoutes->setAlternatingRowColors(true);
    tblAdminRoutes->setStyleSheet(tblStyle);
    tblAdminRoutes->horizontalHeader()->setSectionResizeMode(QHeaderView::Interactive);
    tblAdminRoutes->horizontalHeader()->setSectionResizeMode(0, QHeaderView::Fixed);
    tblAdminRoutes->setColumnWidth(0, 52);
    tblAdminRoutes->setColumnWidth(1, 95);
    tblAdminRoutes->horizontalHeader()->setSectionResizeMode(2, QHeaderView::Stretch);
    tblAdminRoutes->horizontalHeader()->setSectionResizeMode(3, QHeaderView::Stretch);
    tblAdminRoutes->horizontalHeader()->setSectionResizeMode(4, QHeaderView::Stretch);
    tblAdminRoutes->setColumnWidth(5, 160);
    tblAdminRoutes->setColumnWidth(6, 90);
    tblAdminRoutes->setColumnWidth(7, 110);
    tblAdminRoutes->setColumnWidth(8, 150);
    tblAdminRoutes->setColumnWidth(9, 100);
    rLay->addWidget(tblAdminRoutes, 1);
    stackAdmin->addWidget(pageR);

    QWidget *pageB = new QWidget();
    QVBoxLayout *bLay = new QVBoxLayout(pageB);
    bLay->setContentsMargins(0, 4, 0, 0);
    tblAdminBuses = new QTableWidget();
    installTableZoom(tblAdminBuses);
    tblAdminBuses->verticalHeader()->setVisible(false);
    tblAdminBuses->setColumnCount(7);
    tblAdminBuses->setHorizontalHeaderLabels({"STT", "Biển số xe", "Họ tên tài xế", "Tổng sức chứa", "Phân loại xe", "Thông số chi tiết", "Thao tác"});
    tblAdminBuses->setTextElideMode(Qt::ElideNone);
    tblAdminBuses->setWordWrap(true);
    tblAdminBuses->setEditTriggers(QAbstractItemView::NoEditTriggers);
    tblAdminBuses->setSelectionBehavior(QAbstractItemView::SelectRows);
    tblAdminBuses->setAlternatingRowColors(true);
    tblAdminBuses->setStyleSheet(tblStyle);
    tblAdminBuses->horizontalHeader()->setSectionResizeMode(QHeaderView::Interactive);
    tblAdminBuses->horizontalHeader()->setSectionResizeMode(0, QHeaderView::Fixed);
    tblAdminBuses->setColumnWidth(0, 52);
    tblAdminBuses->setColumnWidth(1, 120);
    tblAdminBuses->horizontalHeader()->setSectionResizeMode(2, QHeaderView::Stretch);
    tblAdminBuses->setColumnWidth(3, 120);
    tblAdminBuses->setColumnWidth(4, 165);
    tblAdminBuses->horizontalHeader()->setSectionResizeMode(5, QHeaderView::Stretch);
    tblAdminBuses->setColumnWidth(6, 100);
    bLay->addWidget(tblAdminBuses, 1);
    stackAdmin->addWidget(pageB);

    QWidget *pageD = new QWidget();
    QVBoxLayout *dLay = new QVBoxLayout(pageD);
    dLay->setContentsMargins(0, 4, 0, 0);
    tblAdminDrivers = new QTableWidget();
    installTableZoom(tblAdminDrivers);
    tblAdminDrivers->verticalHeader()->setVisible(false);
    tblAdminDrivers->setColumnCount(5);
    tblAdminDrivers->setHorizontalHeaderLabels({"STT", "Họ và tên tài xế", "Biển số xe phụ trách", "Phân loại phương tiện", "Trạng thái"});
    tblAdminDrivers->setTextElideMode(Qt::ElideNone);
    tblAdminDrivers->setWordWrap(true);
    tblAdminDrivers->setEditTriggers(QAbstractItemView::NoEditTriggers);
    tblAdminDrivers->setSelectionBehavior(QAbstractItemView::SelectRows);
    tblAdminDrivers->setAlternatingRowColors(true);
    tblAdminDrivers->setStyleSheet(tblStyle);
    tblAdminDrivers->horizontalHeader()->setSectionResizeMode(QHeaderView::Interactive);
    tblAdminDrivers->horizontalHeader()->setSectionResizeMode(0, QHeaderView::Fixed);
    tblAdminDrivers->setColumnWidth(0, 52);
    tblAdminDrivers->horizontalHeader()->setSectionResizeMode(1, QHeaderView::Stretch);
    tblAdminDrivers->setColumnWidth(2, 170);
    tblAdminDrivers->setColumnWidth(3, 175);
    tblAdminDrivers->setColumnWidth(4, 160);
    dLay->addWidget(tblAdminDrivers, 1);
    stackAdmin->addWidget(pageD);

    QWidget *pageA = new QWidget();
    QVBoxLayout *aLay = new QVBoxLayout(pageA);
    aLay->setContentsMargins(0, 4, 0, 0);
    tblAdminAccounts = new QTableWidget();
    installTableZoom(tblAdminAccounts);
    tblAdminAccounts->verticalHeader()->setVisible(false);
    tblAdminAccounts->setColumnCount(9);
    tblAdminAccounts->setHorizontalHeaderLabels({"STT", "Tên đăng nhập", "Họ và tên", "Giới tính", "Ngày sinh", "SĐT", "Chức danh / Vai trò", "Mật khẩu", "Thao tác"});
    tblAdminAccounts->setTextElideMode(Qt::ElideNone);
    tblAdminAccounts->setWordWrap(true);
    tblAdminAccounts->setEditTriggers(QAbstractItemView::NoEditTriggers);
    tblAdminAccounts->setSelectionBehavior(QAbstractItemView::SelectRows);
    tblAdminAccounts->setAlternatingRowColors(true);
    tblAdminAccounts->setStyleSheet(tblStyle);
    tblAdminAccounts->horizontalHeader()->setSectionResizeMode(QHeaderView::Interactive);
    tblAdminAccounts->horizontalHeader()->setSectionResizeMode(0, QHeaderView::Fixed);
    tblAdminAccounts->setColumnWidth(0, 50);
    tblAdminAccounts->setColumnWidth(1, 130);
    tblAdminAccounts->horizontalHeader()->setSectionResizeMode(2, QHeaderView::Stretch);
    tblAdminAccounts->setColumnWidth(3, 85);
    tblAdminAccounts->setColumnWidth(4, 105);
    tblAdminAccounts->setColumnWidth(5, 115);
    tblAdminAccounts->setColumnWidth(6, 195);
    tblAdminAccounts->setColumnWidth(7, 95);
    tblAdminAccounts->setColumnWidth(8, 95);
    aLay->addWidget(tblAdminAccounts, 1);
    stackAdmin->addWidget(pageA);

    layout->addWidget(stackAdmin, 1);

    QHBoxLayout *footerLay = new QHBoxLayout();
    lblAdminFooter = new QLabel("Hiển thị 1-14 trong số 14 tuyến");
    lblAdminFooter->setStyleSheet("color: #64748b; font-size: 13px; font-weight: 500;");
    footerLay->addWidget(lblAdminFooter);
    footerLay->addStretch();

    QPushButton *btnExpandAdmin = createExpandTableButton(tab);
    connect(btnExpandAdmin, &QPushButton::clicked, [this]() {
        QTableWidget *activeTbl = tblAdminRoutes;
        QString title = "Danh sách Tuyến xe";
        if (currentAdminTab == 1) { activeTbl = tblAdminBuses; title = "Danh sách Xe Bus"; }
        else if (currentAdminTab == 2) { activeTbl = tblAdminDrivers; title = "Danh sách Tài xế"; }
        else if (currentAdminTab == 3) { activeTbl = tblAdminAccounts; title = "Danh sách Tài khoản"; }
        showExpandedTableDialog(this, activeTbl, title);
    });
    footerLay->addWidget(btnExpandAdmin);

    QHBoxLayout *pageBtns = new QHBoxLayout();
    pageBtns->setSpacing(4);
    QPushButton *btnPrev = new QPushButton("<");
    btnPrev->setFixedSize(28, 28);
    btnPrev->setStyleSheet("QPushButton { background-color: #ffffff; border: 1px solid #cbd5e1; border-radius: 4px; color: #64748b; font-weight: bold; } QPushButton:hover { background-color: #f1f5f9; }");
    QPushButton *btnPage1 = new QPushButton("1");
    btnPage1->setFixedSize(28, 28);
    btnPage1->setStyleSheet("QPushButton { background-color: #0284c7; border: 1px solid #0284c7; border-radius: 4px; color: #ffffff; font-weight: bold; }");
    QPushButton *btnNext = new QPushButton(">");
    btnNext->setFixedSize(28, 28);
    btnNext->setStyleSheet("QPushButton { background-color: #ffffff; border: 1px solid #cbd5e1; border-radius: 4px; color: #64748b; font-weight: bold; } QPushButton:hover { background-color: #f1f5f9; }");
    pageBtns->addWidget(btnPrev);
    pageBtns->addWidget(btnPage1);
    pageBtns->addWidget(btnNext);
    footerLay->addLayout(pageBtns);

    layout->addLayout(footerLay);

    connect(btnNavRoutes, &QPushButton::clicked, [this]() { setAdminSubTab(0); });
    connect(btnNavBuses, &QPushButton::clicked, [this]() { setAdminSubTab(1); });
    connect(btnNavDrivers, &QPushButton::clicked, [this]() { setAdminSubTab(2); });
    connect(btnNavAccounts, &QPushButton::clicked, [this]() { setAdminSubTab(3); });

    connect(txtSearchAdmin, &QLineEdit::textChanged, this, &MainWindow::onFilterAdminTable);

    connect(btnAddAdmin, &QPushButton::clicked, [this]() {
        if (currentAdminTab == 0) onAddRoute();
        else if (currentAdminTab == 1) onAddBus();
        else if (currentAdminTab == 3) onAddAccount();
    });
    connect(btnRemoveAdmin, &QPushButton::clicked, [this]() {
        if (currentAdminTab == 0) onRemoveRoute();
        else if (currentAdminTab == 1) onRemoveBus();
        else if (currentAdminTab == 3) onRemoveAccount();
    });

    setAdminSubTab(0);
    return tab;
}

void MainWindow::setAdminSubTab(int tabIndex) {
    currentAdminTab = tabIndex;
    stackAdmin->setCurrentIndex(tabIndex);
    animateAdminSubTabTransition(tabIndex);

    QString activeStyle = "QPushButton { background-color: #0284c7; color: white; font-weight: bold; font-size: 13px; padding: 7px 16px; border-radius: 6px; border: none; }";
    QString inactiveStyle = "QPushButton { background-color: #ffffff; color: #334155; font-weight: bold; font-size: 13px; padding: 7px 16px; border-radius: 6px; border: 1.5px solid #cbd5e1; } QPushButton:hover { background-color: #f1f5f9; }";

    btnNavRoutes->setStyleSheet(tabIndex == 0 ? activeStyle : inactiveStyle);
    btnNavBuses->setStyleSheet(tabIndex == 1 ? activeStyle : inactiveStyle);
    btnNavDrivers->setStyleSheet(tabIndex == 2 ? activeStyle : inactiveStyle);
    if (btnNavAccounts) btnNavAccounts->setStyleSheet(tabIndex == 3 ? activeStyle : inactiveStyle);

    bool isStaff = (currentAccount && currentAccount->getRole() == UserRole::STAFF);

    if (tabIndex == 0) {
        txtSearchAdmin->setPlaceholderText("Tìm kiếm tuyến xe... 🔍");
        btnAddAdmin->setText("+ Thêm Tuyến Mới");
        btnRemoveAdmin->setText("🗑️ Xóa Tuyến");
        if (isStaff) {
            btnAddAdmin->hide();
            btnRemoveAdmin->hide();
        } else {
            btnAddAdmin->show();
            btnRemoveAdmin->show();
        }
    } else if (tabIndex == 1) {
        txtSearchAdmin->setPlaceholderText("Tìm kiếm xe bus... 🔍");
        btnAddAdmin->setText("+ Thêm Xe Mới");
        btnRemoveAdmin->setText("🗑️ Xóa Xe");
        if (isStaff) {
            btnAddAdmin->hide();
            btnRemoveAdmin->hide();
        } else {
            btnAddAdmin->show();
            btnRemoveAdmin->show();
        }
    } else if (tabIndex == 2) {
        txtSearchAdmin->setPlaceholderText("Tìm kiếm tài xế... 🔍");
        btnAddAdmin->hide();
        btnRemoveAdmin->hide();
    } else if (tabIndex == 3) {
        txtSearchAdmin->setPlaceholderText("Tìm kiếm tài khoản (tên, họ tên, quyền)... 🔍");
        btnAddAdmin->setText("+ Thêm Tài Khoản Mới");
        btnRemoveAdmin->setText("🗑️ Xóa Tài Khoản");
        if (isStaff) {
            btnAddAdmin->hide();
            btnRemoveAdmin->hide();
        } else {
            btnAddAdmin->show();
            btnRemoveAdmin->show();
        }
    }

    txtSearchAdmin->clear();
    refreshAdminData();
}

void MainWindow::refreshAdminData() {
    bool isStaff = (currentAccount && currentAccount->getRole() == UserRole::STAFF);
    if (tblAdminRoutes) tblAdminRoutes->setColumnHidden(9, isStaff);
    if (tblAdminBuses) tblAdminBuses->setColumnHidden(6, isStaff);

    tblAdminRoutes->setRowCount(0);
    const LinkedList<Route>& rList = routeMgr.getRouteList();
    for (int i = 0; i < rList.size(); i++) {
        tblAdminRoutes->insertRow(i);

        QTableWidgetItem *sttItem = new QTableWidgetItem(QString::number(i + 1));
        sttItem->setTextAlignment(Qt::AlignCenter);
        tblAdminRoutes->setItem(i, 0, sttItem);

        QTableWidgetItem *rIdItem = new QTableWidgetItem(QString::fromStdString(rList[i].getRouteId()));
        QFont fBold = rIdItem->font(); fBold.setBold(true);
        rIdItem->setFont(fBold);
        tblAdminRoutes->setItem(i, 1, rIdItem);

        tblAdminRoutes->setItem(i, 2, new QTableWidgetItem(QString::fromStdString(rList[i].getRouteName())));

        tblAdminRoutes->setItem(i, 3, new QTableWidgetItem(QString::fromStdString(rList[i].getDeparture())));

        tblAdminRoutes->setItem(i, 4, new QTableWidgetItem(QString::fromStdString(rList[i].getDestination())));

        // Giờ chạy hoạt động
        QString routeTimeStr = QString::fromStdString(rList[i].getDepartureTime()) + " - " + QString::fromStdString(rList[i].getArrivalTime());
        tblAdminRoutes->setCellWidget(i, 5, createBadgeWidget("⏰ " + routeTimeStr, "#eff6ff", "#1d4ed8"));

        QTableWidgetItem *distItem = new QTableWidgetItem(QString::number(rList[i].getDistanceKm()));
        distItem->setTextAlignment(Qt::AlignCenter);
        tblAdminRoutes->setItem(i, 6, distItem);

        QTableWidgetItem *priceItem = new QTableWidgetItem(formatCurrencyVND(rList[i].getBasePrice()));
        priceItem->setTextAlignment(Qt::AlignRight | Qt::AlignVCenter);
        tblAdminRoutes->setItem(i, 7, priceItem);

        bool isCity = (rList[i].getRouteType() == BusType::CITY);
        tblAdminRoutes->setItem(i, 8, new QTableWidgetItem(""));
        if (isCity) {
            tblAdminRoutes->setCellWidget(i, 8, createBadgeWidget("Nội đô DanaBus", "#e0f2fe", "#0284c7"));
        } else {
            tblAdminRoutes->setCellWidget(i, 8, createBadgeWidget("Liên tỉnh liền kề", "#ffedd5", "#ea580c"));
        }

        tblAdminRoutes->setItem(i, 9, new QTableWidgetItem(""));
        tblAdminRoutes->setCellWidget(i, 9, createActionWidget(QString::fromStdString(rList[i].getRouteId()), true));
    }
    tblAdminRoutes->resizeRowsToContents();

    tblAdminBuses->setRowCount(0);
    tblAdminDrivers->setRowCount(0);
    const LinkedList<Bus*>& bList = busMgr.getBusList();
    for (int i = 0; i < bList.size(); i++) {
        tblAdminBuses->insertRow(i);

        QTableWidgetItem *sttItem = new QTableWidgetItem(QString::number(i + 1));
        sttItem->setTextAlignment(Qt::AlignCenter);
        tblAdminBuses->setItem(i, 0, sttItem);

        QTableWidgetItem *plateItem = new QTableWidgetItem(QString::fromStdString(bList[i]->getBusPlate()));
        QFont fBold = plateItem->font(); fBold.setBold(true);
        plateItem->setFont(fBold);
        tblAdminBuses->setItem(i, 1, plateItem);

        tblAdminBuses->setItem(i, 2, new QTableWidgetItem(QString::fromStdString(bList[i]->getDriverName())));

        QTableWidgetItem *capItem = new QTableWidgetItem(QString("%1 chỗ").arg(bList[i]->getTotalCapacity()));
        capItem->setTextAlignment(Qt::AlignCenter);
        tblAdminBuses->setItem(i, 3, capItem);

        bool isCity = (bList[i]->getType() == BusType::CITY);
        tblAdminBuses->setItem(i, 4, new QTableWidgetItem(""));
        if (isCity) {
            tblAdminBuses->setCellWidget(i, 4, createBadgeWidget("Xe bus DanaBus", "#e0f2fe", "#0284c7"));
        } else {
            tblAdminBuses->setCellWidget(i, 4, createBadgeWidget("Xe khách liên tỉnh", "#ffedd5", "#c2410c"));
        }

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
        tblAdminDrivers->setItem(i, 2, new QTableWidgetItem(QString::fromStdString(bList[i]->getBusPlate())));

        QString drvType = isCity ? "Bus nội đô" : "Xe khách liên tỉnh";
        tblAdminDrivers->setItem(i, 3, new QTableWidgetItem(""));
        tblAdminDrivers->setCellWidget(i, 3, createBadgeWidget(drvType, isCity ? "#e0f2fe" : "#ffedd5", isCity ? "#0284c7" : "#c2410c"));

        tblAdminDrivers->setItem(i, 4, new QTableWidgetItem(""));
        tblAdminDrivers->setCellWidget(i, 4, createBadgeWidget("🟢 Đang hoạt động", "#dcfce7", "#15803d"));
    }
    tblAdminBuses->resizeRowsToContents();
    tblAdminDrivers->resizeRowsToContents();

    const LinkedList<Account>& accList = accMgr.getAccountList();
    if (tblAdminAccounts) {
        tblAdminAccounts->setRowCount(0);
        for (int i = 0; i < accList.size(); i++) {
            tblAdminAccounts->insertRow(i);

            QTableWidgetItem *sttItem = new QTableWidgetItem(QString::number(i + 1));
            sttItem->setTextAlignment(Qt::AlignCenter);
            tblAdminAccounts->setItem(i, 0, sttItem);

            QTableWidgetItem *uItem = new QTableWidgetItem(QString::fromStdString(accList[i].getUsername()));
            QFont fBold = uItem->font(); fBold.setBold(true);
            uItem->setFont(fBold);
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
                tblAdminAccounts->setCellWidget(i, 6, createBadgeWidget("👑 Quản trị viên (Admin)", "#fee2e2", "#dc2626"));
            } else if (role == UserRole::STAFF) {
                tblAdminAccounts->setCellWidget(i, 6, createBadgeWidget("👤 Nhân viên điều hành", "#e0f2fe", "#0284c7"));
            } else {
                tblAdminAccounts->setCellWidget(i, 6, createBadgeWidget("👥 Khách hàng", "#dcfce7", "#15803d"));
            }

            QTableWidgetItem *pwdItem = new QTableWidgetItem("••••••••");
            pwdItem->setTextAlignment(Qt::AlignCenter);
            pwdItem->setToolTip("Mật khẩu đã được bảo mật");
            tblAdminAccounts->setItem(i, 7, pwdItem);

            tblAdminAccounts->setItem(i, 8, new QTableWidgetItem(""));
            tblAdminAccounts->setCellWidget(i, 8, createAccountActionWidget(QString::fromStdString(accList[i].getUsername())));
        }
        tblAdminAccounts->resizeRowsToContents();
    }

    if (currentAdminTab == 0) {
        lblAdminFooter->setText(QString("Hiển thị 1-%1 trong số %2 tuyến").arg(rList.size()).arg(rList.size()));
    } else if (currentAdminTab == 1) {
        lblAdminFooter->setText(QString("Hiển thị 1-%1 trong số %2 xe bus").arg(bList.size()).arg(bList.size()));
    } else if (currentAdminTab == 2) {
        lblAdminFooter->setText(QString("Hiển thị 1-%1 trong số %2 tài xế").arg(bList.size()).arg(bList.size()));
    } else {
        lblAdminFooter->setText(QString("Hiển thị 1-%1 trong số %2 tài khoản").arg(accList.size()).arg(accList.size()));
    }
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

void MainWindow::onDeleteRouteDirect(const QString& routeId) {
    if (currentAccount && currentAccount->getRole() == UserRole::STAFF) {
        showModernAlert(this, ModernDialogTone::Warning, "Phân quyền",
                        "Tài khoản Nhân viên chỉ có quyền Tra cứu / Xem thông tin, không thể xóa.");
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

    if (!currentTable) return;
    int visibleCount = 0;
    for (int r = 0; r < currentTable->rowCount(); r++) {
        bool match = false;
        if (q.isEmpty()) {
            match = true;
        } else {
            for (int c = 0; c < currentTable->columnCount(); c++) {
                QTableWidgetItem *item = currentTable->item(r, c);
                if (item && item->text().toLower().contains(q)) {
                    match = true;
                    break;
                }
            }
        }
        currentTable->setRowHidden(r, !match);
        if (match) visibleCount++;
    }

    QString itemTypeName = (currentAdminTab == 0) ? "tuyến xe" : (currentAdminTab == 1) ? "xe bus" : (currentAdminTab == 2) ? "tài xế" : "tài khoản";
    lblAdminFooter->setText(QString("Hiển thị 1-%1 trong số %2 %3").arg(visibleCount).arg(currentTable->rowCount()).arg(itemTypeName));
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
        cbRole->addItem("👤 Nhân viên điều hành (STAFF)", "STAFF");
        cbRole->addItem("👥 Khách hàng (USER)", "USER");
        cbRole->addItem("👑 Quản trị viên (ADMIN)", "ADMIN");
        cbRole->setStyleSheet(modernDialogComboStyle());
    } else {
        txtRole = new QLineEdit(dlg.cardWidget());
        txtRole->setFixedHeight(40);
        txtRole->setReadOnly(true);
        txtRole->setText("👥 Vai trò: Khách hàng (USER) [Nhân viên tạo]");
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
    cbRole->addItem("👥 Khách hàng (USER)", "USER");
    cbRole->addItem("👤 Nhân viên điều hành (STAFF)", "STAFF");
    cbRole->addItem("👑 Quản trị viên (ADMIN)", "ADMIN");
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
    QVBoxLayout *layout = new QVBoxLayout(tab);
    layout->setContentsMargins(16, 12, 16, 14);
    layout->setSpacing(12);

    QHBoxLayout *topLay = new QHBoxLayout();
    lblTotalRevenue = new QLabel("💰 TỔNG DOANH THU TOÀN HỆ THỐNG: 0 VNĐ");
    lblTotalRevenue->setWordWrap(true);
    lblTotalRevenue->setStyleSheet("font-size: 16px; font-weight: 800; color: #ffffff; padding: 14px 20px; background: qlineargradient(x1:0, y1:0, x2:1, y2:0, stop:0 #059669, stop:1 #047857); border-radius: 8px; border: none;");
    topLay->addWidget(lblTotalRevenue, 1);

    btnRefreshAnalytics = new QPushButton("🔄  Làm Mới Số Liệu");
    btnRefreshAnalytics->setCursor(Qt::PointingHandCursor);
    btnRefreshAnalytics->setStyleSheet(
        "QPushButton {"
        "  font-weight: bold;"
        "  font-size: 13px;"
        "  padding: 12px 24px;"
        "  background: qlineargradient(x1:0, y1:0, x2:1, y2:0, stop:0 #0284c7, stop:1 #0369a1);"
        "  color: white;"
        "  border-radius: 8px;"
        "  border: none;"
        "}"
        "QPushButton:hover { background: #0369a1; }"
    );
    topLay->addWidget(btnRefreshAnalytics);
    layout->addLayout(topLay);

    QHBoxLayout *midLay = new QHBoxLayout();
    midLay->setSpacing(12);

    lblTopCustomer = new QLabel("Khách hàng VIP: ");
    lblTopCustomer->setWordWrap(true);
    lblTopCustomer->setStyleSheet("padding: 12px 16px; background: qlineargradient(x1:0, y1:0, x2:1, y2:0, stop:0 #eff6ff, stop:1 #dbeafe); border: 1.5px solid #bfdbfe; border-radius: 8px; font-size: 13px; color: #1e40af;");
    midLay->addWidget(lblTopCustomer, 1);

    lblTripStats = new QLabel("Chuyến xe nổi bật: ");
    lblTripStats->setWordWrap(true);
    lblTripStats->setStyleSheet("padding: 12px 16px; background: qlineargradient(x1:0, y1:0, x2:1, y2:0, stop:0 #faf5ff, stop:1 #f3e8ff); border: 1.5px solid #e9d5ff; border-radius: 8px; font-size: 13px; color: #6b21a8;");
    midLay->addWidget(lblTripStats, 1);
    layout->addLayout(midLay);

    QTabWidget *tabStats = new QTabWidget();
    tabStats->setStyleSheet(
        "QTabWidget::pane {"
        "  border: 1px solid #e2e8f0;"
        "  background: #ffffff;"
        "  border-radius: 8px;"
        "  top: -1px;"
        "}"
        "QTabBar::tab {"
        "  background: #f8fafc;"
        "  color: #475569;"
        "  font-size: 13px;"
        "  font-weight: bold;"
        "  padding: 8px 16px;"
        "  margin-right: 4px;"
        "  border: 1px solid #e2e8f0;"
        "  border-radius: 6px;"
        "}"
        "QTabBar::tab:selected {"
        "  background: #0284c7;"
        "  color: #ffffff;"
        "  border: 1px solid #0284c7;"
        "}"
        "QTabBar::tab:hover:!selected {"
        "  background: #eff6ff;"
        "  color: #0284c7;"
        "}"
    );

    QString modernTblStyle =
        "QTableWidget {"
        "  background-color: #ffffff;"
        "  alternate-background-color: #f0f9ff;"
        "  gridline-color: #f1f5f9;"
        "  border: 1px solid #e2e8f0;"
        "  border-radius: 8px;"
        "  font-size: 13px;"
        "  color: #1e293b;"
        "  selection-background-color: #e0f2fe;"
        "  selection-color: #0369a1;"
        "}"
        "QHeaderView::section {"
        "  background-color: #f8fafc;"
        "  color: #475569;"
        "  font-weight: 700;"
        "  font-size: 12px;"
        "  border: none;"
        "  border-bottom: 2px solid #e2e8f0;"
        "  padding: 9px 12px;"
        "}"
        "QTableWidget::item {"
        "  padding: 6px 10px;"
        "  border: none;"
        "}";

    auto makeSubTabWidget = [this](QTableWidget *table, const QString &infoText, const QString &expandTitle) -> QWidget* {
        installTableZoom(table);
        QWidget *w = new QWidget();
        QVBoxLayout *l = new QVBoxLayout(w);
        l->setContentsMargins(4, 6, 4, 4);
        l->setSpacing(8);
        l->addWidget(table, 1);

        QHBoxLayout *footer = new QHBoxLayout();
        footer->setContentsMargins(4, 2, 4, 4);
        QLabel *lblInfo = new QLabel(infoText);
        lblInfo->setStyleSheet("color: #64748b; font-size: 12px; font-weight: 500;");
        footer->addWidget(lblInfo);
        footer->addStretch();

        QPushButton *btnExpand = createExpandTableButton(w);
        QObject::connect(btnExpand, &QPushButton::clicked, [this, table, expandTitle]() {
            showExpandedTableDialog(this, table, expandTitle);
        });
        footer->addWidget(btnExpand);

        QPushButton *btnPrev = new QPushButton("<");
        btnPrev->setFixedSize(26, 26);
        btnPrev->setStyleSheet("QPushButton { background-color: #ffffff; border: 1px solid #cbd5e1; border-radius: 4px; color: #64748b; font-weight: bold; } QPushButton:hover { background-color: #f1f5f9; }");
        QPushButton *btnP1 = new QPushButton("1");
        btnP1->setFixedSize(26, 26);
        btnP1->setStyleSheet("QPushButton { background-color: #0284c7; border: 1px solid #0284c7; border-radius: 4px; color: #ffffff; font-weight: bold; }");
        QPushButton *btnNext = new QPushButton(">");
        btnNext->setFixedSize(26, 26);
        btnNext->setStyleSheet("QPushButton { background-color: #ffffff; border: 1px solid #cbd5e1; border-radius: 4px; color: #64748b; font-weight: bold; } QPushButton:hover { background-color: #f1f5f9; }");
        footer->addWidget(btnPrev);
        footer->addWidget(btnP1);
        footer->addWidget(btnNext);

        l->addLayout(footer);
        return w;
    };

    tblTopCustomers = new QTableWidget();
    tblTopCustomers->verticalHeader()->setVisible(false);
    tblTopCustomers->setColumnCount(5);
    tblTopCustomers->setHorizontalHeaderLabels({"Thứ hạng", "Họ và tên khách hàng", "Số điện thoại", "Số vé mua", "Tổng chi tiêu"});
    tblTopCustomers->setTextElideMode(Qt::ElideNone);
    tblTopCustomers->setWordWrap(true);
    tblTopCustomers->setEditTriggers(QAbstractItemView::NoEditTriggers);
    tblTopCustomers->setSelectionBehavior(QAbstractItemView::SelectRows);
    tblTopCustomers->setAlternatingRowColors(true);
    tblTopCustomers->setStyleSheet(modernTblStyle);
    tblTopCustomers->horizontalHeader()->setSectionResizeMode(QHeaderView::Interactive);
    tblTopCustomers->setColumnWidth(0, 85);
    tblTopCustomers->horizontalHeader()->setSectionResizeMode(1, QHeaderView::Stretch);
    tblTopCustomers->setColumnWidth(2, 130);
    tblTopCustomers->setColumnWidth(3, 110);
    tblTopCustomers->setColumnWidth(4, 150);
    tabStats->addTab(makeSubTabWidget(tblTopCustomers, "Hiển thị top 10 khách hàng chi tiêu nhiều nhất", "Top 10 Khách Hàng Chi Tiêu Nhất"), "🏆 Top 10 Khách Hàng Chi Tiêu Nhất");

    tblTopRoutes = new QTableWidget();
    tblTopRoutes->verticalHeader()->setVisible(false);
    tblTopRoutes->setColumnCount(6);
    tblTopRoutes->setHorizontalHeaderLabels({"Thứ hạng", "Mã tuyến", "Tên tuyến đường", "Loại tuyến", "Số vé bán", "Tổng doanh thu"});
    tblTopRoutes->setTextElideMode(Qt::ElideNone);
    tblTopRoutes->setWordWrap(true);
    tblTopRoutes->setEditTriggers(QAbstractItemView::NoEditTriggers);
    tblTopRoutes->setSelectionBehavior(QAbstractItemView::SelectRows);
    tblTopRoutes->setAlternatingRowColors(true);
    tblTopRoutes->setStyleSheet(modernTblStyle);
    tblTopRoutes->horizontalHeader()->setSectionResizeMode(QHeaderView::Interactive);
    tblTopRoutes->setColumnWidth(0, 85);
    tblTopRoutes->setColumnWidth(1, 100);
    tblTopRoutes->horizontalHeader()->setSectionResizeMode(2, QHeaderView::Stretch);
    tblTopRoutes->setColumnWidth(3, 160);
    tblTopRoutes->setColumnWidth(4, 110);
    tblTopRoutes->setColumnWidth(5, 150);
    tabStats->addTab(makeSubTabWidget(tblTopRoutes, "Hiển thị top 10 tuyến xe có doanh thu cao nhất", "Top 10 Tuyến Xe Doanh Thu Cao"), "🛣️ Top 10 Tuyến Xe Doanh Thu Cao");

    tblTopBuses = new QTableWidget();
    tblTopBuses->verticalHeader()->setVisible(false);
    tblTopBuses->setColumnCount(6);
    tblTopBuses->setHorizontalHeaderLabels({"Thứ hạng", "Biển số xe", "Tài xế phụ trách", "Loại xe", "Số vé phục vụ", "Tổng doanh thu"});
    tblTopBuses->setTextElideMode(Qt::ElideNone);
    tblTopBuses->setWordWrap(true);
    tblTopBuses->setEditTriggers(QAbstractItemView::NoEditTriggers);
    tblTopBuses->setSelectionBehavior(QAbstractItemView::SelectRows);
    tblTopBuses->setAlternatingRowColors(true);
    tblTopBuses->setStyleSheet(modernTblStyle);
    tblTopBuses->horizontalHeader()->setSectionResizeMode(QHeaderView::Interactive);
    tblTopBuses->setColumnWidth(0, 110);
    tblTopBuses->setColumnWidth(1, 125);
    tblTopBuses->horizontalHeader()->setSectionResizeMode(2, QHeaderView::Stretch);
    tblTopBuses->setColumnWidth(3, 160);
    tblTopBuses->setColumnWidth(4, 120);
    tblTopBuses->setColumnWidth(5, 150);
    tabStats->addTab(makeSubTabWidget(tblTopBuses, "Hiển thị top 10 xe buýt có doanh thu phục vụ cao nhất", "Top 10 Xe Doanh Thu Cao"), "🚌 Top 10 Xe Doanh Thu Cao");

    tblOccupancy = new QTableWidget();
    tblOccupancy->verticalHeader()->setVisible(false);
    tblOccupancy->setColumnCount(7);
    tblOccupancy->setHorizontalHeaderLabels({"Mã chuyến", "Mã tuyến", "Ngày khởi hành", "Giờ chạy", "Tổng ghế", "Đã đặt", "Tỷ lệ lấp đầy"});
    tblOccupancy->setTextElideMode(Qt::ElideNone);
    tblOccupancy->setWordWrap(true);
    tblOccupancy->setEditTriggers(QAbstractItemView::NoEditTriggers);
    tblOccupancy->setSelectionBehavior(QAbstractItemView::SelectRows);
    tblOccupancy->setAlternatingRowColors(true);
    tblOccupancy->setStyleSheet(modernTblStyle);
    tblOccupancy->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    tabStats->addTab(makeSubTabWidget(tblOccupancy, "Hiển thị tỷ lệ lấp đầy các chuyến xe liên tỉnh", "Tỷ Lệ Lấp Đầy Chuyến Xe"), "📊 Tỷ Lệ Lấp Đầy Chuyến Xe");

    connect(tabStats, &QTabWidget::currentChanged, [tabStats](int idx) {
        applyFadeInAnimation(tabStats->widget(idx), 220, 0.2);
    });

    layout->addWidget(tabStats, 1);

    connect(btnRefreshAnalytics, &QPushButton::clicked, this, &MainWindow::onRefreshStats);

    refreshAnalyticsData();
    return tab;
}

void MainWindow::onRefreshStats() {
    refreshAnalyticsData();
}

void MainWindow::refreshAnalyticsData() {
    auto createRankBadge = [this](int idx) -> QWidget* {
        if (idx == 0) return createBadgeWidget("🥇 Top 1", "#fef3c7", "#b45309");
        if (idx == 1) return createBadgeWidget("🥈 Top 2", "#f1f5f9", "#475569");
        if (idx == 2) return createBadgeWidget("🥉 Top 3", "#ffedd5", "#c2410c");
        return createBadgeWidget(QString("#%1").arg(idx + 1), "#f8fafc", "#64748b");
    };

    long long rev = (long long)ticketMgr.calculateTotalRevenue();
    lblTotalRevenue->setText(QString("💰 TỔNG DOANH THU TOÀN HỆ THỐNG: %1 VNĐ").arg(formatCurrencyVND(rev)));

    std::vector<CustomerStat> custs = ticketMgr.getTopCustomerStats();
    if (!custs.empty()) {
        lblTopCustomer->setText(QString("👑 <b>KHÁCH HÀNG VIP SỐ 1</b><br/>"
                                        "Họ tên: <b>%1</b> | SĐT: %2<br/>"
                                        "Số vé đã mua: <b>%3 vé</b> | Tổng chi: <span style='color: #059669; font-weight: bold;'>%4 VNĐ</span>")
                                .arg(QString::fromStdString(custs[0].name))
                                .arg(QString::fromStdString(custs[0].phone))
                                .arg(custs[0].ticketCount)
                                .arg(formatCurrencyVND(custs[0].totalSpent)));
    } else {
        lblTopCustomer->setText("Chưa có dữ liệu khách hàng đặt vé.");
    }

    tblTopCustomers->setRowCount(0);
    int topCustLimit = (static_cast<int>(custs.size()) < 10) ? static_cast<int>(custs.size()) : 10;
    for (int i = 0; i < topCustLimit; i++) {
        tblTopCustomers->insertRow(i);
        tblTopCustomers->setCellWidget(i, 0, createRankBadge(i));
        tblTopCustomers->setItem(i, 1, new QTableWidgetItem(QString::fromStdString(custs[i].name)));
        tblTopCustomers->setItem(i, 2, new QTableWidgetItem(QString::fromStdString(custs[i].phone)));

        QTableWidgetItem *itemCount = new QTableWidgetItem(QString("%1 vé").arg(custs[i].ticketCount));
        itemCount->setTextAlignment(Qt::AlignCenter);
        tblTopCustomers->setItem(i, 3, itemCount);

        QTableWidgetItem *itemSpent = new QTableWidgetItem(QString("%1 VNĐ").arg(formatCurrencyVND(custs[i].totalSpent)));
        itemSpent->setTextAlignment(Qt::AlignRight | Qt::AlignVCenter);
        itemSpent->setForeground(QColor("#059669"));
        QFont font = itemSpent->font();
        font.setBold(true);
        itemSpent->setFont(font);
        tblTopCustomers->setItem(i, 4, itemSpent);
    }
    tblTopCustomers->resizeRowsToContents();

    std::vector<RouteStat> routeStats = ticketMgr.getTopRouteStats(routeMgr, tripMgr);
    tblTopRoutes->setRowCount(0);
    int topRouteLimit = (static_cast<int>(routeStats.size()) < 10) ? static_cast<int>(routeStats.size()) : 10;
    for (int i = 0; i < topRouteLimit; i++) {
        tblTopRoutes->insertRow(i);
        tblTopRoutes->setCellWidget(i, 0, createRankBadge(i));
        tblTopRoutes->setItem(i, 1, new QTableWidgetItem(QString::fromStdString(routeStats[i].routeId)));
        tblTopRoutes->setItem(i, 2, new QTableWidgetItem(QString::fromStdString(routeStats[i].routeName)));

        bool isCityRoute = (routeStats[i].routeType == "Nội thành");
        tblTopRoutes->setCellWidget(i, 3, createBadgeWidget(isCityRoute ? "Nội đô DanaBus" : "Liên tỉnh liền kề", isCityRoute ? "#e0f2fe" : "#ffedd5", isCityRoute ? "#0284c7" : "#c2410c"));

        QTableWidgetItem *itemCount = new QTableWidgetItem(QString("%1 vé").arg(routeStats[i].ticketCount));
        itemCount->setTextAlignment(Qt::AlignCenter);
        tblTopRoutes->setItem(i, 4, itemCount);

        QTableWidgetItem *itemRev = new QTableWidgetItem(QString("%1 VNĐ").arg(formatCurrencyVND(routeStats[i].totalRev)));
        itemRev->setTextAlignment(Qt::AlignRight | Qt::AlignVCenter);
        itemRev->setForeground(QColor("#0284c7"));
        QFont font = itemRev->font();
        font.setBold(true);
        itemRev->setFont(font);
        tblTopRoutes->setItem(i, 5, itemRev);
    }
    tblTopRoutes->resizeRowsToContents();

    std::vector<BusStat> busStats = ticketMgr.getTopBusStats(busMgr, tripMgr);
    tblTopBuses->setRowCount(0);
    int topBusLimit = (static_cast<int>(busStats.size()) < 10) ? static_cast<int>(busStats.size()) : 10;
    for (int i = 0; i < topBusLimit; i++) {
        tblTopBuses->insertRow(i);
        tblTopBuses->setCellWidget(i, 0, createRankBadge(i));
        tblTopBuses->setItem(i, 1, new QTableWidgetItem(QString::fromStdString(busStats[i].busPlate)));
        tblTopBuses->setItem(i, 2, new QTableWidgetItem(QString::fromStdString(busStats[i].driverName)));

        bool isCityBus = (busStats[i].busType == "Xe bus nội thành");
        tblTopBuses->setCellWidget(i, 3, createBadgeWidget(isCityBus ? "Bus DanaBus" : "Xe liên tỉnh", isCityBus ? "#e0f2fe" : "#ffedd5", isCityBus ? "#0284c7" : "#c2410c"));

        QTableWidgetItem *itemCount = new QTableWidgetItem(QString("%1 vé").arg(busStats[i].ticketCount));
        itemCount->setTextAlignment(Qt::AlignCenter);
        tblTopBuses->setItem(i, 4, itemCount);

        QTableWidgetItem *itemRev = new QTableWidgetItem(QString("%1 VNĐ").arg(formatCurrencyVND(busStats[i].totalRev)));
        itemRev->setTextAlignment(Qt::AlignRight | Qt::AlignVCenter);
        itemRev->setForeground(QColor("#7c3aed"));
        QFont font = itemRev->font();
        font.setBold(true);
        itemRev->setFont(font);
        tblTopBuses->setItem(i, 5, itemRev);
    }
    tblTopBuses->resizeRowsToContents();

    Trip* most = tripMgr.getMostBookedTrip();
    Trip* least = tripMgr.getLeastBookedTrip();
    double maxRate = 0.0, minRate = 0.0;
    Trip* high = tripMgr.getHighestOccupancyTrip(maxRate);
    Trip* low = tripMgr.getLowestOccupancyTrip(minRate);

    QString tripStr = "📈 <b>THỐNG KÊ CHUYẾN XE NỔI BẬT</b><br/>";
    if (most) {
        tripStr += QString("Đặt nhiều vé nhất: <b>%1</b> (%2 ghế)<br/>").arg(QString::fromStdString(most->getTripId())).arg(most->getTotalSeats() - most->getAvailableSeatsCount());
    }
    if (least) {
        tripStr += QString("Đặt ít vé nhất: <b>%1</b> (%2 ghế)<br/>").arg(QString::fromStdString(least->getTripId())).arg(least->getTotalSeats() - least->getAvailableSeatsCount());
    }
    if (high) {
        tripStr += QString("Lấp đầy cao nhất: <b>%1</b> (%2%)<br/>").arg(QString::fromStdString(high->getTripId())).arg(maxRate, 0, 'f', 1);
    }
    if (low) {
        tripStr += QString("Lấp đầy thấp nhất: <b>%1</b> (%2%)").arg(QString::fromStdString(low->getTripId())).arg(minRate, 0, 'f', 1);
    }
    lblTripStats->setText(tripStr);

    tblOccupancy->setRowCount(0);
    const LinkedList<Trip>& tripList = tripMgr.getTripList();
    for (int i = 0; i < tripList.size(); i++) {
        tblOccupancy->insertRow(i);
        int total = tripList[i].getTotalSeats();
        int booked = total - tripList[i].getAvailableSeatsCount();
        double rate = (total > 0) ? ((double)booked / total * 100.0) : 0.0;

        QTableWidgetItem *it0 = new QTableWidgetItem(QString::fromStdString(tripList[i].getTripId()));
        it0->setTextAlignment(Qt::AlignCenter);
        tblOccupancy->setItem(i, 0, it0);

        QTableWidgetItem *it1 = new QTableWidgetItem(QString::fromStdString(tripList[i].getRouteId()));
        it1->setTextAlignment(Qt::AlignCenter);
        tblOccupancy->setItem(i, 1, it1);

        QTableWidgetItem *it2 = new QTableWidgetItem(QString::fromStdString(tripList[i].getDepartureDate()));
        it2->setTextAlignment(Qt::AlignCenter);
        tblOccupancy->setItem(i, 2, it2);

        QTableWidgetItem *it3 = new QTableWidgetItem(QString::fromStdString(tripList[i].getDepartureTime()));
        it3->setTextAlignment(Qt::AlignCenter);
        tblOccupancy->setItem(i, 3, it3);

        QTableWidgetItem *it4 = new QTableWidgetItem(QString::number(total));
        it4->setTextAlignment(Qt::AlignCenter);
        tblOccupancy->setItem(i, 4, it4);

        QTableWidgetItem *it5 = new QTableWidgetItem(QString::number(booked));
        it5->setTextAlignment(Qt::AlignCenter);
        tblOccupancy->setItem(i, 5, it5);

        if (rate >= 80.0) {
            tblOccupancy->setCellWidget(i, 6, createBadgeWidget(QString("%1%").arg(rate, 0, 'f', 1), "#dcfce7", "#15803d"));
        } else if (rate >= 40.0) {
            tblOccupancy->setCellWidget(i, 6, createBadgeWidget(QString("%1%").arg(rate, 0, 'f', 1), "#e0f2fe", "#0284c7"));
        } else {
            tblOccupancy->setCellWidget(i, 6, createBadgeWidget(QString("%1%").arg(rate, 0, 'f', 1), "#fee2e2", "#b91c1c"));
        }
    }
    tblOccupancy->resizeRowsToContents();
}

void MainWindow::handleLoginAction() {
    std::string u = txtLoginUser->text().trimmed().toStdString();
    std::string p = txtLoginPass->text().toStdString();

    if (u.empty() || p.empty()) {
        lblLoginError->setText("⚠️ Vui lòng nhập đầy đủ tên đăng nhập và mật khẩu!");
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
        lblLoginError->setText("❌ Sai tên đăng nhập hoặc mật khẩu! Vui lòng thử lại.");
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
        cbRole->addItem("👤 Nhân viên bán vé (STAFF)", "STAFF");
        cbRole->addItem("👥 Khách hàng (USER)", "USER");
        cbRole->addItem("👑 Quản trị viên (ADMIN)", "ADMIN");
        cbRole->setStyleSheet(modernDialogComboStyle());
    } else {
        txtRole = new QLineEdit(regDlg.cardWidget());
        txtRole->setFixedHeight(40);
        txtRole->setReadOnly(true);
        txtRole->setText(isStaff ? "👥 Vai trò: Hành khách (USER) [Nhân viên tạo]"
                                 : "👥 Vai trò: Hành khách (USER) [Mặc định]");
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

        UserRole role = UserRole::USER;
        if (isAdmin && cbRole) {
            std::string roleCode = cbRole->currentData().toString().toStdString();
            role = Account::parseRole(roleCode);
        }

        bool ok = accMgr.registerAccount(u, p, role, fullName, gender, dobRaw, phone);
        if (ok) {
            FileManager::saveAccounts(accMgr, accountFile);
            FileManager::saveAccounts(accMgr, accountAltFile);
            refreshAdminData();

            QString roleDesc = (role == UserRole::STAFF) ? "Nhân viên (STAFF)" :
                               (role == UserRole::ADMIN) ? "Quản trị viên (ADMIN)" :
                                                           "Hành khách (USER)";

            showModernAlert(&regDlg, ModernDialogTone::Success, "Đăng ký thành công!",
                            QString("Tài khoản <b>%1</b> (%2)<br>Họ tên: <b>%3</b> | Giới tính: %4 | Ngày sinh: %5 | SĐT: %6")
                                .arg(QString::fromStdString(u), roleDesc,
                                     QString::fromStdString(fullName), QString::fromStdString(gender),
                                     QString::fromStdString(dobRaw), QString::fromStdString(phone)));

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
    ModernDialogBase dlg(this, 430);
    dlg.addHeaderBadgeAndTitle(ModernDialogTone::Info, "Khôi phục mật khẩu",
                               "Xác minh họ tên đã đăng ký để đặt lại mật khẩu mới");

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
        std::string newPass = txtNewPass->text().toStdString();
        std::string confPass = txtConfirmPass->text().toStdString();

        if (u.empty() || fullNameInput.isEmpty() || newPass.empty() || confPass.empty()) {
            lblErr->setText("Vui lòng điền đầy đủ tất cả các trường.");
            lblErr->show();
            return;
        }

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
        if (storedName.compare(fullNameInput, Qt::CaseInsensitive) != 0) {
            lblErr->setText("Họ và tên không khớp với thông tin tài khoản đã đăng ký.");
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

void MainWindow::updateUIPermissions() {
    if (!currentAccount) return;

    QString roleTitle = QString::fromStdString(currentAccount->getRoleVietnamese());
    QString name = QString::fromStdString(currentAccount->getFullName());
    QString user = QString::fromStdString(currentAccount->getUsername());
    UserRole role = currentAccount->getRole();

    QString roleColor = (role == UserRole::ADMIN) ? "#dc2626" : (role == UserRole::STAFF) ? "#4f46e5" : "#16a34a";
    lblUserInfo->setText(QString("Người dùng: <b>%1</b> (%2) | Chức danh: <span style='color: %3; font-weight: bold;'>%4</span>")
                         .arg(name, user, roleColor, roleTitle));

    bool isPassenger = (role == UserRole::USER);
    if (txtCityDepTime) {
        txtCityDepTime->setReadOnly(isPassenger);
        txtCityDepTime->setToolTip(isPassenger ? "Giờ hoạt động cố định theo tuyến xe (Hành khách không thể chỉnh sửa)" : "");
        txtCityDepTime->setStyleSheet(QString("QLineEdit { height: 38px; border: 1.5px solid #cbd5e1; border-radius: 6px; padding: 0 8px; font-size: 13px; font-weight: bold; background-color: %1; color: #1d4ed8; } QLineEdit:focus { border-color: #0284c7; }")
                                      .arg(isPassenger ? "#f8fafc" : "#ffffff"));
    }
    if (txtCityArrTime) {
        txtCityArrTime->setReadOnly(isPassenger);
        txtCityArrTime->setToolTip(isPassenger ? "Giờ hoạt động cố định theo tuyến xe (Hành khách không thể chỉnh sửa)" : "");
        txtCityArrTime->setStyleSheet(QString("QLineEdit { height: 38px; border: 1.5px solid #cbd5e1; border-radius: 6px; padding: 0 8px; font-size: 13px; font-weight: bold; background-color: %1; color: #b45309; } QLineEdit:focus { border-color: #0284c7; }")
                                      .arg(isPassenger ? "#f8fafc" : "#ffffff"));
    }

    if (role == UserRole::ADMIN) {
        lblMenuBanner->setText("⚙ MENU QUẢN TRỊ VIÊN - ĐIỀU HÀNH HỆ THỐNG & THỐNG KÊ");
        lblMenuBanner->setStyleSheet("font-size: 13px; font-weight: bold; color: #be123c; padding: 7px 14px; background: qlineargradient(x1:0, y1:0, x2:1, y2:0, stop:0 #fff1f2, stop:1 #ffe4e6); border-radius: 6px; border: 1.5px solid #fecdd3;");

        mainTabs->setTabText(3, "4. Quản Trị - Tuyến, Xe, Tài Xế, Tài Khoản");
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
        if (tblAdminRoutes) tblAdminRoutes->setColumnHidden(9, false);
        if (tblAdminBuses) tblAdminBuses->setColumnHidden(6, false);
        if (tblAdminAccounts) tblAdminAccounts->setColumnHidden(8, false);

        if (txtSearchPhone) {
            txtSearchPhone->setReadOnly(false);
            txtSearchPhone->clear();
            txtSearchPhone->setPlaceholderText("Nhập số điện thoại cần tra cứu (để trống xem tất cả)...");
        }

        btnRegisterAcc->show();
        mainTabs->setCurrentIndex(3);
        setAdminSubTab(0);
        refreshAdminData();
    } else if (role == UserRole::STAFF) {
        lblMenuBanner->setText("📋 MENU NHÂN VIÊN - BÁN VÉ & ĐIỀU HÀNH CHUYẾN XE");
        lblMenuBanner->setStyleSheet("font-size: 13px; font-weight: bold; color: #4338ca; padding: 7px 14px; background: qlineargradient(x1:0, y1:0, x2:1, y2:0, stop:0 #eef2ff, stop:1 #e0e7ff); border-radius: 6px; border: 1.5px solid #c7d2fe;");

        mainTabs->setTabText(3, "4. Tra Cứu - Tuyến, Xe, Tài Xế");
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
        if (tblAdminRoutes) tblAdminRoutes->setColumnHidden(9, true);
        if (tblAdminBuses) tblAdminBuses->setColumnHidden(6, true);
        if (tblAdminAccounts) tblAdminAccounts->setColumnHidden(8, true);
        if (btnAddAdmin) btnAddAdmin->hide();
        if (btnRemoveAdmin) btnRemoveAdmin->hide();

        if (txtSearchPhone) {
            txtSearchPhone->setReadOnly(false);
            txtSearchPhone->clear();
            txtSearchPhone->setPlaceholderText("Nhập số điện thoại cần tra cứu (để trống xem tất cả)...");
        }

        btnRegisterAcc->show();
        mainTabs->setCurrentIndex(0);
        refreshCityRoutesTable();
    } else {

        lblMenuBanner->setText("👋 MENU HÀNH KHÁCH - ĐẶT VÉ XE BUS TRỰC TUYẾN & TRA CỨU");
        lblMenuBanner->setStyleSheet("font-size: 13px; font-weight: bold; color: #047857; padding: 7px 14px; background: qlineargradient(x1:0, y1:0, x2:1, y2:0, stop:0 #ecfdf5, stop:1 #d1fae5); border-radius: 6px; border: 1.5px solid #a7f3d0;");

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
        mainTabs->setCurrentIndex(0);
        refreshCityRoutesTable();
    }
}

void MainWindow::onLogout() {
    currentAccount = nullptr;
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
