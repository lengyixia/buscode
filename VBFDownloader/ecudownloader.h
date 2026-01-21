#ifndef ECUDOWNLOADER_H
#define ECUDOWNLOADER_H

#include <QWidget>

namespace Ui {
class ECUDownloader;
}

class ECUDownloader : public QWidget
{
    Q_OBJECT

public:
    explicit ECUDownloader(QWidget *parent = nullptr);
    ~ECUDownloader();

private:
    Ui::ECUDownloader *ui;
};

#endif // ECUDOWNLOADER_H
