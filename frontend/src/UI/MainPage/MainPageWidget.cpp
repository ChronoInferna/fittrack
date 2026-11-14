#include "MainPageWidget.h"

#include <qsvgwidget.h>

#include <QtWidgets>
#include <QHBoxLayout>

#include "../Style/Styles.h"

// Constructor for main widget
MainPageWidget::MainPageWidget(QWidget *parent) :
    QWidget(parent)
{
  topButtonsLayout = new QHBoxLayout;
  topFrame = new QFrame();

  loginButton = new QPushButton(tr("Login"));
  loginButton->setFlat(true);
  loginButton->setAutoFillBackground(true);

  signUpButton = new QPushButton(tr("Sign Up"));
  signUpButton->setFlat(true);
  signUpButton->setAutoFillBackground(true);

  aboutButton = new QPushButton(tr("About"));
  aboutButton->setFlat(true);
  aboutButton->setAutoFillBackground(true);

  topButtonsLayout->addWidget(loginButton);
  topButtonsLayout->addWidget(signUpButton);
  topButtonsLayout->addStretch(1);
  topButtonsLayout->addWidget(aboutButton);
  topFrame->setLayout(topButtonsLayout);

  topFrame->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);

  topFrame->setFrameShadow(QFrame::Raised);
  topFrame->setFrameShape(QFrame::StyledPanel);
  topFrame->setLineWidth(1);
  topFrame->setMidLineWidth(1);

  topFrame->setAutoFillBackground(true);
  topFrame->setPalette(GetStandardPalette());
  setPalette(GetMainWindowPalette());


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
  pageLayout->addWidget(topFrame);
  //pageLayout->addLayout(topButtonsLayout);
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