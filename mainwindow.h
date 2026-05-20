#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QTranslator>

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

    void switchTranslator(const QString &locale);

private slots:
    void onBrowseInput();
    void onBrowseOutput();
    void onConvert();
    void onAbout();

private:
    QString detectFormat(const QByteArray &data) const;
    void log(const QString &msg);

    Ui::MainWindow *ui;
    QTranslator m_translator;
};
#endif // MAINWINDOW_H
