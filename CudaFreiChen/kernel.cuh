#ifndef KERNEL
#define KERNEL

int calc(
    const unsigned char* srcImage, unsigned char* dstEdgeImage, 
    unsigned char* dstLineImage,  double* angleImage,  int width, int height,
    float min_energy
);

#endif