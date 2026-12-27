#include "UiWidgets.h"

// ==============================================================================
// PHẦN 1 — HÀM VẼ ICON, ĐỊNH DẠNG & Ô MẬT KHẨU (UiStyleHelpers)
// ==============================================================================

void drawFrontBusVector(QPainter &p,  const QRectF &box,  const QColor &busColor) {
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

QPixmap createLoginBusBadgePixmap(int size) {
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

QPixmap createSmallBusIconPixmap(int size) {
    const qreal dpr = 2.0;
    QPixmap pix(qRound(size * dpr), qRound(size * dpr));
    pix.setDevicePixelRatio(dpr);
    pix.fill(Qt::transparent);

    QPainter p(&pix);
    drawFrontBusVector(p, QRectF(1, 1, size - 2, size - 2), QColor("#1d6fe0"));
    p.end();
    return pix;
}

QPixmap createDanaBusHeaderLogoPixmap(int size) {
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

QIcon createUserOutlineIcon(const QColor &color) {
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

QIcon createLockOutlineIcon(const QColor &color) {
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

QIcon createEyeOutlineIcon(bool visible,  const QColor &color) {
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

QIcon createSearchOutlineIcon(const QColor &color) {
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

QIcon createEditOutlineIcon(const QColor &color) {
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

QIcon createTrashOutlineIcon(const QColor &color) {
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

QIcon createSwapOutlineIcon(const QColor &color) {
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

QString formatCurrencyVND(double amount) {
    long long val = (long long)amount;
    QString s = QString::number(val);
    int len = s.length();
    for (int i = len - 3; i > 0; i -= 3) {
        s.insert(i, '.');
    }
    return s;
}

QString formatCurrencyVN(double amount) {
    return formatCurrencyVND(amount) + " ₫";
}

QString formatDistanceVN(double km) {
    QString s = QString::number(km, 'f', 1);
    if (s.endsWith(".0")) {
        s.chop(2);
    } else {
        s.replace('.', ',');
    }
    return s;
}

void applyMonoCodeStyle(QTableWidgetItem *item) {
    if (!item) return;
    QFont f = item->font();
    f.setWeight(QFont::DemiBold);
    item->setFont(f);
    item->setForeground(QColor("#0f172a"));
}

QWidget* createRoutePlateWidget(const QString& routeId,  bool isCity) {
    QWidget *w = new QWidget();
    QHBoxLayout *lay = new QHBoxLayout(w);
    lay->setContentsMargins(6, 0, 6, 0);
    lay->setAlignment(Qt::AlignCenter);

    QLabel *lbl = new QLabel(routeId, w);
    lbl->setAlignment(Qt::AlignCenter);
    lbl->setMinimumWidth(56);
    lbl->setStyleSheet(isCity
        ? "background-color: #1d6fe0; color: #ffffff; border: none; border-radius: 10px; padding: 3px 10px; font-size: 12px; font-weight: 700;"
        : "background-color: #e6f1fd; color: #0c2340; border: 1px solid #bcd3e8; border-radius: 10px; padding: 3px 10px; font-size: 12px; font-weight: 700;");

    lay->addWidget(lbl);
    return w;
}

QWidget* createDotStatusWidget(const QString& text,  const QString& dotColor,  const QString& textColor) {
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

void applyCardElevation(QWidget *card,  int blur,  int yOffset,  int alpha) {
    if (!card) return;
    QGraphicsDropShadowEffect *shadow = new QGraphicsDropShadowEffect(card);
    shadow->setBlurRadius(blur);
    shadow->setOffset(0, yOffset);
    shadow->setColor(QColor(18, 48, 79, alpha));
    card->setGraphicsEffect(shadow);
}

void applyHeaderAlignments(QTableWidget *tbl,  const QVector<Qt::Alignment> &aligns) {
    if (!tbl) return;
    for (int c = 0; c < aligns.size() && c < tbl->columnCount(); c++) {
        if (QTableWidgetItem *hdr = tbl->horizontalHeaderItem(c)) {
            hdr->setTextAlignment(aligns[c]);
        }
    }
}

void applyCleanTableStyle(QTableWidget *tbl,  int rowHeight) {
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
        "QHeaderView::section:hover { background-color: #f4f9ff; color: #1d6fe0; }"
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

QString modernDialogInputStyle() {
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

QString modernDialogComboStyle() {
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

QString modernMainComboStyle(int height) {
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

void configureModernCombo(QComboBox *cb,  int height,  int minChars) {
    if (!cb) return;
    cb->setSizeAdjustPolicy(QComboBox::AdjustToMinimumContentsLengthWithIcon);
    cb->setMinimumContentsLength(minChars);
    cb->setStyleSheet(modernMainComboStyle(height));
    if (cb->view()) {
        cb->view()->setTextElideMode(Qt::ElideNone);
        cb->view()->setHorizontalScrollBarPolicy(Qt::ScrollBarAsNeeded);
    }
}

QString modernDialogPrimaryBtnStyle(const QString &c1,  const QString &c2,  const QString &hover,  const QString &pressed) {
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

QString modernDialogSecondaryBtnStyle() {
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

QLabel* createRequiredFieldLabel(const QString& text,  QWidget* parent,  bool required) {
    QString html = required
        ? QString("<span>%1</span><span style='color:#ef4444; font-weight:700;'>*</span>").arg(text)
        : QString("<span>%1</span>").arg(text);
    QLabel *lbl = new QLabel(html, parent);
    lbl->setStyleSheet("font-size: 12.5px; font-weight: 600; color: #334155; background: transparent; border: none;");
    return lbl;
}

QString modernGenderRadioStyle() {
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

void attachDobAutoFormat(QLineEdit *edit) {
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

void attachPhoneInputFilter(QLineEdit *edit) {
    if (!edit) return;
    edit->setMaxLength(10);
    edit->setValidator(new QRegularExpressionValidator(QRegularExpression("^[0-9]{0,10}$"), edit));
}

QLineEdit* createPasswordInput(QWidget *parent,  const QString& placeholder,  int height,  const QString& styleSheet) {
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

QHBoxLayout* createGenderRadioRow(QWidget *parent,  const QString& initialGender, 
                                         QRadioButton*& outMale,  QRadioButton*& outFemale) {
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

void applyFadeInAnimation(QWidget *target,  int durationMs,  qreal startOpacity) {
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

QWidget* createRowEditDeleteWidget(const QString& editTip,  const QString& delTip,  QPushButton*& outEdit,  QPushButton*& outDel) {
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

// ==============================================================================
// PHẦN 2 — TIỆN ÍCH TRẠM DỪNG & GIỜ CHẠY TUYẾN (ScenicWidgets)
// ==============================================================================

bool isRouteLiveNow(const QString& depStr,  const QString& arrStr) {
    QTime dep = QTime::fromString(depStr.trimmed(), "HH:mm");
    QTime arr = QTime::fromString(arrStr.trimmed(), "HH:mm");
    if (!dep.isValid() || !arr.isValid()) return true;
    QTime now = QTime::currentTime();
    return (now >= dep && now < arr);
}

QString formatStopDisplayName(const QString& raw) {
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

QString normalizeStopBase(const QString& raw) {
    QString s = raw.trimmed();
    if (s.startsWith("Đối diện ", Qt::CaseInsensitive)) {
        s = s.mid(9).trimmed();
    }
    return s.toLower();
}

// ==============================================================================
// PHẦN 3 — HUY HIỆU & 4 HỘP THOẠI DÙNG CHUNG (ModernDialogs)
// ==============================================================================

QPixmap createToneBadgePixmap(ModernDialogTone tone,  int size) {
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

void showModernAlert(QWidget *parent,  ModernDialogTone tone,  const QString &title,  const QString &message,  const QString &btnText) {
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

bool showModernConfirm(QWidget *parent,  ModernDialogTone tone,  const QString &title,  const QString &message,  const QString &confirmText,  const QString &cancelText) {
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

void showTicketReceiptDialog(QWidget *parent,  const QString &title,  const QString &subtitle, 
                                    const QVector<QPair<QString,  QString>> &details,  const QString &totalText) {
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

QString showSingleTextPromptDialog(QWidget *parent,  const QString &title,  const QString &subtitle, 
                                          const QString &fieldLabel,  const QString &placeholder, 
                                          const QString &defaultVal,  bool destructive,  bool *okOut) {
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
