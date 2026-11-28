//
// Created by wilso on 11/10/2026.
//

#ifndef CONANFILE_PY_ACOOUNT_PAGE_H
#define CONANFILE_PY_ACOOUNT_PAGE_H

#include <QWidget>

#include "PasswordDialog/account_password.h"
#include "DeleteDialog/deleteaccount_page.h"
#include "ChangeOrganizationDialog/changeorganizationdialog.h"

#include "../../../../shared/src/Structs/User.h"

class account_page;
class delAccount_page;
class changeOrg;

QT_BEGIN_NAMESPACE

namespace Ui {
    class account_page;
}

QT_END_NAMESPACE

class account_page : public QWidget {
    Q_OBJECT

public:
    explicit account_page(QWidget* mainWindow, QWidget *parent = nullptr);

    ~account_page() override;
    void delaccount_clicked();
    void changePass_clicked();
    void changeOrg_clicked();

  void Setup(const User& user);

  void Close();

private:
    Ui::account_page *ui;
    account_password *password_dialog;
    deleteAccount_page *delaccount_dialog;
    changeOrg *changeorg_dialog;
};


#endif //CONANFILE_PY_ACOOUNT_PAGE_H
