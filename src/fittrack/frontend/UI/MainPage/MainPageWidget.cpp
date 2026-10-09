//
// Created by dougl on 10/6/2026.
//

#include <QtWidgets>
#include <QHBoxLayout>

#include "MainPageWidget.h"

// Constructor for main widget
MainPageWidget::MainPageWidget(QWidget *parent) :
    QWidget(parent)
{
  topButtonsLayout = new QHBoxLayout;
  loginButton = new QPushButton(tr("Login"));
  signUpButton = new QPushButton(tr("Sign Up"));
  aboutButton = new QPushButton(tr("About"));

  topButtonsLayout->addWidget(loginButton);
  topButtonsLayout->addWidget(signUpButton);
  topButtonsLayout->addStretch(1);
  topButtonsLayout->addWidget(aboutButton);

  view = new QGraphicsView();

  auto *mainLayout = new QGridLayout;
  mainLayout->addLayout(topButtonsLayout, 0, 0);
  mainLayout->addWidget(view, 1, 0);
  setLayout(mainLayout);
}

// Destructor
MainPageWidget::~MainPageWidget()
{
  delete loginButton;
  delete signUpButton;
  delete aboutButton;
  delete topButtonsLayout;
  delete view;
}