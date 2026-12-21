// Tests all classes and dialogs, used to measure the code coverage
#include <cstdlib>
#include <iostream>
#include <string>
#include <vector>

#include <QApplication>
#include <QComboBox>
#include <QLabel>
#include <QPushButton>
#include <QTimer>

#include "predickadvocatormenudialog.h"
#include "qtpredickadvocatormaindialog.h"
#include "qtpredickadvocatormenudialog.h"

namespace {

int n_errors = 0;

void check(const bool condition, const std::string& description)
{
  if (!condition)
  {
    std::cerr << "Test failed: " << description << '\n';
    ++n_errors;
  }
}

void test_menu_dialog()
{
  ribi::PreDickAdvocaTorMenuDialog d;
  for (const std::string arg: {"--about", "--help", "--history", "--licence", "--version"})
  {
    check(d.Execute( {"PreDickAdvocaTor", arg} ) == 0, "Command-line argument " + arg);
  }
  check(d.Execute( {"PreDickAdvocaTor"} ) == 0, "Without arguments, show the help");
  check(d.Execute( {"PreDickAdvocaTor", "-x"} ) == 1, "Unknown argument");
}

/// Close every modal dialog regularly, so that a modal dialog does not block the test
void close_modal_dialogs_regularly()
{
  QTimer * const timer = new QTimer(qApp);
  QObject::connect(timer, &QTimer::timeout, []()
    {
      if (QWidget * const w = QApplication::activeModalWidget()) { w->close(); }
    }
  );
  timer->start(200);
}

void test_qt_main_dialog()
{
  ribi::QtPreDickAdvocaTorMainDialog d(42);
  QComboBox * const left = d.findChild<QComboBox*>("box_left");
  QComboBox * const right = d.findChild<QComboBox*>("box_right");
  left->setCurrentIndex(0);
  right->setCurrentIndex(0);
  check(d.findChild<QLabel*>("label1")->text() == "-", "A team does not play against itself");
  right->setCurrentIndex(1);
  check(d.findChild<QLabel*>("label1")->text() != "-", "Show the score of two teams");
  left->setCurrentIndex(2);
}

void test_qt_menu_dialog()
{
  ribi::QtPreDickAdvocaTorMenuDialog d;
  d.show();
  d.findChild<QPushButton*>("button_about")->click();
  d.findChild<QPushButton*>("button_start")->click();
  check(d.isVisible(), "The menu is visible");
  d.findChild<QPushButton*>("button_quit")->click();
  check(!d.isVisible(), "Quit closes the menu");
}

} //~namespace

int main(int argc, char * argv[])
{
  test_menu_dialog();

  QApplication app(argc, argv);
  close_modal_dialogs_regularly();
  test_qt_main_dialog();
  test_qt_menu_dialog();

  if (n_errors != 0)
  {
    std::cerr << n_errors << " test(s) failed\n";
    return EXIT_FAILURE;
  }
  std::cout << "All tests passed\n";
  return EXIT_SUCCESS;
}
