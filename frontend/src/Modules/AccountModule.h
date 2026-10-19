#ifndef FITTRACK_ACCOUNTMODULE_H
#define FITTRACK_ACCOUNTMODULE_H

#include <map>

#include <QString>
#include <QNetworkAccessManager>

class AccountModule {
  QNetworkAccessManager* qnam;

public:
  explicit AccountModule(QNetworkAccessManager* qnam);

  void HttpTest();
};

#endif // FITTRACK_ACCOUNTMODULE_H
