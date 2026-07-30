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
    addMap(imageRowLayout, "map1", ":/images/testMap.png");
    addMap(imageRowLayout, "map2", ":/images/testMap.png");
    imageRowLayout->addStretch();


    QTreeWidgetItem *labelChild = new QTreeWidgetItem();
    //labelItem->setDisabled(true);
    polityLabelItem1->addChild(labelChild);

    ui->treeWidget->setItemWidget(labelChild, 0, imageRowFrame);
    ui->treeWidget->header()->setSectionResizeMode(0, QHeaderView::ResizeToContents);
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

//Test Comment

MainWindow::~MainWindow()
{
    delete ui;
}
