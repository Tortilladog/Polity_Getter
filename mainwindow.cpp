#include "mainwindow.h"
#include "./ui_mainwindow.h"
#include <qpushbutton.h>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    ui->treeWidget->setIndentation(0);

    //Add first tree item
    QTreeWidgetItem *polityLabelItem1 = new QTreeWidgetItem;
    ui->treeWidget->addTopLevelItem(polityLabelItem1);

    //Make it a label
    QLabel *polityLabel1 = new QLabel("testLabel");
    ui->treeWidget->setItemWidget(polityLabelItem1, 0, polityLabel1);


    //Create a horizontal frame for the image/image-name pairs to be within
    QFrame* imageRowFrame = new QFrame(ui->treeWidget);
    QHBoxLayout* imageRowLayout = new QHBoxLayout(imageRowFrame);

    //Add test map to imageRow
    addMap(imageRowLayout, "map1", ":/resources/images/testMap.png");
    addMap(imageRowLayout, "map2", ":/resources/images/testMap.png");
    imageRowLayout->addStretch();


    QTreeWidgetItem *labelChild = new QTreeWidgetItem();
    //labelItem->setDisabled(true);
    polityLabelItem1->addChild(labelChild);

    ui->treeWidget->setItemWidget(labelChild, 0, imageRowFrame);
    ui->treeWidget->header()->setSectionResizeMode(0, QHeaderView::ResizeToContents);

    connect(this,
            &MainWindow::wikidataQueryFinished,
            this,
            &MainWindow::handleWikidataResults);
}

void MainWindow::addMap(QHBoxLayout *targetLayout, const QString &inputLabelString, const QString &inputImagePath)
{
    //Make verticle frame for the image's name and the image
    QFrame* imageAndTextFrame = new QFrame;
    imageAndTextFrame->setFixedWidth(210);
    QVBoxLayout* imageAndTextLayout = new QVBoxLayout(imageAndTextFrame);
    imageAndTextLayout->setContentsMargins(0, 0, 0, 0);
    imageAndTextLayout->setSpacing(0);

    //Add the image/image-name frame to the horizontal row frame
    targetLayout->addWidget(imageAndTextFrame, 0, Qt::AlignLeft);

    //Creates a label for the image based on the inputted label and adds it to the top spot of the image/image-name pair frame
    QLabel* imageLabel = new QLabel(inputLabelString);
    imageLabel->setAlignment(Qt::AlignCenter);
    imageAndTextLayout->addWidget(imageLabel);

    //Make a new label, a new pixmap based on the inputted image path, then make that label the pixap and format it
    QLabel *mapAsLabel = new QLabel;

    QPixmap map(inputImagePath);
    mapAsLabel->setPixmap(
        map.scaled(
            200,
            200,
            Qt::KeepAspectRatio,
            Qt::SmoothTransformation
        )
    );

    mapAsLabel->setFixedSize(200, 200);
    mapAsLabel->setAlignment(Qt::AlignCenter);

    //Add new map to verticle frame
    imageAndTextLayout->addWidget(mapAsLabel);
}

QString MainWindow::loadQueryFile(const QString &filePath)
{
    QFile file(filePath);

    if(!file.open(QIODevice::ReadOnly | QIODevice::Text))
    {
        qDebug() << "Could not open query file:"
                 << filePath;
        return "";
    }

    QTextStream textStream(&file);

    return textStream.readAll();
}

void MainWindow::queryWikidata(const QString &filePath, QueryType type)
{
    QString query = loadQueryFile(filePath);
    QUrl url("https://query.wikidata.org/sparql");

    QNetworkRequest request(url);
    request.setHeader(QNetworkRequest::UserAgentHeader, "PolityGetter/1.0");
    request.setHeader(QNetworkRequest::ContentTypeHeader, "application/x-www-form-urlencoded");

    QUrlQuery data;

    data.addQueryItem("query", query);
    data.addQueryItem("format", "json");

    QNetworkAccessManager *networkManager = new QNetworkAccessManager(this);
    QNetworkReply *reply = networkManager->post(request, data.toString(QUrl::FullyEncoded).toUtf8());

    connect(reply, &QNetworkReply::finished, this,
            [reply, type, this]()
            {
                qDebug() << "Finished";

                if(reply->error() != QNetworkReply::NoError)
                {
                    qDebug() << "Network error:";
                    qDebug() << reply->errorString();
                }

                QByteArray data = reply->readAll();

                qDebug() << "Response bytes:";
                qDebug() << data.size();

                qDebug() << "Response:";
                qDebug() << data;

                emit wikidataQueryFinished(data, type);

                reply->deleteLater();
            }
    );
}

void MainWindow::handleWikidataResults(QByteArray data, QueryType type){
    switch(type)
    {
        case QueryType::Polities:
            parsePolities(data);
            break;
    }
}

void MainWindow::parsePolities(const QByteArray &jsonData)
{
    connect(this,
            &MainWindow::wikidataQueryFinished,
            this,
            &MainWindow::handleWikidataResults);

    QJsonDocument doc = QJsonDocument::fromJson(jsonData);

    QJsonObject root = doc.object();

    QJsonArray bindings = root["results"].toObject()["bindings"].toArray();

    for(const QJsonValue &value : bindings){
        QJsonObject row = value.toObject();

        Polity polity;

        polity.qid = row["qid"].toObject()["value"].toString();
        polity.name = row["countryLabel"].toObject()["value"].toString();

        polities.append(polity);
    }

    for (const Polity &polity : polities)
    {
        qDebug()
        << "QID:" << polity.qid
        << "Name:" << polity.name;

        //Add tree item
        QTreeWidgetItem *polityLabelItemTest = new QTreeWidgetItem;
        ui->treeWidget->addTopLevelItem(polityLabelItemTest);

        //Make it a label
        QLabel *polityLabelTest = new QLabel(polity.name + "          " + polity.qid);
        ui->treeWidget->setItemWidget(polityLabelItemTest, 0, polityLabelTest);
    }
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::on_pushButton_clicked()
{
    queryWikidata(":/resources/queries/getPolities.rq", QueryType::Polities);
}

