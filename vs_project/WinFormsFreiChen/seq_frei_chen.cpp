#pragma once

#include <Windows.h>
#include "image_mat.h"

namespace ffff {
	// ****************************** ORIGINAL SEQUENTIAL CREATE DIRECTION MAP **************************
	void seq_create_map_direction(Bitmap^ image_map, double* angles)
	{
		unsigned int width = image_map->Width;
		unsigned int height = image_map->Height;

		int length = 2;
		int step = 3;

		for (unsigned int y = 0; y < height - 2; y += step)
		{
			for (unsigned int x = 0; x < width - 2; x += step)
			{
				int x1 = x + 1;
				int y1 = y + 1;

				double angle = angles[y1 * width + x1];

				int x2 = x1 + (int)lround(cos(angle) * length);
				int y2 = y1 - (int)lround(sin(angle) * length);

				int dx = abs(x2 - x1);
				int dy = abs(y2 - y1);

				int sx = (x1 < x2) ? 1 : -1;
				int sy = (y1 < y2) ? 1 : -1;

				int error = dx - dy;

				for (;;)
				{
					if (x1 >= 0 && x1 < width && y1 >= 0 && y1 < height)
					{
						image_map->SetPixel(x1, y1, Color::White);
					}

					if (x1 == x2 && y1 == y2)
						break;

					int e2 = 2 * error;

					if (e2 > -dy)
					{
						error -= dy;
						x1 += sx;
					}

					if (e2 < dx)
					{
						error += dx;
						y1 += sy;
					}
				}
			}
		}
	}



	//****************************** ORIGINAL SEQUENTIAL FREI-CHEN OPERATOR **************************
	void seq_operator_frei_chen(Bitmap^ image_src, Bitmap^ image_edge, Bitmap^ image_line, double* angles)
	{
		unsigned int width = image_src->Width;
		unsigned int height = image_src->Height;

		// проход скользящим окном 3x3 по изображению
		for (unsigned int y = 0; y < height - 2; y++)
		{
			for (unsigned int x = 0; x < width - 2; x++)
			{
				float s[9] = { 0.0f };
				float b[9];
				float total_energy = 0.0f;

				// считываем значения пикселей в окне 3x3
				for (int i = 0; i < 3; i++)
				{
					for (int j = 0; j < 3; j++)
					{
						Color pixel = image_src->GetPixel(x + j, y + i);
						float p = pixel.R;
						b[i * 3 + j] = p;
					}
				}

				// свертка с 9 масками
				for (int k = 0; k < 9; k++)
				{
					for (int n = 0; n < 9; n++)
					{
						s[k] += w[k][n] * b[n];
					}

					total_energy += s[k] * s[k];
				}

				float energy_edge = s[0] * s[0] + s[1] * s[1] + s[2] * s[2] + s[3] * s[3];
				float energy_line = s[4] * s[4] + s[5] * s[5] + s[6] * s[6] + s[7] * s[7];

				float F_edge = 0.0f, F_line = 0.0f;

				if (total_energy > MIN_ENERGY)
				{
					F_edge = energy_edge / total_energy;
					F_line = energy_line / total_energy;
				}

				if (F_edge > 1.0f) F_edge = 1.0f;
				if (F_line > 1.0f) F_line = 1.0f;

				int edge = (int)(F_edge * 255.0f);
				int line = (int)(F_line * 255.0f);

				image_edge->SetPixel(x + 1, y + 1, Color::FromArgb(edge, edge, edge));
				image_line->SetPixel(x + 1, y + 1, Color::FromArgb(line, line, line));

				// градиент
				float gx = -s[1];
				float gy = s[0];

				angles[(y + 1) * width + (x + 1)] = atan2f(gy, gx);
			}
		}
	}


}

