//
// Created by dougl on 10/6/2026.
//

#include <qsvgwidget.h>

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

  centerLayout = new QVBoxLayout;
  logo = new QSvgWidget();
  mainText = new QLabel(tr("A fitness planning app."));

  centerLayout->addWidget(logo);
  centerLayout->addWidget(mainText);

  centerSpacingLayout = new QHBoxLayout;

  centerSpacingLayout->addStretch(1);
  centerSpacingLayout->addLayout(centerLayout);
  centerSpacingLayout->addStretch(1);

  pageLayout = new QVBoxLayout;
  pageLayout->addLayout(topButtonsLayout);
  pageLayout->addLayout(centerSpacingLayout);

  setLayout(pageLayout);
}

// Destructor
MainPageWidget::~MainPageWidget()
{
  delete loginButton;
  delete signUpButton;
  delete aboutButton;
  delete topButtonsLayout;
  delete centerLayout;
  delete centerSpacingLayout;
  delete pageLayout;
  delete logo;
  delete mainText;
}