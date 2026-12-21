// Tests all classes and dialogs, used to measure the code coverage
#include <cstdlib>
#include <iostream>
#include <stdexcept>
#include <string>
#include <vector>

#include <QApplication>
#include <QDoubleSpinBox>
#include <QLineEdit>
#include <QPushButton>
#include <QTimer>

#include "functionplottermaindialog.h"
#include "functionplottermenudialog.h"
#include "qtfunctionplottermenudialog.h"
#include "qtfunctionplotterplot2ddialog.h"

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

void test_main_dialog()
{
  const ribi::FunctionPlotterMainDialog d("x * 2", 0.0, 10.0, 10);
  check(d.GetXs().size() == 10, "GetXs");
  check(d.GetXs()[1] == 1.0, "The x values are spread over the range");
  check(d.GetYs()[1] == 2.0, "The y values are calculated");
  // 1/x cannot be calculated at x = 0
  const ribi::FunctionPlotterMainDialog e("1/x", 0.0, 10.0, 10);
  check(e.GetYs()[0] == 0.0, "A value that cannot be calculated becomes zero");
  try
  {
    ribi::FunctionPlotterMainDialog("x +", 0.0, 10.0, 10);
    check(false, "An invalid function must throw");
  }
  catch (const std::runtime_error&) {}
  try
  {
    ribi::FunctionPlotterMainDialog("x", 10.0, 0.0, 10);
    check(false, "An invalid range must throw");
  }
  catch (const std::runtime_error&) {}
}

void test_menu_dialog()
{
  ribi::FunctionPlotterMenuDialog d;
  for (const std::string arg: {"--about", "--help", "--history", "--licence", "--version"})
  {
    check(d.Execute( {"FunctionPlotter", arg} ) == 0, "Command-line argument " + arg);
  }
  check(d.Execute( {"FunctionPlotter"} ) == 1, "Without arguments, show the help");
  check(d.Execute( {"FunctionPlotter", "-x", "x"} ) == 1, "Unknown argument");
  check(d.Execute( {"FunctionPlotter", "-e", "sin(x)"} ) == 0, "Plot a function");
  check(d.Execute( {"FunctionPlotter", "--equation", "x +"} ) == 1, "Invalid function");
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

void test_qt_plot_dialog()
{
  ribi::QtFunctionPlotterPlot2dDialog d;
  d.show();
  QApplication::processEvents();
  d.findChild<QLineEdit*>("edit_equation")->setText("x +");
  check(d.windowTitle() != "Function plotted successfully", "An invalid function is reported");
  d.findChild<QLineEdit*>("edit_equation")->setText("x * x");
  check(d.windowTitle() == "Function plotted successfully", "A valid function is plotted");
  d.resize(400, 300);
  QApplication::processEvents();
}

void test_qt_menu_dialog()
{
  ribi::QtFunctionPlotterMenuDialog d;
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
  test_main_dialog();
  test_menu_dialog();

  QApplication app(argc, argv);
  close_modal_dialogs_regularly();
  test_qt_plot_dialog();
  test_qt_menu_dialog();

  if (n_errors != 0)
  {
    std::cerr << n_errors << " test(s) failed\n";
    return EXIT_FAILURE;
  }
  std::cout << "All tests passed\n";
  return EXIT_SUCCESS;
}
