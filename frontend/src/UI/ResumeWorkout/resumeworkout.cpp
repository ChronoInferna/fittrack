#include "resumeworkout.h"
#include "ui_resumeworkout.h"

#include <QTableWidget>
#include <QTableWidgetItem>
#include <QHeaderView>

#include "../Style/Styles.h"

#include "../../App.h"

ResumeWorkout::ResumeWorkout(QWidget *parent)
    : QWidget(parent), ui(new Ui::ResumeWorkout) {
  ui->setupUi(this);

  setLayout(ui->mainLayout);
  ui->exerciseFrame->setLayout(ui->exerciseLayout);

  setPalette(GetMainWindowPalette());
  ui->exerciseFrame->setPalette(GetStandardPalette());
  ui->upNextLabel->setPalette(GetStandardPalette()); //Inconsistent, but I think it looks better in black.

  auto pal = GetStandardPalette();
  pal.setColor(QPalette::Base, Qt::white);
  pal.setColor(QPalette::AlternateBase, Qt::lightGray);

  ui->exerciseTable->setPalette(pal);


  //Workout Table
  ui->exerciseTable->setRowCount(1);
  ui->exerciseTable->setColumnCount(2);
  ui->exerciseTable->setHorizontalHeaderLabels({"Exercise","Equipment Type"});
  ui->exerciseTable->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);

  connect(ui->finishedButton, &QPushButton::clicked, this, &ResumeWorkout::FinishedButtonClicked);
  connect(ui->inUseButton, &QPushButton::clicked, this, &ResumeWorkout::InUseButtonClicked);
}

void ResumeWorkout::FinishedButtonClicked() {
  App::Get()->moduleController()->workoutPlanModule()->FinishWorkout();
  Refresh();
}

void ResumeWorkout::InUseButtonClicked() {
  App::Get()->moduleController()->workoutPlanModule()->SkipWorkout();
  Refresh();
}

void ResumeWorkout::Refresh() {
  auto plan = App::Get()->moduleController()->workoutPlanModule()->Exercises();

  if (plan.empty()) { return; } //Don't do anything if there is no valid data to display.

  auto iter = plan.begin();

  Exercise first = *iter;

  ui->exerciseNameLabel->setText(first.name.c_str());
  ui->requiresLabel->setText(("Requires: " + first.equipment).c_str());
  ui->exerciseInstructionsLabel->setText(first.instructions.c_str());

  ++iter;

  ui->exerciseTable->setRowCount(plan.size() - 1);
  int i = 0;
  for (; iter != plan.end(); ++iter) {
    const Exercise& curr = *iter;
    ui->exerciseTable->setItem(i,0, new QTableWidgetItem(curr.name.c_str()));
    ui->exerciseTable->setItem(i,1, new QTableWidgetItem(curr.equipment.c_str()));
    i++;
  }
}

ResumeWorkout::~ResumeWorkout() { delete ui; }
