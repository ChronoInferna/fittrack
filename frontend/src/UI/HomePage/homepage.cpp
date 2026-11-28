#include "homepage.h"
#include "ui_homepage.h"

#include <QPushButton>

#include "../Style/Styles.h"

#include "../../App.h"


HomePage::HomePage(QWidget *parent) : QWidget(parent), ui(new Ui::HomePage) {
  ui->setupUi(this);

  setLayout(ui->mainLayout);

  setPalette(GetMainWindowPalette());

  connect(ui->account_pushButton, &QPushButton::clicked, this, &HomePage::account_button);
  connect(ui->create_pushButton, &QPushButton::clicked, this, &HomePage::create_workout_button);
  connect(ui->resume_pushButton, &QPushButton::clicked, this, &HomePage::resume_workout_button);
  connect(ui->equip_pushButton, &QPushButton::clicked, this, &HomePage::equipment_button);

}

void HomePage::SetWelcomeText(const User& user) const {
  ui->welcomeLabel->setText(("Welcome, " + user.GetUsername() + "!").c_str());
}

HomePage::~HomePage() { delete ui; }


void HomePage::account_button() {
  App::Get()->mainWindow()->SetCurrentMenu(MenuType::accountPage);
}

void HomePage::create_workout_button() {
  App::Get()->mainWindow()->SetCurrentMenu(MenuType::createWorkout);
}

void HomePage::resume_workout_button() {
  App::Get()->mainWindow()->SetCurrentMenu(MenuType::resumeWorkout);
}

void HomePage::equipment_button() {
  App::Get()->mainWindow()->SetCurrentMenu(MenuType::equipmentPage);
}

void HomePage::SetVisibleButtons(const AccountType type) const {
  switch (type) {
  case user: {
    ui->equip_pushButton->hide();
    ui->create_pushButton->show();
    ui->resume_pushButton->show();
    RefreshResumeWorkoutButton();
  } break;
  case gym: {
    ui->create_pushButton->hide();
    ui->resume_pushButton->hide();
    ui->equip_pushButton->show();
  } break;
  }
}

void HomePage::RefreshResumeWorkoutButton() const {
  const bool shouldShowResume = App::Get()->moduleController()->workoutPlanModule()->HasWorkoutPlan();
  ui->resume_pushButton->setEnabled(shouldShowResume);
}