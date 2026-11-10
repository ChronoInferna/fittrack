//
// Created by wilso on 10/28/2026.
//


#ifndef CONANFILE_PY_resume_workout_H
#define CONANFILE_PY_resume_workout_H


#include <QMainWindow>




QT_BEGIN_NAMESPACE


namespace Ui {
    class resume_workout;
}


QT_END_NAMESPACE


class resume_workout : public QMainWindow {
    Q_OBJECT


 public:
    explicit resume_workout(QWidget *parent = nullptr);


    ~resume_workout() override;


private:
    Ui::resume_workout *ui;
    QMovie *movie;
};




#endif //CONANFILE_PY_resume_workout_H
