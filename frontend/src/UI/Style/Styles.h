#ifndef FITTRACK_STYLES_H
#define FITTRACK_STYLES_H

#include <QPalette>

QPalette GetBasePalette();
QPalette GetMainWindowPalette();
QPalette GetStandardPalette();

namespace Pal {
  static QColor orange = QColor::fromRgb(252, 161, 3);
  static QColor midOrange = QColor::fromRgb(209, 118, 0);
  static QColor darkOrange = QColor::fromRgb(163, 82, 0);
  static QColor darkerOrange = QColor::fromRgb(135, 56, 0);
  static QColor darkestOrange = QColor::fromRgb(89, 31, 0);
  static QColor midlightOrange = QColor::fromRgb(252, 186, 3);
  static QColor lightOrange = QColor::fromRgb(252, 211, 3);
}

#endif // FITTRACK_STYLES_H
