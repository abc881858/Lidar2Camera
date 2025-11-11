#ifndef CUDADECODE_H
#define CUDADECODE_H

#include <QString>
#include "cuda.h"
#include "cuda_runtime_api.h"
#include "NvDecoder.h"
#include "NvCodecUtils.h"
#include <QDebug>

class CudaDecode
{
public:
    CudaDecode();
    QImage decode(unsigned char *avpkt_data, int avpkt_size, int width, int height);

private:
    NvDecoder * camera_dec = nullptr; //decoder object
    cudaVideoCodec eCodec = cudaVideoCodec_HEVC; //the decoder type H265

    static int iGpu; //the GPU ID
    static CUdevice cuDevice; //the selected device
    static CUcontext cuContext; //the context to decode

    uint32_t bgrLen = 0; //the lenght of BGR24 data
    uint32_t yuvLen = 0; //the length of YUV420 data
    uint8_t *pDevice_YUV_src = nullptr;  //YUV data on device
    uint8_t *pDevice_BGR_dst = nullptr;  //BGR data on device

};

#endif // CUDADECODE_H
