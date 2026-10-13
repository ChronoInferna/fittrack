//
// Created by dougl on 10/6/2026.
//

#ifndef FITTRACK_FRONTEND_APPWIDGET_H
#define FITTRACK_FRONTEND_APPWIDGET_H

#include <QWidget>

class QPushButton;

class AppWidget : public QWidget {
  Q_OBJECT

public:
  explicit AppWidget(QWidget* parent = nullptr);
  ~AppWidget() override;

private:
  QPushButton* button;
};

#endif // FITTRACK_FRONTEND_APPWIDGET_H
