#ifndef FITTRACK_FRONTEND_MAINPAGEWIDGET_H
#define FITTRACK_FRONTEND_MAINPAGEWIDGET_H

#include <QWidget>
#include <QHBoxLayout>
#include <QVBoxLayout>
#include <QLabel>
#include <QFrame>
#include <qsvgwidget.h>

class QPushButton;

class MainPageWidget : public QWidget {
  Q_OBJECT

public:
  explicit MainPageWidget(QWidget* parent = nullptr);
  ~MainPageWidget() override;

  QFrame* topFrame;
  QPushButton* loginButton;
  QPushButton* signUpButton;
  QPushButton* aboutButton;

  QHBoxLayout* topButtonsLayout;
  QVBoxLayout* pageLayout;
  QHBoxLayout* centerSpacingLayout;
  QVBoxLayout* centerLayout;

  QSvgWidget* logo;
  QLabel* mainText;
};

#endif // FITTRACK_FRONTEND_MAINPAGEWIDGET_H
