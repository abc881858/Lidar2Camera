#include "cudadecode.h"
#include <QImage>

simplelogger::Logger *logger = simplelogger::LoggerFactory::CreateConsoleLogger();
CUdevice CudaDecode::cuDevice = 0;
CUcontext CudaDecode::cuContext = nullptr;
int CudaDecode::iGpu = 0; //the GPU ID

CudaDecode::CudaDecode()
{
    ck(cuInit(0));
    int gpu_num = 0;
    iGpu = 0;
    ck(cuDeviceGetCount(&gpu_num));
//    qDebug() << "GPU ordinal should be within [" << 0 << ", " << gpu_num - 1 << "]" << endl;

    ck(cuDeviceGet(&cuDevice, iGpu)); //get the device of GPU iGpu
    char szDeviceName[80];
    ck(cuDeviceGetName(szDeviceName, sizeof(szDeviceName), cuDevice)); //get the device name
//    qDebug() << "GPU in use: " << szDeviceName <<" and GPU ID: "<< iGpu << endl;
    ck(cuCtxCreate(&cuContext, 0, cuDevice)); //create the context

    camera_dec = new NvDecoder(cuContext, int(1920), int(1080), false, eCodec, nullptr, false, false,nullptr, nullptr); //first false means: not use device frame
    bgrLen = 1920*1080*3; //the data len of BGR24 or RGB24
    yuvLen = bgrLen/2; //the data len of YUV420

    ck(cudaSetDevice(iGpu)); //select the GPU to malloc
    ck(cudaMalloc((void **)(&pDevice_YUV_src), yuvLen)); //the GPU memory for save YUV420 data
    ck(cudaMalloc((void **)(&pDevice_BGR_dst), bgrLen)); //the GPU memory for save BGR24 or RGB24 data

}

QImage CudaDecode::decode(unsigned char *avpkt_data, int avpkt_size, int width, int height)
{
    QImage image;

    int nFrameReturned = 0; //record the frame num of decode
    uint8_t ** ppFrame; //for save the Decode result

    if (camera_dec == nullptr)
    {
        qDebug("%s() %d the camera decoder not initialized", __func__, __LINE__);
        return image;
    }

    camera_dec->Decode(avpkt_data, avpkt_size, &ppFrame, &nFrameReturned); //call the API of NvDecode to do Decode
    if(nFrameReturned >0) //must be check here, if nFrameReturned <=0, call camera_dec->XXXX will failed, because the m_nWidth is 0
    {
        int nWidth = camera_dec->GetWidth(); //get the decoded frame width
        int nHeight = camera_dec->GetHeight(); //get the decoded frame height

        if(nWidth != width || nHeight != height) //check the decoded result, if the decoded result not same with the output frame info from yaml file, return -1
        {
            qDebug("Decoded Image(%d, %d) not same with Input set by yaml file(%d, %d), please update the yaml file\n", nWidth, nHeight, width, height);
            return image;
        }

        std::vector<uint8_t> decoded_data;
        decoded_data.resize(bgrLen); //resize the data according the bgrLen (width*height*3)

        ck(cudaSetDevice(iGpu)); //select the GPU to run
        ck(cudaMemcpy(pDevice_YUV_src, ppFrame[0], yuvLen, cudaMemcpyHostToDevice)); //copy the data to GPU memory

        NV12ToRGB(pDevice_YUV_src, pDevice_BGR_dst, width, height); //transcode NV12 to BGR24 with cuda API

        ck(cudaMemcpy(decoded_data.data(), pDevice_BGR_dst, bgrLen, cudaMemcpyDeviceToHost)); //copy the decoded result data from GPU memory to CPU

        image = QImage(decoded_data.data(), width, height, QImage::Format_RGB888);
        image.convertTo(QImage::Format_RGBA8888);
    }
    else
    {
//        qDebug("%s() %d the nFrameReturned less then 0", __func__, __LINE__);
    }

    return image;
}
