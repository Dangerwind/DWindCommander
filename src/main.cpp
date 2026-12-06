#include "file_system/file_system.h"
#include <QApplication>
#include <QHBoxLayout>
#include <QListWidget>
#include <QPushButton>
#include <QToolBar>
#include <QWidget>
#include <print>
#include <system_error>
int main(int argc, char *argv[]) {
  QApplication app(argc, argv);

  std::error_code ec;
  auto curPath = std::filesystem::current_path(ec);
  if (ec) {
    std::println("Ошибочка, {}", ec.message());
    return 1;
  }

  auto onePanel = DWind::FileSystem::create(curPath);
  auto twoPanel = DWind::FileSystem::create(curPath);

  if ((onePanel == std::nullopt) || (twoPanel == std::nullopt)) {
    std::println("Критическая ошбочка");
    return 1;
  }

  auto window = new QWidget;
  window->setWindowTitle("DWindCommander");
  window->resize(900, 500);

  auto central = new QVBoxLayout(window); // вертикально: верх → низ

  auto toolbar = new QToolBar; // полоса крошек
  central->addWidget(toolbar);

  auto panels = new QHBoxLayout; // сюда переезжают панели
  auto left = new QListWidget;   // панель 1
  auto right = new QListWidget;  // панель 2
  panels->addWidget(left);
  panels->addWidget(right);
  central->addLayout(panels); // layout внутрь layout — норм

  auto fill = [](QListWidget *list, const DWind::FileSystem &panel) {
    for (const auto &entry : panel.getData()) {
      list->addItem(QString::fromStdString(entry.path().filename().string()));
    }
  };

  fill(left, *onePanel);
  fill(right, *twoPanel);

  std::function<void(QToolBar *, const DWind::FileSystem &)> fillCrumbs =
      [&](QToolBar *bar, const DWind::FileSystem &panel) {
        bar->clear();

        std::filesystem::path acc; // накапливаемый путь
        for (const auto &part : panel.getPath()) {
          acc /= part;
          auto btn =
              new QPushButton(QString::fromStdString(acc.filename().string()));
          bar->addWidget(btn);

          // ЗАХВАТ acc ПО ЗНАЧЕНИЮ — снапшот ступеньки пути!
          QObject::connect(btn, &QPushButton::clicked,
                           [&, acc] { // ← acc копируется в лямбду
                             if (onePanel->setPath(acc)) {
                               fillCrumbs(bar,
                                          *onePanel); // перерисовать крошки
                               fill(left, *onePanel); // перерисовать панель
                             }
                           });
        }
      };

  window->show();

  QObject::connect(left, &QListWidget::itemDoubleClicked,
                   [&onePanel, left, fill](QListWidgetItem *item) {
                     const auto newPath =
                         onePanel->getPath() / item->text().toStdString();
                     if (onePanel->setPath(newPath)) {
                       left->clear();         // стереть список
                       fill(left, *onePanel); // перечитать из логики
                     }
                   });

  return app.exec(); // event loop: работает до закрытия окна
}