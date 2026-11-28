#ifndef FITTRACK_FRONTEND_MAINPAGEWIDGET_H
#define FITTRACK_FRONTEND_MAINPAGEWIDGET_H

#include <qsvgwidget.h>

#include <QWidget>
#include <QPushButton>
#include <QHBoxLayout>
#include <QVBoxLayout>
#include <QLabel>
#include <QFrame>

class QPushButton;

class MainPageWidget : public QWidget {
  Q_OBJECT

public:
  explicit MainPageWidget(QWidget* parent = nullptr);
  ~MainPageWidget() override;

  void SetSvg(const QByteArray& data) const;

  QFrame* topFrame;
  QPushButton* loginButton;
  QPushButton* signUpButton;
  QPushButton* aboutButton;

  QHBoxLayout* topButtonsLayout;
  QVBoxLayout* pageLayout;
  QVBoxLayout* centerLayout;

  QSvgWidget* logo;
  QLabel* mainText;
};

#endif // FITTRACK_FRONTEND_MAINPAGEWIDGET_H
