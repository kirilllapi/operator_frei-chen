#ifndef KERNEL
#define KERNEL

int cuda_operator_frei_chen(const unsigned char*, unsigned char*, unsigned char*, double*,  int, int, float, int, int, float*);
int cuda_create_map_direction(unsigned char*, double*, int, int, int, int, float*);

#endif