#include "homepage.h"

#include <QPushButton>

#include "ui_homepage.h"
#include "../EquipmentPage/equipmentpage.h"

HomePage::HomePage(QWidget *parent) : QWidget(parent), ui(new Ui::HomePage) {
  ui->setupUi(this);
  connect(ui->account_pushButton, &QPushButton::clicked, this, &HomePage::account_button);
  connect(ui->create_pushButton, &QPushButton::clicked, this, &HomePage::create_workout_button);
  connect(ui->resume_pushButton, &QPushButton::clicked, this, &HomePage::resume_workout_button);
  connect(ui->equip_pushButton, &QPushButton::clicked, this, &HomePage::equipment_button);

}

HomePage::~HomePage() { delete ui; }


void HomePage::account_button() {
  this->close();

}

void HomePage::create_workout_button() {
  this->close();
}

void HomePage::resume_workout_button() {
  this->close();
}

void HomePage::equipment_button() {
  this->close(); 
}