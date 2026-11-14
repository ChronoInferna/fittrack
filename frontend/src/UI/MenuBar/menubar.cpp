#include "menubar.h"
#include "ui_menubar.h"

#include "../Style/Styles.h"

#include "../../App.h"

MenuBar::MenuBar(QWidget *parent) : QWidget(parent), ui(new Ui::MenuBar) {
  ui->setupUi(this);

  setLayout(ui->menuHoldingLayout);
  ui->menuBarWidget->setLayout(ui->menuBarLayout);

  setPalette(GetStandardPalette());

  connect(ui->homeButton, &QPushButton::clicked, this, &MenuBar::HomeButtonClicked);
  connect(ui->signOutButton, &QPushButton::clicked, this, &MenuBar::SignOutButtonClicked);
}

MenuBar::~MenuBar() { delete ui; }

void MenuBar::AddMenu(QWidget* widget) {
  ui->menuHoldingLayout->addWidget(widget);
}

void MenuBar::SetHomeButtonActive(const bool active) {
  ui->homeButton->setEnabled(active);
}

void MenuBar::SetMenuBarVisible(const bool visible) {
  ui->menuBarWidget->setVisible(visible);
}

void MenuBar::HomeButtonClicked() {
  App::Get()->mainWindow()->SetCurrentMenu(MenuType::homePage);
}

void MenuBar::SignOutButtonClicked() {
  App::Get()->moduleController()->accountModule()->LogOut();
  App::Get()->mainWindow()->SetCurrentMenu(MenuType::mainPage);
}