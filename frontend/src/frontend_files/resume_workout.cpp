//
// Created by wilso on 11/10/2026.
//

//
// Created by wilso on 10/28/2026.
//


// You may need to build the project (run Qt uic code generator) to get "ui_resume_workout.h" resolved


#include "resume_workout.h"


#include <qcheckbox.h>
#include <qheaderview.h>
#include <qmovie.h>
#include <QPushButton>
#include <qtablewidget.h>
#include <qtoolbutton.h>


#include "ui_resume_workout.h"


//Majority of this pages function utilizes information from database


resume_workout::resume_workout(QWidget *parent) : QMainWindow(parent), ui(new Ui::resume_workout) {
   ui->setupUi(this);
   //Workout Instruction Gif. Temp Gif for Now


   movie = new QMovie(":/images/barbell-biceps.gif", QByteArray(), this);
   ui->workout_gif_label->setMovie(movie);
   movie->setScaledSize(QSize(371, 71));
   ui->workout_gif_label->setAlignment(Qt::AlignCenter);
   ui->workout_gif_label->setMovie(movie);
   movie->start();

   //Workout Table
   ui->current_workout_table->setRowCount(1);
   ui->current_workout_table->setColumnCount(3);
   ui->current_workout_table->setHorizontalHeaderLabels({"Exercise","Sets", "Reps"});


   //Currently Hardcoded Exercise
   ui->current_workout_table->setItem(0,0, new QTableWidgetItem("Push Ups"));
   ui->current_workout_table->setItem(0,1, new QTableWidgetItem("3"));
   ui->current_workout_table->setItem(0,2, new QTableWidgetItem("30"));
   ui->current_workout_table->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);




   //Push Buttons
   connect(ui->leftarrow_toolButton, &QToolButton::clicked, this, [this]() {
   QString current_gif = ":/images/barbell-biceps.gif"; // Should be modified to receive gif file name from the current workout
   this->movie->stop();
   this->movie->setFileName(current_gif);
   this->movie->start();


   //Changes Name of Exercise Label
   ui->exercise_name_label->setText(tr("Exercise Name"));
   });


   connect(ui->rightarrow_toolButton, &QToolButton::clicked, this, [this]() {
   QString current_gif = ":/images/barbell-biceps.gif"; // Should be modified to receive gif file name from the current workout
   this->movie->stop();
   this->movie->setFileName(current_gif);
   this->movie->start();


   //Changes Name of Exercise Label
   ui->exercise_name_label->setText(tr("Exercise Name"));
   });


   connect(ui->profile_commandButton, &QPushButton::clicked, this, [this]() {
       //Closes window and opens account page
   });


   connect(ui->busy_check_button, &QCheckBox::toggled, this, [this](bool checked) {
       if (checked) {
           //Changing exercise implementation
       }
   });


}


resume_workout::~resume_workout() {
   delete ui;
}
