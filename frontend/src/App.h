#ifndef FITTRACK_APP_H
#define FITTRACK_APP_H

#include <mutex>

#include <QApplication>
#include <QWindow>
#include <Qt>

#include "Modules/ModuleController.h"
#include "frontend_files/mainwindow.h"

class App {
  QApplication *_app = nullptr;
  QWindow *_window = nullptr;
  MainWindow *_mainWindow = nullptr;
  ModuleController *_moduleController = nullptr;

protected:
  App(int argc, char **argv);

  static App* _instance; //Current instance
  static std::mutex _mutex; //used for thread safety
  
public:
  //Singleton - should not be constructible or assignable
  App(App& other) = delete;
  void operator=(const App&) = delete;

  ///Sets up the application. Should only be called in main.
  static void Setup(int argc, char **argv);

  ///Gets the application instance
  static App *Get();

  ~App();

  [[nodiscard]] QApplication *app() const { return _app; }
  [[nodiscard]] QWindow *window() const { return _window; }
  [[nodiscard]] MainWindow *mainWindow() const { return _mainWindow; }
  [[nodiscard]] ModuleController *moduleController() const {
    return _moduleController;
  }
};

#endif // FITTRACK_APP_H
