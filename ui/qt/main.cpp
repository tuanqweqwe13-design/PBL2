#include <QApplication>
#include <QFont>
#include <QFontDatabase>
#include <QStringList>
#include "MainWindow.h"

int main(int argc, char *argv[]) {
    QApplication a(argc, argv);

    const char* fontPaths[] = {
        ":/assets/fonts/BeVietnamPro-Regular.ttf",
        ":/assets/fonts/BeVietnamPro-Medium.ttf",
        ":/assets/fonts/BeVietnamPro-SemiBold.ttf",
        ":/assets/fonts/BeVietnamPro-Bold.ttf"
    };
    QString primaryFamily;
    for (const char* path : fontPaths) {
        int id = QFontDatabase::addApplicationFont(QString::fromLatin1(path));
        if (id != -1 && primaryFamily.isEmpty()) {
            const QStringList families = QFontDatabase::applicationFontFamilies(id);
            if (!families.isEmpty()) {
                primaryFamily = families.first();
            }
        }
    }

    QFont appFont(primaryFamily.isEmpty() ? QStringLiteral("Segoe UI") : primaryFamily, 10);
    appFont.setStyleStrategy(QFont::PreferAntialias);
    a.setFont(appFont);

    MainWindow w;
    w.show();
    return a.exec();
}
