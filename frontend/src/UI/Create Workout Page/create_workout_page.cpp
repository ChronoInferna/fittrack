//
// Created by wilso on 11/12/2026.
//

// You may need to build the project (run Qt uic code generator) to get "ui_create_workout_page.h" resolved

#include "create_workout_page.h"
#include "ui_create_workout_page.h"


create_workout_page::create_workout_page(QWidget *parent) : QWidget(parent), ui(new Ui::create_workout_page) {
    ui->setupUi(this);
}

create_workout_page::~create_workout_page() {
    delete ui;
}
