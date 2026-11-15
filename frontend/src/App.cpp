#include "App.h"

#include <cassert>

App *App::_instance{nullptr};
std::mutex App::_mutex;

App::App(int argc, char **argv) {
  _app = new QApplication(argc, argv);
  _window = new QWindow();
  _moduleController = new ModuleController();

  _mainWindow = new MainWindow();
  _mainWindow->show();
}

void App::Setup(int argc, char **argv) {
  assert(_instance == nullptr);
  _instance = new App(argc, argv);

  //This has to be called after loading App, so it's called here
  _instance->moduleController()->resourceModule()->LoadResources();
}

App *App::Get() {
  assert(_instance != nullptr);

  std::lock_guard lock(_mutex); // This ensures thread safety with callbacks
  return _instance;
}

App::~App() {
  delete _mainWindow;
  delete _window;
  delete _app;
  delete _moduleController;
}
