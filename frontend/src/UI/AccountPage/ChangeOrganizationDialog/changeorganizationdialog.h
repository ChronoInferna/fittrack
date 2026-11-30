//
// Created by wilso on 11/11/2026.
//

#ifndef CONANFILE_PY_CHANGEORG_H
#define CONANFILE_PY_CHANGEORG_H

#include <QDialog>


QT_BEGIN_NAMESPACE

namespace Ui {
    class ChangeOrganizationDialog;
}

QT_END_NAMESPACE

class changeOrg : public QDialog {
    Q_OBJECT

public:
    explicit changeOrg(QWidget *parent = nullptr);

    ~changeOrg() override;
    void save_clicked();
    void cancel_clicked();

    void EditFields();
    void ClearFields();

private:
    Ui::ChangeOrganizationDialog *ui;
};


#endif //CONANFILE_PY_CHANGEORG_H
