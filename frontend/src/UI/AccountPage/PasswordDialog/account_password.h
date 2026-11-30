#ifndef CONANFILE_PY_ACCOUNT_PASSWORD_H
#define CONANFILE_PY_ACCOUNT_PASSWORD_H

#include <QDialog>


QT_BEGIN_NAMESPACE

namespace Ui {
    class account_password;
}

QT_END_NAMESPACE

class account_password : public QDialog {
    Q_OBJECT

public:
    explicit account_password(QWidget *parent = nullptr);

    ~account_password() override;
    void save_clicked();
    void cancel_clicked();
    void EditFields();

    void ClearFields();

private:
    Ui::account_password *ui;
};


#endif //CONANFILE_PY_ACCOUNT_PASSWORD_H
