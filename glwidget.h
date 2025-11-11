#ifndef GLWIDGET_H
#define GLWIDGET_H

#include <QOpenGLWidget>
#include <QImage>

#include <QMatrix4x4>
#include <QVector3D>
#include <QOpenGLBuffer>
#include <QOpenGLContext>
#include <QOpenGLExtraFunctions>
#include <QOpenGLFunctions>
#include <QOpenGLShaderProgram>
#include <QOpenGLTexture>
#include <QOpenGLVertexArrayObject>

class GLWidget : public QOpenGLWidget
{
    Q_OBJECT

public:
    GLWidget(QWidget *parent);

    void setImage(QImage image);
    void setOrigenImage(QImage image);
    QImage currentImage;
    QImage origenImage;

protected:
    void paintEvent(QPaintEvent *);
    void resizeGL(int w, int h);

private:
    int m_w;
    int m_h;

};

#endif
