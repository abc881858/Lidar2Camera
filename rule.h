#ifndef RULE_H
#define RULE_H

#include <QObject>
#include <QVector3D>
#include <QTime>
#include <QDebug>
#include <QRect>
#include <opencv2/opencv.hpp>
#include <QImage>

#if defined(qRule)
#undef qRule
#endif
#define qRule (Rule::instance())

class Rule : public QObject
{
    Q_OBJECT
public:
    static Rule* instance();

    void initFrontLidar();
    void initLeftLidar();
    void initRearLidar();
    void initRightLidar();
    void initCameraParam();

    QImage decode(const QList<QVector3D> &list, const QList<QVector3D> &list2, QString lidar_yaml, QString camera_yaml);

    void writeYaml(int index);
    QString myDir;

    double velodyne16_front_yaw{0.};
    double velodyne16_front_pitch{0.};
    double velodyne16_front_roll{0.};
    double velodyne16_front_x{0.};
    double velodyne16_front_y{0.};
    double velodyne16_front_z{0.};

    double velodyne16_left_yaw;
    double velodyne16_left_pitch;
    double velodyne16_left_roll;
    double velodyne16_left_x;
    double velodyne16_left_y;
    double velodyne16_left_z;

    double velodyne16_rear_yaw;
    double velodyne16_rear_pitch;
    double velodyne16_rear_roll;
    double velodyne16_rear_x;
    double velodyne16_rear_y;
    double velodyne16_rear_z;

    double velodyne16_right_yaw;
    double velodyne16_right_pitch;
    double velodyne16_right_roll;
    double velodyne16_right_x;
    double velodyne16_right_y;
    double velodyne16_right_z;

    void setFrontRT();
    void setLeftRT();
    void setRearRT();
    void setRightRT();

    QRect rect_camera[9];
    int current_camera_width;
    int current_camera_height;

    QImage correct(QImage img);
    void initUndistortMap(int index);
    CvMat* Mapx;
    CvMat* Mapy;

    IplImage* QImage2IPL(QImage source);

private:
    float *rotation_front;
    float *tanslation_front;
    float *rotation_left;
    float *tanslation_left;
    float *rotation_rear;
    float *tanslation_rear;
    float *rotation_right;
    float *tanslation_right;
    float *transform_camera[9];

    float *intrinsics_camera[9];
    float *distortion_coeffs_camera[9];

    float *rotation;
    float *tanslation;
    float *transform;
};

#endif // RULE_H
