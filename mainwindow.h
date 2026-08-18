#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QTreeWidget>
#include <QTreeWidgetItem>
#include <QLabel>

#include <QHeaderView>
#include <qboxlayout.h>

//
#include <QNetworkAccessManager>
#include <QNetworkRequest>
#include <QNetworkReply>
#include <QUrlQuery>
#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonArray>

#include <QFile>
#include <QTextStream>

#include "polity.h"

#include <functional>

#include <QDebug>

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

enum class QueryType
{
    Polities,
    Maps,
    StartDate,
    EndDate
};

class MainWindow : public QMainWindow
{
    Q_OBJECT
    signals:
        void wikidataQueryFinished(QByteArray data, QueryType type);

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow() override;

private slots:
    void on_pushButton_clicked();

private:
    void addMap(QHBoxLayout *targetLayout, const QString &inputLabelString, const QString &inputImagePath);

    Ui::MainWindow *ui;

    QString loadQueryFile(const QString &filePath);

    void queryWikidata(const QString &filePath, QueryType type);
    void handleWikidataResults(QByteArray data, QueryType type);
    void parsePolities(const QByteArray &jsonData);

    QVector<Polity> polities;
};

#endif // MAINWINDOW_H
