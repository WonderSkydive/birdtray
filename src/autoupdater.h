#pragma once
#include <QNetworkAccessManager>
#include <QAction>
#include <QLabel>

class AutoUpdater : public QObject {
    Q_OBJECT
public:
    explicit AutoUpdater(QObject *parent = nullptr);
    static QString channel(const QByteArray &os);
    static int compare(const QString &installed, const QString &remote);
    void checkForUpdates(bool interactive = false);
    void schedule(bool enabled);
    void attach(QAction *action);
    QString summary() const;
    static QString text(const char *es, const char *en);
    void openSite(bool news = false) const;
signals:
    void onCheckUpdateFinished(bool available, const QString &error);
    void displayChanged();
private:
    void finish(const QString &error);
    QString installed, suite, latest, status;
    QNetworkAccessManager network;
    bool busy=false, manual=false, available=false;
};
