//
// Created by dougl on 10/6/2026.
//

#include <QtWidgets>

#include "AppWidget.h"

// Constructor for main widget
AppWidget::AppWidget(QWidget *parent) :
    QWidget(parent)
{
  button = new QPushButton(tr("Push Me!"));

  auto *mainLayout = new QGridLayout;
  mainLayout->addWidget(button,0,0);
  setLayout(mainLayout);
  setWindowTitle(tr("Connecting buttons to processes.."));
}

// Destructor
AppWidget::~AppWidget()
{
  delete button;
}