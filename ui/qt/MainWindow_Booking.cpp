#include "MainWindow.h"
#include "UiWidgets.h"
#include "core/PricingConstants.h"
#include "models/ticket/CityBusTicket.h"
#include "models/ticket/IntercityBusTicket.h"

// ==============================================================================
// TAB 0 — XE BUS NỘI ĐÔ DANABUS (Tuyến, timeline trạm & đặt vé lượt/tháng)
// ==============================================================================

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
        updateCityBookButtonState();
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
        updateCityBookButtonState();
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

    connect(txtCityName, &QLineEdit::textChanged, [this](const QString&) {
        updateCityBookButtonState();
        updateCityOrderSummary();
    });
    connect(txtCityPhone, &QLineEdit::textChanged, [this](const QString&) {
        updateCityBookButtonState();
        updateCityOrderSummary();
    });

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

        bool showRow = matchSearch;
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
    tblCityRoutes->setSortingEnabled(false);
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

            QTableWidgetItem *item0 = new SortableTableItem("");
            item0->setData(Qt::UserRole, rId);
            tblCityRoutes->setItem(row, 0, item0);
            tblCityRoutes->setCellWidget(row, 0, new RouteCodeCellWidget(rId, isRouteLiveNow(dep, arr), tblCityRoutes));

            QString routePath = QString("%1 › %2").arg(depPlace, destPlace);
            QTableWidgetItem *pathItem = new SortableTableItem("");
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

            QTableWidgetItem *itemDep = new SortableTableItem(dep);
            itemDep->setTextAlignment(Qt::AlignRight | Qt::AlignVCenter);
            itemDep->setForeground(QColor("#0c2340"));
            tblCityRoutes->setItem(row, 2, itemDep);

            QTableWidgetItem *itemArr = new SortableTableItem(arr);
            itemArr->setTextAlignment(Qt::AlignRight | Qt::AlignVCenter);
            itemArr->setForeground(QColor("#0c2340"));
            tblCityRoutes->setItem(row, 3, itemArr);

            double dist = list[i].getDistanceKm();
            QTableWidgetItem *itemDist = new SortableTableItem(formatDistanceVN(dist));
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
    tblCityRoutes->setSortingEnabled(true);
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
    double discountRate = 0.0;
    if (currentAccount != nullptr) {
        std::string myPhone = resolveCurrentUserPhone();
        std::string enteredPhone = txtCityPhone ? txtCityPhone->text().trimmed().toStdString() : "";
        std::string enteredName = txtCityName ? txtCityName->text().trimmed().toStdString() : "";
        bool isSelfPreview = (enteredPhone.empty() && enteredName.empty() && currentAccount->getRole() == UserRole::USER) ||
                             (!myPhone.empty() && enteredPhone == myPhone) ||
                             (myPhone.empty() && !enteredName.empty() && enteredName == currentAccount->getFullName());
        if (isSelfPreview) {
            discountRate = currentAccount->getDiscountRate();
        }
    }
    QString discountSuffix = (discountRate > 0.0) ? QString(" (-%1% Ưu tiên)").arg(static_cast<int>(discountRate * 100)) : "";

    double price = BusPricing::CITY_MONTHLY_INTER_PRICE;
    if (idx == 0) {
        price = BusPricing::CITY_SINGLE_PRICE * (1.0 - discountRate);
        if (lblCityOrderLeft) lblCityOrderLeft->setText(QString("1 vé lượt · %1%2").arg(rId, discountSuffix));
    } else if (idx == 1) {
        price = BusPricing::CITY_MONTHLY_SINGLE_PRICE * (1.0 - discountRate);
        if (lblCityOrderLeft) lblCityOrderLeft->setText(QString("Vé tháng đơn tuyến · %1%2").arg(rId, discountSuffix));
    } else {
        price = BusPricing::CITY_MONTHLY_INTER_PRICE * (1.0 - discountRate);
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
    double basePrice = BusPricing::CITY_MONTHLY_INTER_PRICE;
    std::string depTime = "05:30";
    std::string arrTime = "21:00";

    if (cType != CityTicketType::MONTHLY_INTER_ROUTE) {
        routeId = cbCityRouteId->currentData().toString().toStdString();
        Route* r = routeMgr.findRoute(routeId);
        basePrice = (cType == CityTicketType::SINGLE_PASS) ? BusPricing::CITY_SINGLE_PRICE : BusPricing::CITY_MONTHLY_SINGLE_PRICE;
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

    QString confirmType = (cType == CityTicketType::SINGLE_PASS) ? "Vé lượt (1 lượt)" :
                          (cType == CityTicketType::MONTHLY_SINGLE_ROUTE) ? "Vé tháng đơn tuyến" :
                          "Vé tháng liên tuyến";
    QString confirmRoute = (cType == CityTicketType::MONTHLY_INTER_ROUTE) ? "Toàn hệ thống nội đô" : QString::fromStdString(routeId);
    if (!showModernConfirm(
            this, ModernDialogTone::Info, "Xác nhận đặt vé nội đô",
            QString("Bạn có chắc chắn muốn đặt <b>%1</b> (%2)?<br>"
                    "Hành khách: <b>%3</b> · SĐT: %4<br>"
                    "Thành tiền: <b>%5</b>")
                .arg(confirmType, confirmRoute, QString::fromStdString(name),
                     QString::fromStdString(phone), formatCurrencyVN(basePrice)),
            "Xác nhận đặt vé", "Hủy")) {
        return;
    }

    std::string bookingDate = CityBusTicket::getCurrentDateStr();
    std::string expDate = CityBusTicket::calculateExpiryDate(bookingDate, cType);
    std::string tId = ticketMgr.getNextTicketId("TC_", BusPricing::CITY_TICKET_ID_BASE);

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

// ==============================================================================
// TAB 1 — XE BUS LIÊN TỈNH (Chọn chuyến, sơ đồ ghế 2-2 & đặt nhiều ghế)
// ==============================================================================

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
        selectedSeats.clear();
        if (seatLayout) {
            while (QLayoutItem *item = seatLayout->takeAt(0)) {
                if (item->widget()) delete item->widget();
                delete item;
            }
        }
        seatButtons.clear();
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

    double luggageFee = chkLuggage->isChecked() ? BusPricing::INTERCITY_LUGGAGE_FEE : 0.0;
    Route* r = routeMgr.findRoute(trip->getRouteId());
    double basePrice = r ? r->getBasePrice() : BusPricing::INTERCITY_DEFAULT_PRICE;
    double finalUnitBase = basePrice;
    std::string todayStr = CityBusTicket::getCurrentDateStr();

    QStringList previewSeats;
    for (int sNo : seatsToBook) previewSeats << QString("%1").arg(sNo, 2, 10, QChar('0'));
    double previewTotal = finalUnitBase * seatsToBook.size() + luggageFee;
    if (!showModernConfirm(
            this, ModernDialogTone::Info, "Xác nhận đặt vé liên tỉnh",
            QString("Bạn có chắc chắn muốn đặt <b>%1 ghế</b> (%2) cho chuyến <b>%3 · %4</b>?<br>"
                    "Hành khách: <b>%5</b> · SĐT: %6<br>"
                    "Tổng thanh toán: <b>%7</b>")
                .arg(seatsToBook.size())
                .arg(previewSeats.join(", "),
                     QString::fromStdString(trip->getDepartureTime()),
                     QString::fromStdString(trip->getDepartureDate()),
                     QString::fromStdString(name),
                     QString::fromStdString(phone),
                     formatCurrencyVN(previewTotal)),
            "Xác nhận đặt vé", "Hủy")) {
        return;
    }

    QStringList bookedIds;
    QStringList bookedSeatLabels;
    double grandTotal = 0.0;

    for (int idx = 0; idx < seatsToBook.size(); idx++) {
        int sNo = seatsToBook[idx];
        trip->bookSeat(sNo);
        std::string tId = ticketMgr.getNextTicketId("TI_", BusPricing::INTERCITY_TICKET_ID_BASE);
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

// ==============================================================================
// TAB 2 — TRA CỨU, QUÉT VÉ NỘI ĐÔ & HỦY VÉ
// ==============================================================================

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
    leftLay->addWidget(tblLookupTickets, 1);

    QHBoxLayout *lookupFooter = new QHBoxLayout();
    lblLookupFooter = new QLabel("Hiển thị 0 vé", leftPane);
    lblLookupFooter->setStyleSheet("color: #46607c; font-size: 12.5px; font-weight: 500;");
    lookupFooter->addWidget(lblLookupFooter);
    lookupFooter->addStretch();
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
    boxScanCard = boxScan;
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
    const LinkedList<Ticket*>& allTickets = ticketMgr.getTicketList();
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
    tblLookupTickets->setSortingEnabled(false);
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

    int row = 0;
    for (int i = 0; i < static_cast<int>(matched.size()); i++) {
        Ticket* curTicket = matched[i];
        tblLookupTickets->insertRow(row);

        QTableWidgetItem *item0 = new SortableTableItem(QString::fromStdString(curTicket->getTicketId()));
        applyMonoCodeStyle(item0);
        item0->setTextAlignment(Qt::AlignCenter);
        tblLookupTickets->setItem(row, 0, item0);

        tblLookupTickets->setItem(row, 1, new SortableTableItem(QString::fromStdString(curTicket->getPassengerName())));
        tblLookupTickets->setItem(row, 2, new SortableTableItem(QString::fromStdString(curTicket->getPassengerPhone())));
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
            Trip* trip = tripMgr.findTrip(it->getTripId());
            if (trip) {
                detail = QString("Ghế %1 (%2)\n%3 · %4")
                             .arg(it->getSeatNumber(), 2, 10, QChar('0'))
                             .arg(QString::fromStdString(it->getTripId()))
                             .arg(QString::fromStdString(trip->getDepartureTime()))
                             .arg(QString::fromStdString(trip->getDepartureDate()));
            } else {
                detail = QString("Ghế %1 (%2)").arg(it->getSeatNumber(), 2, 10, QChar('0')).arg(QString::fromStdString(it->getTripId()));
            }
        }
        QTableWidgetItem *typeItem = new SortableTableItem("");
        typeItem->setData(Qt::UserRole, typeLabel);
        tblLookupTickets->setItem(row, 3, typeItem);
        tblLookupTickets->setCellWidget(
            row, 3,
            createBadgeWidget(typeLabel, isMonthly ? "#f5b83d" : "#c9e0fb", isMonthly ? "#3b2a00" : "#1d6fe0")
        );
        QTableWidgetItem *detailItem = new SortableTableItem(detail);
        if (detail.contains("hết hạn")) {
            detailItem->setForeground(QColor("#c2410c"));
        }
        tblLookupTickets->setItem(row, 4, detailItem);

        double finalPriceVal = curTicket->calculateFinalPrice();
        QTableWidgetItem *pItem = new SortableTableItem(formatCurrencyVN(finalPriceVal));
        pItem->setData(Qt::UserRole, finalPriceVal);
        pItem->setTextAlignment(Qt::AlignRight | Qt::AlignVCenter);
        pItem->setForeground(QColor("#0f172a"));
        QFont fp = pItem->font(); fp.setWeight(QFont::DemiBold); pItem->setFont(fp);
        tblLookupTickets->setItem(row, 5, pItem);

        bool isPaid = (curTicket->getStatus() == TicketStatus::PAID);
        QTableWidgetItem *statusItem = new SortableTableItem("");
        statusItem->setData(Qt::UserRole, isPaid ? 0 : 1);
        tblLookupTickets->setItem(row, 6, statusItem);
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
    tblLookupTickets->setSortingEnabled(true);
    if (lblLookupFooter) {
        if (isCustomer) {
            lblLookupFooter->setText(QString("Hiển thị %1 vé của bạn").arg(row));
        } else {
            lblLookupFooter->setText(QString("Hiển thị %1 / %2 vé").arg(row).arg(list.size()));
        }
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
