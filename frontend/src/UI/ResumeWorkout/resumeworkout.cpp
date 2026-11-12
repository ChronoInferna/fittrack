//
// Created by dougl on 11/11/2026.
//

// You may need to build the project (run Qt uic code generator) to get
// "ui_ResumeWorkout.h" resolved

#include "resumeworkout.h"
#include "ui_resumeworkout.h"

#include <QTableWidget>
#include <QTableWidgetItem>
#include <QHeaderView>

ResumeWorkout::ResumeWorkout(QWidget *parent)
    : QWidget(parent), ui(new Ui::ResumeWorkout) {
  ui->setupUi(this);

  setLayout(ui->mainLayout);
  ui->exerciseFrame->setLayout(ui->exerciseLayout);

  //Workout Table
  ui->exerciseTable->setRowCount(1);
  ui->exerciseTable->setColumnCount(3);
  ui->exerciseTable->setHorizontalHeaderLabels({"Exercise","Sets", "Reps"});


  //Currently Hardcoded Exercise
  ui->exerciseTable->setItem(0,0, new QTableWidgetItem("Push Ups"));
  ui->exerciseTable->setItem(0,1, new QTableWidgetItem("3"));
  ui->exerciseTable->setItem(0,2, new QTableWidgetItem("30"));
  ui->exerciseTable->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
}

ResumeWorkout::~ResumeWorkout() { delete ui; }
