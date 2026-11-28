//
// Created by wilso on 11/12/2026.
//

#ifndef CONANFILE_PY_CREATE_WORKOUT_PAGE_H
#define CONANFILE_PY_CREATE_WORKOUT_PAGE_H

#include <QWidget>


QT_BEGIN_NAMESPACE

namespace Ui {
    class create_workout_page;
}

QT_END_NAMESPACE

class create_workout_page : public QWidget {
    Q_OBJECT

public:
    explicit create_workout_page(QWidget *parent = nullptr);

    ~create_workout_page() override;

    void CheckValidInputs() const;
    void AddWorkoutButtonClicked();
    void AddPrimBodyPartToDrop() const;
    void AddSecBodyPartToDrop() const;
    void AddTertBodyPartToDrop() const;
    void AddGymToDrop() const;


private:
    Ui::create_workout_page *ui;
};


#endif //CONANFILE_PY_CREATE_WORKOUT_PAGE_H
