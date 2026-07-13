#include "vlcwidget.h"
#include "ui_vlcwidget.h"
#include <QFileDialog>
#include <QMessageBox>
#include <QDebug>


VLCWidget::VLCWidget(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::VLCWidget)
{
    ui->setupUi(this);
}

VLCWidget::~VLCWidget()
{
    delete ui;

    //还需要调用相关的函数来释放vlc使用过程中创建的资源
    libvlc_media_player_release(_pMediaPlayer);
    libvlc_media_release(_pMedia);
    libvlc_release(_pInstance);

}


void VLCWidget::on_btnOpen_clicked()
{
    QString Filename = QFileDialog::getOpenFileName(this,
                                                    "请选择一个视频文件",
                                                    "D:\\N卡录制\\视频和图片\\Desktop",
                                                    "视频文件(*mp4);;(*.avi)");
    //标准文件对话框返回的文件路径是以'/'为分隔符的
    //经过如下函数的转换，分隔符变成'\\'，才能被vlc接受
    Filename = QDir::toNativeSeparators(Filename);

    //创建vlc实例
    _pInstance = libvlc_new(0, nullptr);
    if(!_pInstance)
    {
        QMessageBox::information(this, "失败提示", "libvlc_new failed");
        return;
    }

    //根据选择的文件创建了媒体对象

    _pMedia = libvlc_media_new_path(_pInstance, Filename.toStdString().c_str());
    if(!_pMedia)
    {
        QMessageBox::information(this, "失败提示", "libvlc_media_new_path failed");
        return;
    }


    //由媒体对象创建媒体播放器对象
    _pMediaPlayer = libvlc_media_player_new_from_media(_pMedia);

    if(!_pMediaPlayer)
    {
        QMessageBox::information(this, "失败提示",
                                 "libvlc_media_player_new_from_media failed");
        return;
    }

    //设置窗口句柄，也就是设置视频播放的位置（窗口区域）
    //选择一个播放器对象，执行播放功能，视频的播放画面显示在参数2对应的窗口
    libvlc_media_player_set_hwnd(_pMediaPlayer,(void*)ui->videoWidget->winId());

    QMessageBox::information(this, "文件加载完毕", "请点击播放");
}

void VLCWidget::on_btnPlay_clicked()
{
    libvlc_state_t sta = libvlc_media_player_get_state(_pMediaPlayer);
    if(sta == libvlc_NothingSpecial ||
       sta == libvlc_Paused ||
       sta == libvlc_Stopped)
    {
        libvlc_media_player_play(_pMediaPlayer);
    }
}

void VLCWidget::on_btnPause_clicked()
{
    libvlc_state_t sta = libvlc_media_player_get_state(_pMediaPlayer);
    if(sta == libvlc_Playing)
    {
        libvlc_media_player_pause(_pMediaPlayer);
    }
}

void VLCWidget::on_btnStop_clicked()
{
    libvlc_state_t sta = libvlc_media_player_get_state(_pMediaPlayer);
    if(sta == libvlc_Playing || sta == libvlc_Paused)
    {
        libvlc_media_player_stop(_pMediaPlayer);
    }
}
