// You may need to build the project (run Qt uic code generator) to get "ui_create_workout_page.h" resolved

#include "create_workout_page.h"
#include "ui_create_workout_page.h"

#include <QComboBox>
#include <QHeaderView>

#include "../../App.h"

create_workout_page::create_workout_page(QWidget *parent) : QWidget(parent), ui(new Ui::create_workout_page) {
    ui->setupUi(this);

    setLayout(ui->mainLayout);

  QString dropdownStyle = "QComboBox { background-color: #FCA103; border: 1px solid #FCA103; }"
       "QComboBox QAbstractItemView { background-color: lightGray; selection-background-color: #FCA103; border: 1px solid lightGray; "
       "color: black; selection-color: white; padding-left: 1px }";

  ui->gym_comboBox->setStyleSheet(dropdownStyle);
  ui->primarymg_comboBox->setStyleSheet(dropdownStyle);
  ui->secondarymg_comboBox->setStyleSheet(dropdownStyle);

  connect(ui->createPlanButton, &QPushButton::clicked, this, &create_workout_page::CreatePlanButtonClicked);
  connect(ui->gym_comboBox, &QComboBox::currentIndexChanged, this, &create_workout_page::ValidateInputs);
  connect(ui->primarymg_comboBox, &QComboBox::currentIndexChanged, this, &create_workout_page::ValidateInputs);
  connect(ui->secondarymg_comboBox, &QComboBox::currentIndexChanged, this, &create_workout_page::ValidateInputs);
}

create_workout_page::~create_workout_page() {
    delete ui;
}


void create_workout_page::ValidateInputs() const {

    bool valid = true;

    if (!ui->gym_comboBox->currentData().isValid()) {
        valid = false;
    }
    if (valid && !ui->primarymg_comboBox->currentData().isValid()) {
       valid = false;
    }

    if (valid && !ui->secondarymg_comboBox->currentData().isValid()) {
       valid = false;
    }

    ui->createPlanButton->setEnabled(valid);
}

void create_workout_page::CreatePlanButtonClicked() {
  auto gym = ui->gym_comboBox->currentData().toString();
  auto primary = ui->primarymg_comboBox->currentData().toString();
  auto secondary = ui->secondarymg_comboBox->currentData().toString();

  App::Get()->moduleController()->workoutPlanModule()->CreateWorkoutPlan(gym, primary, secondary);
}


void create_workout_page::Setup() {
  App::Get()->moduleController()->workoutPlanModule()->GetGyms();
  App::Get()->moduleController()->workoutPlanModule()->GetBodyParts();
}

void create_workout_page::AddGymsToDrop() const {

    auto& gyms = App::Get()->moduleController()->workoutPlanModule()->Gyms();
    ui->gym_comboBox->clear();

  //Get index from GET gyms
    for (auto gym : gyms) {
        ui->gym_comboBox->addItem(gym.GetOrganization().c_str(), gym.GetUsername().c_str()); //Input the gym name
    }
}

void create_workout_page::AddBodyPartsToDrop() const {
  auto& bodyParts = App::Get()->moduleController()->workoutPlanModule()->BodyParts();
  //Get index from GET gyms

  ui->primarymg_comboBox->clear();
  ui->secondarymg_comboBox->clear();

  for (auto part : bodyParts) {

    auto partc = QString(part.c_str());

    ui->primarymg_comboBox->addItem(partc, partc);
    ui->secondarymg_comboBox->addItem(partc, partc);
  }
}