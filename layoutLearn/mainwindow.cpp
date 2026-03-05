#include "mainwindow.h"
#include <QApplication>
#include <QButtonGroup>
#include <QPushButton>
#include <QSplitter>
#include <QStackedWidget>
#include <QToolBar>
#include <QVBoxLayout>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
{
    this->resize(1920, 1080);
    // setupPalette();
    setupUI();
    setupViews();
}
void MainWindow::setupPalette()
{
    QPalette palette;
    palette.setColor(QPalette::Window, QColor("#262626"));
    palette.setColor(QPalette::WindowText, Qt::white);
    palette.setColor(QPalette::Base, QColor("#363636"));
    palette.setColor(QPalette::Text, Qt::white);

    QApplication::setPalette(palette);
}

void MainWindow::setupUI()
{
    // QStackedWidget *stackedWidget = new QStackedWidget(this);

    // QWidget *MPR = new QWidget(stackedWidget);
    // QWidget *RS = new QWidget(stackedWidget); // Range shift

    // stackedWidget->addWidget(MPR);
    // stackedWidget->addWidget(RS);

    // QVBoxLayout *layout = new QVBoxLayout;
    // layout->addWidget(stackedWidget);
    // setLayout(layout);

    QToolBar *toolbar = new QToolBar(this);
    this->addToolBar(toolbar);

    // QButtonGroup *funcGroup = new QButtonGroup(this);
    // QPushButton *DRR = new QPushButton(this);
    // QPushButton *MIP = new QPushButton(this);
    // QPushButton *RS = new QPushButton(this);

    // DRR->setCheckable(true);
    // MIP->setCheckable(true);
    // RS->setCheckable(true);

    // funcGroup->addButton(DRR);
    // funcGroup->addButton(MIP);
    // funcGroup->addButton(RS);

    // funcGroup->setExclusive(true);

    QActionGroup *modeGroup = new QActionGroup(this);
    modeGroup->setExclusive(true);

    QAction *actDRR = toolbar->addAction("DRR");
    actDRR->setCheckable(true);
    modeGroup->addAction(actDRR);

    QAction *actMIP = toolbar->addAction("MIP");
    actMIP->setCheckable(true);
    modeGroup->addAction(actMIP);

    QAction *actRS = toolbar->addAction("RS");
    actRS->setCheckable(true);
    modeGroup->addAction(actRS);

    // toolbar->add
}

void MainWindow::setupViews()
{
    QSplitter *verSplitter1 = new QSplitter(Qt::Vertical, this);
    QSplitter *verSplitter2 = new QSplitter(Qt::Vertical, this);
    QSplitter *horSplitter = new QSplitter(Qt::Horizontal, this);

    horSplitter->addWidget(verSplitter1);
    horSplitter->addWidget(verSplitter2);

    QWidget *threeD = new QWidget(this);
    QWidget *axial = new QWidget(this);
    QWidget *coronal = new QWidget(this);
    QWidget *sagittal = new QWidget(this);

    verSplitter1->addWidget(threeD);
    verSplitter1->addWidget(coronal);

    verSplitter2->addWidget(sagittal);
    verSplitter2->addWidget(axial);
    this->setCentralWidget(horSplitter);

    threeD->setMinimumSize(100, 100);
    axial->setMinimumSize(100, 100);
    coronal->setMinimumSize(100, 100);
    sagittal->setMinimumSize(100, 100);

    threeD->setObjectName("medicalSlice");
    axial->setObjectName("medicalSlice");
    sagittal->setObjectName("medicalSlice");
    coronal->setObjectName("medicalSlice");

    connect(verSplitter2, &QSplitter::splitterMoved, [=]() {
        verSplitter1->setSizes(verSplitter2->sizes());
    });
    connect(verSplitter1, &QSplitter::splitterMoved, [=]() {
        verSplitter2->setSizes(verSplitter1->sizes());
    });
}
