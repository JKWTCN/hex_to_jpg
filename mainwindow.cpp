#include "mainwindow.h"
#include "ui_mainwindow.h"

#include <QApplication>
#include <QDesktopServices>
#include <QDir>
#include <QFileDialog>
#include <QMessageBox>
#include <QSettings>
#include <QTextStream>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    connect(ui->browseInputBtn, &QPushButton::clicked, this, &MainWindow::onBrowseInput);
    connect(ui->browseOutputBtn, &QPushButton::clicked, this, &MainWindow::onBrowseOutput);
    connect(ui->convertBtn, &QPushButton::clicked, this, &MainWindow::onConvert);

    connect(ui->actionEnglish, &QAction::triggered, this, [this]() { switchTranslator(QString()); });
    connect(ui->actionChinese, &QAction::triggered, this, [this]() { switchTranslator("zh_CN"); });
    connect(ui->actionAbout, &QAction::triggered, this, &MainWindow::onAbout);

    ui->logEdit->setPlaceholderText(tr("Ready."));

    QSettings settings;
    const QString savedLang = settings.value("language").toString();
    if (!savedLang.isEmpty())
        switchTranslator(savedLang);
    else if (QLocale::system().name().startsWith("zh"))
        switchTranslator("zh_CN");
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::switchTranslator(const QString &locale)
{
    qApp->removeTranslator(&m_translator);

    if (!locale.isEmpty()) {
        if (m_translator.load(":/i18n/hex_to_jpg_" + locale))
            qApp->installTranslator(&m_translator);
    }

    ui->retranslateUi(this);
    ui->logEdit->setPlaceholderText(tr("Ready."));

    QSettings settings;
    settings.setValue("language", locale);
}

void MainWindow::onBrowseInput()
{
    QString path = QFileDialog::getOpenFileName(this, tr("Select Hex File"), {},
                                                tr("Text Files (*.txt);;All Files (*)"));
    if (!path.isEmpty())
        ui->inputPathEdit->setText(path);
}

void MainWindow::onBrowseOutput()
{
    QString dir = QFileDialog::getExistingDirectory(this, tr("Select Output Directory"));
    if (!dir.isEmpty())
        ui->outputDirEdit->setText(dir);
}

void MainWindow::onConvert()
{
    const QString inputPath = ui->inputPathEdit->text().trimmed();
    if (inputPath.isEmpty()) {
        QMessageBox::warning(this, tr("Error"), tr("Please select an input file."));
        return;
    }

    QFile inFile(inputPath);
    if (!inFile.open(QIODevice::ReadOnly | QIODevice::Text)) {
        log(tr("Failed to open input: %1").arg(inFile.errorString()));
        return;
    }
    QString hexStr = QTextStream(&inFile).readAll();
    inFile.close();

    hexStr.remove(u' ').remove(u'\n').remove(u'\r').remove(u'\t');
    if (hexStr.isEmpty()) {
        log(tr("Input file is empty."));
        return;
    }

    if (hexStr.length() % 2 != 0)
        hexStr += u'f';

    const QByteArray byteData = QByteArray::fromHex(hexStr.toUtf8());

    QString suffix;
    const int comboIndex = ui->formatCombo->currentIndex();
    if (comboIndex == 0) {
        suffix = detectFormat(byteData);
        log(tr("Auto-detected format: %1").arg(suffix));
    } else {
        suffix = ui->formatCombo->currentText();
    }

    QString outputDir = ui->outputDirEdit->text().trimmed();
    if (outputDir.isEmpty())
        outputDir = QFileInfo(inputPath).absolutePath();

    const QString baseName = QFileInfo(inputPath).completeBaseName();
    const QString outputPath = outputDir + u'/' + baseName + suffix;

    QFile outFile(outputPath);
    if (!outFile.open(QIODevice::WriteOnly)) {
        log(tr("Failed to write output: %1").arg(outFile.errorString()));
        return;
    }
    outFile.write(byteData);
    outFile.close();

    log(tr("Done. %1 bytes written to %2").arg(byteData.size()).arg(outputPath));
    statusBar()->showMessage(tr("Converted: %1").arg(outputPath));
}

QString MainWindow::detectFormat(const QByteArray &data) const
{
    if (data.size() < 4)
        return ".bin";

    if (data.size() >= 3 && (unsigned char)data[0] == 0xFF
        && (unsigned char)data[1] == 0xD8 && (unsigned char)data[2] == 0xFF)
        return ".jpg";

    if (data.size() >= 4 && (unsigned char)data[0] == 0x89
        && data.mid(1, 3) == "PNG")
        return ".png";

    if (data.size() >= 4 && data.startsWith("GIF8"))
        return ".gif";

    if (data.size() >= 2 && data[0] == 'B' && data[1] == 'M')
        return ".bmp";

    if (data.size() >= 12 && data.startsWith("RIFF")
        && data.mid(8, 4) == "WEBP")
        return ".webp";

    if (data.size() >= 4 && (unsigned char)data[0] == 0x00
        && (unsigned char)data[1] == 0x00
        && (unsigned char)data[2] == 0x01
        && (unsigned char)data[3] == 0x00)
        return ".ico";

    return ".bin";
}

void MainWindow::onAbout()
{
    QMessageBox::about(this, tr("About Hex to Image"),
        tr("<h3>Hex to Image</h3>"
           "<p>A tool that converts hexadecimal data to image files.</p>"
           "<p>Supported formats: JPG, PNG, GIF, BMP, WEBP, ICO</p>"
           "<p><a href=\"https://github.com/JKWTCN/hex_to_jpg\">GitHub</a></p>"));
}

void MainWindow::log(const QString &msg)
{
    ui->logEdit->append(msg);
}
