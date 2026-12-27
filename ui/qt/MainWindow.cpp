#include "MainWindow.h"
#include "UiWidgets.h"

// ==============================================================================
// PHẦN 1 — KHUNG CỬA SỔ CHÍNH, NẠP/LƯU DỮ LIỆU, ĐĂNG NHẬP & 5 HERO BANNER
// ==============================================================================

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

MainWindow::MainWindow(const AppDataPaths& paths, QWidget *parent)
    : QMainWindow(parent), currentAccount(nullptr),
      routeFile(paths.routeFile), busFile(paths.busFile), tripFile(paths.tripFile),
      ticketFile(paths.ticketFile), accountFile(paths.accountFile),
      btnPriority(nullptr), skyHeroStack(nullptr),
      lblCityEmpty(nullptr), txtSearchCityRoute(nullptr),
      lblCityPriceBanner(nullptr), lblCityStubCode(nullptr), lblCityStubPath(nullptr),
      lblCityTicketRule(nullptr), lblCityRouteHoursNote(nullptr), lblCityOrderLeft(nullptr), lblCityOrderSummary(nullptr),
      lblCityNeedHint(nullptr),
      cityStopsCard(nullptr), lblCityStopsTitle(nullptr), lblCityStopsCount(nullptr),
      btnCityDirOutbound(nullptr), btnCityDirReturn(nullptr), cityStopsDirection(0),
      cityStopsListLayout(nullptr), lblCitySumDist(nullptr), lblCitySumHours(nullptr), lblCitySumCount(nullptr),
      cbIntercityTrips(nullptr), lblTripRouteVal(nullptr), lblTripPlateVal(nullptr),
      lblTripSeatsVal(nullptr), seatChipsContainer(nullptr), seatChipsLayout(nullptr),
      lblInterPriceLabel(nullptr), lblInterTicketPrice(nullptr), lblInterTotalPrice(nullptr),
      txtSearchPhone(nullptr), btnSearchPhone(nullptr),
      lblCancelStatus(nullptr), boxScanCard(nullptr), txtScanTicketId(nullptr), cbScanRouteId(nullptr), btnScanTicket(nullptr), lblScanStatus(nullptr),
      tblAdminAccounts(nullptr), tblAdminPriority(nullptr), currentAdminTab(0),
      btnNavRoutes(nullptr), btnNavBuses(nullptr), btnNavDrivers(nullptr), btnNavAccounts(nullptr), btnNavPriority(nullptr),
      txtSearchAdmin(nullptr), btnAddAdmin(nullptr), btnRemoveAdmin(nullptr),
      stackAdmin(nullptr), lblAdminFooter(nullptr),
      lblStatsDate(nullptr), chartRevShare(nullptr), chartTopRoutes(nullptr), statsStack(nullptr),
      btnRefreshAnalytics(nullptr) {
    setWindowTitle("HỆ THỐNG QUẢN LÝ BÁN VÉ XE BUS ĐÀ NẴNG - PBL2");
    resize(1260, 780);
}

MainWindow::~MainWindow() {}

void MainWindow::closeEvent(QCloseEvent *event) {
    saveData();
    event->accept();
}

void MainWindow::saveData() {
    FileManager::saveRoutes(routeMgr, routeFile);
    FileManager::saveBuses(busMgr, busFile);
    FileManager::saveTrips(tripMgr, tripFile);
    FileManager::saveTickets(ticketMgr, ticketFile);
    FileManager::saveAccounts(accMgr, accountFile);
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

// ==============================================================================
// PHẦN 2 — XÁC THỰC, ĐĂNG KÝ, QUÊN MẬT KHẨU, ƯU TIÊN, PHÂN QUYỀN & ĐĂNG XUẤT
// ==============================================================================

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

static std::string savePriorityCardImage(const std::string& accountFile, const std::string& username,
                                         const QString& srcPath, const QString& side) {
    QFileInfo accInfo(QString::fromStdString(accountFile));
    QString docsDirPath = accInfo.absoluteDir().filePath("priority_docs");
    QDir().mkpath(docsDirPath);
    QString ext = QFileInfo(srcPath).suffix();
    if (ext.isEmpty()) ext = "png";
    QString fileName = QString("%1_%2.%3").arg(QString::fromStdString(username), side, ext);
    QString destAbs = QDir(docsDirPath).filePath(fileName);
    if (QFileInfo(srcPath).absoluteFilePath() != QFileInfo(destAbs).absoluteFilePath()) {
        QFile::remove(destAbs);
        QFile::copy(srcPath, destAbs);
    }
    return QString("data/priority_docs/%1").arg(fileName).toStdString();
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
        QObject::connect(btnPick, &QPushButton::clicked, [&, btnText, lblFile]() {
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
                    newAcc->setPriorityCategory(static_cast<PassengerCategory>(cbPriorityCat->currentData().toInt()));
                    newAcc->setFrontImagePath(savePriorityCardImage(accountFile, u, regFrontPath, "front"));
                    newAcc->setBackImagePath(savePriorityCardImage(accountFile, u, regBackPath, "back"));
                    newAcc->setPriorityStatus(PriorityStatus::PENDING);
                    newAcc->setPriorityExpiryDate("");
                }
            }
            FileManager::saveAccounts(accMgr, accountFile);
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

        std::string savedFront = savePriorityCardImage(accountFile, currentAccount->getUsername(), selectedFront, "front");
        std::string savedBack = savePriorityCardImage(accountFile, currentAccount->getUsername(), selectedBack, "back");

        PassengerCategory chosenCat = static_cast<PassengerCategory>(cbCat->currentData().toInt());
        currentAccount->setPriorityCategory(chosenCat);
        currentAccount->setFrontImagePath(savedFront);
        currentAccount->setBackImagePath(savedBack);
        currentAccount->setPriorityStatus(PriorityStatus::PENDING);
        currentAccount->setPriorityExpiryDate("");

        FileManager::saveAccounts(accMgr, accountFile);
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
        refreshAdminData();
        showModernAlert(&dlg, ModernDialogTone::Success, "Đã duyệt ưu tiên",
                        QString("Tài khoản %1 đã được duyệt giảm giá 50% đến hết ngày %2.").arg(username, expiryStr));
        dlg.accept();
    });
    connect(btnReject, &QPushButton::clicked, [&]() {
        target->setPriorityStatus(PriorityStatus::REJECTED);
        target->setPriorityExpiryDate("");
        FileManager::saveAccounts(accMgr, accountFile);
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
        if (txtCityName) txtCityName->clear();
        if (txtCityPhone) txtCityPhone->clear();
        if (txtInterName) txtInterName->clear();
        if (txtInterPhone) txtInterPhone->clear();
        if (boxScanCard) boxScanCard->show();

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
        if (txtCityName) txtCityName->clear();
        if (txtCityPhone) txtCityPhone->clear();
        if (txtInterName) txtInterName->clear();
        if (txtInterPhone) txtInterPhone->clear();
        if (boxScanCard) boxScanCard->show();

        setAdminSubTab(0);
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
        if (boxScanCard) boxScanCard->hide();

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
    selectedSeats.clear();
    if (txtCityName) txtCityName->clear();
    if (txtCityPhone) txtCityPhone->clear();
    if (txtInterName) txtInterName->clear();
    if (txtInterPhone) txtInterPhone->clear();
    if (txtSearchPhone) txtSearchPhone->clear();
    if (txtScanTicketId) txtScanTicketId->clear();
    if (txtCancelId) txtCancelId->clear();
    if (lblScanStatus) lblScanStatus->hide();
    if (lblCancelStatus) lblCancelStatus->hide();
    updatePriorityButtonState();
    updateCityOrderSummary();
    updateCityBookButtonState();
    updateIntercityBookingSummary();
    updateIntercityBookButtonState();
    updateLookupActionButtons();
    lblLoginError->hide();
    txtLoginPass->clear();
    animateRootPageTransition(pageLogin);
}

void MainWindow::onOpenRegisterDialog() {
    showRegisterDialog();
}
