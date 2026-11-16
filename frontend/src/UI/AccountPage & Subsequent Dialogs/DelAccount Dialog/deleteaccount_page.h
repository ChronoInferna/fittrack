//
// Created by wilso on 11/11/2026.
//

#ifndef CONANFILE_PY_DELETEACCOUNT_PAGE_H
#define CONANFILE_PY_DELETEACCOUNT_PAGE_H

#include <QDialog>


QT_BEGIN_NAMESPACE

namespace Ui {
    class deleteAccount_page;
}

QT_END_NAMESPACE

class deleteAccount_page : public QDialog {
    Q_OBJECT

public:
    explicit deleteAccount_page(QWidget *parent = nullptr);

    ~deleteAccount_page() override;
    void yes_clicked();
    void no_clicked();

private:
    Ui::deleteAccount_page *ui;
};


#endif //CONANFILE_PY_DELETEACCOUNT_PAGE_H
