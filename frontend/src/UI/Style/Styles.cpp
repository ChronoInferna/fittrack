//
// Created by dougl on 11/13/2026.
//

#include "Styles.h"

QPalette GetBasePalette() {
  auto pal = QPalette();

  pal.setColor(QPalette::Light, Pal::lightOrange);
  pal.setColor(QPalette::Midlight, Pal::midlightOrange);
  pal.setColor(QPalette::Button, Pal::orange);
  pal.setColor(QPalette::Mid, Pal::midOrange);
  pal.setColor(QPalette::Dark, Pal::darkOrange);

  pal.setColor(QPalette::Disabled, QPalette::Light, Qt::white);
  pal.setColor(QPalette::Disabled, QPalette::Midlight, Qt::lightGray);
  pal.setColor(QPalette::Disabled, QPalette::Button, Qt::gray);
  pal.setColor(QPalette::Disabled, QPalette::Mid, Qt::darkGray);
  pal.setColor(QPalette::Disabled, QPalette::Dark, Qt::black);

  pal.setColor(QPalette::Highlight, Pal::orange);
  pal.setColor(QPalette::Accent, Pal::orange);
  pal.setColor(QPalette::Base, Qt::lightGray);
  pal.setColor(QPalette::AlternateBase, Qt::gray);
  pal.setColor(QPalette::Text, Qt::black);

  pal.setColor(QPalette::ToolTipBase, Qt::lightGray);

  pal.setColor(QPalette::HighlightedText, Qt::white);
  pal.setColor(QPalette::ButtonText, Qt::white);

  return pal;
}

QPalette GetMainWindowPalette() {
  auto pal = GetBasePalette();

  QGradient grad = QGradient(QGradient::MeanFruit);

  pal.setBrush(QPalette::Window, grad);

  pal.setColor(QPalette::WindowText, Qt::white);

  return pal;
}

QPalette GetStandardPalette() {
  auto pal = GetBasePalette();

  pal.setBrush(QPalette::Window, Qt::white);

  pal.setColor(QPalette::WindowText, Qt::black);

  return pal;
}


