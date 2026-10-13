//
// Created by dougl on 10/6/2026.
//

#ifndef FITTRACK_FRONTEND_MAINPAGEWIDGET_H
#define FITTRACK_FRONTEND_MAINPAGEWIDGET_H

#include <QWidget>
#include <QHBoxLayout>
#include <QGraphicsView>

class QPushButton;

class MainPageWidget : public QWidget {
  Q_OBJECT

public:
  explicit MainPageWidget(QWidget* parent = nullptr);
  ~MainPageWidget() override;

private:
  QPushButton* loginButton;
  QPushButton* signUpButton;
  QPushButton* aboutButton;

  QHBoxLayout* topButtonsLayout;

  QGraphicsView* view;
};

#endif // FITTRACK_FRONTEND_MAINPAGEWIDGET_H
