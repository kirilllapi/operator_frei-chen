#pragma once

typedef enum
{
	cn_grayscale = 1,
	cn_rgb = 3

} channel;

typedef struct image_mat_structure
{
	unsigned char* data;
	unsigned int width;
	unsigned int height;
	channel cn;

} *image_mat;


image_mat new_image(unsigned int, unsigned int, channel);
void free_image(image_mat);
