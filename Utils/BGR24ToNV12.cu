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
__global__ static void RGB2NV12(unsigned char * Device_RGB,  unsigned char *Device_YUV, int width, int height )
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

    // step.1 ----------Get R0 Pixels: (B1,G1,R1) & (B2,G2,R2)--------------//
    unsigned char B1 = Device_RGB[index1 + 2];
    unsigned char G1 = Device_RGB[index1 + 1];
    unsigned char R1 = Device_RGB[index1 + 0];

    unsigned char B2 = Device_RGB[index2 + 2];
    unsigned char G2 = Device_RGB[index2 + 1];
    unsigned char R2 = Device_RGB[index2 + 0];

    // step.2 ----------Get R1 Pixels: (B3,G3,R3) & (B4,G4,R4)--------------//
    unsigned char B3 = Device_RGB[index3 + 2];
    unsigned char G3 = Device_RGB[index3 + 1];
    unsigned char R3 = Device_RGB[index3 + 0];

    unsigned char B4 = Device_RGB[index4 + 2];
    unsigned char G4 = Device_RGB[index4 + 1];
    unsigned char R4 = Device_RGB[index4 + 0];

    int Y = ((66 * R1 + 129 * G1 + 25 * B1 + 128) >> 8) + 16;
    int U = ((-38 * R1 - 74 * G1 + 112 * B1 + 128) >> 8) + 128;
    int V = ((112 * R1 - 94 * G1 - 18 * B1 + 128) >> 8) + 128;
    Y = Y < 16 ? 16 : (Y > 255 ? 255 : Y);
    U = U < 0 ? 0 : (U > 255 ? 255 : U);
    V = V < 0 ? 0 : (V > 255 ? 255 : V);

    int len = width*height;
    indexY = y*width + x;
    int index = (y >> 1) * width;
    int indexU = len + index + (x & ~1);
    int indexV = len + +index + (x & ~1) + 1;

    Device_YUV[indexY] = (unsigned char)Y;
    Device_YUV[indexU] = (unsigned char)U;
    Device_YUV[indexV] = (unsigned char)V;

    Y = ((66 * R2 + 129 * G2 + 25 * B2 + 128) >> 8) + 16;
    U = ((-38 * R2 - 74 * G2 + 112 * B2 + 128) >> 8) + 128;
    V = ((112 * R2 - 94 * G2 - 18 * B2 + 128) >> 8) + 128;
    Y = Y < 16 ? 16 : (Y > 255 ? 255 : Y);
    U = U < 0 ? 0 : (U > 255 ? 255 : U);
    V = V < 0 ? 0 : (V > 255 ? 255 : V);

    indexU = len + index + ((x+1) & ~1);
    indexV = len + +index + ((x+1) & ~1) + 1;
    Device_YUV[indexY + 1] = (unsigned char)Y;
    Device_YUV[indexU] = (unsigned char)U;
    Device_YUV[indexV] = (unsigned char)V;

    Y = ((66 * R3 + 129 * G3 + 25 * B3 + 128) >> 8) + 16;
    U = ((-38 * R3 - 74 * G3 + 112 * B3 + 128) >> 8) + 128;
    V = ((112 * R3 - 94 * G3 - 18 * B3 + 128) >> 8) + 128;

    Y = Y < 16 ? 16 : (Y > 255 ? 255 : Y);
    U = U < 0 ? 0 : (U > 255 ? 255 : U);
    V = V < 0 ? 0 : (V > 255 ? 255 : V);

    indexY += width;
    index = ((y +1) >> 1) * width;
    indexU = len + index + (x & ~1);
    indexV = len + +index + (x & ~1) + 1;
    Device_YUV[indexY] = (unsigned char)Y;
    Device_YUV[indexU] = (unsigned char)U;
    Device_YUV[indexV] = (unsigned char)V;

    Y = ((66 * R4 + 129 * G4 + 25 * B4 + 128) >> 8) + 16;
    U = ((-38 * R4 - 74 * G4 + 112 * B4 + 128) >> 8) + 128;
    V = ((112 * R4 - 94 * G4 - 18 * B4 + 128) >> 8) + 128;

    Y = Y < 16 ? 16 : (Y > 255 ? 255 : Y);
    U = U < 0 ? 0 : (U > 255 ? 255 : U);
    V = V < 0 ? 0 : (V > 255 ? 255 : V);

    indexU = len + index + ((x+1) & ~1);
    indexV = len + +index + ((x+1) & ~1) + 1;
    Device_YUV[indexY + 1] = (unsigned char)Y;
    Device_YUV[indexU] = (unsigned char)U;
    Device_YUV[indexV] = (unsigned char)V;
}

__global__ static void BGR2NV12(unsigned char * Device_BGR,  unsigned char *Device_YUV, int width, int height )
{
    int x = blockIdx.x * (blockDim.x << 1) + (threadIdx.x << 1);
    int y = blockIdx.y * (blockDim.y << 1) + (threadIdx.y << 1);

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

    // step.1 ----------Get R0 Pixels: (B1,G1,R1) & (B2,G2,R2)--------------//
    unsigned char B1 = Device_BGR[index1 + 0];
    unsigned char G1 = Device_BGR[index1 + 1];
    unsigned char R1 = Device_BGR[index1 + 2];

    unsigned char B2 = Device_BGR[index2 + 0];
    unsigned char G2 = Device_BGR[index2 + 1];
    unsigned char R2 = Device_BGR[index2 + 2];

    // step.2 ----------Get R1 Pixels: (B3,G3,R3) & (B4,G4,R4)--------------//
    unsigned char B3 = Device_BGR[index3 + 0];
    unsigned char G3 = Device_BGR[index3 + 1];
    unsigned char R3 = Device_BGR[index3 + 2];

    unsigned char B4 = Device_BGR[index4 + 0];
    unsigned char G4 = Device_BGR[index4 + 1];
    unsigned char R4 = Device_BGR[index4 + 2];

    int Y = ((66 * R1 + 129 * G1 + 25 * B1 + 128) >> 8) + 16;
    int U = ((-38 * R1 - 74 * G1 + 112 * B1 + 128) >> 8) + 128;
    int V = ((112 * R1 - 94 * G1 - 18 * B1 + 128) >> 8) + 128;
    Y = Y < 16 ? 16 : (Y > 255 ? 255 : Y);
    U = U < 0 ? 0 : (U > 255 ? 255 : U);
    V = V < 0 ? 0 : (V > 255 ? 255 : V);

    int len = width*height;
    indexY = y*width + x;
    int index = (y >> 1) * width;
    int indexU = len + index + (x & ~1);
    int indexV = len + +index + (x & ~1) + 1;

    Device_YUV[indexY] = (unsigned char)Y;
    Device_YUV[indexU] = (unsigned char)U;
    Device_YUV[indexV] = (unsigned char)V;

    Y = ((66 * R2 + 129 * G2 + 25 * B2 + 128) >> 8) + 16;
    U = ((-38 * R2 - 74 * G2 + 112 * B2 + 128) >> 8) + 128;
    V = ((112 * R2 - 94 * G2 - 18 * B2 + 128) >> 8) + 128;
    Y = Y < 16 ? 16 : (Y > 255 ? 255 : Y);
    U = U < 0 ? 0 : (U > 255 ? 255 : U);
    V = V < 0 ? 0 : (V > 255 ? 255 : V);

    indexU = len + index + ((x+1) & ~1);
    indexV = len + +index + ((x+1) & ~1) + 1;
    Device_YUV[indexY + 1] = (unsigned char)Y;
    Device_YUV[indexU] = (unsigned char)U;
    Device_YUV[indexV] = (unsigned char)V;

    Y = ((66 * R3 + 129 * G3 + 25 * B3 + 128) >> 8) + 16;
    U = ((-38 * R3 - 74 * G3 + 112 * B3 + 128) >> 8) + 128;
    V = ((112 * R3 - 94 * G3 - 18 * B3 + 128) >> 8) + 128;
    Y = Y < 16 ? 16 : (Y > 255 ? 255 : Y);
    U = U < 0 ? 0 : (U > 255 ? 255 : U);
    V = V < 0 ? 0 : (V > 255 ? 255 : V);

    indexY += width;
    index = ((y +1) >> 1) * width;
    indexU = len + index + (x & ~1);
    indexV = len + +index + (x & ~1) + 1;
    Device_YUV[indexY] = (unsigned char)Y;
    Device_YUV[indexU] = (unsigned char)U;
    Device_YUV[indexV] = (unsigned char)V;

    Y = ((66 * R4 + 129 * G4 + 25 * B4 + 128) >> 8) + 16;
    U = ((-38 * R4 - 74 * G4 + 112 * B4 + 128) >> 8) + 128;
    V = ((112 * R4 - 94 * G4 - 18 * B4 + 128) >> 8) + 128;
    Y = Y < 16 ? 16 : (Y > 255 ? 255 : Y);
    U = U < 0 ? 0 : (U > 255 ? 255 : U);
    V = V < 0 ? 0 : (V > 255 ? 255 : V);

    indexU = len + index + ((x+1) & ~1);
    indexV = len + +index + ((x+1) & ~1) + 1;
    Device_YUV[indexY + 1] = (unsigned char)Y;
    Device_YUV[indexU] = (unsigned char)U;
    Device_YUV[indexV] = (unsigned char)V;
}

int RGBToNV12(unsigned char *Device_RGB ,unsigned char * Device_YUV,int width,int height)
{
    dim3 block(8, 8);
    int gridx = (width + 15)/16;
    int gridy = (height + 15)/16;
    dim3 grid(gridx,gridy);

    RGB2NV12 << <grid, block >> >(Device_RGB, Device_YUV,  width, height);
    return 0;
}

int BGRToNV12(unsigned char *Device_BGR ,unsigned char * Device_YUV,int width,int height)
{
    dim3 block(8, 8);
    int gridx = (width + 15)/16;
    int gridy = (height + 15)/16;
    dim3 grid(gridx,gridy);

    BGR2NV12 << <grid, block >> >(Device_BGR, Device_YUV,  width, height);
    return 0;
}
