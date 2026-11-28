//
// Created by wilso on 11/12/2026.
//

// You may need to build the project (run Qt uic code generator) to get "ui_create_workout_page.h" resolved

#include "create_workout_page.h"
#include "ui_create_workout_page.h"


create_workout_page::create_workout_page(QWidget *parent) : QWidget(parent), ui(new Ui::create_workout_page) {
    ui->setupUi(this);

    AddPrimBodyPartToDrop();
    AddSecBodyPartToDrop();
    AddTertBodyPartToDrop();
    AddGymToDrop();

    CheckValidInputs();
    connect(ui->add_pushButton, &QPushButton::clicked, this, &create_workout_page::AddWorkoutButtonClicked);

    //Initialize Prim Table
    ui->prim_tableWidget->setRowCount(1);
    ui->prim_tableWidget->setColumnCount(3);
    ui->prim_tableWidget->setHorizontalHeaderLabels({"Name","Sets", "Reps"});
    ui->prim_tableWidget->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);

    //Initialize Sec Table
    ui->sec_tableWidget->setRowCount(1);
    ui->sec_tableWidget->setColumnCount(3);
    ui->sec_tableWidget->setHorizontalHeaderLabels({"Name","Sets", "Reps"});
    ui->sec_tableWidget->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);

    //Initialize Tert Table
    ui->tert_tableWidget->setRowCount(1);
    ui->tert_tableWidget->setColumnCount(3);
    ui->tert_tableWidget->setHorizontalHeaderLabels({"Name","Sets", "Reps"});
    ui->tert_tableWidget->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);

}

create_workout_page::~create_workout_page() {
    delete ui;
}

void create_workout_page::CheckValidInputs() const {
    if (!ui->gym_comboBox->currentData().isValid()) {
        return;
    }
    if (!ui->primarymg_comboBox->currentData().isValid()) {
        return;
    }

    if (!ui->secondarymg_comboBox->currentData().isValid()) {
        return;
    }
    if (!ui->tertiarymg_comboBox->currentData().isValid()) {
        return;
    }

    ui->primaryadd_pushButton->setEnabled();
    ui->secondaryadd_pushButton->setEnabled();
    ui->tertiaryadd_pushButton->setEnabled();
}


void create_workout_page::AddPrimBodyPartToDrop() const {
    ui->primarymg_comboBox->addItem("Upper Arms");
    ui->primarymg_comboBox->addItem("Upper Legs");
    ui->primarymg_comboBox->addItem("Back");
    ui->primarymg_comboBox->addItem("Waist");
    ui->primarymg_comboBox->addItem("Chest");
    ui->primarymg_comboBox->addItem("Shoulders");
    ui->primarymg_comboBox->addItem("Lower Legs");
    ui->primarymg_comboBox->addItem("Lower Arms");
    ui->primarymg_comboBox->addItem("Cardio");
    ui->primarymg_comboBox->addItem("Neck");
}


void create_workout_page::AddSecBodyPartToDrop() const {
    ui->secondarymg_comboBox->addItem("Upper Arms");
    ui->secondarymg_comboBox->addItem("Upper Legs");
    ui->secondarymg_comboBox->addItem("Back");
    ui->secondarymg_comboBox->addItem("Waist");
    ui->secondarymg_comboBox->addItem("Chest");
    ui->secondarymg_comboBox->addItem("Shoulders");
    ui->secondarymg_comboBox->addItem("Lower Legs");
    ui->secondarymg_comboBox->addItem("Lower Arms");
    ui->secondarymg_comboBox->addItem("Cardio");
    ui->secondarymg_comboBox->addItem("Neck");
}


void create_workout_page::AddTertBodyPartToDrop() const {
    ui->tertiarymg_comboBox->addItem("Upper Arms");
    ui->tertiarymg_comboBox->addItem("Upper Legs");
    ui->tertiarymg_comboBox->addItem("Back");
    ui->tertiarymg_comboBox->addItem("Waist");
    ui->tertiarymg_comboBox->addItem("Chest");
    ui->tertiarymg_comboBox->addItem("Shoulders");
    ui->tertiarymg_comboBox->addItem("Lower Legs");
    ui->tertiarymg_comboBox->addItem("Lower Arms");
    ui->tertiarymg_comboBox->addItem("Cardio");
    ui->tertiarymg_comboBox->addItem("Neck");
}

void create_workout_page::AddWorkoutButtonClicked() {
    //get workout based on gym 

    //Populate tables//

    //Prim Table
    int rows = 3;
    this->ui->prim_tableWidget->setRowCount(rows);

    for (int i = 0; i < rows; i++) {
        this->ui->prim_tableWidget->insertRow(rows);

        QString name = "";
        QString sets = "";
        QString reps = "";

        ui->prim_tableWidget->setItem(
            rows, 0, new QTableWidgetItem(name)
            );

        ui->prim_tableWidget->setItem(
            rows, 1, new QTableWidgetItem(sets)
            );

        ui->prim_tableWidget->setItem(
            rows, 2, new QTableWidgetItem(reps)
            );
        rows++;
    }

    // Secondary Table
    rows = 2;
    this->ui->sec_tableWidget->setRowCount(rows);

    for (int i = 0; i < rows; i++) {
        this->ui->sec_tableWidget->insertRow(rows);

        QString name = "";
        QString sets = "";
        QString reps = "";

        ui->sec_tableWidget->setItem(
            rows, 0, new QTableWidgetItem(name)
            );

        ui->sec_tableWidget->setItem(
            rows, 1, new QTableWidgetItem(sets)
            );

        ui->sec_tableWidget->setItem(
            rows, 2, new QTableWidgetItem(reps)
            );
        rows++;
    }
    //Tertiary Table

    //Check if needed
    if () {
        return;
    }

    rows = 1;
    this->ui->tert_tableWidget->setRowCount(rows);

    for (int i = 0; i < rows; i++) {
        this->ui->tert_tableWidget->insertRow(rows);

        QString name = "";
        QString sets = "";
        QString reps = "";

        ui->tert_tableWidget->setItem(
            rows, 0, new QTableWidgetItem(name)
            );

        ui->tert_tableWidget->setItem(
            rows, 1, new QTableWidgetItem(sets)
            );

        ui->tert_tableWidget->setItem(
            rows, 2, new QTableWidgetItem(reps)
            );
        rows++;
    }


}

void create_workout_page::AddGymToDrop() const {
    //Get index from GET gyms
    for (int i = 0; i < ui->gym_comboBox->count(); ++i) {
        ui->gym_comboBox->addItem(); //Input the gym name
    }

}