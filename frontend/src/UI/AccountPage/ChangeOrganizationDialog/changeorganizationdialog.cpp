// You may need to build the project (run Qt uic code generator) to get "ui_changeOrg.h" resolved

#include "changeorganizationdialog.h"
#include "ui_changeorganizationdialog.h"

#include <QLineEdit>
#include <QPushButton>

changeOrg::changeOrg(QWidget *parent) : QDialog(parent), ui(new Ui::ChangeOrganizationDialog) {
    ui->setupUi(this);

    connect(ui->orgLineEdit, &QLineEdit::textEdited, this, &changeOrg::EditFields);
    connect(ui->saveButton, &QPushButton::clicked, this, &changeOrg::save_clicked);
    connect(ui->cancelButton, &QPushButton::clicked, this, &changeOrg::cancel_clicked);

}

changeOrg::~changeOrg() {
    delete ui;
}

void changeOrg::save_clicked() {
    //stores input
    const QString newOrg = ui->orgLineEdit->text();


    //TODO request org name change
}

void changeOrg::EditFields() {
  // get current inputs
  const QString orgName = ui->orgLineEdit->text();

  ui->saveButton->setEnabled(!orgName.isEmpty());
}

void changeOrg::cancel_clicked() {
    //closes window
    this->close();
}

