#include "rule.h"
#include <yaml-cpp/yaml.h>
#include <iostream>
#include <vector>
#include <stdio.h>

#include <cuda.h>
#include <cuda_runtime.h>
#include <device_launch_parameters.h>

#include <time.h>
#include <stdlib.h>
#include "cublas_v2.h"
#include <QDir>
#include <QtMath>

Q_GLOBAL_STATIC(Rule, rule)

Rule* Rule::instance()
{
    return rule();
}

void Rule::setFrontRT()
{
    double roll = velodyne16_front_roll*3.1415926/180;
    double pitch = velodyne16_front_pitch*3.1415926/180;
    double yaw = velodyne16_front_yaw*3.1415926/180;
    rotation_front[0] = qCos(pitch)*qCos(yaw);
    rotation_front[1] = -qCos(roll)*qSin(yaw)+qSin(roll)*qSin(pitch)*qCos(yaw);
    rotation_front[2] = qSin(roll)*qSin(yaw)+qCos(roll)*qSin(pitch)*qCos(yaw);
    rotation_front[3] = qCos(pitch)*qSin(yaw);
    rotation_front[4] = qCos(roll)*qCos(yaw)+qSin(roll)*qSin(pitch)*qSin(yaw);
    rotation_front[5] = -qSin(roll)*qCos(yaw)+qCos(roll)*qSin(pitch)*qSin(yaw);
    rotation_front[6] = -qSin(pitch);
    rotation_front[7] = qSin(roll)*qCos(pitch);
    rotation_front[8] = qCos(roll)*qCos(pitch);
    tanslation_front[0] = velodyne16_front_x;
    tanslation_front[1] = velodyne16_front_y;
    tanslation_front[2] = velodyne16_front_z;
}

void Rule::setLeftRT()
{
    double roll = velodyne16_left_roll*3.1415926/180;
    double pitch = velodyne16_left_pitch*3.1415926/180;
    double yaw = velodyne16_left_yaw*3.1415926/180;
    rotation_left[0] = qCos(pitch)*qCos(yaw);
    rotation_left[1] = -qCos(roll)*qSin(yaw)+qSin(roll)*qSin(pitch)*qCos(yaw);
    rotation_left[2] = qSin(roll)*qSin(yaw)+qCos(roll)*qSin(pitch)*qCos(yaw);
    rotation_left[3] = qCos(pitch)*qSin(yaw);
    rotation_left[4] = qCos(roll)*qCos(yaw)+qSin(roll)*qSin(pitch)*qSin(yaw);
    rotation_left[5] = -qSin(roll)*qCos(yaw)+qCos(roll)*qSin(pitch)*qSin(yaw);
    rotation_left[6] = -qSin(pitch);
    rotation_left[7] = qSin(roll)*qCos(pitch);
    rotation_left[8] = qCos(roll)*qCos(pitch);
    tanslation_left[0] = velodyne16_left_x;
    tanslation_left[1] = velodyne16_left_y;
    tanslation_left[2] = velodyne16_left_z;
}

void Rule::setRearRT()
{
    double roll = velodyne16_rear_roll*3.1415926/180;
    double pitch = velodyne16_rear_pitch*3.1415926/180;
    double yaw = velodyne16_rear_yaw*3.1415926/180;
    rotation_rear[0] = qCos(pitch)*qCos(yaw);
    rotation_rear[1] = -qCos(roll)*qSin(yaw)+qSin(roll)*qSin(pitch)*qCos(yaw);
    rotation_rear[2] = qSin(roll)*qSin(yaw)+qCos(roll)*qSin(pitch)*qCos(yaw);
    rotation_rear[3] = qCos(pitch)*qSin(yaw);
    rotation_rear[4] = qCos(roll)*qCos(yaw)+qSin(roll)*qSin(pitch)*qSin(yaw);
    rotation_rear[5] = -qSin(roll)*qCos(yaw)+qCos(roll)*qSin(pitch)*qSin(yaw);
    rotation_rear[6] = -qSin(pitch);
    rotation_rear[7] = qSin(roll)*qCos(pitch);
    rotation_rear[8] = qCos(roll)*qCos(pitch);
    tanslation_rear[0] = velodyne16_rear_x;
    tanslation_rear[1] = velodyne16_rear_y;
    tanslation_rear[2] = velodyne16_rear_z;
}

void Rule::setRightRT()
{
    double roll = velodyne16_right_roll*3.1415926/180;
    double pitch = velodyne16_right_pitch*3.1415926/180;
    double yaw = velodyne16_right_yaw*3.1415926/180;
    rotation_right[0] = qCos(pitch)*qCos(yaw);
    rotation_right[1] = -qCos(roll)*qSin(yaw)+qSin(roll)*qSin(pitch)*qCos(yaw);
    rotation_right[2] = qSin(roll)*qSin(yaw)+qCos(roll)*qSin(pitch)*qCos(yaw);
    rotation_right[3] = qCos(pitch)*qSin(yaw);
    rotation_right[4] = qCos(roll)*qCos(yaw)+qSin(roll)*qSin(pitch)*qSin(yaw);
    rotation_right[5] = -qSin(roll)*qCos(yaw)+qCos(roll)*qSin(pitch)*qSin(yaw);
    rotation_right[6] = -qSin(pitch);
    rotation_right[7] = qSin(roll)*qCos(pitch);
    rotation_right[8] = qCos(roll)*qCos(pitch);
    tanslation_right[0] = velodyne16_right_x;
    tanslation_right[1] = velodyne16_right_y;
    tanslation_right[2] = velodyne16_right_z;
}

QImage Rule::decode(const QList<QVector3D> &list, const QList<QVector3D> &list2, QString lidar_yaml, QString camera_yaml)
{
    if(lidar_yaml == "lidar_side_front")
    {
        rotation = rotation_front;
        tanslation = tanslation_front;
    }
    else if(lidar_yaml == "lidar_side_left")
    {
        rotation = rotation_left;
        tanslation = tanslation_left;
    }
    else if(lidar_yaml == "lidar_side_rear")
    {
        rotation = rotation_rear;
        tanslation = tanslation_rear;
    }
    else if(lidar_yaml == "lidar_side_right")
    {
        rotation = rotation_right;
        tanslation = tanslation_right;
    }

    if(camera_yaml == "camera_encoded_0")
    {
        transform = transform_camera[0];
    }
    else if(camera_yaml == "camera_encoded_1")
    {
        transform = transform_camera[1];
    }
    else if(camera_yaml == "camera_encoded_2")
    {
        transform = transform_camera[2];
    }
    else if(camera_yaml == "camera_encoded_3")
    {
        transform = transform_camera[3];
    }
    else if(camera_yaml == "camera_encoded_4")
    {
        transform = transform_camera[4];
    }
    else if(camera_yaml == "camera_encoded_5")
    {
        transform = transform_camera[5];
    }
    else if(camera_yaml == "camera_encoded_6")
    {
        transform = transform_camera[6];
    }
    else if(camera_yaml == "camera_encoded_7")
    {
        transform = transform_camera[7];
    }
    else if(camera_yaml == "camera_encoded_8")
    {
        transform = transform_camera[8];
    }

    int n = list.size();

    float *h_B = (float*)malloc(3*n*sizeof(float));
    float *h_C = (float*)malloc(3*n*sizeof(float));
    float *h_D = (float*)malloc(4*n*sizeof(float));

    for(int i=0;i<n;i++)
    {
        h_B[3*i] = list.at(i).x();
        h_B[3*i+1] = list.at(i).y();
        h_B[3*i+2] = list.at(i).z();
    }

    //GPU 计算矩阵相乘
    cublasHandle_t handle;
    cublasCreate(&handle);

    float *d_A, *d_B, *d_C;
    cudaMalloc ( (void**)&d_A, 9 * sizeof(float) );
    cudaMalloc ( (void**)&d_B, 3*n * sizeof(float) );
    cudaMalloc ( (void**)&d_C, 3*n * sizeof(float) );

    cudaMemcpy(d_A, rotation, 9*sizeof(float), cudaMemcpyHostToDevice);
    cudaMemcpy(d_B, h_B, 3*n*sizeof(float), cudaMemcpyHostToDevice);

    float a = 1.0f;
    float b = 0.0f;

    cublasSgemm ( handle, CUBLAS_OP_T, CUBLAS_OP_N, 3, n, 3, &a, d_A, 3, d_B, 3, &b, d_C, 3);

    cudaMemcpy(h_C, d_C, 3*n*sizeof(float), cudaMemcpyDeviceToHost);

    for(int i=0;i<n;i++)
    {
        int k1 = 4*i;
        int k2 = 3*i;
        h_D[k1] = h_C[k2] + tanslation[0];
        h_D[k1+1] = h_C[k2+1] + tanslation[1];
        h_D[k1+2] = h_C[k2+2] + tanslation[2];
        h_D[k1+3] = 1.0f;
    }

    float *h_F = (float*)malloc(3*n*sizeof(float));

    float *d_D, *d_E, *d_F;
    cudaMalloc ( (void**)&d_D, 4*n * sizeof(float) );
    cudaMalloc ( (void**)&d_E, 12 * sizeof(float) );
    cudaMalloc ( (void**)&d_F, 3*n * sizeof(float) );

    cudaMemcpy(d_E, transform, 12*sizeof(float), cudaMemcpyHostToDevice);
    cudaMemcpy(d_D, h_D, 4*n*sizeof(float), cudaMemcpyHostToDevice);

    cublasSgemm ( handle, CUBLAS_OP_T, CUBLAS_OP_N, 3, n, 4, &a, d_E, 4, d_D, 4, &b, d_F, 3);

    cudaMemcpy(h_F, d_F, 3*n*sizeof(float), cudaMemcpyDeviceToHost);

    QImage maskImage = QImage(current_camera_width,current_camera_height,QImage::Format_RGBA8888);
    maskImage.fill(Qt::transparent);

    for(int i=0; i<n; i++)
    {
        QVector3D colorValue = list2.at(i);
        int k = 3*i;
        int u = int(h_F[k]/h_F[k+2]);
        int v = int(h_F[k+1]/h_F[k+2]);

        if(u-1>0 && u<current_camera_width-1 && v-1>0 && v<current_camera_height-1)
        {
            QRgb *line = (QRgb *)maskImage.scanLine(v-1);
            line += (u-1);
            *line = qRgb(colorValue.z(), colorValue.y(), colorValue.x());
            line ++;
            *line = qRgb(colorValue.z(), colorValue.y(), colorValue.x());
            line ++;
            *line = qRgb(colorValue.z(), colorValue.y(), colorValue.x());
            QRgb *line2 = (QRgb *)maskImage.scanLine(v);
            line2 += (u-1);
            *line2 = qRgb(colorValue.z(), colorValue.y(), colorValue.x());
            line2 ++;
            *line2 = qRgb(colorValue.z(), colorValue.y(), colorValue.x());
            line2 ++;
            *line2 = qRgb(colorValue.z(), colorValue.y(), colorValue.x());
        }
    }

    cudaFree (d_A);
    cudaFree (d_B);
    cudaFree (d_C);
    free (h_B);
    free (h_C);
    cudaFree (d_D);
    cudaFree (d_E);
    cudaFree (d_F);
    free (h_D);
    free (h_F);

    cublasDestroy (handle);

    return maskImage;
}

void Rule::initFrontLidar()
{
    QString str = qRule->myDir + "/lidar/lidar_1.yaml";
    if(QDir(str).isReadable())
    {
        YAML::Node velodyne16_front = YAML::LoadFile(str.toStdString());
        velodyne16_front_yaw = velodyne16_front["lidar_1"]["rotation_veh_lidar_euler"]["yaw"].as<double>();
        velodyne16_front_pitch = velodyne16_front["lidar_1"]["rotation_veh_lidar_euler"]["pitch"].as<double>();
        velodyne16_front_roll = velodyne16_front["lidar_1"]["rotation_veh_lidar_euler"]["roll"].as<double>();
        velodyne16_front_x = velodyne16_front["lidar_1"]["translation_veh_lidar"]["x"].as<double>();
        velodyne16_front_y = velodyne16_front["lidar_1"]["translation_veh_lidar"]["y"].as<double>();
        velodyne16_front_z = velodyne16_front["lidar_1"]["translation_veh_lidar"]["z"].as<double>();

        std::vector<float> rotation_vel2veh_matrix_data = velodyne16_front["lidar_1"]["rotation_lidar2veh_matrix"]["data"].as< std::vector<float> >();
        std::vector<float> tanslation_vel2veh_vector_data = velodyne16_front["lidar_1"]["tanslation_lidar2veh_vector"]["data"].as< std::vector<float> >();

        rotation_front = (float*)malloc(3*3*sizeof(float));
        tanslation_front = (float*)malloc(3*1*sizeof(float));

        rotation_front[0] = rotation_vel2veh_matrix_data.at(0);
        rotation_front[1] = rotation_vel2veh_matrix_data.at(1);
        rotation_front[2] = rotation_vel2veh_matrix_data.at(2);
        rotation_front[3] = rotation_vel2veh_matrix_data.at(3);
        rotation_front[4] = rotation_vel2veh_matrix_data.at(4);
        rotation_front[5] = rotation_vel2veh_matrix_data.at(5);
        rotation_front[6] = rotation_vel2veh_matrix_data.at(6);
        rotation_front[7] = rotation_vel2veh_matrix_data.at(7);
        rotation_front[8] = rotation_vel2veh_matrix_data.at(8);

        tanslation_front[0] = tanslation_vel2veh_vector_data.at(0);
        tanslation_front[1] = tanslation_vel2veh_vector_data.at(1);
        tanslation_front[2] = tanslation_vel2veh_vector_data.at(2);
    }
    else
    {
        qDebug() << "can not open file: " + str;
    }
}

void Rule::initLeftLidar()
{
    QString str = qRule->myDir + "/lidar/lidar_2.yaml";
    if(QDir(str).isReadable())
    {
        YAML::Node velodyne16_left = YAML::LoadFile(str.toStdString());
        velodyne16_left_yaw = velodyne16_left["lidar_2"]["rotation_veh_lidar_euler"]["yaw"].as<double>();
        velodyne16_left_pitch = velodyne16_left["lidar_2"]["rotation_veh_lidar_euler"]["pitch"].as<double>();
        velodyne16_left_roll = velodyne16_left["lidar_2"]["rotation_veh_lidar_euler"]["roll"].as<double>();
        velodyne16_left_x = velodyne16_left["lidar_2"]["translation_veh_lidar"]["x"].as<double>();
        velodyne16_left_y = velodyne16_left["lidar_2"]["translation_veh_lidar"]["y"].as<double>();
        velodyne16_left_z = velodyne16_left["lidar_2"]["translation_veh_lidar"]["z"].as<double>();

        std::vector<float> rotation_vel2veh_matrix_data = velodyne16_left["lidar_2"]["rotation_lidar2veh_matrix"]["data"].as< std::vector<float> >();
        std::vector<float> tanslation_vel2veh_vector_data = velodyne16_left["lidar_2"]["tanslation_lidar2veh_vector"]["data"].as< std::vector<float> >();

        rotation_left = (float*)malloc(3*3*sizeof(float));
        tanslation_left = (float*)malloc(3*1*sizeof(float));

        rotation_left[0] = rotation_vel2veh_matrix_data.at(0);
        rotation_left[1] = rotation_vel2veh_matrix_data.at(1);
        rotation_left[2] = rotation_vel2veh_matrix_data.at(2);
        rotation_left[3] = rotation_vel2veh_matrix_data.at(3);
        rotation_left[4] = rotation_vel2veh_matrix_data.at(4);
        rotation_left[5] = rotation_vel2veh_matrix_data.at(5);
        rotation_left[6] = rotation_vel2veh_matrix_data.at(6);
        rotation_left[7] = rotation_vel2veh_matrix_data.at(7);
        rotation_left[8] = rotation_vel2veh_matrix_data.at(8);

        tanslation_left[0] = tanslation_vel2veh_vector_data.at(0);
        tanslation_left[1] = tanslation_vel2veh_vector_data.at(1);
        tanslation_left[2] = tanslation_vel2veh_vector_data.at(2);
    }
    else
    {
        qDebug() << "can not open file: " + str;
    }
}

void Rule::initRearLidar()
{
    QString str = qRule->myDir + "/lidar/lidar_3.yaml";
    if(QDir(str).isReadable())
    {
        YAML::Node velodyne16_rear = YAML::LoadFile(str.toStdString());
        velodyne16_rear_yaw = velodyne16_rear["lidar_3"]["rotation_veh_lidar_euler"]["yaw"].as<double>();
        velodyne16_rear_pitch = velodyne16_rear["lidar_3"]["rotation_veh_lidar_euler"]["pitch"].as<double>();
        velodyne16_rear_roll = velodyne16_rear["lidar_3"]["rotation_veh_lidar_euler"]["roll"].as<double>();
        velodyne16_rear_x = velodyne16_rear["lidar_3"]["translation_veh_lidar"]["x"].as<double>();
        velodyne16_rear_y = velodyne16_rear["lidar_3"]["translation_veh_lidar"]["y"].as<double>();
        velodyne16_rear_z = velodyne16_rear["lidar_3"]["translation_veh_lidar"]["z"].as<double>();

        std::vector<float> rotation_vel2veh_matrix_data = velodyne16_rear["lidar_3"]["rotation_lidar2veh_matrix"]["data"].as< std::vector<float> >();
        std::vector<float> tanslation_vel2veh_vector_data = velodyne16_rear["lidar_3"]["tanslation_lidar2veh_vector"]["data"].as< std::vector<float> >();

        rotation_rear = (float*)malloc(3*3*sizeof(float));
        tanslation_rear = (float*)malloc(3*1*sizeof(float));

        rotation_rear[0] = rotation_vel2veh_matrix_data.at(0);
        rotation_rear[1] = rotation_vel2veh_matrix_data.at(1);
        rotation_rear[2] = rotation_vel2veh_matrix_data.at(2);
        rotation_rear[3] = rotation_vel2veh_matrix_data.at(3);
        rotation_rear[4] = rotation_vel2veh_matrix_data.at(4);
        rotation_rear[5] = rotation_vel2veh_matrix_data.at(5);
        rotation_rear[6] = rotation_vel2veh_matrix_data.at(6);
        rotation_rear[7] = rotation_vel2veh_matrix_data.at(7);
        rotation_rear[8] = rotation_vel2veh_matrix_data.at(8);

        tanslation_rear[0] = tanslation_vel2veh_vector_data.at(0);
        tanslation_rear[1] = tanslation_vel2veh_vector_data.at(1);
        tanslation_rear[2] = tanslation_vel2veh_vector_data.at(2);
    }
    else
    {
        qDebug() << "can not open file: " + str;
    }
}

void Rule::initRightLidar()
{
    QString str = qRule->myDir + "/lidar/lidar_4.yaml";
    if(QDir(str).isReadable())
    {
        YAML::Node velodyne16_right = YAML::LoadFile(str.toStdString());
        velodyne16_right_yaw = velodyne16_right["lidar_4"]["rotation_veh_lidar_euler"]["yaw"].as<double>();
        velodyne16_right_pitch = velodyne16_right["lidar_4"]["rotation_veh_lidar_euler"]["pitch"].as<double>();
        velodyne16_right_roll = velodyne16_right["lidar_4"]["rotation_veh_lidar_euler"]["roll"].as<double>();
        velodyne16_right_x = velodyne16_right["lidar_4"]["translation_veh_lidar"]["x"].as<double>();
        velodyne16_right_y = velodyne16_right["lidar_4"]["translation_veh_lidar"]["y"].as<double>();
        velodyne16_right_z = velodyne16_right["lidar_4"]["translation_veh_lidar"]["z"].as<double>();

        std::vector<float> rotation_vel2veh_matrix_data = velodyne16_right["lidar_4"]["rotation_lidar2veh_matrix"]["data"].as< std::vector<float> >();
        std::vector<float> tanslation_vel2veh_vector_data = velodyne16_right["lidar_4"]["tanslation_lidar2veh_vector"]["data"].as< std::vector<float> >();

        rotation_right = (float*)malloc(3*3*sizeof(float));
        tanslation_right = (float*)malloc(3*1*sizeof(float));

        rotation_right[0] = rotation_vel2veh_matrix_data.at(0);
        rotation_right[1] = rotation_vel2veh_matrix_data.at(1);
        rotation_right[2] = rotation_vel2veh_matrix_data.at(2);
        rotation_right[3] = rotation_vel2veh_matrix_data.at(3);
        rotation_right[4] = rotation_vel2veh_matrix_data.at(4);
        rotation_right[5] = rotation_vel2veh_matrix_data.at(5);
        rotation_right[6] = rotation_vel2veh_matrix_data.at(6);
        rotation_right[7] = rotation_vel2veh_matrix_data.at(7);
        rotation_right[8] = rotation_vel2veh_matrix_data.at(8);

        tanslation_right[0] = tanslation_vel2veh_vector_data.at(0);
        tanslation_right[1] = tanslation_vel2veh_vector_data.at(1);
        tanslation_right[2] = tanslation_vel2veh_vector_data.at(2);
    }
    else
    {
        qDebug() << "can not open file: " + str;
    }
}

void Rule::initCameraParam()
{ 
    for(int i=0; i<9; i++)
    {
        QString name = QString("cam_").append(QString::number(i));
        QString str = myDir + QString("/camera/%1.yaml").arg(name);
        if(QDir(str).isReadable())
        {
            YAML::Node camera = YAML::LoadFile(str.toStdString());
            std::vector<float> transform_veh2image_matrix_data = camera[name.toStdString()]["transform_veh2image_matrix"]["data"].as< std::vector<float> >();
            std::vector<float> intrinsics_data = camera[name.toStdString()]["intrinsics"]["data"].as< std::vector<float> >();
            std::vector<float> distortion_coeffs_data = camera[name.toStdString()]["distortion_coeffs"]["data"].as< std::vector<float> >();
            transform_camera[i] = (float*)malloc(3*4*sizeof(float));
            for(int j=0; j<12; j++)
            {
                transform_camera[i][j] = transform_veh2image_matrix_data.at(j);
            }
            rect_camera[i].setWidth(camera[name.toStdString()]["resolution"]["width"].as<int>());
            rect_camera[i].setHeight(camera[name.toStdString()]["resolution"]["height"].as<int>());

            intrinsics_camera[i] = (float*)malloc(4*sizeof(float));
            distortion_coeffs_camera[i] = (float*)malloc(5*sizeof(float));
            for(int ii=0; ii<4; ii++)
            {
                intrinsics_camera[i][ii] = intrinsics_data.at(ii);
            }
            for(int jj=0; jj<5; jj++)
            {
                distortion_coeffs_camera[i][jj] = distortion_coeffs_data.at(jj);
            }
        }
        else
        {
            qDebug() << QString("can not open file: %1.yaml").arg(name);
        }
    }
}

void Rule::initUndistortMap(int index)
{
    CvMat* intrinsics = cvCreateMat(3,3,CV_32FC1);
    intrinsics->data.fl[0] = intrinsics_camera[index][0];
    intrinsics->data.fl[1] = 0;
    intrinsics->data.fl[2] = intrinsics_camera[index][2];
    intrinsics->data.fl[3] = 0;
    intrinsics->data.fl[4] = intrinsics_camera[index][1];
    intrinsics->data.fl[5] = intrinsics_camera[index][3];
    intrinsics->data.fl[6] = 0;
    intrinsics->data.fl[7] = 0;
    intrinsics->data.fl[8] = 1;

    CvMat* distortion_coeff = cvCreateMat(1,5, CV_32FC1);
    distortion_coeff->data.fl[0] = distortion_coeffs_camera[index][0];
    distortion_coeff->data.fl[1] = distortion_coeffs_camera[index][1];
    distortion_coeff->data.fl[2] = distortion_coeffs_camera[index][2];
    distortion_coeff->data.fl[3] = distortion_coeffs_camera[index][3];
    distortion_coeff->data.fl[4] = distortion_coeffs_camera[index][4];

    Mapx = cvCreateMat(current_camera_height, current_camera_width, CV_32F);
    Mapy = cvCreateMat(current_camera_height, current_camera_width, CV_32F);
    cvInitUndistortMap(intrinsics, distortion_coeff, Mapx, Mapy);
}

IplImage* Rule::QImage2IPL(QImage source)
{
    IplImage* cvImage;
    IplImage* colorImage;
    cvImage = cvCreateImageHeader(cvSize(source.width(), source.height()), IPL_DEPTH_8U, 4);
    cvImage->imageData = (char*)source.bits();
    colorImage = cvCreateImage(cvGetSize(cvImage), 8, 3);
    cvConvertImage(cvImage, colorImage, 0);
    cvReleaseImage(&cvImage);

    return colorImage;
}

QImage Rule::correct(QImage img)
{
    //QImage2IplImage
    IplImage *iplImg = QImage2IPL(img);

    IplImage *undistImg = cvCloneImage(iplImg);
    if(undistImg->height==Mapx->height)
    {
        cvRemap(iplImg, undistImg, Mapx, Mapy);
    }
    cvReleaseImage(&iplImg);

    //IplImage2qimage
    uchar *imgData = (uchar *)undistImg->imageData;

    QImage image = QImage(imgData, undistImg->width, undistImg->height, QImage::Format_RGB888).copy(0,0,img.width(),img.height());

    cvReleaseImage(&undistImg);

    return image;
}

void Rule::writeYaml(int index)
{
    if(index==0)
    {
        QFile file(QDir::currentPath() + "/config/new/velodyne16_front.yaml");
        if (!file.open(QIODevice::WriteOnly | QIODevice::Text))
        {
            return;
        }

        double roll = velodyne16_front_roll*3.1415926/180;
        double pitch = velodyne16_front_pitch*3.1415926/180;
        double yaw = velodyne16_front_yaw*3.1415926/180;

        QTextStream out(&file);

        out << "velodyne16_front:\n"

            << "  rotation_vel2veh_matrix:\n"
            << "    rows: 3\n"
            << "    cols: 3\n"
            << QString("    data: [%1, %2, %3, %4, %5, %6, %7, %8, %9]\n").arg(QString::number(qCos(pitch)*qCos(yaw)),
                                                                             QString::number(-qCos(roll)*qSin(yaw)+qSin(roll)*qSin(pitch)*qCos(yaw)),
                                                                             QString::number(qSin(roll)*qSin(yaw)+qCos(roll)*qSin(pitch)*qCos(yaw)),
                                                                             QString::number(qCos(pitch)*qSin(yaw)),
                                                                             QString::number(qCos(roll)*qCos(yaw)+qSin(roll)*qSin(pitch)*qSin(yaw)),
                                                                             QString::number(-qSin(roll)*qCos(yaw)+qCos(roll)*qSin(pitch)*qSin(yaw)),
                                                                             QString::number(-qSin(pitch)),
                                                                             QString::number(qSin(roll)*qCos(pitch)),
                                                                             QString::number(qCos(roll)*qCos(pitch)))

            << "  tanslation_vel2veh_vector:\n"
            << "    rows: 3\n"
            << "    cols: 1\n"
            << QString("    data: [%1, %2, %3]\n").arg(QString::number(velodyne16_front_x),
                                                       QString::number(velodyne16_front_y),
                                                       QString::number(velodyne16_front_z))

            << "  rotation_veh_vel_euler:\n"
            << "    yaw: " << QString::number(velodyne16_front_yaw) << endl
            << "    pitch: "<< QString::number(velodyne16_front_pitch) << endl
            << "    roll: "<< QString::number(velodyne16_front_roll) << endl

            << "  translation_veh_vel:\n"
            << "    x: "<< QString::number(velodyne16_front_x) << endl
            << "    y: "<< QString::number(velodyne16_front_y) << endl
            << "    z: "<< QString::number(velodyne16_front_z) << endl

            << "  timeshift_vel_veh: 0.000000000";

        file.close();
    }
    else if(index==1)
    {
        QFile file(QDir::currentPath() + "/config/new/velodyne16_left.yaml");
        if (!file.open(QIODevice::WriteOnly | QIODevice::Text))
        {
            return;
        }

        double roll = velodyne16_left_roll*3.1415926/180;
        double pitch = velodyne16_left_pitch*3.1415926/180;
        double yaw = velodyne16_left_yaw*3.1415926/180;

        QTextStream out(&file);

        out << "velodyne16_left:\n"

            << "  rotation_vel2veh_matrix:\n"
            << "    rows: 3\n"
            << "    cols: 3\n"
            << QString("    data: [%1, %2, %3, %4, %5, %6, %7, %8, %9]\n").arg(QString::number(qCos(pitch)*qCos(yaw)),
                                                                               QString::number(-qCos(roll)*qSin(yaw)+qSin(roll)*qSin(pitch)*qCos(yaw)),
                                                                               QString::number(qSin(roll)*qSin(yaw)+qCos(roll)*qSin(pitch)*qCos(yaw)),
                                                                               QString::number(qCos(pitch)*qSin(yaw)),
                                                                               QString::number(qCos(roll)*qCos(yaw)+qSin(roll)*qSin(pitch)*qSin(yaw)),
                                                                               QString::number(-qSin(roll)*qCos(yaw)+qCos(roll)*qSin(pitch)*qSin(yaw)),
                                                                               QString::number(-qSin(pitch)),
                                                                               QString::number(qSin(roll)*qCos(pitch)),
                                                                               QString::number(qCos(roll)*qCos(pitch)))

            << "  tanslation_vel2veh_vector:\n"
            << "    rows: 3\n"
            << "    cols: 1\n"
            << QString("    data: [%1, %2, %3]\n").arg(QString::number(velodyne16_left_x),
                                                       QString::number(velodyne16_left_y),
                                                       QString::number(velodyne16_left_z))

            << "  rotation_veh_vel_euler:\n"
            << "    yaw: " << QString::number(velodyne16_left_yaw) << endl
            << "    pitch: "<< QString::number(velodyne16_left_pitch) << endl
            << "    roll: "<< QString::number(velodyne16_left_roll) << endl

            << "  translation_veh_vel:\n"
            << "    x: "<< QString::number(velodyne16_left_x) << endl
            << "    y: "<< QString::number(velodyne16_left_y) << endl
            << "    z: "<< QString::number(velodyne16_left_z) << endl

            << "  timeshift_vel_veh: 0.000000000";

        file.close();
    }
    else if(index==2)
    {
        QFile file(QDir::currentPath() + "/config/new/velodyne16_rear.yaml");
        if (!file.open(QIODevice::WriteOnly | QIODevice::Text))
        {
            return;
        }

        double roll = velodyne16_rear_roll*3.1415926/180;
        double pitch = velodyne16_rear_pitch*3.1415926/180;
        double yaw = velodyne16_rear_yaw*3.1415926/180;

        QTextStream out(&file);

        out << "velodyne16_rear:\n"

            << "  rotation_vel2veh_matrix:\n"
            << "    rows: 3\n"
            << "    cols: 3\n"
            << QString("    data: [%1, %2, %3, %4, %5, %6, %7, %8, %9]\n").arg(QString::number(qCos(pitch)*qCos(yaw)),
                                                                               QString::number(-qCos(roll)*qSin(yaw)+qSin(roll)*qSin(pitch)*qCos(yaw)),
                                                                               QString::number(qSin(roll)*qSin(yaw)+qCos(roll)*qSin(pitch)*qCos(yaw)),
                                                                               QString::number(qCos(pitch)*qSin(yaw)),
                                                                               QString::number(qCos(roll)*qCos(yaw)+qSin(roll)*qSin(pitch)*qSin(yaw)),
                                                                               QString::number(-qSin(roll)*qCos(yaw)+qCos(roll)*qSin(pitch)*qSin(yaw)),
                                                                               QString::number(-qSin(pitch)),
                                                                               QString::number(qSin(roll)*qCos(pitch)),
                                                                               QString::number(qCos(roll)*qCos(pitch)))

            << "  tanslation_vel2veh_vector:\n"
            << "    rows: 3\n"
            << "    cols: 1\n"
            << QString("    data: [%1, %2, %3]\n").arg(QString::number(velodyne16_rear_x),
                                                       QString::number(velodyne16_rear_y),
                                                       QString::number(velodyne16_rear_z))

            << "  rotation_veh_vel_euler:\n"
            << "    yaw: " << QString::number(velodyne16_rear_yaw) << endl
            << "    pitch: "<< QString::number(velodyne16_rear_pitch) << endl
            << "    roll: "<< QString::number(velodyne16_rear_roll) << endl

            << "  translation_veh_vel:\n"
            << "    x: "<< QString::number(velodyne16_rear_x) << endl
            << "    y: "<< QString::number(velodyne16_rear_y) << endl
            << "    z: "<< QString::number(velodyne16_rear_z) << endl

            << "  timeshift_vel_veh: 0.000000000";

        file.close();
    }
    else if(index==3)
    {
        QFile file(QDir::currentPath() + "/config/new/velodyne16_right.yaml");
        if (!file.open(QIODevice::WriteOnly | QIODevice::Text))
        {
            return;
        }

        double roll = velodyne16_right_roll*3.1415926/180;
        double pitch = velodyne16_right_pitch*3.1415926/180;
        double yaw = velodyne16_right_yaw*3.1415926/180;

        QTextStream out(&file);

        out << "velodyne16_right:\n"

            << "  rotation_vel2veh_matrix:\n"
            << "    rows: 3\n"
            << "    cols: 3\n"
            << QString("    data: [%1, %2, %3, %4, %5, %6, %7, %8, %9]\n").arg(QString::number(qCos(pitch)*qCos(yaw)),
                                                                               QString::number(-qCos(roll)*qSin(yaw)+qSin(roll)*qSin(pitch)*qCos(yaw)),
                                                                               QString::number(qSin(roll)*qSin(yaw)+qCos(roll)*qSin(pitch)*qCos(yaw)),
                                                                               QString::number(qCos(pitch)*qSin(yaw)),
                                                                               QString::number(qCos(roll)*qCos(yaw)+qSin(roll)*qSin(pitch)*qSin(yaw)),
                                                                               QString::number(-qSin(roll)*qCos(yaw)+qCos(roll)*qSin(pitch)*qSin(yaw)),
                                                                               QString::number(-qSin(pitch)),
                                                                               QString::number(qSin(roll)*qCos(pitch)),
                                                                               QString::number(qCos(roll)*qCos(pitch)))

            << "  tanslation_vel2veh_vector:\n"
            << "    rows: 3\n"
            << "    cols: 1\n"
            << QString("    data: [%1, %2, %3]\n").arg(QString::number(velodyne16_right_x),
                                                       QString::number(velodyne16_right_y),
                                                       QString::number(velodyne16_right_z))

            << "  rotation_veh_vel_euler:\n"
            << "    yaw: " << QString::number(velodyne16_right_yaw) << endl
            << "    pitch: "<< QString::number(velodyne16_right_pitch) << endl
            << "    roll: "<< QString::number(velodyne16_right_roll) << endl

            << "  translation_veh_vel:\n"
            << "    x: "<< QString::number(velodyne16_right_x) << endl
            << "    y: "<< QString::number(velodyne16_right_y) << endl
            << "    z: "<< QString::number(velodyne16_right_z) << endl

            << "  timeshift_vel_veh: 0.000000000";

        file.close();
    }
}

