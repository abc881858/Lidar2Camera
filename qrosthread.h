#ifndef QROSTHREAD_H
#define QROSTHREAD_H

#include <ros/ros.h>
#include <ros/console.h>
#include <ros/package.h>

#include "Video_encoded_data.h"
#include "sensor_msgs/PointCloud2.h"
#include "cudadecode.h"

#include <QByteArray>
#include <QFile>
#include <QImage>
#include <QThread>
#include <QTime>
#include <QVector3D>

class QRosThread : public QThread
{
    Q_OBJECT
public:
    QRosThread(QObject* parent = nullptr);
    ~QRosThread() override;
    size_t findChannelIndex(const sensor_msgs::PointCloud2ConstPtr &cloud, const std::string &channel);
    void getLidarFrame(const sensor_msgs::PointCloud2ConstPtr &cloud);
    void getRawFrame(const kyber_msgs::Video_encoded_data::ConstPtr &msg);
    void subscribe(QString cameraTopicName, QString lidarTopicName);

protected:
    void run() override;

private:
    CudaDecode *cuda[9];
    ros::Subscriber subCamera;
    ros::Subscriber subLidar;
    QString topic_lidar_name;
    QString topic_camera_name;
    int index_of_camera{0};

signals:
    void decodedCamera(QImage image, qlonglong t);
    void decodedLidar(QImage image, qlonglong t);
};

#endif // QROSTHREAD_H
