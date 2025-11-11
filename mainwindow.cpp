#include "mainwindow.h"
#include "ui_mainwindow.h"
#include <QTimer>
#include <QKeyEvent>
#include <QDir>
#include <QFile>
#include <QFileDialog>
#include <QtMath>
#include <QTextStream>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    ui->yaml_widget->hide();
}

MainWindow::~MainWindow()
{
    ros::shutdown();
    delete ui;
}

void MainWindow::resizeEvent(QResizeEvent*)
{
    ui->widget_w->resize(frameGeometry().size());
    ui->widget_render->resize(frameGeometry().size());
}

void MainWindow::init()
{
    if(isMaximized())
    {
        showNormal();
    }

    ui->label_name_camera->setText("cam_0");
    ui->label_name_lidar->setText("front");
    qRule->current_camera_width = qRule->rect_camera[0].width();
    qRule->current_camera_height = qRule->rect_camera[0].height();
    resize(qRule->current_camera_width, qRule->current_camera_height);

    qrosthread.subscribe("camera_encoded_0", "lidar_side_front");

    connect(&qrosthread, &QRosThread::decodedCamera, this, &MainWindow::sendCameraImage);
    connect(&qrosthread, &QRosThread::decodedLidar, this, &MainWindow::sendLidarImage);
    qrosthread.start();

    QTimer *fps_timer = new QTimer;
    fps_timer->start(1000);
    connect(fps_timer, &QTimer::timeout, [=]() {
        ui->label_fps_camera->setText(QString::number(fps_camera));
        ui->label_fps_lidar->setText(QString::number(fps_lidar));
        fps_camera = 0;
        fps_lidar = 0;
    });
}

void MainWindow::sendCameraImage(QImage image, qlonglong t)
{
    ui->label_stamp_camera->setText(QString::number(t));
    fps_camera++;
    if(image.isNull())
    {
        return;
    }
    ui->widget_render->setOrigenImage(image);
}

void MainWindow::sendLidarImage(QImage image, qlonglong t)
{
    ui->label_stamp_lidar->setText(QString::number(t));
    fps_lidar++;
    if(image.isNull())
    {
        return;
    }
    ui->widget_render->setImage(image);
}

void MainWindow::ModifyTf()
{
    if(ui->comboBox->currentIndex() == 0)
    {
        qRule->velodyne16_front_yaw = ui->lineEdit_yaw->text().toDouble();
        qRule->velodyne16_front_pitch = ui->lineEdit_pitch->text().toDouble();
        qRule->velodyne16_front_roll = ui->lineEdit_roll->text().toDouble();
        qRule->velodyne16_front_x = ui->lineEdit_x->text().toDouble();
        qRule->velodyne16_front_y = ui->lineEdit_y->text().toDouble();
        qRule->velodyne16_front_z = ui->lineEdit_z->text().toDouble();
        qRule->setFrontRT();
    }
    else if(ui->comboBox->currentIndex() == 1)
    {
        qRule->velodyne16_left_yaw = ui->lineEdit_yaw->text().toDouble();
        qRule->velodyne16_left_pitch = ui->lineEdit_pitch->text().toDouble();
        qRule->velodyne16_left_roll = ui->lineEdit_roll->text().toDouble();
        qRule->velodyne16_left_x = ui->lineEdit_x->text().toDouble();
        qRule->velodyne16_left_y = ui->lineEdit_y->text().toDouble();
        qRule->velodyne16_left_z = ui->lineEdit_z->text().toDouble();
        qRule->setLeftRT();
    }
    else if(ui->comboBox->currentIndex() == 2)
    {
        qRule->velodyne16_rear_yaw = ui->lineEdit_yaw->text().toDouble();
        qRule->velodyne16_rear_pitch = ui->lineEdit_pitch->text().toDouble();
        qRule->velodyne16_rear_roll = ui->lineEdit_roll->text().toDouble();
        qRule->velodyne16_rear_x = ui->lineEdit_x->text().toDouble();
        qRule->velodyne16_rear_y = ui->lineEdit_y->text().toDouble();
        qRule->velodyne16_rear_z = ui->lineEdit_z->text().toDouble();
        qRule->setRearRT();
    }
    else if(ui->comboBox->currentIndex() == 3)
    {
        qRule->velodyne16_right_yaw = ui->lineEdit_yaw->text().toDouble();
        qRule->velodyne16_right_pitch = ui->lineEdit_pitch->text().toDouble();
        qRule->velodyne16_right_roll = ui->lineEdit_roll->text().toDouble();
        qRule->velodyne16_right_x = ui->lineEdit_x->text().toDouble();
        qRule->velodyne16_right_y = ui->lineEdit_y->text().toDouble();
        qRule->velodyne16_right_z = ui->lineEdit_z->text().toDouble();
        qRule->setRightRT();
    }
}

void MainWindow::on_save_button_clicked()
{
    QDir d(QDir::currentPath() + "/config/new");
    if(!d.exists())
    {
        d.mkdir(QDir::currentPath() + "/config/new");
    }

    if(ui->comboBox->currentIndex() == 0)
    {
        //front
        if(QDir(qRule->myDir + "/lidar/velodyne_lidar/velodyne16_front.yaml").isReadable())
        {
            QString new_name(QDir::currentPath() + "/config/new/velodyne16_front.yaml");
            if(QDir(new_name).exists())
            {
                QFile::remove(new_name);
            }

            qRule->writeYaml(0);
        }
    }
    else if(ui->comboBox->currentIndex() == 1)
    {
        //left
        if(QDir(qRule->myDir + "/lidar/velodyne_lidar/velodyne16_left.yaml").isReadable())
        {
            QString new_name(QDir::currentPath() + "/config/new/velodyne16_left.yaml");
            if(QDir(new_name).exists())
            {
                QFile::remove(new_name);
            }

            qRule->writeYaml(1);
        }
    }
    else if(ui->comboBox->currentIndex() == 2)
    {
        //rear
        if(QDir(qRule->myDir + "/lidar/velodyne_lidar/velodyne16_rear.yaml").isReadable())
        {
            QString new_name(QDir::currentPath() + "/config/new/velodyne16_rear.yaml");
            if(QDir(new_name).exists())
            {
                QFile::remove(new_name);
            }

            qRule->writeYaml(2);
        }
    }
    else if(ui->comboBox->currentIndex() == 3)
    {
        //right
        if(QDir(qRule->myDir + "/lidar/velodyne_lidar/velodyne16_right.yaml").isReadable())
        {
            QString new_name(QDir::currentPath() + "/config/new/velodyne16_right.yaml");
            if(QDir(new_name).exists())
            {
                QFile::remove(new_name);
            }
            qRule->writeYaml(3);
        }
    }
}

void MainWindow::on_comboBox_currentIndexChanged(int index)
{
    if(index == 0)
    {
        ui->lineEdit_x->setText(QString::number(qRule->velodyne16_front_x));
        ui->lineEdit_y->setText(QString::number(qRule->velodyne16_front_y));
        ui->lineEdit_z->setText(QString::number(qRule->velodyne16_front_z));
        ui->lineEdit_yaw->setText(QString::number(qRule->velodyne16_front_yaw));
        ui->lineEdit_pitch->setText(QString::number(qRule->velodyne16_front_pitch));
        ui->lineEdit_roll->setText(QString::number(qRule->velodyne16_front_roll));
    }
    else if(index == 1)
    {
        ui->lineEdit_x->setText(QString::number(qRule->velodyne16_left_x));
        ui->lineEdit_y->setText(QString::number(qRule->velodyne16_left_y));
        ui->lineEdit_z->setText(QString::number(qRule->velodyne16_left_z));
        ui->lineEdit_yaw->setText(QString::number(qRule->velodyne16_left_yaw));
        ui->lineEdit_pitch->setText(QString::number(qRule->velodyne16_left_pitch));
        ui->lineEdit_roll->setText(QString::number(qRule->velodyne16_left_roll));
    }
    else if(index == 2)
    {
        ui->lineEdit_x->setText(QString::number(qRule->velodyne16_rear_x));
        ui->lineEdit_y->setText(QString::number(qRule->velodyne16_rear_y));
        ui->lineEdit_z->setText(QString::number(qRule->velodyne16_rear_z));
        ui->lineEdit_yaw->setText(QString::number(qRule->velodyne16_rear_yaw));
        ui->lineEdit_pitch->setText(QString::number(qRule->velodyne16_rear_pitch));
        ui->lineEdit_roll->setText(QString::number(qRule->velodyne16_rear_roll));
    }
    else if(index == 3)
    {
        ui->lineEdit_x->setText(QString::number(qRule->velodyne16_right_x));
        ui->lineEdit_y->setText(QString::number(qRule->velodyne16_right_y));
        ui->lineEdit_z->setText(QString::number(qRule->velodyne16_right_z));
        ui->lineEdit_yaw->setText(QString::number(qRule->velodyne16_right_yaw));
        ui->lineEdit_pitch->setText(QString::number(qRule->velodyne16_right_pitch));
        ui->lineEdit_roll->setText(QString::number(qRule->velodyne16_right_roll));
    }
}

void MainWindow::on_reset_Button_clicked()
{
    if(ui->comboBox->currentIndex() == 0)
    {
        qRule->initFrontLidar();
        ui->lineEdit_x->setText(QString::number(qRule->velodyne16_front_x));
        ui->lineEdit_y->setText(QString::number(qRule->velodyne16_front_y));
        ui->lineEdit_z->setText(QString::number(qRule->velodyne16_front_z));
        ui->lineEdit_yaw->setText(QString::number(qRule->velodyne16_front_yaw));
        ui->lineEdit_pitch->setText(QString::number(qRule->velodyne16_front_pitch));
        ui->lineEdit_roll->setText(QString::number(qRule->velodyne16_front_roll));
    }
    else if(ui->comboBox->currentIndex() == 1)
    {
        qRule->initLeftLidar();
        ui->lineEdit_x->setText(QString::number(qRule->velodyne16_left_x));
        ui->lineEdit_y->setText(QString::number(qRule->velodyne16_left_y));
        ui->lineEdit_z->setText(QString::number(qRule->velodyne16_left_z));
        ui->lineEdit_yaw->setText(QString::number(qRule->velodyne16_left_yaw));
        ui->lineEdit_pitch->setText(QString::number(qRule->velodyne16_left_pitch));
        ui->lineEdit_roll->setText(QString::number(qRule->velodyne16_left_roll));
    }
    else if(ui->comboBox->currentIndex() == 2)
    {
        qRule->initRearLidar();
        ui->lineEdit_x->setText(QString::number(qRule->velodyne16_rear_x));
        ui->lineEdit_y->setText(QString::number(qRule->velodyne16_rear_y));
        ui->lineEdit_z->setText(QString::number(qRule->velodyne16_rear_z));
        ui->lineEdit_yaw->setText(QString::number(qRule->velodyne16_rear_yaw));
        ui->lineEdit_pitch->setText(QString::number(qRule->velodyne16_rear_pitch));
        ui->lineEdit_roll->setText(QString::number(qRule->velodyne16_rear_roll));
    }
    else if(ui->comboBox->currentIndex() == 3)
    {
        qRule->initRightLidar();
        ui->lineEdit_x->setText(QString::number(qRule->velodyne16_right_x));
        ui->lineEdit_y->setText(QString::number(qRule->velodyne16_right_y));
        ui->lineEdit_z->setText(QString::number(qRule->velodyne16_right_z));
        ui->lineEdit_yaw->setText(QString::number(qRule->velodyne16_right_yaw));
        ui->lineEdit_pitch->setText(QString::number(qRule->velodyne16_right_pitch));
        ui->lineEdit_roll->setText(QString::number(qRule->velodyne16_right_roll));
    }
}

void MainWindow::on_step_edit_editingFinished()
{
    if(ui->step_edit->text().isEmpty())
    {
        step = 0.1;
    }
    else
    {
        step = ui->step_edit->text().toDouble();
    }
}

void MainWindow::on_lineEdit_x_editingFinished()
{
    ModifyTf();
}

void MainWindow::on_lineEdit_y_editingFinished()
{
    ModifyTf();
}

void MainWindow::on_lineEdit_z_editingFinished()
{
    ModifyTf();
}

void MainWindow::on_lineEdit_yaw_editingFinished()
{
    ModifyTf();
}

void MainWindow::on_lineEdit_pitch_editingFinished()
{
    ModifyTf();
}

void MainWindow::on_lineEdit_roll_editingFinished()
{
    ModifyTf();
}

void MainWindow::on_x_minus_clicked()
{
    ui->lineEdit_x->setText(QString::number(ui->lineEdit_x->text().toDouble()-step));

    ModifyTf();
}

void MainWindow::on_x_add_clicked()
{
    ui->lineEdit_x->setText(QString::number(ui->lineEdit_x->text().toDouble()+step));

    ModifyTf();
}

void MainWindow::on_y_minus_clicked()
{
    ui->lineEdit_y->setText(QString::number(ui->lineEdit_y->text().toDouble()-step));

    ModifyTf();
}

void MainWindow::on_y_add_clicked()
{
    ui->lineEdit_y->setText(QString::number(ui->lineEdit_y->text().toDouble()+step));

    ModifyTf();
}

void MainWindow::on_z_minus_clicked()
{
    ui->lineEdit_z->setText(QString::number(ui->lineEdit_z->text().toDouble()-step));

    ModifyTf();
}

void MainWindow::on_z_add_clicked()
{
    ui->lineEdit_z->setText(QString::number(ui->lineEdit_z->text().toDouble()+step));

    ModifyTf();
}

void MainWindow::on_yaw_minus_clicked()
{
    ui->lineEdit_yaw->setText(QString::number(ui->lineEdit_yaw->text().toDouble()-step));

    ModifyTf();
}

void MainWindow::on_yaw_add_clicked()
{
    ui->lineEdit_yaw->setText(QString::number(ui->lineEdit_yaw->text().toDouble()+step));

    ModifyTf();
}

void MainWindow::on_pitch_minus_clicked()
{
    ui->lineEdit_pitch->setText(QString::number(ui->lineEdit_pitch->text().toDouble()-step));

    ModifyTf();
}

void MainWindow::on_pitch_add_clicked()
{
    ui->lineEdit_pitch->setText(QString::number(ui->lineEdit_pitch->text().toDouble()+step));

    ModifyTf();
}

void MainWindow::on_roll_minus_clicked()
{
    ui->lineEdit_roll->setText(QString::number(ui->lineEdit_roll->text().toDouble()-step));

    ModifyTf();
}

void MainWindow::on_roll_add_clicked()
{
    ui->lineEdit_roll->setText(QString::number(ui->lineEdit_roll->text().toDouble()+step));

    ModifyTf();
}

void MainWindow::on_actionshow_triggered()
{
    ui->yaml_widget->show();
}

void MainWindow::on_actionhide_triggered()
{
    ui->yaml_widget->hide();
}

void MainWindow::on_actionstart_triggered()
{
    connect(&qrosthread, &QRosThread::decodedCamera, this, &MainWindow::sendCameraImage);
    connect(&qrosthread, &QRosThread::decodedLidar, this, &MainWindow::sendLidarImage);
    qrosthread.start();
}

void MainWindow::on_actionstop_triggered()
{
    disconnect(&qrosthread, &QRosThread::decodedCamera, this, &MainWindow::sendCameraImage);
    disconnect(&qrosthread, &QRosThread::decodedLidar, this, &MainWindow::sendLidarImage);
    qrosthread.terminate();
}

void MainWindow::on_actioncam_0_triggered()
{
    on_actionstop_triggered();

    ui->label_name_camera->setText("cam_0");
    ui->comboBox_cam->setCurrentIndex(0);

    if(isMaximized())
    {
        showNormal();
    }

    qRule->current_camera_width = qRule->rect_camera[0].width();
    qRule->current_camera_height = qRule->rect_camera[0].height();
    resize(qRule->current_camera_width, qRule->current_camera_height);

    qrosthread.subscribe("camera_encoded_0","");

    QTimer::singleShot(150, [=](){
        on_actionstart_triggered();
    });
}

void MainWindow::on_actioncam_1_triggered()
{
    on_actionstop_triggered();

    ui->label_name_camera->setText("cam_1");
    ui->comboBox_cam->setCurrentIndex(1);

    if(isMaximized())
    {
        showNormal();
    }

    qRule->current_camera_width = qRule->rect_camera[1].width();
    qRule->current_camera_height = qRule->rect_camera[1].height();
    resize(qRule->current_camera_width, qRule->current_camera_height);

    qrosthread.subscribe("camera_encoded_1","");

    QTimer::singleShot(150, [=](){
        on_actionstart_triggered();
    });
}

void MainWindow::on_actioncam_2_triggered()
{
    on_actionstop_triggered();

    ui->label_name_camera->setText("cam_2");
    ui->comboBox_cam->setCurrentIndex(2);

    if(isMaximized())
    {
        showNormal();
    }

    qRule->current_camera_width = qRule->rect_camera[2].width();
    qRule->current_camera_height = qRule->rect_camera[2].height();
    resize(qRule->current_camera_width, qRule->current_camera_height);

    qrosthread.subscribe("camera_encoded_2","");

    QTimer::singleShot(150, [=](){
        on_actionstart_triggered();
    });
}

void MainWindow::on_actioncam_3_triggered()
{
    on_actionstop_triggered();

    ui->label_name_camera->setText("cam_3");
    ui->comboBox_cam->setCurrentIndex(3);

    if(isMaximized())
    {
        showNormal();
    }

    qRule->current_camera_width = qRule->rect_camera[3].width();
    qRule->current_camera_height = qRule->rect_camera[3].height();
    resize(qRule->current_camera_width, qRule->current_camera_height);

    qrosthread.subscribe("camera_encoded_3","");

    QTimer::singleShot(150, [=](){
        on_actionstart_triggered();
    });
}

void MainWindow::on_actioncam_4_triggered()
{
    on_actionstop_triggered();

    ui->label_name_camera->setText("cam_4");
    ui->comboBox_cam->setCurrentIndex(4);

    if(isMaximized())
    {
        showNormal();
    }

    qRule->current_camera_width = qRule->rect_camera[4].width();
    qRule->current_camera_height = qRule->rect_camera[4].height();
    resize(qRule->current_camera_width, qRule->current_camera_height);

    qrosthread.subscribe("camera_encoded_4","");

    QTimer::singleShot(150, [=](){
        on_actionstart_triggered();
    });
}

void MainWindow::on_actioncam_5_triggered()
{
    on_actionstop_triggered();

    ui->label_name_camera->setText("cam_5");
    ui->comboBox_cam->setCurrentIndex(5);

    if(isMaximized())
    {
        showNormal();
    }

    qRule->current_camera_width = qRule->rect_camera[5].width();
    qRule->current_camera_height = qRule->rect_camera[5].height();
    resize(qRule->current_camera_width, qRule->current_camera_height);

    qrosthread.subscribe("camera_encoded_5","");

    QTimer::singleShot(150, [=](){
        on_actionstart_triggered();
    });
}

void MainWindow::on_actioncam_6_triggered()
{
    on_actionstop_triggered();

    ui->label_name_camera->setText("cam_6");
    ui->comboBox_cam->setCurrentIndex(6);

    if(isMaximized())
    {
        showNormal();
    }

    qRule->current_camera_width = qRule->rect_camera[6].width();
    qRule->current_camera_height = qRule->rect_camera[6].height();
    resize(qRule->current_camera_width, qRule->current_camera_height);

    QTimer::singleShot(150, [=](){
        qrosthread.subscribe("camera_encoded_6","");
    });

    QTimer::singleShot(150, [=](){
        on_actionstart_triggered();
    });
}

void MainWindow::on_actioncam_7_triggered()
{
    on_actionstop_triggered();

    ui->label_name_camera->setText("cam_7");
    ui->comboBox_cam->setCurrentIndex(7);

    if(isMaximized())
    {
        showNormal();
    }

    qRule->current_camera_width = qRule->rect_camera[7].width();
    qRule->current_camera_height = qRule->rect_camera[7].height();
    resize(qRule->current_camera_width, qRule->current_camera_height);

    qrosthread.subscribe("camera_encoded_7","");

    QTimer::singleShot(150, [=](){
        on_actionstart_triggered();
    });
}

void MainWindow::on_actioncam_8_triggered()
{
    on_actionstop_triggered();

    ui->label_name_camera->setText("cam_8");
    ui->comboBox_cam->setCurrentIndex(8);

    if(isMaximized())
    {
        showNormal();
    }

    qRule->current_camera_width = qRule->rect_camera[8].width();
    qRule->current_camera_height = qRule->rect_camera[8].height();
    resize(qRule->current_camera_width, qRule->current_camera_height);

    qrosthread.subscribe("camera_encoded_8","");

    QTimer::singleShot(150, [=](){
        on_actionstart_triggered();
    });
}

void MainWindow::on_actionfront_triggered()
{
    on_actionstop_triggered();
    qrosthread.subscribe("","lidar_side_front");
    ui->label_name_lidar->setText("front");
    ui->comboBox->setCurrentIndex(0);

    QTimer::singleShot(150, [=](){
        on_actionstart_triggered();
    });
}

void MainWindow::on_actionleft_triggered()
{
    on_actionstop_triggered();
    qrosthread.subscribe("","lidar_side_left");
    ui->label_name_lidar->setText("left");
    ui->comboBox->setCurrentIndex(1);

    QTimer::singleShot(150, [=](){
        on_actionstart_triggered();
    });
}

void MainWindow::on_actionrear_triggered()
{
    on_actionstop_triggered();
    qrosthread.subscribe("","lidar_side_rear");
    ui->label_name_lidar->setText("rear");
    ui->comboBox->setCurrentIndex(2);

    QTimer::singleShot(150, [=](){
        on_actionstart_triggered();
    });
}

void MainWindow::on_actionright_triggered()
{
    on_actionstop_triggered();
    qrosthread.subscribe("","lidar_side_right");
    ui->label_name_lidar->setText("right");
    ui->comboBox->setCurrentIndex(3);

    QTimer::singleShot(150, [=](){
        on_actionstart_triggered();
    });
}

void MainWindow::on_actionsetYaml_triggered()
{
    qRule->myDir = QFileDialog::getExistingDirectory(this, tr("Open [sensor] Folder"), "./",
                                                    QFileDialog::ShowDirsOnly|QFileDialog::DontResolveSymlinks);

    qRule->initFrontLidar();
    qRule->initLeftLidar();
    qRule->initRearLidar();
    qRule->initRightLidar();
    ui->lineEdit_x->setText(QString::number(qRule->velodyne16_front_x));
    ui->lineEdit_y->setText(QString::number(qRule->velodyne16_front_y));
    ui->lineEdit_z->setText(QString::number(qRule->velodyne16_front_z));
    ui->lineEdit_yaw->setText(QString::number(qRule->velodyne16_front_yaw));
    ui->lineEdit_pitch->setText(QString::number(qRule->velodyne16_front_pitch));
    ui->lineEdit_roll->setText(QString::number(qRule->velodyne16_front_roll));
    qRule->initCameraParam();

    init();
}
