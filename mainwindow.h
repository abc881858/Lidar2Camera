#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include "rule.h"
#include <QPixmap>
#include <QPainter>
#include "qrosthread.h"

QT_BEGIN_NAMESPACE
namespace Ui { class MainWindow; }
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();
    void init();
    QRosThread qrosthread;
    void ModifyTf();

private:
    Ui::MainWindow *ui;

    int fps_camera{0};
    int fps_lidar{0};
    bool stop{false};

    double step{0.1};

public slots:
    void sendLidarImage(QImage image, qlonglong t);
    void sendCameraImage(QImage image, qlonglong t);

protected:
    void resizeEvent(QResizeEvent *);

private slots:
    void on_save_button_clicked();
    void on_comboBox_currentIndexChanged(int index);
    void on_reset_Button_clicked();
    void on_step_edit_editingFinished();
    void on_lineEdit_x_editingFinished();
    void on_lineEdit_y_editingFinished();
    void on_lineEdit_z_editingFinished();
    void on_lineEdit_yaw_editingFinished();
    void on_lineEdit_pitch_editingFinished();
    void on_lineEdit_roll_editingFinished();
    void on_x_minus_clicked();
    void on_x_add_clicked();
    void on_y_minus_clicked();
    void on_y_add_clicked();
    void on_z_minus_clicked();
    void on_z_add_clicked();
    void on_yaw_minus_clicked();
    void on_yaw_add_clicked();
    void on_pitch_minus_clicked();
    void on_pitch_add_clicked();
    void on_roll_minus_clicked();
    void on_roll_add_clicked();
    void on_actionshow_triggered();
    void on_actionhide_triggered();
    void on_actionstart_triggered();
    void on_actionstop_triggered();
    void on_actioncam_0_triggered();
    void on_actioncam_2_triggered();
    void on_actionfront_triggered();
    void on_actioncam_1_triggered();
    void on_actioncam_3_triggered();
    void on_actioncam_4_triggered();
    void on_actioncam_5_triggered();
    void on_actioncam_6_triggered();
    void on_actioncam_7_triggered();
    void on_actioncam_8_triggered();
    void on_actionleft_triggered();
    void on_actionrear_triggered();
    void on_actionright_triggered();
    void on_actionsetYaml_triggered();
};

#endif // MAINWINDOW_H
