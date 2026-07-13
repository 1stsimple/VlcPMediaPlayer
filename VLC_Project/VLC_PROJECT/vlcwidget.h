#ifndef VLCWIDGET_H
#define VLCWIDGET_H

#include <QWidget>
#include <vlc/vlc.h>


QT_BEGIN_NAMESPACE
namespace Ui { class VLCWidget; }
QT_END_NAMESPACE

class VLCWidget : public QWidget
{
    Q_OBJECT

public:
    VLCWidget(QWidget *parent = nullptr);
    ~VLCWidget();

private slots:
    void on_btnOpen_clicked();

    void on_btnPlay_clicked();

    void on_btnPause_clicked();

    void on_btnStop_clicked();

private:
    Ui::VLCWidget *ui;

    //vlc实例，媒体对象，媒体播放器对象都要跨函数使用，设置为数据成员比较好
    libvlc_instance_t * _pInstance = nullptr;//类似于QApplicaton a
    libvlc_media_t * _pMedia = nullptr;
    libvlc_media_player_t * _pMediaPlayer = nullptr;
};
#endif // VLCWIDGET_H
