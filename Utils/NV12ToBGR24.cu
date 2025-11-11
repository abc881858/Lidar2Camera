/*
* Copyright 2017-2018 NVIDIA Corporation.  All rights reserved.
*
* Please refer to the NVIDIA end user license agreement (EULA) associated
* with this source code for terms and conditions that govern your use of
* this software. Any use, reproduction, disclosure, or distribution of
* this software and related documentation outside the terms of the EULA
* is strictly prohibited.
*
*/

#include <stdint.h>
#include <cuda_runtime.h>
#include "Utils/NvCodecUtils.h"
__global__ static void NV122BGR(unsigned char * Device_YUV,  unsigned char *Device_BGR, int width, int height )
{
    int x = blockIdx.x * (blockDim.x << 1) + (threadIdx.x << 1) ;
    int y = blockIdx.y * (blockDim.y << 1) + (threadIdx.y << 1) ;

    if ((x >= width -1) || (y >= height - 1))
    {
        return;
    }

    int indexY = y * width * 3;
    int indexX = x * 3;
    int index1 = indexY + indexX; //(y*width + x) * 3;
    int index2 = index1 + 3; //(y*width + x +1) * 3;
    int index3 = index1 + width*3; //((y + 1)*width + x) * 3;
    int index4 = index3 + 3; //((y + 1)*width + x+1) * 3;

    int len = width*height;
    indexY = y*width + x;
    int index = (y >> 1) * width;
    int indexU = len + index + (x & ~1);
    int indexV = len + +index + (x & ~1) + 1;

    int Y = (0xff & ((int)Device_YUV[indexY]));
    int U = (0xff & ((int)Device_YUV[indexU]));
    int V = (0xff & ((int)Device_YUV[indexV]));
    Y = Y < 16 ? 16 : (Y > 255 ? 255 : Y);
    U = U < 0 ? 0 : (U > 255 ? 255 : U);
    V = V < 0 ? 0 : (V > 255 ? 255 : V);

    int r = (1.166f * (Y - 16) + 1.596f * (V - 128));
    int g = (1.164f * (Y - 16) - 0.813f * (V - 128)- 0.391f * (U - 128));
    int b = (1.164f * (Y - 16) + 2.018f * (U - 128));
    r = r < 0 ? 0 : (r > 255 ? 255 : r);
    g = g < 0 ? 0 : (g > 255 ? 255 : g);
    b = b < 0 ? 0 : (b > 255 ? 255 : b);
    Device_BGR[index1] = (unsigned char)b;
    Device_BGR[index1+1] = (unsigned char)g;
    Device_BGR[index1+2] = (unsigned char)r;

    indexU = len + index + ((x+1) & ~1);
    indexV = len + +index + ((x+1) & ~1) + 1;
    Y = (0xff & ((int)Device_YUV[indexY+1]));
    U = (0xff & ((int)Device_YUV[indexU]));
    V = (0xff & ((int)Device_YUV[indexV]));
    Y = Y < 16 ? 16 : (Y > 255 ? 255 : Y);
    U = U < 0 ? 0 : (U > 255 ? 255 : U);
    V = V < 0 ? 0 : (V > 255 ? 255 : V);

    r = (1.166f * (Y - 16) + 1.596f * (V - 128));
    g = (1.164f * (Y - 16) - 0.813f * (V - 128)- 0.391f * (U - 128));
    b = (1.164f * (Y - 16) + 2.018f * (U - 128));
    r = r < 0 ? 0 : (r > 255 ? 255 : r);
    g = g < 0 ? 0 : (g > 255 ? 255 : g);
    b = b < 0 ? 0 : (b > 255 ? 255 : b);
    Device_BGR[index2] = (unsigned char)b;
    Device_BGR[index2+1] = (unsigned char)g;
    Device_BGR[index2+2] = (unsigned char)r;

    indexY += width;
    index = ((y +1) >> 1) * width;
    indexU = len + index + (x & ~1);
    indexV = len + +index + (x & ~1) + 1;
    Y = (0xff & ((int)Device_YUV[indexY]));
    U = (0xff & ((int)Device_YUV[indexU]));
    V = (0xff & ((int)Device_YUV[indexV]));
    Y = Y < 16 ? 16 : (Y > 255 ? 255 : Y);
    U = U < 0 ? 0 : (U > 255 ? 255 : U);
    V = V < 0 ? 0 : (V > 255 ? 255 : V);

    r = (1.166f * (Y - 16) + 1.596f * (V - 128));
    g = (1.164f * (Y - 16) - 0.813f * (V - 128)- 0.391f * (U - 128));
    b = (1.164f * (Y - 16) + 2.018f * (U - 128));
    r = r < 0 ? 0 : (r > 255 ? 255 : r);
    g = g < 0 ? 0 : (g > 255 ? 255 : g);
    b = b < 0 ? 0 : (b > 255 ? 255 : b);
    Device_BGR[index3] = (unsigned char)b;
    Device_BGR[index3+1] = (unsigned char)g;
    Device_BGR[index3+2] = (unsigned char)r;

    indexU = len + index + ((x+1) & ~1);
    indexV = len + +index + ((x+1) & ~1) + 1;
    Y = (0xff & ((int)Device_YUV[indexY+1]));
    U = (0xff & ((int)Device_YUV[indexU]));
    V = (0xff & ((int)Device_YUV[indexV]));
    Y = Y < 16 ? 16 : (Y > 255 ? 255 : Y);
    U = U < 0 ? 0 : (U > 255 ? 255 : U);
    V = V < 0 ? 0 : (V > 255 ? 255 : V);

    r = (1.166f * (Y - 16) + 1.596f * (V - 128));
    g = (1.164f * (Y - 16) - 0.813f * (V - 128)- 0.391f * (U - 128));
    b = (1.164f * (Y - 16) + 2.018f * (U - 128));
    r = r < 0 ? 0 : (r > 255 ? 255 : r);
    g = g < 0 ? 0 : (g > 255 ? 255 : g);
    b = b < 0 ? 0 : (b > 255 ? 255 : b);
    Device_BGR[index4] = (unsigned char)b;
    Device_BGR[index4+1] = (unsigned char)g;
    Device_BGR[index4+2] = (unsigned char)r;
}

__global__ static void NV122RGB(unsigned char * Device_YUV,  unsigned char *Device_RGB, int width, int height )
{
    int x = blockIdx.x * (blockDim.x << 1) + (threadIdx.x << 1) ;
    int y = blockIdx.y * (blockDim.y << 1) + (threadIdx.y << 1) ;

    if ((x >= width -1) || (y >= height - 1))
    {
        return;
    }

    int indexY = y * width * 3;
    int indexX = x * 3;
    int index1 = indexY + indexX; //(y*width + x) * 3;
    int index2 = index1 + 3; //(y*width + x +1) * 3;
    int index3 = index1 + width*3; //((y + 1)*width + x) * 3;
    int index4 = index3 + 3; //((y + 1)*width + x+1) * 3;

    int len = width*height;
    indexY = y*width + x;
    int index = (y >> 1) * width;
    int indexU = len + index + (x & ~1);
    int indexV = len + +index + (x & ~1) + 1;

    int Y = (0xff & ((int)Device_YUV[indexY]));
    int U = (0xff & ((int)Device_YUV[indexU]));
    int V = (0xff & ((int)Device_YUV[indexV]));
    Y = Y < 16 ? 16 : (Y > 255 ? 255 : Y);
    U = U < 0 ? 0 : (U > 255 ? 255 : U);
    V = V < 0 ? 0 : (V > 255 ? 255 : V);

    int r = (1.166f * (Y - 16) + 1.596f * (V - 128));
    int g = (1.164f * (Y - 16) - 0.813f * (V - 128)- 0.391f * (U - 128));
    int b = (1.164f * (Y - 16) + 2.018f * (U - 128));
    r = r < 0 ? 0 : (r > 255 ? 255 : r);
    g = g < 0 ? 0 : (g > 255 ? 255 : g);
    b = b < 0 ? 0 : (b > 255 ? 255 : b);
    Device_RGB[index1] = (unsigned char)r;
    Device_RGB[index1+1] = (unsigned char)g;
    Device_RGB[index1+2] = (unsigned char)b;

    indexU = len + index + ((x+1) & ~1);
    indexV = len + +index + ((x+1) & ~1) + 1;
    Y = (0xff & ((int)Device_YUV[indexY+1]));
    U = (0xff & ((int)Device_YUV[indexU]));
    V = (0xff & ((int)Device_YUV[indexV]));
    Y = Y < 16 ? 16 : (Y > 255 ? 255 : Y);
    U = U < 0 ? 0 : (U > 255 ? 255 : U);
    V = V < 0 ? 0 : (V > 255 ? 255 : V);

    r = (1.166f * (Y - 16) + 1.596f * (V - 128));
    g = (1.164f * (Y - 16) - 0.813f * (V - 128)- 0.391f * (U - 128));
    b = (1.164f * (Y - 16) + 2.018f * (U - 128));
    r = r < 0 ? 0 : (r > 255 ? 255 : r);
    g = g < 0 ? 0 : (g > 255 ? 255 : g);
    b = b < 0 ? 0 : (b > 255 ? 255 : b);
    Device_RGB[index2] = (unsigned char)r;
    Device_RGB[index2+1] = (unsigned char)g;
    Device_RGB[index2+2] = (unsigned char)b;

    indexY += width;
    index = ((y +1) >> 1) * width;
    indexU = len + index + (x & ~1);
    indexV = len + +index + (x & ~1) + 1;
    Y = (0xff & ((int)Device_YUV[indexY]));
    U = (0xff & ((int)Device_YUV[indexU]));
    V = (0xff & ((int)Device_YUV[indexV]));
    Y = Y < 16 ? 16 : (Y > 255 ? 255 : Y);
    U = U < 0 ? 0 : (U > 255 ? 255 : U);
    V = V < 0 ? 0 : (V > 255 ? 255 : V);

    r = (1.166f * (Y - 16) + 1.596f * (V - 128));
    g = (1.164f * (Y - 16) - 0.813f * (V - 128)- 0.391f * (U - 128));
    b = (1.164f * (Y - 16) + 2.018f * (U - 128));
    r = r < 0 ? 0 : (r > 255 ? 255 : r);
    g = g < 0 ? 0 : (g > 255 ? 255 : g);
    b = b < 0 ? 0 : (b > 255 ? 255 : b);
    Device_RGB[index3] = (unsigned char)r;
    Device_RGB[index3+1] = (unsigned char)g;
    Device_RGB[index3+2] = (unsigned char)b;

    indexU = len + index + ((x+1) & ~1);
    indexV = len + +index + ((x+1) & ~1) + 1;
    Y = (0xff & ((int)Device_YUV[indexY+1]));
    U = (0xff & ((int)Device_YUV[indexU]));
    V = (0xff & ((int)Device_YUV[indexV]));
    Y = Y < 16 ? 16 : (Y > 255 ? 255 : Y);
    U = U < 0 ? 0 : (U > 255 ? 255 : U);
    V = V < 0 ? 0 : (V > 255 ? 255 : V);

    r = (1.166f * (Y - 16) + 1.596f * (V - 128));
    g = (1.164f * (Y - 16) - 0.813f * (V - 128)- 0.391f * (U - 128));
    b = (1.164f * (Y - 16) + 2.018f * (U - 128));
    r = r < 0 ? 0 : (r > 255 ? 255 : r);
    g = g < 0 ? 0 : (g > 255 ? 255 : g);
    b = b < 0 ? 0 : (b > 255 ? 255 : b);
    Device_RGB[index4] = (unsigned char)r;
    Device_RGB[index4+1] = (unsigned char)g;
    Device_RGB[index4+2] = (unsigned char)b;
}

int NV12ToBGR(unsigned char * Device_YUV, unsigned char * Device_BGR, int width,int height)
{
    dim3 block(8, 8);
    int gridx = (width + 15)/16;
    int gridy = (height + 15)/16;
    dim3 grid(gridx,gridy);

    NV122BGR<< <grid, block >> >(Device_YUV, Device_BGR, width, height);
    return 0;
}

int NV12ToRGB(unsigned char * Device_YUV, unsigned char * Device_RGB, int width,int height)
{
    dim3 block(8, 8);
    int gridx = (width + 15)/16;
    int gridy = (height + 15)/16;
    dim3 grid(gridx,gridy);

    NV122RGB<< <grid, block >> >(Device_YUV, Device_RGB, width, height);
    return 0;
}
