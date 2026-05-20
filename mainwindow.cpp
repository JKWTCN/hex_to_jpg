#include "mainwindow.h"
#include "ui_mainwindow.h"

#include <QFileDialog>
#include <QMessageBox>
#include <QTextStream>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    connect(ui->browseInputBtn, &QPushButton::clicked, this, &MainWindow::onBrowseInput);
    connect(ui->browseOutputBtn, &QPushButton::clicked, this, &MainWindow::onBrowseOutput);
    connect(ui->convertBtn, &QPushButton::clicked, this, &MainWindow::onConvert);

    ui->logEdit->setPlaceholderText(tr("Ready."));
}

MainWindow::~MainWindow()
{
    delete ui;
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

    // Read and clean hex string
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

    // Pad odd length
    if (hexStr.length() % 2 != 0)
        hexStr += u'f';

    const QByteArray byteData = QByteArray::fromHex(hexStr.toUtf8());

    // Determine output suffix
    QString suffix;
    const int comboIndex = ui->formatCombo->currentIndex();
    if (comboIndex == 0) {
        // Auto detect
        suffix = detectFormat(byteData);
        log(tr("Auto-detected format: %1").arg(suffix));
    } else {
        suffix = ui->formatCombo->currentText(); // e.g. ".jpg"
    }

    // Build output path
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

    // JPEG: FF D8 FF
    if (data.size() >= 3 && (unsigned char)data[0] == 0xFF
        && (unsigned char)data[1] == 0xD8 && (unsigned char)data[2] == 0xFF)
        return ".jpg";

    // PNG: 89 50 4E 47
    if (data.size() >= 4 && (unsigned char)data[0] == 0x89
        && data.mid(1, 3) == "PNG")
        return ".png";

    // GIF: 47 49 46 38
    if (data.size() >= 4 && data.startsWith("GIF8"))
        return ".gif";

    // BMP: 42 4D
    if (data.size() >= 2 && data[0] == 'B' && data[1] == 'M')
        return ".bmp";

    // WebP: RIFF....WEBP
    if (data.size() >= 12 && data.startsWith("RIFF")
        && data.mid(8, 4) == "WEBP")
        return ".webp";

    // ICO: 00 00 01 00
    if (data.size() >= 4 && (unsigned char)data[0] == 0x00
        && (unsigned char)data[1] == 0x00
        && (unsigned char)data[2] == 0x01
        && (unsigned char)data[3] == 0x00)
        return ".ico";

    return ".bin";
}

void MainWindow::log(const QString &msg)
{
    ui->logEdit->append(msg);
}
