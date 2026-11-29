#pragma once
#include <cmath>
#include <chrono>
#include <omp.h>
#include <Windows.h>

#include "image_mat.h"

namespace $safeprojectname$ {

	using namespace System;
	using namespace System::ComponentModel;
	using namespace System::Collections;
	using namespace System::Windows::Forms;
	using namespace System::Data;
	using namespace System::Drawing;


	#define SQRT2 1.4142135624f
	#define K_G   0.35355339f   // 1/(2*SQRT2)  W1..W4
	#define K_L   0.5f          // 1/2          W5, W6
	#define K_LP  0.16666667f   // 1/6          W7, W8
	#define K_AVG 0.33333333f   // 1/3          W9


	static const float v[9][9] = {

		// W1 - ISOTROPIC AVERAGE GRADIENT
		{
			 K_G * 1.0f,  K_G * SQRT2,  K_G * 1.0f,
			 K_G * 0.0f,  K_G * 0.0f,   K_G * 0.0f,
			-K_G * 1.0f, -K_G * SQRT2, -K_G * 1.0f
		},

		// W2 - ISOTROPIC AVERAGE GRADIENT
		{
			K_G * 1.0f,    K_G * 0.0f, -K_G * 1.0f,
			K_G * SQRT2,   K_G * 0.0f, -K_G * SQRT2,
			K_G * 1.0f,    K_G * 0.0f, -K_G * 1.0f
		},

		// W3 - Ripple operator
		{
			 K_G * 0.0f,   -K_G * 1.0f,  K_G * SQRT2,
			 K_G * 1.0f,    K_G * 0.0f, -K_G * 1.0f,
			-K_G * SQRT2,   K_G * 1.0f,  K_G * 0.0f
		},

		// W4 - Ripple operator
		{
			 K_G * SQRT2,  -K_G * 1.0f,  K_G * 0.0f,
			-K_G * 1.0f,    K_G * 0.0f,  K_G * 1.0f,
			 K_G * 0.0f,    K_G * 1.0f, -K_G * SQRT2
		},

		// W5 - Line
		{
			 K_L * 0.0f,  K_L * 1.0f,  K_L * 0.0f,
			-K_L * 1.0f,  K_L * 0.0f, -K_L * 1.0f,
			 K_L * 0.0f,  K_L * 1.0f,  K_L * 0.0f
		},

		// W6 - Line
		{
			-K_L * 1.0f,  K_L * 0.0f,  K_L * 1.0f,
			 K_L * 0.0f,  K_L * 0.0f,  K_L * 0.0f,
			 K_L * 1.0f,  K_L * 0.0f, -K_L * 1.0f
		},

		// W7 - Discrete Laplacian
		{
			 K_LP * 1.0f, -K_LP * 2.0f,  K_LP * 1.0f,
			-K_LP * 2.0f,  K_LP * 4.0f, -K_LP * 2.0f,
			 K_LP * 1.0f, -K_LP * 2.0f,  K_LP * 1.0f
		},

		// W8 - Discrete Laplacian
		{
			-K_LP * 2.0f,  K_LP * 1.0f, -K_LP * 2.0f,
			 K_LP * 1.0f,  K_LP * 4.0f,  K_LP * 1.0f,
			-K_LP * 2.0f,  K_LP * 1.0f, -K_LP * 2.0f
		},

		// W9 - Average
		{
			K_AVG * 1.0f, K_AVG * 1.0f, K_AVG * 1.0f,
			K_AVG * 1.0f, K_AVG * 1.0f, K_AVG * 1.0f,
			K_AVG * 1.0f, K_AVG * 1.0f, K_AVG * 1.0f
		}
	};

	struct frei_chen_data
	{
		const unsigned char* image_src;
		unsigned char* image_edge;
		unsigned char* image_line;
		double* angle;

		unsigned int width;
		unsigned int height;

		float min_energy;

		int threads_x;
		int threads_y;

		float* timerValueGPU;
	};


	struct information_device_data
	{
		int threads_x;
		int threads_y;
		int max_threads_per_block;
	};

	struct map_direction_data
	{
		unsigned char* image_src;
		double* angles;
		unsigned int width;
		unsigned int height;

		int threads_x;
		int threads_y;

		float* timerValueGPU;
	};

	/// <summary>
	/// Summary for MyForm
	/// </summary>
	public ref class MyForm : public System::Windows::Forms::Form
	{
	public:
		MyForm(void)
		{
			InitializeComponent();
			//
			//TODO: Add the constructor code here
			//
		}

	protected:
		/// <summary>
		/// Clean up any resources being used.
		/// </summary>
		~MyForm()
		{
			if (components)
			{
				delete components;
			}
		}
	private: System::Windows::Forms::Label^ minEnergyLabel;
	protected:

	protected:
	private: System::Windows::Forms::TextBox^ textBox1;

	private: System::Windows::Forms::Label^ label7;

	private: System::Windows::Forms::Label^ label8;
	private: System::Windows::Forms::ComboBox^ SchedOperOmpComboBox;

	private: System::Windows::Forms::ComboBox^ NumThreadsOperOmpComboBox;

	private: System::Windows::Forms::NumericUpDown^ chunkOperOmpNumericUpDown;





	private: System::Windows::Forms::Label^ label9;
	private: System::Windows::Forms::Label^ resultsLabel;

	private: System::Windows::Forms::Panel^ panel1;
	private: System::Windows::Forms::Panel^ panel2;
	private: System::Windows::Forms::Label^ originalAlghoritmLabel;

	private: System::Windows::Forms::Panel^ panel3;
	private: System::Windows::Forms::Label^ OMPAlghoritmLabel;

	private: System::Windows::Forms::PictureBox^ imageMapPictureBox;
	private: System::Windows::Forms::Label^ mapLabel;


	private: System::Windows::Forms::Panel^ panel4;

	private: System::Windows::Forms::Label^ label15;
	private: System::Windows::Forms::Label^ label14;
	private: System::Windows::Forms::Label^ label17;
	private: System::Windows::Forms::Label^ label16;
	private: System::Windows::Forms::Label^ label19;
	private: System::Windows::Forms::ComboBox^ NumThreadsMapOmpComboBox;


	private: System::Windows::Forms::ComboBox^ SchedMapOmpComboBox;




	private: System::Windows::Forms::Label^ label18;
	private: System::Windows::Forms::Label^ label20;
	private: System::Windows::Forms::NumericUpDown^ chunkMapOmpNumericUpDown;
	private: System::Windows::Forms::Button^ Calculate_Sequential;
	private: System::Windows::Forms::Label^ threadsXOperCudaLabel;
	private: System::Windows::Forms::NumericUpDown^ threadsYOperCudaNumericUpDown;






	private: System::Windows::Forms::Label^ threadsYOperCudaLabel;
	private: System::Windows::Forms::NumericUpDown^ threadsXOperCudaNumericUpDown;
	private: System::Windows::Forms::NumericUpDown^ threadsXMapCudaNumericUpDown;






	private: System::Windows::Forms::Label^ threadsXMapCudaLabel;
	private: System::Windows::Forms::NumericUpDown^ threadsYMapCudaNumericUpDown;



	private: System::Windows::Forms::Label^ threadsYMapCudaLabel;
	private: System::Windows::Forms::Label^ totalThreadsLabel;
	private: System::Windows::Forms::Label^ maxThreadsLabel;
	private: System::Windows::Forms::Label^ totalThreadsForImageLabel;
	private: System::Windows::Forms::Label^ totalBlocksForImageLabel;
	private: System::Windows::Forms::Label^ totalThreadsMapLabel;
private: System::Windows::Forms::Label^ totalBlocksForImageMapLabel;
private: System::Windows::Forms::Label^ totalThreadsForImageMapLabel;













	///////////////////////////////////////////// ALGORITHM ////////////////////////////////////////////
	private:
		float MIN_ENERGY = 800.0f;


		   // ****************************** ORIGINAL SEQUENTIAL CREATE DIRECTION MAP **************************
	private: void seq_create_map_direction(Bitmap^ image_map, double* angle_frei_chen)
	{
		unsigned int width = image_map->Width;
		unsigned int height = image_map->Height;

		int length = 2;
		int step = 3;

		for (unsigned int x = 0; x < width - 2; x += step)
		{
			for (unsigned int y = 0; y < height - 2; y += step)
			{
				int x1 = (int)x + 1;
				int y1 = (int)y + 1;

				double angle = angle_frei_chen[y1 * width + x1];

				int x2 = x1 + (int)(cos(angle) * length);
				int y2 = y1 - (int)(sin(angle) * length);

				int dx = abs(x2 - x1);
				int dy = abs(y2 - y1);

				int sx = (x1 < x2) ? 1 : -1;
				int sy = (y1 < y2) ? 1 : -1;

				int error = dx - dy;

				int width = (int)image_map->Width;
				int height = (int)image_map->Height;

				for (;;)
				{
					if (x1 >= 0 && x1 < width &&
						y1 >= 0 && y1 < height)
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
	private: void seq_operator_frei_chen(Bitmap^ image_src, Bitmap^ image_dst_edge, Bitmap^ image_dst_line, double* angle_frei_chen)
	{
		unsigned int width = image_src->Width;
		unsigned int height = image_src->Height;

		for (unsigned int y = 0; y < height - 2; y++)
		{
			for (unsigned int x = 0; x < width - 2; x++)
			{
				float s[9] = { 0.0f };
				float b[9];
				float total_energy = 0.0f;

				// окно 3x3 читаем один раз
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
						s[k] += v[k][n] * b[n];
					}

					total_energy += s[k] * s[k];
				}

				float energy_edge = s[0] * s[0] + s[1] * s[1] + s[2] * s[2] + s[3] * s[3];
				float energy_line = s[4] * s[4] + s[5] * s[5] + s[6] * s[6] + s[7] * s[7];

				float stat_edge = 0.0f, stat_line = 0.0f;

				if (total_energy > MIN_ENERGY)
				{
					stat_edge = energy_edge / total_energy;
					stat_line = energy_line / total_energy;
				}

				if (stat_edge > 1.0f) stat_edge = 1.0f;
				if (stat_line > 1.0f) stat_line = 1.0f;

				int edge = (int)(stat_edge * 255.0f);
				int line = (int)(stat_line * 255.0f);

				image_dst_edge->SetPixel(x + 1, y + 1, Color::FromArgb(edge, edge, edge));
				image_dst_line->SetPixel(x + 1, y + 1, Color::FromArgb(line, line, line));

				// градиент
				float gx = -s[1];
				float gy = s[0];

				angle_frei_chen[(y + 1) * width + (x + 1)] = atan2f(gy, gx);
			}
		}
	}






		// ****************************** PARALLEL CREATE DIRECTION MAP **************************
	private: double omp_create_map_direction(Bitmap^ image_map, double* angle_frei_chen)
	{
		unsigned int width = image_map->Width;
		unsigned int height = image_map->Height;

		int length = 2;
		int step = 3;

		int count_x = ((int)width - 2 + step - 1) / step;
		int count_y = ((int)height - 2 + step - 1) / step;

		int total_lines = count_x * count_y;

		image_mat image_map_mat = new_image(width, height, cn_grayscale);

		int chank_size = (int)chunkMapOmpNumericUpDown->Value;
		int num_threads = Convert::ToInt32(NumThreadsMapOmpComboBox->SelectedItem);

		if (SchedMapOmpComboBox->SelectedIndex == 0)
		{
			#pragma omp parallel num_threads(num_threads)
			{
				#pragma omp for schedule(static, chank_size)
				for (int p = 0; p < total_lines; p++)
				{
					int x = (p / count_y) * step;
					int y = (p % count_y) * step;

					int x1 = x + 1;
					int y1 = y + 1;


					int x2 = x1 + (int)(cos(angle_frei_chen[y1 * width + x1]) * length);
					int y2 = y1 - (int)(sin(angle_frei_chen[y1 * width + x1]) * length);

					int dx = abs(x2 - x1);
					int dy = abs(y2 - y1);

					int sx = (x1 < x2) ? 1 : -1;
					int sy = (y1 < y2) ? 1 : -1;

					int error = dx - dy;

					for (;;)
					{
						if (x1 >= 0 && x1 < (int)width && y1 >= 0 && y1 < (int)height)
						{
							image_map_mat->data[y1 * width + x1] = 255;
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
		else if (SchedMapOmpComboBox->SelectedIndex == 1)
		{
			#pragma omp parallel num_threads(num_threads)
			{
				#pragma omp for schedule(guided, chank_size)
				for (int p = 0; p < total_lines; p++)
				{
					int x = (p / count_y) * step;
					int y = (p % count_y) * step;

					int x1 = x + 1;
					int y1 = y + 1;


					int x2 = x1 + (int)(cos(angle_frei_chen[y1 * width + x1]) * length);
					int y2 = y1 - (int)(sin(angle_frei_chen[y1 * width + x1]) * length);

					int dx = abs(x2 - x1);
					int dy = abs(y2 - y1);

					int sx = (x1 < x2) ? 1 : -1;
					int sy = (y1 < y2) ? 1 : -1;

					int error = dx - dy;

					for (;;)
					{
						if (x1 >= 0 && x1 < (int)width && y1 >= 0 && y1 < (int)height)
						{
							image_map_mat->data[y1 * width + x1] = 255;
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
		else if (SchedMapOmpComboBox->SelectedIndex == 2)
		{
			#pragma omp parallel num_threads(num_threads)
			{
				#pragma omp for schedule(dynamic, chank_size)
				for (int p = 0; p < total_lines; p++)
				{
					int x = (p / count_y) * step;
					int y = (p % count_y) * step;

					int x1 = x + 1;
					int y1 = y + 1;


					int x2 = x1 + (int)(cos(angle_frei_chen[y1 * width + x1]) * length);
					int y2 = y1 - (int)(sin(angle_frei_chen[y1 * width + x1]) * length);

					int dx = abs(x2 - x1);
					int dy = abs(y2 - y1);

					int sx = (x1 < x2) ? 1 : -1;
					int sy = (y1 < y2) ? 1 : -1;

					int error = dx - dy;

					for (;;)
					{
						if (x1 >= 0 && x1 < (int)width && y1 >= 0 && y1 < (int)height)
						{
							image_map_mat->data[y1 * width + x1] = 255;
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


		auto start = std::chrono::high_resolution_clock::now();
	
		// Переносим результат в Bitmap
		for (unsigned int y = 0; y < height; y++)
		{
			for (unsigned int x = 0; x < width; x++)
			{
				int pixel_value = (int)image_map_mat->data[y * width + x];
				image_map->SetPixel(x, y, Color::FromArgb(pixel_value, pixel_value, pixel_value));
			}
		}

		auto end = std::chrono::high_resolution_clock::now();
		double time = std::chrono::duration<double, std::milli>(end - start).count();

		label17->Text = "Bitmap transfer (direction map) time: " + System::String::Format("{0:F4}", time / 1000.0) + " s";

		free_image(image_map_mat);

		return time;
	}


	//****************************** PARALLEL OMP FREI-CHEN OPERATOR **************************
	private: double omp_operator_frei_chen(Bitmap^ image_src, Bitmap^ image_dst_edge, Bitmap^ image_dst_line, double* angle_frei_chen)
	{
		unsigned int width = image_src->Width;
		unsigned int height = image_src->Height;

		image_mat image_src_mat = new_image(width, height, cn_grayscale);
		image_mat image_dst_edge_mat = new_image(width, height, cn_grayscale);
		image_mat image_dst_line_mat = new_image(width, height, cn_grayscale);

		for (unsigned int y = 0; y < height; y++)
		{
			for (unsigned int x = 0; x < width; x++)
			{
				image_src_mat->data[y * width + x] = (unsigned char)image_src->GetPixel(x, y).R;
			}
		}

		int chank_size = (int)chunkOperOmpNumericUpDown->Value;
		int num_threads = Convert::ToInt32(NumThreadsOperOmpComboBox->SelectedItem);

		if (SchedOperOmpComboBox->SelectedIndex == 0)
		{ 
			int total_pixels = (height - 2) * (width - 2);

			#pragma omp parallel num_threads(num_threads)
			{
				#pragma omp for schedule(static, chank_size)
				for (int p = 0; p < total_pixels; p++)
				{
					int y = p / (width - 2);
					int x = p % (width - 2);

					float s[9] = { 0.0f };
					float b[9];
					float total_energy = 0.0f;

					for (int i = 0; i < 3; i++)
					{
						for (int j = 0; j < 3; j++)
						{
							b[i * 3 + j] = (float)image_src_mat->data[(y + i) * width + (x + j)];
						}
					}

					// свертка с 9 масками
					for (int k = 0; k < 9; k++)
					{
						for (int n = 0; n < 9; n++)
						{
							s[k] += v[k][n] * b[n];
						}

						total_energy += s[k] * s[k];
					}

					float energy_edge = s[0] * s[0] + s[1] * s[1] + s[2] * s[2] + s[3] * s[3];
					float energy_line = s[4] * s[4] + s[5] * s[5] + s[6] * s[6] + s[7] * s[7];

					float stat_edge = 0.0f, stat_line = 0.0f;

					if (total_energy > MIN_ENERGY)
					{
						stat_edge = energy_edge / total_energy;
						stat_line = energy_line / total_energy;
					}

					if (stat_edge > 1.0f) stat_edge = 1.0f;
					if (stat_line > 1.0f) stat_line = 1.0f;

					image_dst_edge_mat->data[y * width + x] = (int)(stat_edge * 255.0f);
					image_dst_line_mat->data[y * width + x] = (int)(stat_line * 255.0f);

					// градиент
					float gx = -s[1];
					float gy = s[0];

					angle_frei_chen[(y + 1) * width + (x + 1)] = atan2f(gy, gx);
				}
			}
		}
		else if (SchedOperOmpComboBox->SelectedIndex == 1)
		{
			int total_pixels = (height - 2) * (width - 2);

			#pragma omp parallel num_threads(num_threads)
			{
				#pragma omp for schedule(guided, chank_size)
				for (int p = 0; p < total_pixels; p++)
				{
					int y = p / (width - 2);
					int x = p % (width - 2);

					float s[9] = { 0.0f };
					float b[9];
					float total_energy = 0.0f;

					for (int i = 0; i < 3; i++)
					{
						for (int j = 0; j < 3; j++)
						{
							b[i * 3 + j] = (float)image_src_mat->data[(y + i) * width + (x + j)];
						}
					}

					// свертка с 9 масками
					for (int k = 0; k < 9; k++)
					{
						for (int n = 0; n < 9; n++)
						{
							s[k] += v[k][n] * b[n];
						}

						total_energy += s[k] * s[k];
					}

					float energy_edge = s[0] * s[0] + s[1] * s[1] + s[2] * s[2] + s[3] * s[3];
					float energy_line = s[4] * s[4] + s[5] * s[5] + s[6] * s[6] + s[7] * s[7];

					float stat_edge = 0.0f, stat_line = 0.0f;

					if (total_energy > MIN_ENERGY)
					{
						stat_edge = energy_edge / total_energy;
						stat_line = energy_line / total_energy;
					}

					if (stat_edge > 1.0f) stat_edge = 1.0f;
					if (stat_line > 1.0f) stat_line = 1.0f;
					
					image_dst_edge_mat->data[y * width + x] = (int)(stat_edge * 255.0f);
					image_dst_line_mat->data[y * width + x] = (int)(stat_line * 255.0f);

					// градиент
					float gx = -s[1];
					float gy = s[0];

					angle_frei_chen[(y + 1) * width + (x + 1)] = atan2f(gy, gx);
				}
			}
		}
		else if (SchedOperOmpComboBox->SelectedIndex == 2)
		{
			int total_pixels = (height - 2) * (width - 2);

			#pragma omp parallel num_threads(num_threads)
			{
				#pragma omp for schedule(dynamic, chank_size)
				for (int p = 0; p < total_pixels; p++)
				{
					int y = p / (width - 2);
					int x = p % (width - 2);

					float s[9] = { 0.0f };
					float b[9];
					float total_energy = 0.0f;

					for (int i = 0; i < 3; i++)
					{
						for (int j = 0; j < 3; j++)
						{
							b[i * 3 + j] = (float)image_src_mat->data[(y + i) * width + (x + j)];
						}
					}

					// свертка с 9 масками
					for (int k = 0; k < 9; k++)
					{
						for (int n = 0; n < 9; n++)
						{
							s[k] += v[k][n] * b[n];
						}

						total_energy += s[k] * s[k];
					}

					float energy_edge = s[0] * s[0] + s[1] * s[1] + s[2] * s[2] + s[3] * s[3];
					float energy_line = s[4] * s[4] + s[5] * s[5] + s[6] * s[6] + s[7] * s[7];

					float stat_edge = 0.0f, stat_line = 0.0f;

					if (total_energy > MIN_ENERGY)
					{
						stat_edge = energy_edge / total_energy;
						stat_line = energy_line / total_energy;
					}

					if (stat_edge > 1.0f) stat_edge = 1.0f;
					if (stat_line > 1.0f) stat_line = 1.0f;

					image_dst_edge_mat->data[y * width + x] = (int)(stat_edge * 255.0f);
					image_dst_line_mat->data[y * width + x] = (int)(stat_line * 255.0f);

					// градиент
					float gx = -s[1];
					float gy = s[0];

					angle_frei_chen[(y + 1) * width + (x + 1)] = atan2f(gy, gx);
				}
			}
		}

		auto start = std::chrono::high_resolution_clock::now();
		for (unsigned int y = 0; y < height; y++)
		{
			for (unsigned int x = 0; x < width; x++)
			{
				int pixel_value_edge = (int)image_dst_edge_mat->data[y * width + x];
				int pixel_value_line = (int)image_dst_line_mat->data[y * width + x];

				image_dst_edge->SetPixel(x, y, Color::FromArgb(pixel_value_edge, pixel_value_edge, pixel_value_edge));
				image_dst_line->SetPixel(x, y, Color::FromArgb(pixel_value_line, pixel_value_line, pixel_value_line));
			}
		}
		auto end = std::chrono::high_resolution_clock::now();
		double time = std::chrono::duration<double, std::milli>(end - start).count();

		label14->Text = "Bitmap transfer (operator) time: " + System::String::Format("{0:F4}", time / 1000.0) + " s";

		free_image(image_src_mat);
		free_image(image_dst_edge_mat);
		free_image(image_dst_line_mat);

		return time;
	}




	private: float cuda_create_map_direction(Bitmap^ image_map, double* angle_frei_chen)
	{
		unsigned int height = image_map->Height;
		unsigned int width = image_map->Width;

		image_mat image_map_mat = new_image(width, height, cn_grayscale);

		float timerValueGPU;
		map_direction_data map_data = { image_map_mat->data, angle_frei_chen, width, height, (int)threadsXMapCudaNumericUpDown->Value, (int)threadsYMapCudaNumericUpDown->Value, &timerValueGPU };
		
		HMODULE hDLL = LoadLibrary(L".\\CUDAFreiChenOperator.dll");
		if (hDLL == NULL)
		{
			MessageBox::Show("Cannot load CudaFreiChen.dll!");
			return 0.0;
		}

		typedef map_direction_data* (__cdecl* cuda_function)(map_direction_data*);
		cuda_function run_cuda = (cuda_function)GetProcAddress(hDLL, "calculate_map_direction");
		if (run_cuda == NULL)
		{
			FreeLibrary(hDLL);
			MessageBox::Show("Cannot find calculate_map_direction!");
			return 0.0;
		}

		//////////////////////////////////////////
		map_direction_data* result = run_cuda(&map_data);
		//////////////////////////////////////////

		if (result == nullptr)
		{
			FreeLibrary(hDLL);
			MessageBox::Show("CUDA calculation error!");
			return 0.0;
		}

		FreeLibrary(hDLL);


		// Переносим результат в Bitmap
		for (unsigned int y = 0; y < height; y++)
		{
			for (unsigned int x = 0; x < width; x++)
			{
				int pixel_value = (int)image_map_mat->data[y * width + x];
				image_map->SetPixel(x, y, Color::FromArgb(pixel_value, pixel_value, pixel_value));
			}
		}

		free_image(image_map_mat);

		return timerValueGPU;
	}
	


	//****************************** PARALLEL CUDA FREI-CHEN OPERATOR **************************
	private: float cuda_operator_frei_chen(Bitmap^ image_src, Bitmap^ image_dst_edge, Bitmap^ image_dst_line, double* angle_frei_chen)
	{
		unsigned int width = image_src->Width;
		unsigned int height = image_src->Height;

		image_mat image_src_mat = new_image(width, height, cn_grayscale);
		image_mat image_dst_edge_mat = new_image(width, height, cn_grayscale);
		image_mat image_dst_line_mat = new_image(width, height, cn_grayscale);

		for (unsigned int y = 0; y < height; y++)
		{
			for (unsigned int x = 0; x < width; x++)
			{
				image_src_mat->data[y * width + x] = (unsigned char)image_src->GetPixel(x, y).R;
			}
		}

		float timerValueGPU;

		frei_chen_data operator_data = { image_src_mat->data, image_dst_edge_mat->data, image_dst_line_mat->data, angle_frei_chen, width, height, MIN_ENERGY, (int)threadsXOperCudaNumericUpDown->Value, (int)threadsYOperCudaNumericUpDown->Value, &timerValueGPU };

		HMODULE hDLL = LoadLibrary(L".\\CUDAFreiChenOperator.dll");
		if (hDLL == NULL)
		{
			MessageBox::Show("Cannot load CudaFreiChen.dll!");
			return 0.0;
		}

		// Получаем адрес функции
		typedef frei_chen_data* (__cdecl* cuda_function)(frei_chen_data*);
		cuda_function run_cuda = (cuda_function)GetProcAddress(hDLL, "calculate_frei_chen");
		if (run_cuda == NULL)
		{
			FreeLibrary(hDLL);
			MessageBox::Show("Cannot find calculate_frei_chen!");
			return 0.0;
		}

		//////////////////////////////////////////
		frei_chen_data* result = run_cuda(&operator_data);
		//////////////////////////////////////////

		if (result == nullptr)
		{
			FreeLibrary(hDLL);
			MessageBox::Show("CUDA calculation error!");
			return 0.0;
		}

		FreeLibrary(hDLL);

		for (unsigned int y = 0; y < height; y++)
		{
			for (unsigned int x = 0; x < width; x++)
			{
				int pixel_value_edge = result->image_edge[y * width + x];
				int pixel_value_line = result->image_line[y * width + x];

				image_dst_edge->SetPixel(x, y, Color::FromArgb(pixel_value_edge, pixel_value_edge, pixel_value_edge));
				image_dst_line->SetPixel(x, y, Color::FromArgb(pixel_value_line, pixel_value_line, pixel_value_line));
			}
		}

		free_image(image_src_mat);
		free_image(image_dst_edge_mat);
		free_image(image_dst_line_mat);

		return timerValueGPU;
	}



	private: System::Windows::Forms::MenuStrip^ menuStrip1;
	protected:
	private: System::Windows::Forms::ToolStripMenuItem^ fileToolStripMenuItem;
	private: System::Windows::Forms::ToolStripMenuItem^ openToolStripMenuItem;
	private: System::Windows::Forms::ToolStripMenuItem^ saveToolStripMenuItem;

	private: System::Windows::Forms::OpenFileDialog^ openFileDialog1;
	private: System::Windows::Forms::SaveFileDialog^ saveFileDialog1;
	private: System::Windows::Forms::PictureBox^ imageOriginalPictureBox;

	private: System::Windows::Forms::PictureBox^ imageEdgePictureBox;
	private: System::Windows::Forms::PictureBox^ imageLinePictureBox;
	private: System::Windows::Forms::Label^ orignalImageLabel;
	private: System::Windows::Forms::Label^ edgesLabel;
	private: System::Windows::Forms::Label^ linesLabel;

	private: System::Windows::Forms::Button^ Calculate_OMP;
	private: System::Windows::Forms::Button^ Calculate_CUDA;
	private: System::Windows::Forms::Label^ timeOriginalOperLabel;
	private: System::Windows::Forms::Label^ timeOMPOperLabel;
	private: System::Windows::Forms::Label^ timeCUDAOperLabel;




	private:
		/// <summary>
		/// Required designer variable.
		/// </summary>
		System::ComponentModel::Container ^components;

#pragma region Windows Form Designer generated code
		/// <summary>
		/// Required method for Designer support - do not modify
		/// the contents of this method with the code editor.
		/// </summary>
		void InitializeComponent(void)
		{
			this->menuStrip1 = (gcnew System::Windows::Forms::MenuStrip());
			this->fileToolStripMenuItem = (gcnew System::Windows::Forms::ToolStripMenuItem());
			this->openToolStripMenuItem = (gcnew System::Windows::Forms::ToolStripMenuItem());
			this->saveToolStripMenuItem = (gcnew System::Windows::Forms::ToolStripMenuItem());
			this->openFileDialog1 = (gcnew System::Windows::Forms::OpenFileDialog());
			this->saveFileDialog1 = (gcnew System::Windows::Forms::SaveFileDialog());
			this->imageOriginalPictureBox = (gcnew System::Windows::Forms::PictureBox());
			this->imageEdgePictureBox = (gcnew System::Windows::Forms::PictureBox());
			this->imageLinePictureBox = (gcnew System::Windows::Forms::PictureBox());
			this->orignalImageLabel = (gcnew System::Windows::Forms::Label());
			this->edgesLabel = (gcnew System::Windows::Forms::Label());
			this->linesLabel = (gcnew System::Windows::Forms::Label());
			this->Calculate_OMP = (gcnew System::Windows::Forms::Button());
			this->Calculate_CUDA = (gcnew System::Windows::Forms::Button());
			this->timeOriginalOperLabel = (gcnew System::Windows::Forms::Label());
			this->timeOMPOperLabel = (gcnew System::Windows::Forms::Label());
			this->timeCUDAOperLabel = (gcnew System::Windows::Forms::Label());
			this->minEnergyLabel = (gcnew System::Windows::Forms::Label());
			this->textBox1 = (gcnew System::Windows::Forms::TextBox());
			this->label7 = (gcnew System::Windows::Forms::Label());
			this->label8 = (gcnew System::Windows::Forms::Label());
			this->SchedOperOmpComboBox = (gcnew System::Windows::Forms::ComboBox());
			this->NumThreadsOperOmpComboBox = (gcnew System::Windows::Forms::ComboBox());
			this->chunkOperOmpNumericUpDown = (gcnew System::Windows::Forms::NumericUpDown());
			this->label9 = (gcnew System::Windows::Forms::Label());
			this->resultsLabel = (gcnew System::Windows::Forms::Label());
			this->panel1 = (gcnew System::Windows::Forms::Panel());
			this->label17 = (gcnew System::Windows::Forms::Label());
			this->label14 = (gcnew System::Windows::Forms::Label());
			this->panel2 = (gcnew System::Windows::Forms::Panel());
			this->Calculate_Sequential = (gcnew System::Windows::Forms::Button());
			this->originalAlghoritmLabel = (gcnew System::Windows::Forms::Label());
			this->panel3 = (gcnew System::Windows::Forms::Panel());
			this->label20 = (gcnew System::Windows::Forms::Label());
			this->chunkMapOmpNumericUpDown = (gcnew System::Windows::Forms::NumericUpDown());
			this->label19 = (gcnew System::Windows::Forms::Label());
			this->NumThreadsMapOmpComboBox = (gcnew System::Windows::Forms::ComboBox());
			this->SchedMapOmpComboBox = (gcnew System::Windows::Forms::ComboBox());
			this->label18 = (gcnew System::Windows::Forms::Label());
			this->OMPAlghoritmLabel = (gcnew System::Windows::Forms::Label());
			this->imageMapPictureBox = (gcnew System::Windows::Forms::PictureBox());
			this->mapLabel = (gcnew System::Windows::Forms::Label());
			this->panel4 = (gcnew System::Windows::Forms::Panel());
			this->totalBlocksForImageMapLabel = (gcnew System::Windows::Forms::Label());
			this->totalThreadsForImageMapLabel = (gcnew System::Windows::Forms::Label());
			this->totalThreadsMapLabel = (gcnew System::Windows::Forms::Label());
			this->totalBlocksForImageLabel = (gcnew System::Windows::Forms::Label());
			this->totalThreadsForImageLabel = (gcnew System::Windows::Forms::Label());
			this->totalThreadsLabel = (gcnew System::Windows::Forms::Label());
			this->maxThreadsLabel = (gcnew System::Windows::Forms::Label());
			this->threadsYMapCudaNumericUpDown = (gcnew System::Windows::Forms::NumericUpDown());
			this->threadsYMapCudaLabel = (gcnew System::Windows::Forms::Label());
			this->threadsXMapCudaNumericUpDown = (gcnew System::Windows::Forms::NumericUpDown());
			this->threadsXMapCudaLabel = (gcnew System::Windows::Forms::Label());
			this->threadsYOperCudaNumericUpDown = (gcnew System::Windows::Forms::NumericUpDown());
			this->threadsYOperCudaLabel = (gcnew System::Windows::Forms::Label());
			this->threadsXOperCudaNumericUpDown = (gcnew System::Windows::Forms::NumericUpDown());
			this->threadsXOperCudaLabel = (gcnew System::Windows::Forms::Label());
			this->label15 = (gcnew System::Windows::Forms::Label());
			this->label16 = (gcnew System::Windows::Forms::Label());
			this->menuStrip1->SuspendLayout();
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->imageOriginalPictureBox))->BeginInit();
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->imageEdgePictureBox))->BeginInit();
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->imageLinePictureBox))->BeginInit();
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->chunkOperOmpNumericUpDown))->BeginInit();
			this->panel1->SuspendLayout();
			this->panel2->SuspendLayout();
			this->panel3->SuspendLayout();
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->chunkMapOmpNumericUpDown))->BeginInit();
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->imageMapPictureBox))->BeginInit();
			this->panel4->SuspendLayout();
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->threadsYMapCudaNumericUpDown))->BeginInit();
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->threadsXMapCudaNumericUpDown))->BeginInit();
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->threadsYOperCudaNumericUpDown))->BeginInit();
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->threadsXOperCudaNumericUpDown))->BeginInit();
			this->SuspendLayout();
			// 
			// menuStrip1
			// 
			this->menuStrip1->Items->AddRange(gcnew cli::array< System::Windows::Forms::ToolStripItem^  >(1) { this->fileToolStripMenuItem });
			this->menuStrip1->Location = System::Drawing::Point(0, 0);
			this->menuStrip1->Name = L"menuStrip1";
			this->menuStrip1->Size = System::Drawing::Size(1718, 24);
			this->menuStrip1->TabIndex = 0;
			this->menuStrip1->Text = L"menuStrip1";
			this->menuStrip1->ItemClicked += gcnew System::Windows::Forms::ToolStripItemClickedEventHandler(this, &MyForm::menuStrip1_ItemClicked);
			// 
			// fileToolStripMenuItem
			// 
			this->fileToolStripMenuItem->DropDownItems->AddRange(gcnew cli::array< System::Windows::Forms::ToolStripItem^  >(2) {
				this->openToolStripMenuItem,
					this->saveToolStripMenuItem
			});
			this->fileToolStripMenuItem->Name = L"fileToolStripMenuItem";
			this->fileToolStripMenuItem->Size = System::Drawing::Size(37, 20);
			this->fileToolStripMenuItem->Text = L"File";
			// 
			// openToolStripMenuItem
			// 
			this->openToolStripMenuItem->Name = L"openToolStripMenuItem";
			this->openToolStripMenuItem->Size = System::Drawing::Size(180, 22);
			this->openToolStripMenuItem->Text = L"Open";
			this->openToolStripMenuItem->Click += gcnew System::EventHandler(this, &MyForm::openToolStripMenuItem_Click);
			// 
			// saveToolStripMenuItem
			// 
			this->saveToolStripMenuItem->Name = L"saveToolStripMenuItem";
			this->saveToolStripMenuItem->Size = System::Drawing::Size(180, 22);
			this->saveToolStripMenuItem->Text = L"Save";
			this->saveToolStripMenuItem->Click += gcnew System::EventHandler(this, &MyForm::saveToolStripMenuItem_Click);
			// 
			// openFileDialog1
			// 
			this->openFileDialog1->FileName = L"openFileDialog1";
			// 
			// imageOriginalPictureBox
			// 
			this->imageOriginalPictureBox->BorderStyle = System::Windows::Forms::BorderStyle::FixedSingle;
			this->imageOriginalPictureBox->Location = System::Drawing::Point(12, 50);
			this->imageOriginalPictureBox->Name = L"imageOriginalPictureBox";
			this->imageOriginalPictureBox->Size = System::Drawing::Size(562, 392);
			this->imageOriginalPictureBox->SizeMode = System::Windows::Forms::PictureBoxSizeMode::Zoom;
			this->imageOriginalPictureBox->TabIndex = 1;
			this->imageOriginalPictureBox->TabStop = false;
			// 
			// imageEdgePictureBox
			// 
			this->imageEdgePictureBox->BorderStyle = System::Windows::Forms::BorderStyle::FixedSingle;
			this->imageEdgePictureBox->Location = System::Drawing::Point(580, 50);
			this->imageEdgePictureBox->Name = L"imageEdgePictureBox";
			this->imageEdgePictureBox->Size = System::Drawing::Size(562, 392);
			this->imageEdgePictureBox->SizeMode = System::Windows::Forms::PictureBoxSizeMode::Zoom;
			this->imageEdgePictureBox->TabIndex = 2;
			this->imageEdgePictureBox->TabStop = false;
			// 
			// imageLinePictureBox
			// 
			this->imageLinePictureBox->BorderStyle = System::Windows::Forms::BorderStyle::FixedSingle;
			this->imageLinePictureBox->Location = System::Drawing::Point(1148, 50);
			this->imageLinePictureBox->Name = L"imageLinePictureBox";
			this->imageLinePictureBox->Size = System::Drawing::Size(562, 392);
			this->imageLinePictureBox->SizeMode = System::Windows::Forms::PictureBoxSizeMode::Zoom;
			this->imageLinePictureBox->TabIndex = 3;
			this->imageLinePictureBox->TabStop = false;
			// 
			// orignalImageLabel
			// 
			this->orignalImageLabel->AutoSize = true;
			this->orignalImageLabel->Location = System::Drawing::Point(12, 34);
			this->orignalImageLabel->Name = L"orignalImageLabel";
			this->orignalImageLabel->Size = System::Drawing::Size(72, 13);
			this->orignalImageLabel->TabIndex = 4;
			this->orignalImageLabel->Text = L"Orignal Image";
			// 
			// edgesLabel
			// 
			this->edgesLabel->AutoSize = true;
			this->edgesLabel->Location = System::Drawing::Point(577, 34);
			this->edgesLabel->Name = L"edgesLabel";
			this->edgesLabel->Size = System::Drawing::Size(37, 13);
			this->edgesLabel->TabIndex = 5;
			this->edgesLabel->Text = L"Edges";
			// 
			// linesLabel
			// 
			this->linesLabel->AutoSize = true;
			this->linesLabel->Location = System::Drawing::Point(1145, 34);
			this->linesLabel->Name = L"linesLabel";
			this->linesLabel->Size = System::Drawing::Size(32, 13);
			this->linesLabel->TabIndex = 6;
			this->linesLabel->Text = L"Lines";
			// 
			// Calculate_OMP
			// 
			this->Calculate_OMP->Location = System::Drawing::Point(4, 30);
			this->Calculate_OMP->Name = L"Calculate_OMP";
			this->Calculate_OMP->Size = System::Drawing::Size(119, 36);
			this->Calculate_OMP->TabIndex = 8;
			this->Calculate_OMP->Text = L"Calculate OMP";
			this->Calculate_OMP->UseVisualStyleBackColor = true;
			this->Calculate_OMP->Click += gcnew System::EventHandler(this, &MyForm::Calculate_OMP_Click);
			// 
			// Calculate_CUDA
			// 
			this->Calculate_CUDA->Location = System::Drawing::Point(5, 41);
			this->Calculate_CUDA->Name = L"Calculate_CUDA";
			this->Calculate_CUDA->Size = System::Drawing::Size(118, 35);
			this->Calculate_CUDA->TabIndex = 9;
			this->Calculate_CUDA->Text = L"Calculate CUDA";
			this->Calculate_CUDA->UseVisualStyleBackColor = true;
			this->Calculate_CUDA->Click += gcnew System::EventHandler(this, &MyForm::Calculate_CUDA_Click);
			// 
			// timeOriginalOperLabel
			// 
			this->timeOriginalOperLabel->AutoSize = true;
			this->timeOriginalOperLabel->Location = System::Drawing::Point(15, 11);
			this->timeOriginalOperLabel->Name = L"timeOriginalOperLabel";
			this->timeOriginalOperLabel->Size = System::Drawing::Size(104, 13);
			this->timeOriginalOperLabel->TabIndex = 10;
			this->timeOriginalOperLabel->Text = L"Time Original (oper.):";
			// 
			// timeOMPOperLabel
			// 
			this->timeOMPOperLabel->AutoSize = true;
			this->timeOMPOperLabel->Location = System::Drawing::Point(15, 68);
			this->timeOMPOperLabel->Name = L"timeOMPOperLabel";
			this->timeOMPOperLabel->Size = System::Drawing::Size(93, 13);
			this->timeOMPOperLabel->TabIndex = 11;
			this->timeOMPOperLabel->Text = L"Time OMP (oper.):";
			// 
			// timeCUDAOperLabel
			// 
			this->timeCUDAOperLabel->AutoSize = true;
			this->timeCUDAOperLabel->Location = System::Drawing::Point(15, 126);
			this->timeCUDAOperLabel->Name = L"timeCUDAOperLabel";
			this->timeCUDAOperLabel->Size = System::Drawing::Size(94, 13);
			this->timeCUDAOperLabel->TabIndex = 12;
			this->timeCUDAOperLabel->Text = L"Time Cuda (oper.):";
			// 
			// minEnergyLabel
			// 
			this->minEnergyLabel->AutoSize = true;
			this->minEnergyLabel->Location = System::Drawing::Point(12, 460);
			this->minEnergyLabel->Name = L"minEnergyLabel";
			this->minEnergyLabel->Size = System::Drawing::Size(63, 13);
			this->minEnergyLabel->TabIndex = 13;
			this->minEnergyLabel->Text = L"Min Energy:";
			// 
			// textBox1
			// 
			this->textBox1->Location = System::Drawing::Point(81, 457);
			this->textBox1->Name = L"textBox1";
			this->textBox1->Size = System::Drawing::Size(100, 20);
			this->textBox1->TabIndex = 14;
			this->textBox1->Text = L"800";
			this->textBox1->TextChanged += gcnew System::EventHandler(this, &MyForm::textBox1_TextChanged);
			// 
			// label7
			// 
			this->label7->AutoSize = true;
			this->label7->Location = System::Drawing::Point(129, 9);
			this->label7->Name = L"label7";
			this->label7->Size = System::Drawing::Size(85, 13);
			this->label7->TabIndex = 16;
			this->label7->Text = L"Schedule (oper.)";
			// 
			// label8
			// 
			this->label8->AutoSize = true;
			this->label8->Location = System::Drawing::Point(225, 10);
			this->label8->Name = L"label8";
			this->label8->Size = System::Drawing::Size(100, 13);
			this->label8->TabIndex = 18;
			this->label8->Text = L"Num threads (oper.)";
			// 
			// SchedOperOmpComboBox
			// 
			this->SchedOperOmpComboBox->FormattingEnabled = true;
			this->SchedOperOmpComboBox->Items->AddRange(gcnew cli::array< System::Object^  >(3) { L"static", L"guided", L"dynamic" });
			this->SchedOperOmpComboBox->Location = System::Drawing::Point(132, 25);
			this->SchedOperOmpComboBox->Name = L"SchedOperOmpComboBox";
			this->SchedOperOmpComboBox->Size = System::Drawing::Size(90, 21);
			this->SchedOperOmpComboBox->TabIndex = 19;
			// 
			// NumThreadsOperOmpComboBox
			// 
			this->NumThreadsOperOmpComboBox->FormattingEnabled = true;
			this->NumThreadsOperOmpComboBox->Location = System::Drawing::Point(228, 25);
			this->NumThreadsOperOmpComboBox->Name = L"NumThreadsOperOmpComboBox";
			this->NumThreadsOperOmpComboBox->Size = System::Drawing::Size(89, 21);
			this->NumThreadsOperOmpComboBox->TabIndex = 20;
			// 
			// chunkOperOmpNumericUpDown
			// 
			this->chunkOperOmpNumericUpDown->Location = System::Drawing::Point(323, 25);
			this->chunkOperOmpNumericUpDown->Maximum = System::Decimal(gcnew cli::array< System::Int32 >(4) { 4096, 0, 0, 0 });
			this->chunkOperOmpNumericUpDown->Minimum = System::Decimal(gcnew cli::array< System::Int32 >(4) { 1, 0, 0, 0 });
			this->chunkOperOmpNumericUpDown->Name = L"chunkOperOmpNumericUpDown";
			this->chunkOperOmpNumericUpDown->Size = System::Drawing::Size(92, 20);
			this->chunkOperOmpNumericUpDown->TabIndex = 21;
			this->chunkOperOmpNumericUpDown->Value = System::Decimal(gcnew cli::array< System::Int32 >(4) { 1, 0, 0, 0 });
			// 
			// label9
			// 
			this->label9->AutoSize = true;
			this->label9->Location = System::Drawing::Point(325, 10);
			this->label9->Name = L"label9";
			this->label9->Size = System::Drawing::Size(77, 13);
			this->label9->TabIndex = 22;
			this->label9->Text = L"Chunck (oper.)";
			// 
			// resultsLabel
			// 
			this->resultsLabel->AutoSize = true;
			this->resultsLabel->Location = System::Drawing::Point(577, 445);
			this->resultsLabel->Name = L"resultsLabel";
			this->resultsLabel->Size = System::Drawing::Size(42, 13);
			this->resultsLabel->TabIndex = 23;
			this->resultsLabel->Text = L"Results";
			// 
			// panel1
			// 
			this->panel1->BorderStyle = System::Windows::Forms::BorderStyle::FixedSingle;
			this->panel1->Controls->Add(this->label17);
			this->panel1->Controls->Add(this->label14);
			this->panel1->Controls->Add(this->timeCUDAOperLabel);
			this->panel1->Controls->Add(this->timeOriginalOperLabel);
			this->panel1->Controls->Add(this->timeOMPOperLabel);
			this->panel1->Location = System::Drawing::Point(580, 461);
			this->panel1->Name = L"panel1";
			this->panel1->Size = System::Drawing::Size(562, 176);
			this->panel1->TabIndex = 24;
			// 
			// label17
			// 
			this->label17->AutoSize = true;
			this->label17->Location = System::Drawing::Point(337, 84);
			this->label17->Name = L"label17";
			this->label17->Size = System::Drawing::Size(0, 13);
			this->label17->TabIndex = 14;
			// 
			// label14
			// 
			this->label14->AutoSize = true;
			this->label14->Location = System::Drawing::Point(358, 68);
			this->label14->Name = L"label14";
			this->label14->Size = System::Drawing::Size(0, 13);
			this->label14->TabIndex = 13;
			// 
			// panel2
			// 
			this->panel2->BorderStyle = System::Windows::Forms::BorderStyle::FixedSingle;
			this->panel2->Controls->Add(this->Calculate_Sequential);
			this->panel2->Location = System::Drawing::Point(15, 510);
			this->panel2->Name = L"panel2";
			this->panel2->Size = System::Drawing::Size(132, 43);
			this->panel2->TabIndex = 25;
			// 
			// Calculate_Sequential
			// 
			this->Calculate_Sequential->Location = System::Drawing::Point(5, 2);
			this->Calculate_Sequential->Name = L"Calculate_Sequential";
			this->Calculate_Sequential->Size = System::Drawing::Size(118, 36);
			this->Calculate_Sequential->TabIndex = 0;
			this->Calculate_Sequential->Text = L"Calculate Sequential";
			this->Calculate_Sequential->UseVisualStyleBackColor = true;
			this->Calculate_Sequential->Click += gcnew System::EventHandler(this, &MyForm::Calculate_Sequences_Click);
			// 
			// originalAlghoritmLabel
			// 
			this->originalAlghoritmLabel->AutoSize = true;
			this->originalAlghoritmLabel->Location = System::Drawing::Point(11, 494);
			this->originalAlghoritmLabel->Name = L"originalAlghoritmLabel";
			this->originalAlghoritmLabel->Size = System::Drawing::Size(88, 13);
			this->originalAlghoritmLabel->TabIndex = 26;
			this->originalAlghoritmLabel->Text = L"Original Algorithm";
			// 
			// panel3
			// 
			this->panel3->BorderStyle = System::Windows::Forms::BorderStyle::FixedSingle;
			this->panel3->Controls->Add(this->label20);
			this->panel3->Controls->Add(this->chunkMapOmpNumericUpDown);
			this->panel3->Controls->Add(this->label19);
			this->panel3->Controls->Add(this->NumThreadsMapOmpComboBox);
			this->panel3->Controls->Add(this->SchedMapOmpComboBox);
			this->panel3->Controls->Add(this->label18);
			this->panel3->Controls->Add(this->SchedOperOmpComboBox);
			this->panel3->Controls->Add(this->Calculate_OMP);
			this->panel3->Controls->Add(this->label7);
			this->panel3->Controls->Add(this->label8);
			this->panel3->Controls->Add(this->NumThreadsOperOmpComboBox);
			this->panel3->Controls->Add(this->label9);
			this->panel3->Controls->Add(this->chunkOperOmpNumericUpDown);
			this->panel3->Location = System::Drawing::Point(15, 588);
			this->panel3->Name = L"panel3";
			this->panel3->Size = System::Drawing::Size(432, 97);
			this->panel3->TabIndex = 27;
			// 
			// label20
			// 
			this->label20->AutoSize = true;
			this->label20->Location = System::Drawing::Point(325, 53);
			this->label20->Name = L"label20";
			this->label20->Size = System::Drawing::Size(73, 13);
			this->label20->TabIndex = 28;
			this->label20->Text = L"Chunck (map)";
			// 
			// chunkMapOmpNumericUpDown
			// 
			this->chunkMapOmpNumericUpDown->Location = System::Drawing::Point(323, 68);
			this->chunkMapOmpNumericUpDown->Maximum = System::Decimal(gcnew cli::array< System::Int32 >(4) { 4096, 0, 0, 0 });
			this->chunkMapOmpNumericUpDown->Minimum = System::Decimal(gcnew cli::array< System::Int32 >(4) { 1, 0, 0, 0 });
			this->chunkMapOmpNumericUpDown->Name = L"chunkMapOmpNumericUpDown";
			this->chunkMapOmpNumericUpDown->Size = System::Drawing::Size(92, 20);
			this->chunkMapOmpNumericUpDown->TabIndex = 27;
			this->chunkMapOmpNumericUpDown->Value = System::Decimal(gcnew cli::array< System::Int32 >(4) { 1, 0, 0, 0 });
			// 
			// label19
			// 
			this->label19->AutoSize = true;
			this->label19->Location = System::Drawing::Point(225, 51);
			this->label19->Name = L"label19";
			this->label19->Size = System::Drawing::Size(96, 13);
			this->label19->TabIndex = 25;
			this->label19->Text = L"Num threads (map)";
			// 
			// NumThreadsMapOmpComboBox
			// 
			this->NumThreadsMapOmpComboBox->FormattingEnabled = true;
			this->NumThreadsMapOmpComboBox->Location = System::Drawing::Point(228, 67);
			this->NumThreadsMapOmpComboBox->Name = L"NumThreadsMapOmpComboBox";
			this->NumThreadsMapOmpComboBox->Size = System::Drawing::Size(89, 21);
			this->NumThreadsMapOmpComboBox->TabIndex = 26;
			// 
			// SchedMapOmpComboBox
			// 
			this->SchedMapOmpComboBox->FormattingEnabled = true;
			this->SchedMapOmpComboBox->Items->AddRange(gcnew cli::array< System::Object^  >(3) { L"static", L"guided", L"dynamic" });
			this->SchedMapOmpComboBox->Location = System::Drawing::Point(132, 67);
			this->SchedMapOmpComboBox->Name = L"SchedMapOmpComboBox";
			this->SchedMapOmpComboBox->Size = System::Drawing::Size(90, 21);
			this->SchedMapOmpComboBox->TabIndex = 24;
			// 
			// label18
			// 
			this->label18->AutoSize = true;
			this->label18->Location = System::Drawing::Point(130, 50);
			this->label18->Name = L"label18";
			this->label18->Size = System::Drawing::Size(81, 13);
			this->label18->TabIndex = 23;
			this->label18->Text = L"Schedule (map)";
			// 
			// OMPAlghoritmLabel
			// 
			this->OMPAlghoritmLabel->AutoSize = true;
			this->OMPAlghoritmLabel->Location = System::Drawing::Point(12, 572);
			this->OMPAlghoritmLabel->Name = L"OMPAlghoritmLabel";
			this->OMPAlghoritmLabel->Size = System::Drawing::Size(77, 13);
			this->OMPAlghoritmLabel->TabIndex = 28;
			this->OMPAlghoritmLabel->Text = L"OMP Algorithm";
			// 
			// imageMapPictureBox
			// 
			this->imageMapPictureBox->BorderStyle = System::Windows::Forms::BorderStyle::FixedSingle;
			this->imageMapPictureBox->Location = System::Drawing::Point(1148, 460);
			this->imageMapPictureBox->Name = L"imageMapPictureBox";
			this->imageMapPictureBox->Size = System::Drawing::Size(562, 392);
			this->imageMapPictureBox->SizeMode = System::Windows::Forms::PictureBoxSizeMode::Zoom;
			this->imageMapPictureBox->TabIndex = 29;
			this->imageMapPictureBox->TabStop = false;
			// 
			// mapLabel
			// 
			this->mapLabel->AutoSize = true;
			this->mapLabel->Location = System::Drawing::Point(1145, 444);
			this->mapLabel->Name = L"mapLabel";
			this->mapLabel->Size = System::Drawing::Size(71, 13);
			this->mapLabel->TabIndex = 30;
			this->mapLabel->Text = L"Map direction";
			// 
			// panel4
			// 
			this->panel4->BorderStyle = System::Windows::Forms::BorderStyle::FixedSingle;
			this->panel4->Controls->Add(this->totalBlocksForImageMapLabel);
			this->panel4->Controls->Add(this->totalThreadsForImageMapLabel);
			this->panel4->Controls->Add(this->totalThreadsMapLabel);
			this->panel4->Controls->Add(this->totalBlocksForImageLabel);
			this->panel4->Controls->Add(this->totalThreadsForImageLabel);
			this->panel4->Controls->Add(this->totalThreadsLabel);
			this->panel4->Controls->Add(this->maxThreadsLabel);
			this->panel4->Controls->Add(this->threadsYMapCudaNumericUpDown);
			this->panel4->Controls->Add(this->threadsYMapCudaLabel);
			this->panel4->Controls->Add(this->threadsXMapCudaNumericUpDown);
			this->panel4->Controls->Add(this->threadsXMapCudaLabel);
			this->panel4->Controls->Add(this->threadsYOperCudaNumericUpDown);
			this->panel4->Controls->Add(this->threadsYOperCudaLabel);
			this->panel4->Controls->Add(this->threadsXOperCudaNumericUpDown);
			this->panel4->Controls->Add(this->threadsXOperCudaLabel);
			this->panel4->Controls->Add(this->Calculate_CUDA);
			this->panel4->Location = System::Drawing::Point(15, 720);
			this->panel4->Name = L"panel4";
			this->panel4->Size = System::Drawing::Size(674, 132);
			this->panel4->TabIndex = 31;
			this->panel4->Paint += gcnew System::Windows::Forms::PaintEventHandler(this, &MyForm::panel4_Paint);
			// 
			// totalBlocksForImageMapLabel
			// 
			this->totalBlocksForImageMapLabel->AutoSize = true;
			this->totalBlocksForImageMapLabel->Location = System::Drawing::Point(329, 107);
			this->totalBlocksForImageMapLabel->Name = L"totalBlocksForImageMapLabel";
			this->totalBlocksForImageMapLabel->Size = System::Drawing::Size(172, 13);
			this->totalBlocksForImageMapLabel->TabIndex = 48;
			this->totalBlocksForImageMapLabel->Text = L"Total Blocks for Image (map): none";
			// 
			// totalThreadsForImageMapLabel
			// 
			this->totalThreadsForImageMapLabel->AutoSize = true;
			this->totalThreadsForImageMapLabel->Location = System::Drawing::Point(329, 94);
			this->totalThreadsForImageMapLabel->Name = L"totalThreadsForImageMapLabel";
			this->totalThreadsForImageMapLabel->Size = System::Drawing::Size(179, 13);
			this->totalThreadsForImageMapLabel->TabIndex = 47;
			this->totalThreadsForImageMapLabel->Text = L"Total Threads for Image (map): none";
			// 
			// totalThreadsMapLabel
			// 
			this->totalThreadsMapLabel->AutoSize = true;
			this->totalThreadsMapLabel->Location = System::Drawing::Point(329, 80);
			this->totalThreadsMapLabel->Name = L"totalThreadsMapLabel";
			this->totalThreadsMapLabel->Size = System::Drawing::Size(258, 13);
			this->totalThreadsMapLabel->TabIndex = 46;
			this->totalThreadsMapLabel->Text = L"Total Threads per Block (map): threads_x * threads_y";
			// 
			// totalBlocksForImageLabel
			// 
			this->totalBlocksForImageLabel->AutoSize = true;
			this->totalBlocksForImageLabel->Location = System::Drawing::Point(329, 54);
			this->totalBlocksForImageLabel->Name = L"totalBlocksForImageLabel";
			this->totalBlocksForImageLabel->Size = System::Drawing::Size(176, 13);
			this->totalBlocksForImageLabel->TabIndex = 45;
			this->totalBlocksForImageLabel->Text = L"Total Blocks for Image (oper.): none";
			// 
			// totalThreadsForImageLabel
			// 
			this->totalThreadsForImageLabel->AutoSize = true;
			this->totalThreadsForImageLabel->Location = System::Drawing::Point(329, 40);
			this->totalThreadsForImageLabel->Name = L"totalThreadsForImageLabel";
			this->totalThreadsForImageLabel->Size = System::Drawing::Size(183, 13);
			this->totalThreadsForImageLabel->TabIndex = 44;
			this->totalThreadsForImageLabel->Text = L"Total Threads for Image (oper.): none";
			// 
			// totalThreadsLabel
			// 
			this->totalThreadsLabel->AutoSize = true;
			this->totalThreadsLabel->Location = System::Drawing::Point(329, 26);
			this->totalThreadsLabel->Name = L"totalThreadsLabel";
			this->totalThreadsLabel->Size = System::Drawing::Size(281, 13);
			this->totalThreadsLabel->TabIndex = 43;
			this->totalThreadsLabel->Text = L"Total Threads per Block (oper.): threads_x * threads_y * 9 ";
			// 
			// maxThreadsLabel
			// 
			this->maxThreadsLabel->AutoSize = true;
			this->maxThreadsLabel->Location = System::Drawing::Point(329, 11);
			this->maxThreadsLabel->Name = L"maxThreadsLabel";
			this->maxThreadsLabel->Size = System::Drawing::Size(120, 13);
			this->maxThreadsLabel->TabIndex = 42;
			this->maxThreadsLabel->Text = L"Max Threads per Block:";
			// 
			// threadsYMapCudaNumericUpDown
			// 
			this->threadsYMapCudaNumericUpDown->Location = System::Drawing::Point(231, 95);
			this->threadsYMapCudaNumericUpDown->Maximum = System::Decimal(gcnew cli::array< System::Int32 >(4) { 4096, 0, 0, 0 });
			this->threadsYMapCudaNumericUpDown->Minimum = System::Decimal(gcnew cli::array< System::Int32 >(4) { 1, 0, 0, 0 });
			this->threadsYMapCudaNumericUpDown->Name = L"threadsYMapCudaNumericUpDown";
			this->threadsYMapCudaNumericUpDown->Size = System::Drawing::Size(92, 20);
			this->threadsYMapCudaNumericUpDown->TabIndex = 41;
			this->threadsYMapCudaNumericUpDown->Value = System::Decimal(gcnew cli::array< System::Int32 >(4) { 1, 0, 0, 0 });
			this->threadsYMapCudaNumericUpDown->ValueChanged += gcnew System::EventHandler(this, &MyForm::threadsYMapCudaNumericUpDown_ValueChanged);
			// 
			// threadsYMapCudaLabel
			// 
			this->threadsYMapCudaLabel->AutoSize = true;
			this->threadsYMapCudaLabel->Location = System::Drawing::Point(228, 79);
			this->threadsYMapCudaLabel->Name = L"threadsYMapCudaLabel";
			this->threadsYMapCudaLabel->Size = System::Drawing::Size(85, 13);
			this->threadsYMapCudaLabel->TabIndex = 40;
			this->threadsYMapCudaLabel->Text = L"Threads Y (map)";
			// 
			// threadsXMapCudaNumericUpDown
			// 
			this->threadsXMapCudaNumericUpDown->Location = System::Drawing::Point(132, 95);
			this->threadsXMapCudaNumericUpDown->Maximum = System::Decimal(gcnew cli::array< System::Int32 >(4) { 4096, 0, 0, 0 });
			this->threadsXMapCudaNumericUpDown->Minimum = System::Decimal(gcnew cli::array< System::Int32 >(4) { 1, 0, 0, 0 });
			this->threadsXMapCudaNumericUpDown->Name = L"threadsXMapCudaNumericUpDown";
			this->threadsXMapCudaNumericUpDown->Size = System::Drawing::Size(92, 20);
			this->threadsXMapCudaNumericUpDown->TabIndex = 39;
			this->threadsXMapCudaNumericUpDown->Value = System::Decimal(gcnew cli::array< System::Int32 >(4) { 1, 0, 0, 0 });
			this->threadsXMapCudaNumericUpDown->ValueChanged += gcnew System::EventHandler(this, &MyForm::threadsXMapCudaNumericUpDown_ValueChanged);
			// 
			// threadsXMapCudaLabel
			// 
			this->threadsXMapCudaLabel->AutoSize = true;
			this->threadsXMapCudaLabel->Location = System::Drawing::Point(129, 79);
			this->threadsXMapCudaLabel->Name = L"threadsXMapCudaLabel";
			this->threadsXMapCudaLabel->Size = System::Drawing::Size(85, 13);
			this->threadsXMapCudaLabel->TabIndex = 38;
			this->threadsXMapCudaLabel->Text = L"Threads X (map)";
			// 
			// threadsYOperCudaNumericUpDown
			// 
			this->threadsYOperCudaNumericUpDown->Location = System::Drawing::Point(231, 27);
			this->threadsYOperCudaNumericUpDown->Maximum = System::Decimal(gcnew cli::array< System::Int32 >(4) { 4096, 0, 0, 0 });
			this->threadsYOperCudaNumericUpDown->Minimum = System::Decimal(gcnew cli::array< System::Int32 >(4) { 1, 0, 0, 0 });
			this->threadsYOperCudaNumericUpDown->Name = L"threadsYOperCudaNumericUpDown";
			this->threadsYOperCudaNumericUpDown->Size = System::Drawing::Size(92, 20);
			this->threadsYOperCudaNumericUpDown->TabIndex = 37;
			this->threadsYOperCudaNumericUpDown->Value = System::Decimal(gcnew cli::array< System::Int32 >(4) { 1, 0, 0, 0 });
			this->threadsYOperCudaNumericUpDown->ValueChanged += gcnew System::EventHandler(this, &MyForm::threadsYOperCudaNumericUpDown_ValueChanged);
			// 
			// threadsYOperCudaLabel
			// 
			this->threadsYOperCudaLabel->AutoSize = true;
			this->threadsYOperCudaLabel->Location = System::Drawing::Point(228, 11);
			this->threadsYOperCudaLabel->Name = L"threadsYOperCudaLabel";
			this->threadsYOperCudaLabel->Size = System::Drawing::Size(89, 13);
			this->threadsYOperCudaLabel->TabIndex = 36;
			this->threadsYOperCudaLabel->Text = L"Threads Y (oper.)";
			// 
			// threadsXOperCudaNumericUpDown
			// 
			this->threadsXOperCudaNumericUpDown->Location = System::Drawing::Point(132, 27);
			this->threadsXOperCudaNumericUpDown->Maximum = System::Decimal(gcnew cli::array< System::Int32 >(4) { 4096, 0, 0, 0 });
			this->threadsXOperCudaNumericUpDown->Minimum = System::Decimal(gcnew cli::array< System::Int32 >(4) { 1, 0, 0, 0 });
			this->threadsXOperCudaNumericUpDown->Name = L"threadsXOperCudaNumericUpDown";
			this->threadsXOperCudaNumericUpDown->Size = System::Drawing::Size(92, 20);
			this->threadsXOperCudaNumericUpDown->TabIndex = 35;
			this->threadsXOperCudaNumericUpDown->Value = System::Decimal(gcnew cli::array< System::Int32 >(4) { 1, 0, 0, 0 });
			this->threadsXOperCudaNumericUpDown->ValueChanged += gcnew System::EventHandler(this, &MyForm::threadsXOperCudaNumericUpDown_ValueChanged);
			// 
			// threadsXOperCudaLabel
			// 
			this->threadsXOperCudaLabel->AutoSize = true;
			this->threadsXOperCudaLabel->Location = System::Drawing::Point(129, 11);
			this->threadsXOperCudaLabel->Name = L"threadsXOperCudaLabel";
			this->threadsXOperCudaLabel->Size = System::Drawing::Size(89, 13);
			this->threadsXOperCudaLabel->TabIndex = 34;
			this->threadsXOperCudaLabel->Text = L"Threads X (oper.)";
			// 
			// label15
			// 
			this->label15->AutoSize = true;
			this->label15->Location = System::Drawing::Point(13, 704);
			this->label15->Name = L"label15";
			this->label15->Size = System::Drawing::Size(84, 13);
			this->label15->TabIndex = 33;
			this->label15->Text = L"CUDA Calculate";
			// 
			// label16
			// 
			this->label16->Location = System::Drawing::Point(277, 32);
			this->label16->Name = L"label16";
			this->label16->Size = System::Drawing::Size(41, 13);
			this->label16->TabIndex = 0;
			this->label16->Text = L"label16";
			// 
			// MyForm
			// 
			this->AutoScaleDimensions = System::Drawing::SizeF(6, 13);
			this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::Font;
			this->ClientSize = System::Drawing::Size(1718, 866);
			this->Controls->Add(this->label15);
			this->Controls->Add(this->panel4);
			this->Controls->Add(this->mapLabel);
			this->Controls->Add(this->imageMapPictureBox);
			this->Controls->Add(this->OMPAlghoritmLabel);
			this->Controls->Add(this->panel3);
			this->Controls->Add(this->originalAlghoritmLabel);
			this->Controls->Add(this->panel2);
			this->Controls->Add(this->panel1);
			this->Controls->Add(this->resultsLabel);
			this->Controls->Add(this->textBox1);
			this->Controls->Add(this->minEnergyLabel);
			this->Controls->Add(this->linesLabel);
			this->Controls->Add(this->edgesLabel);
			this->Controls->Add(this->orignalImageLabel);
			this->Controls->Add(this->imageLinePictureBox);
			this->Controls->Add(this->imageEdgePictureBox);
			this->Controls->Add(this->imageOriginalPictureBox);
			this->Controls->Add(this->menuStrip1);
			this->FormBorderStyle = System::Windows::Forms::FormBorderStyle::FixedSingle;
			this->MainMenuStrip = this->menuStrip1;
			this->Name = L"MyForm";
			this->Text = L"MyForm";
			this->Load += gcnew System::EventHandler(this, &MyForm::MyForm_Load);
			this->menuStrip1->ResumeLayout(false);
			this->menuStrip1->PerformLayout();
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->imageOriginalPictureBox))->EndInit();
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->imageEdgePictureBox))->EndInit();
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->imageLinePictureBox))->EndInit();
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->chunkOperOmpNumericUpDown))->EndInit();
			this->panel1->ResumeLayout(false);
			this->panel1->PerformLayout();
			this->panel2->ResumeLayout(false);
			this->panel3->ResumeLayout(false);
			this->panel3->PerformLayout();
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->chunkMapOmpNumericUpDown))->EndInit();
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->imageMapPictureBox))->EndInit();
			this->panel4->ResumeLayout(false);
			this->panel4->PerformLayout();
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->threadsYMapCudaNumericUpDown))->EndInit();
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->threadsXMapCudaNumericUpDown))->EndInit();
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->threadsYOperCudaNumericUpDown))->EndInit();
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->threadsXOperCudaNumericUpDown))->EndInit();
			this->ResumeLayout(false);
			this->PerformLayout();

		}
#pragma endregion


	private:
		information_device_data* device_data;

	private: System::Void MyForm_Load(System::Object^ sender, System::EventArgs^ e) {

		int max_threads = omp_get_max_threads();
		for (int i = 1; i <= max_threads; i++)
		{
			NumThreadsOperOmpComboBox->Items->Add(i.ToString());
			NumThreadsMapOmpComboBox->Items->Add(i.ToString());
		}
		NumThreadsOperOmpComboBox->SelectedIndex = max_threads - 1;
		NumThreadsMapOmpComboBox->SelectedIndex = max_threads - 1;

		SchedOperOmpComboBox->SelectedIndex = 0;
		SchedMapOmpComboBox->SelectedIndex = 0;



		HMODULE hDLL = LoadLibrary(L".\\CUDAFreiChenOperator.dll");
		if (hDLL == NULL)
		{
			MessageBox::Show("Cannot load CudaFreiChen.dll!");
			return;
		}

		// Получаем адрес функции
		typedef information_device_data* (__cdecl* cuda_function)();
		cuda_function run_cuda = (cuda_function)GetProcAddress(hDLL, "get_information_device");
		if (run_cuda == NULL)
		{
			FreeLibrary(hDLL);
			MessageBox::Show("Cannot find get_information_device!");
			return;
		}

		//////////////////////////////////////////
		device_data = run_cuda();
		//////////////////////////////////////////

		if (device_data == nullptr)
		{
			FreeLibrary(hDLL);
			MessageBox::Show("CUDA calculation error!");
			return;
		}

		FreeLibrary(hDLL);

		threadsXOperCudaNumericUpDown->Minimum = 1;
		threadsXOperCudaNumericUpDown->Maximum = device_data->threads_x;

		threadsYOperCudaNumericUpDown->Minimum = 1;
		threadsYOperCudaNumericUpDown->Maximum = device_data->threads_y;

		maxThreadsLabel->Text = "Max Threads per Block: " + device_data->max_threads_per_block.ToString();

		int totalThreads = (int)threadsXOperCudaNumericUpDown->Value * (int)threadsYOperCudaNumericUpDown->Value * 9;
		totalThreadsLabel->Text = "Total Threads per Block (oper.): threads_x * threads_y * 9 = " + totalThreads.ToString();

		threadsXMapCudaNumericUpDown->Minimum = 1;
		threadsXMapCudaNumericUpDown->Maximum = device_data->threads_x;

		threadsYMapCudaNumericUpDown->Minimum = 1;
		threadsYMapCudaNumericUpDown->Maximum = device_data->threads_y;
	}


	   // Код для обработки события нажатия на пункт меню "Open"
private: System::Void openToolStripMenuItem_Click(System::Object^ sender, System::EventArgs^ e) {
	 openFileDialog1->Filter = "Images (bmp, jpg, jpeg, png) |* .jpg; *.bmp; *.jpeg; *.png";
	 openFileDialog1->Title = "Select image file";
	 if (openFileDialog1->ShowDialog() == System::Windows::Forms::DialogResult::OK)
	 {
		 imageOriginalPictureBox->Image = Bitmap::FromFile(openFileDialog1 -> FileName);
	 }
}



	   // Код для обработки события нажатия на пункт меню "Save"
private: System::Void saveToolStripMenuItem_Click(System::Object^ sender, System::EventArgs^ e) {
	saveFileDialog1->Title = "Save image";
	saveFileDialog1->Filter = "Images (*.bmp, *.jpg, *.jpeg, *.png) | *.jpg; *.bmp; *.jpeg; *.png";
	if (saveFileDialog1->ShowDialog() == System::Windows::Forms::DialogResult::OK)
	{
		Bitmap^ bitmap = gcnew Bitmap(imageEdgePictureBox->Image);
		bitmap->Save(saveFileDialog1->FileName);

		Bitmap^ bitmap2 = gcnew Bitmap(imageLinePictureBox->Image);
		String^ path = System::IO::Path::Combine(
			System::IO::Path::GetDirectoryName(saveFileDialog1->FileName),
			System::IO::Path::GetFileNameWithoutExtension(saveFileDialog1->FileName) + "_2" +
			System::IO::Path::GetExtension(saveFileDialog1->FileName));
		bitmap2->Save(path);

		Bitmap^ bitmap3 = gcnew Bitmap(imageMapPictureBox->Image);
		String^ path3 = System::IO::Path::Combine(
			System::IO::Path::GetDirectoryName(saveFileDialog1->FileName),
			System::IO::Path::GetFileNameWithoutExtension(saveFileDialog1->FileName) + "_3" +
			System::IO::Path::GetExtension(saveFileDialog1->FileName));
		bitmap3->Save(path3);
	}
}


	   // Код для обработки поля ввода минимальной энергии
private: System::Void textBox1_TextChanged(System::Object^ sender, System::EventArgs^ e) {
	float value;
	if (System::Single::TryParse(textBox1->Text, value))
	{
		MIN_ENERGY = value;
	}
}


	   // Код для обработки события нажатия на кнопку "Calculate_Sequences"
private: System::Void Calculate_Sequences_Click(System::Object^ sender, System::EventArgs^ e) {
	Bitmap^ image_src = gcnew Bitmap(imageOriginalPictureBox->Image);
	Bitmap^ image_dst_edge = gcnew Bitmap(image_src->Width, image_src->Height);
	Bitmap^ image_dst_line = gcnew Bitmap(image_src->Width, image_src->Height);

	Bitmap^ image_map_direction = gcnew Bitmap(image_src->Width, image_src->Height);
	for (unsigned int y = 0; y < image_src->Height; y++)
	{
		for (unsigned int x = 0; x < image_src->Width; x++)
		{
			image_map_direction->SetPixel(x, y, Color::FromArgb(0, 0, 0));
		}
	}

	double* angle_frei_chen = (double*)malloc(image_src->Width * image_src->Height * sizeof(double));

	auto start = std::chrono::high_resolution_clock::now();
	seq_operator_frei_chen(image_src, image_dst_edge, image_dst_line, angle_frei_chen);
	auto end = std::chrono::high_resolution_clock::now();
	double time = std::chrono::duration<double, std::milli>(end - start).count();

	start = std::chrono::high_resolution_clock::now();
	seq_create_map_direction(image_map_direction, angle_frei_chen);
	end = std::chrono::high_resolution_clock::now();
	double time_create_map = std::chrono::duration<double, std::milli>(end - start).count();

	timeOriginalOperLabel->Text = "Time Original (oper.): " + System::String::Format("{0:F4}", time / 1000.0) + " s;\n"
		+ "Time Create Map Direction: " + System::String::Format("{0:F4}", time_create_map / 1000.0) + " s";

	imageEdgePictureBox->Image = image_dst_edge;
	imageLinePictureBox->Image = image_dst_line;
	imageMapPictureBox->Image = image_map_direction;

	free(angle_frei_chen);
}


	   // Код для обработки события нажатия на кнопку "Calculate OMP"
private: System::Void Calculate_OMP_Click(System::Object^ sender, System::EventArgs^ e) {
	Bitmap^ image_src = gcnew Bitmap(imageOriginalPictureBox->Image);
	Bitmap^ image_dst_edge = gcnew Bitmap(image_src->Width, image_src->Height);
	Bitmap^ image_dst_line = gcnew Bitmap(image_src->Width, image_src->Height);

	Bitmap^ image_map_direction = gcnew Bitmap(image_src->Width, image_src->Height);
	for (unsigned int y = 0; y < image_src->Height; y++)
	{
		for (unsigned int x = 0; x < image_src->Width; x++)
		{
			image_map_direction->SetPixel(x, y, Color::FromArgb(255, 255, 255));
		}
	}

	double* angle_frei_chen = (double*)malloc(image_src->Width * image_src->Height * sizeof(double));
	auto start = std::chrono::high_resolution_clock::now();
	double transfer_time_operator_frei_chen = omp_operator_frei_chen(image_src, image_dst_edge, image_dst_line, angle_frei_chen);
	auto end = std::chrono::high_resolution_clock::now();
	double time_operator = std::chrono::duration<double, std::milli>(end - start).count();

	start = std::chrono::high_resolution_clock::now();
	double transfer_time_create_map = omp_create_map_direction(image_map_direction, angle_frei_chen);
	end = std::chrono::high_resolution_clock::now();
	double time_create_map = std::chrono::duration<double, std::milli>(end - start).count();

	timeOMPOperLabel->Text = "Time OMP (oper.): " + System::String::Format("{0:F4}", (time_operator - transfer_time_operator_frei_chen) / 1000.0) + " s;\n"
		+ "Time Create Map Direction OMP: " + System::String::Format("{0:F4}", (time_create_map - transfer_time_create_map) / 1000.0) + " s";

	imageEdgePictureBox->Image = image_dst_edge;
	imageLinePictureBox->Image = image_dst_line;
	imageMapPictureBox->Image = image_map_direction;

	free(angle_frei_chen);
}



private: System::Void Calculate_CUDA_Click(System::Object^ sender, System::EventArgs^ e) {
	Bitmap^ image_src = gcnew Bitmap(imageOriginalPictureBox->Image);
	Bitmap^ image_dst_edge = gcnew Bitmap(image_src->Width, image_src->Height);
	Bitmap^ image_dst_line = gcnew Bitmap(image_src->Width, image_src->Height);

	Bitmap^ image_map_direction = gcnew Bitmap(image_src->Width, image_src->Height);

	for (unsigned int y = 0; y < image_src->Height; y++)
	{
		for (unsigned int x = 0; x < image_src->Width; x++)
		{
			image_map_direction->SetPixel(x, y, Color::FromArgb(0, 0, 0));
		}
	}

	
	double* angle_frei_chen = (double*)calloc((size_t)image_src->Width * image_src->Height, sizeof(double));
	
	auto start = std::chrono::high_resolution_clock::now();
	float transfer_time_operator_frei_chen = cuda_operator_frei_chen(image_src, image_dst_edge, image_dst_line, angle_frei_chen);
	auto end = std::chrono::high_resolution_clock::now();
	double time_operator = std::chrono::duration<double, std::milli>(end - start).count();
	
	start = std::chrono::high_resolution_clock::now();
	float transfer_time_create_map = cuda_create_map_direction(image_map_direction, angle_frei_chen);
	end = std::chrono::high_resolution_clock::now();
	double time_create_map = std::chrono::duration<double, std::milli>(end - start).count();

	timeCUDAOperLabel->Text = "Time CUDA (oper.): " + System::String::Format("{0:F4}", (transfer_time_operator_frei_chen) / 1000.0) + " s;\n" +
		"Time Create Map Direction: " + System::String::Format("{0:F4}", (transfer_time_create_map) / 1000.0) + " s";

	imageEdgePictureBox->Image = image_dst_edge;
	imageLinePictureBox->Image = image_dst_line;
	imageMapPictureBox->Image = image_map_direction;

	free(angle_frei_chen);
}


private: System::Void panel4_Paint(System::Object^ sender, System::Windows::Forms::PaintEventArgs^ e) {
}
private: System::Void menuStrip1_ItemClicked(System::Object^ sender, System::Windows::Forms::ToolStripItemClickedEventArgs^ e) {
}

private: System::Void threadsYOperCudaNumericUpDown_ValueChanged(System::Object^ sender, System::EventArgs^ e) {

	if (imageOriginalPictureBox->Image == nullptr)
		return;

	int threads_x = (int)threadsXOperCudaNumericUpDown->Value;
	int threads_y = (int)threadsYOperCudaNumericUpDown->Value;

	int totalThreads = threads_x * threads_y * 9;

	totalThreadsLabel->Text = "Total Threads per Block (oper.): threads_x * threads_y * 9 = " + totalThreads.ToString();

	if (totalThreads > device_data->max_threads_per_block)
	{
		totalThreadsLabel->ForeColor = System::Drawing::Color::Red;
	}
	else
	{
		totalThreadsLabel->ForeColor = System::Drawing::Color::Black;
	}

	int width = imageOriginalPictureBox->Image->Width - 2;
	int height = imageOriginalPictureBox->Image->Height - 2;

	int blocks_x = (width + threads_x - 1) / threads_x;
	int blocks_y = (height + threads_y - 1) / threads_y;

	int num_blocks = blocks_x * blocks_y;

	long long total_image_threads = (long long)num_blocks * totalThreads;


	totalThreadsForImageLabel->Text = "Total Threads for Image (" + width + "x" + height + " ) (oper.) : " + total_image_threads.ToString();
	totalBlocksForImageLabel->Text = "Total Blocks for Image (" + width + "x" + height + " ) (oper.) : " + num_blocks.ToString();

}

private: System::Void threadsXOperCudaNumericUpDown_ValueChanged(System::Object^ sender, System::EventArgs^ e) {


	if (imageOriginalPictureBox->Image == nullptr)
		return;

	int threads_x = (int)threadsXOperCudaNumericUpDown->Value;
	int threads_y = (int)threadsYOperCudaNumericUpDown->Value;


	int totalThreads = threads_x * threads_y * 9;

	totalThreadsLabel->Text = "Total Threads per Block (oper.): threads_x * threads_y * 9 = " + totalThreads.ToString();

	if (totalThreads > device_data->max_threads_per_block)
	{
		totalThreadsLabel->ForeColor = System::Drawing::Color::Red;
	}
	else
	{
		totalThreadsLabel->ForeColor = System::Drawing::Color::Black;
	}

	int width = imageOriginalPictureBox->Image->Width - 2;
	int height = imageOriginalPictureBox->Image->Height - 2;

	int blocks_x = (width + threads_x - 1) / threads_x;
	int blocks_y = (height + threads_y - 1) / threads_y;

	int num_blocks = blocks_x * blocks_y;

	long long total_image_threads = (long long)num_blocks * totalThreads;


	totalThreadsForImageLabel->Text = "Total Threads for Image (" + width + "x" + height +" ) (oper.) : " + total_image_threads.ToString();
	totalBlocksForImageLabel->Text = "Total Blocks for Image (" + width + "x" + height + " ) (oper.) : " + num_blocks.ToString();
}

private: System::Void threadsXMapCudaNumericUpDown_ValueChanged(System::Object^ sender, System::EventArgs^ e) {

	if (imageOriginalPictureBox->Image == nullptr)
		return;

	int threads_x = (int)threadsXMapCudaNumericUpDown->Value;
	int threads_y = (int)threadsYMapCudaNumericUpDown->Value;

	int totalThreads = threads_x * threads_y;

	totalThreadsMapLabel->Text = "Total Threads per Block (map): threads_x * threads_y = " + totalThreads.ToString();

	if (totalThreads > device_data->max_threads_per_block)
	{
		totalThreadsMapLabel->ForeColor = System::Drawing::Color::Red;
	}
	else
	{
		totalThreadsMapLabel->ForeColor = System::Drawing::Color::Black;
	}

	int width = imageOriginalPictureBox->Image->Width;
	int height = imageOriginalPictureBox->Image->Height;

	int step = 3;

	int count_x = (width - step) / step + 1;
	int count_y = (height - step) / step + 1;

	int blocks_x = (count_x + threads_x - 1) / threads_x;
	int blocks_y = (count_y + threads_y - 1) / threads_y;

	int num_blocks = blocks_x * blocks_y;

	long long total_image_threads = (long long)num_blocks * totalThreads;

	totalThreadsForImageMapLabel->Text = "Total Threads for Image (" + width + "x" + height + " ) (map) : " + total_image_threads.ToString();
	totalBlocksForImageMapLabel->Text = "Total Blocks for Image (" + width + "x" + height + " ) (map) : " + num_blocks.ToString();
}
private: System::Void threadsYMapCudaNumericUpDown_ValueChanged(System::Object^ sender, System::EventArgs^ e) {

	if (imageOriginalPictureBox->Image == nullptr)
		return;

	int threads_x = (int)threadsXMapCudaNumericUpDown->Value;
	int threads_y = (int)threadsYMapCudaNumericUpDown->Value;

	int totalThreads = threads_x * threads_y;

	totalThreadsMapLabel->Text = "Total Threads per Block (map): threads_x * threads_y = " + totalThreads.ToString();

	if (totalThreads > device_data->max_threads_per_block)
	{
		totalThreadsMapLabel->ForeColor = System::Drawing::Color::Red;
	}
	else
	{
		totalThreadsMapLabel->ForeColor = System::Drawing::Color::Black;
	}

	int width = imageOriginalPictureBox->Image->Width;
	int height = imageOriginalPictureBox->Image->Height;

	int step = 3;

	int count_x = (width - step) / step + 1;
	int count_y = (height - step) / step + 1;

	int blocks_x = (count_x + threads_x - 1) / threads_x;
	int blocks_y = (count_y + threads_y - 1) / threads_y;

	int num_blocks = blocks_x * blocks_y;

	long long total_image_threads = (long long)num_blocks * totalThreads;

	totalThreadsForImageMapLabel->Text = "Total Threads for Image (" + width + "x" + height + " ) (map) : " + total_image_threads.ToString();
	totalBlocksForImageMapLabel->Text = "Total Blocks for Image (" + width + "x" + height + " ) (map) : " + num_blocks.ToString();
}
	  
};

}
