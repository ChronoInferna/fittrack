//
// Created by wilso on 10/28/2026.
//

#ifndef CONANFILE_PY_USER_HOME_H
#define CONANFILE_PY_USER_HOME_H

#include <QMainWindow>


QT_BEGIN_NAMESPACE

namespace Ui {
    class user_home;
}

QT_END_NAMESPACE

class user_home : public QMainWindow {
    Q_OBJECT

public:
    explicit user_home(QWidget *parent = nullptr);

    ~user_home() override;

private:
    Ui::user_home *ui;
    QMovie *movie;
};


#endif //CONANFILE_PY_USER_HOME_H
