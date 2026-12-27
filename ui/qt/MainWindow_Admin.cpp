#include "MainWindow.h"
#include "UiWidgets.h"
#include "models/bus/CityBus.h"
#include "models/bus/IntercityBus.h"
#include "models/ticket/CityBusTicket.h"
#include "models/ticket/IntercityBusTicket.h"

// ==============================================================================
// TAB 3 — QUẢN TRỊ 5 BẢNG (Tuyến, Xe, Tài xế, Tài khoản, Ưu tiên)
// ==============================================================================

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
    applyCleanTableStyle(tblAdminRoutes, 44);
    applyCardElevation(tblAdminRoutes, 20, 4, 14);
    tblAdminRoutes->setColumnCount(9);
    tblAdminRoutes->setHorizontalHeaderLabels({"STT", "Mã tuyến", "Điểm đi", "Điểm đến", "Giờ chạy", "Cự ly (km)", "Giá sàn", "Loại tuyến", "Thao tác"});
    tblAdminRoutes->horizontalHeader()->setSectionResizeMode(QHeaderView::Interactive);
    tblAdminRoutes->horizontalHeader()->setSectionResizeMode(0, QHeaderView::Fixed);
    tblAdminRoutes->setColumnWidth(0, 60);
    tblAdminRoutes->setColumnWidth(1, 136);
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
    if (isStaff || currentAdminTab == 2 || currentAdminTab == 4) {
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
    QString dummyReason;
    for (const QString& id : ids) {
        std::string s = id.toStdString();
        if (currentAdminTab == 0) {
            if (!canDeleteRouteSafe(tripMgr, ticketMgr, busMgr, s, dummyReason)) { skippedInUse++; continue; }
            if (routeMgr.removeRoute(s)) deleted++;
        } else if (currentAdminTab == 1) {
            if (!canDeleteBusSafe(tripMgr, s, dummyReason)) { skippedInUse++; continue; }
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

// ==============================================================================
// TAB 4 — THỐNG KÊ KPI, BIỂU ĐỒ & BẢNG XẾP HẠNG TOP 10
// ==============================================================================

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

    auto makeSubPageWidget = [](QTableWidget *table, const QString &infoText, const QString & = QString()) -> QWidget* {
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
    tblTopRoutes->setColumnWidth(1, 136);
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
