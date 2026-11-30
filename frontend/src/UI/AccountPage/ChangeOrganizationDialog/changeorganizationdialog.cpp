// You may need to build the project (run Qt uic code generator) to get "ui_changeOrg.h" resolved

#include "changeorganizationdialog.h"
#include "ui_changeorganizationdialog.h"

#include <QLineEdit>
#include <QPushButton>

#include "../../Style/Styles.h"

#include "../../../App.h"

changeOrg::changeOrg(QWidget *parent) : QDialog(parent), ui(new Ui::ChangeOrganizationDialog) {
    ui->setupUi(this);

  setWindowFlags(Qt::Dialog | Qt::FramelessWindowHint);

  auto pal = GetStandardPalette();
  pal.setColor(QPalette::Window, QColor::fromRgb(0, 0, 0, 0));
  setPalette(pal);

  setLayout(ui->frameLayout);
  ui->frame->setPalette(GetStandardPalette());
  ui->frame->setLayout(ui->mainLayout);

  ui->saveButton->setEnabled(false);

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


  App::Get()->moduleController()->accountModule()->ChangeOrganization(newOrg.toStdString());
  App::Get()->mainWindow()->RefreshAccountPage();

  this->close();
  ClearFields();
}

void changeOrg::EditFields() {
  // get current inputs
  const QString orgName = ui->orgLineEdit->text();

  ui->saveButton->setEnabled(!orgName.isEmpty());
}

void changeOrg::cancel_clicked() {
    //closes window
    this->close();
    ClearFields();
}

void changeOrg::ClearFields() {
  ui->orgLineEdit->clear();
  EditFields();
}
