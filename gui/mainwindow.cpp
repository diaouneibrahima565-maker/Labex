#include <QWidget>
#include <QLabel>
#include <QVBoxLayout>

#include "mainwindow.h"

#include <QLabel>
#include <QVBoxLayout>

MainWindow::MainWindow() {
    setWindowTitle("Labex");
    resize(1200, 750);
    setMinimumSize(800, 500);

    QWidget *content = new QWidget();

    setCentralWidget(content);

    QVBoxLayout *layout = new QVBoxLayout(content);

    QLabel *title = new QLabel("Welcome to Labex");
    title->setAlignment(Qt::AlignCenter);

    QLabel *subtitle = new QLabel("Part of the Steadyglen Ecosystem");
    subtitle->setAlignment(Qt::AlignCenter);

    layout->addWidget(title);
    layout->addWidget(subtitle);
}
