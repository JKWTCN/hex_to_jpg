#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow() override;

private slots:
    void onBrowseInput();
    void onBrowseOutput();
    void onConvert();

private:
    QString detectFormat(const QByteArray &data) const;
    void log(const QString &msg);

    Ui::MainWindow *ui;
};
#endif // MAINWINDOW_H
