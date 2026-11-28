#pragma once
#include <cmath>
#include <chrono>
#include <omp.h>

#include "log.h"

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



	//NOTE ============== Методы работы с изображениями ==============  


	/// @brief Создание и инициализация изображения нулями
	/// @param width Ширина изображения
	/// @param height Высота изображения
	/// @param channels Каналы (1 - gray, 3 - rgb)
	/// @return Инициализированное изображение
	image_mat new_image(unsigned int width, unsigned int height, channel channels)
	{
		if (width == 0 || height == 0 || channels == 0) print_error("new_image: invalid input parameters.");

		image_mat image = (image_mat)malloc(sizeof(struct image_mat_structure));
		if (image == NULL) print_error("new_image: not enough memory.");

		image->width = width;
		image->height = height;
		image->cn = channels;

		image->data = (unsigned char*)calloc(width * height * channels, sizeof(unsigned char));
		if (image->data == NULL) print_error("new_image: not enough memory.");

		return image;
	}



	/// @brief Освобождение памяти, выделенное под изображение
	/// @param image Входное изображение
	void free_image(image_mat image)
	{
		if (image == NULL || image->data == NULL)
		{
			print_error("image_mat: invalid input image_mat.");
		}

		free(image->data);
		free(image);
	}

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
	private: System::Windows::Forms::Label^ label6;
	protected:
	private: System::Windows::Forms::TextBox^ textBox1;

	private: System::Windows::Forms::Label^ label7;

	private: System::Windows::Forms::Label^ label8;
	private: System::Windows::Forms::ComboBox^ SchedComboBox;
	private: System::Windows::Forms::ComboBox^ NumThreadsComboBox;
	private: System::Windows::Forms::NumericUpDown^ chunkNumericUpDown;
	private: System::Windows::Forms::Label^ label9;
	private: System::Windows::Forms::Label^ label10;
	private: System::Windows::Forms::Panel^ panel1;
	private: System::Windows::Forms::Panel^ panel2;
	private: System::Windows::Forms::Label^ label11;
	private: System::Windows::Forms::Panel^ panel3;
	private: System::Windows::Forms::Label^ label12;
	private: System::Windows::Forms::PictureBox^ pictureBox4;
	private: System::Windows::Forms::Label^ label13;
	private: System::Windows::Forms::Panel^ panel4;

	private: System::Windows::Forms::Label^ label15;
	private: System::Windows::Forms::Label^ label14;
	private: System::Windows::Forms::Label^ label17;
	private: System::Windows::Forms::Label^ label16;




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
				if (stat_edge < 0.12f) stat_edge = 0.0f;
				if (stat_line < 0.12f) stat_line = 0.0f;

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

		int num_threads = Convert::ToInt32(NumThreadsComboBox->SelectedItem);
		int chank_size = (int)chunkNumericUpDown->Value;

		int count_x = ((int)width - 2 + step - 1) / step;
		int count_y = ((int)height - 2 + step - 1) / step;

		int total_lines = count_x * count_y;

		image_mat image_map_mat = new_image(width, height, cn_grayscale);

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

		int chank_size = (int)chunkNumericUpDown->Value;
		int num_threads = Convert::ToInt32(NumThreadsComboBox->SelectedItem);

		if (SchedComboBox->SelectedIndex == 0)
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
					if (stat_edge < 0.12f) stat_edge = 0.0f;
					if (stat_line < 0.12f) stat_line = 0.0f;

					image_dst_edge_mat->data[y * width + x] = (int)(stat_edge * 255.0f);
					image_dst_line_mat->data[y * width + x] = (int)(stat_line * 255.0f);

					// градиент
					float gx = -s[1];
					float gy = s[0];

					angle_frei_chen[(y + 1) * width + (x + 1)] = atan2f(gy, gx);
				}
			}
		}
		else if (SchedComboBox->SelectedIndex == 1)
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
					if (stat_edge < 0.12f) stat_edge = 0.0f;
					if (stat_line < 0.12f) stat_line = 0.0f;

					image_dst_edge_mat->data[y * width + x] = (int)(stat_edge * 255.0f);
					image_dst_line_mat->data[y * width + x] = (int)(stat_line * 255.0f);

					// градиент
					float gx = -s[1];
					float gy = s[0];

					angle_frei_chen[(y + 1) * width + (x + 1)] = atan2f(gy, gx);
				}
			}
		}
		else if (SchedComboBox->SelectedIndex == 2)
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
					if (stat_edge < 0.12f) stat_edge = 0.0f;
					if (stat_line < 0.12f) stat_line = 0.0f;

					image_dst_edge_mat->data[y * width + x] = (int)(stat_edge * 255.0f);
					image_dst_line_mat->data[y * width + x] = (int)(stat_line * 255.0f);

					// градиент
					float gx = -s[1];
					float gy = s[0];

					angle_frei_chen[(y + 1) * width + (x + 1)] = atan2f(gy, gx);\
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



	private: System::Windows::Forms::MenuStrip^ menuStrip1;
	protected:
	private: System::Windows::Forms::ToolStripMenuItem^ fileToolStripMenuItem;
	private: System::Windows::Forms::ToolStripMenuItem^ openToolStripMenuItem;
	private: System::Windows::Forms::ToolStripMenuItem^ saveToolStripMenuItem;
	private: System::Windows::Forms::ToolStripMenuItem^ exitToolStripMenuItem;
	private: System::Windows::Forms::OpenFileDialog^ openFileDialog1;
	private: System::Windows::Forms::SaveFileDialog^ saveFileDialog1;
	private: System::Windows::Forms::PictureBox^ pictureBox1;
	private: System::Windows::Forms::PictureBox^ pictureBox2;
	private: System::Windows::Forms::PictureBox^ pictureBox3;
	private: System::Windows::Forms::Label^ F;
	private: System::Windows::Forms::Label^ label1;
	private: System::Windows::Forms::Label^ label2;
	private: System::Windows::Forms::Button^ Calculate_Original;
	private: System::Windows::Forms::Button^ Calculate_OMP;
	private: System::Windows::Forms::Button^ Calculate_CUDA;



	private: System::Windows::Forms::Label^ label3;
	private: System::Windows::Forms::Label^ label4;
	private: System::Windows::Forms::Label^ label5;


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
			this->exitToolStripMenuItem = (gcnew System::Windows::Forms::ToolStripMenuItem());
			this->openFileDialog1 = (gcnew System::Windows::Forms::OpenFileDialog());
			this->saveFileDialog1 = (gcnew System::Windows::Forms::SaveFileDialog());
			this->pictureBox1 = (gcnew System::Windows::Forms::PictureBox());
			this->pictureBox2 = (gcnew System::Windows::Forms::PictureBox());
			this->pictureBox3 = (gcnew System::Windows::Forms::PictureBox());
			this->F = (gcnew System::Windows::Forms::Label());
			this->label1 = (gcnew System::Windows::Forms::Label());
			this->label2 = (gcnew System::Windows::Forms::Label());
			this->Calculate_Original = (gcnew System::Windows::Forms::Button());
			this->Calculate_OMP = (gcnew System::Windows::Forms::Button());
			this->Calculate_CUDA = (gcnew System::Windows::Forms::Button());
			this->label3 = (gcnew System::Windows::Forms::Label());
			this->label4 = (gcnew System::Windows::Forms::Label());
			this->label5 = (gcnew System::Windows::Forms::Label());
			this->label6 = (gcnew System::Windows::Forms::Label());
			this->textBox1 = (gcnew System::Windows::Forms::TextBox());
			this->label7 = (gcnew System::Windows::Forms::Label());
			this->label8 = (gcnew System::Windows::Forms::Label());
			this->SchedComboBox = (gcnew System::Windows::Forms::ComboBox());
			this->NumThreadsComboBox = (gcnew System::Windows::Forms::ComboBox());
			this->chunkNumericUpDown = (gcnew System::Windows::Forms::NumericUpDown());
			this->label9 = (gcnew System::Windows::Forms::Label());
			this->label10 = (gcnew System::Windows::Forms::Label());
			this->panel1 = (gcnew System::Windows::Forms::Panel());
			this->label17 = (gcnew System::Windows::Forms::Label());
			this->label14 = (gcnew System::Windows::Forms::Label());
			this->panel2 = (gcnew System::Windows::Forms::Panel());
			this->label11 = (gcnew System::Windows::Forms::Label());
			this->panel3 = (gcnew System::Windows::Forms::Panel());
			this->label12 = (gcnew System::Windows::Forms::Label());
			this->pictureBox4 = (gcnew System::Windows::Forms::PictureBox());
			this->label13 = (gcnew System::Windows::Forms::Label());
			this->panel4 = (gcnew System::Windows::Forms::Panel());
			this->label15 = (gcnew System::Windows::Forms::Label());
			this->label16 = (gcnew System::Windows::Forms::Label());
			this->menuStrip1->SuspendLayout();
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->pictureBox1))->BeginInit();
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->pictureBox2))->BeginInit();
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->pictureBox3))->BeginInit();
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->chunkNumericUpDown))->BeginInit();
			this->panel1->SuspendLayout();
			this->panel2->SuspendLayout();
			this->panel3->SuspendLayout();
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->pictureBox4))->BeginInit();
			this->panel4->SuspendLayout();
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
			// 
			// fileToolStripMenuItem
			// 
			this->fileToolStripMenuItem->DropDownItems->AddRange(gcnew cli::array< System::Windows::Forms::ToolStripItem^  >(3) {
				this->openToolStripMenuItem,
					this->saveToolStripMenuItem, this->exitToolStripMenuItem
			});
			this->fileToolStripMenuItem->Name = L"fileToolStripMenuItem";
			this->fileToolStripMenuItem->Size = System::Drawing::Size(37, 20);
			this->fileToolStripMenuItem->Text = L"File";
			this->fileToolStripMenuItem->Click += gcnew System::EventHandler(this, &MyForm::fileToolStripMenuItem_Click);
			// 
			// openToolStripMenuItem
			// 
			this->openToolStripMenuItem->Name = L"openToolStripMenuItem";
			this->openToolStripMenuItem->Size = System::Drawing::Size(103, 22);
			this->openToolStripMenuItem->Text = L"Open";
			this->openToolStripMenuItem->Click += gcnew System::EventHandler(this, &MyForm::openToolStripMenuItem_Click);
			// 
			// saveToolStripMenuItem
			// 
			this->saveToolStripMenuItem->Name = L"saveToolStripMenuItem";
			this->saveToolStripMenuItem->Size = System::Drawing::Size(103, 22);
			this->saveToolStripMenuItem->Text = L"Save";
			this->saveToolStripMenuItem->Click += gcnew System::EventHandler(this, &MyForm::saveToolStripMenuItem_Click);
			// 
			// exitToolStripMenuItem
			// 
			this->exitToolStripMenuItem->Name = L"exitToolStripMenuItem";
			this->exitToolStripMenuItem->Size = System::Drawing::Size(103, 22);
			this->exitToolStripMenuItem->Text = L"Exit";
			// 
			// openFileDialog1
			// 
			this->openFileDialog1->FileName = L"openFileDialog1";
			// 
			// pictureBox1
			// 
			this->pictureBox1->BorderStyle = System::Windows::Forms::BorderStyle::FixedSingle;
			this->pictureBox1->Location = System::Drawing::Point(12, 50);
			this->pictureBox1->Name = L"pictureBox1";
			this->pictureBox1->Size = System::Drawing::Size(562, 392);
			this->pictureBox1->SizeMode = System::Windows::Forms::PictureBoxSizeMode::Zoom;
			this->pictureBox1->TabIndex = 1;
			this->pictureBox1->TabStop = false;
			// 
			// pictureBox2
			// 
			this->pictureBox2->BorderStyle = System::Windows::Forms::BorderStyle::FixedSingle;
			this->pictureBox2->Location = System::Drawing::Point(580, 50);
			this->pictureBox2->Name = L"pictureBox2";
			this->pictureBox2->Size = System::Drawing::Size(562, 392);
			this->pictureBox2->SizeMode = System::Windows::Forms::PictureBoxSizeMode::Zoom;
			this->pictureBox2->TabIndex = 2;
			this->pictureBox2->TabStop = false;
			// 
			// pictureBox3
			// 
			this->pictureBox3->BorderStyle = System::Windows::Forms::BorderStyle::FixedSingle;
			this->pictureBox3->Location = System::Drawing::Point(1148, 50);
			this->pictureBox3->Name = L"pictureBox3";
			this->pictureBox3->Size = System::Drawing::Size(562, 392);
			this->pictureBox3->SizeMode = System::Windows::Forms::PictureBoxSizeMode::Zoom;
			this->pictureBox3->TabIndex = 3;
			this->pictureBox3->TabStop = false;
			// 
			// F
			// 
			this->F->AutoSize = true;
			this->F->Location = System::Drawing::Point(12, 34);
			this->F->Name = L"F";
			this->F->Size = System::Drawing::Size(72, 13);
			this->F->TabIndex = 4;
			this->F->Text = L"Orignal Image";
			this->F->Click += gcnew System::EventHandler(this, &MyForm::label1_Click);
			// 
			// label1
			// 
			this->label1->AutoSize = true;
			this->label1->Location = System::Drawing::Point(577, 34);
			this->label1->Name = L"label1";
			this->label1->Size = System::Drawing::Size(37, 13);
			this->label1->TabIndex = 5;
			this->label1->Text = L"Edges";
			// 
			// label2
			// 
			this->label2->AutoSize = true;
			this->label2->Location = System::Drawing::Point(1145, 34);
			this->label2->Name = L"label2";
			this->label2->Size = System::Drawing::Size(32, 13);
			this->label2->TabIndex = 6;
			this->label2->Text = L"Lines";
			// 
			// Calculate_Original
			// 
			this->Calculate_Original->Location = System::Drawing::Point(3, 3);
			this->Calculate_Original->Name = L"Calculate_Original";
			this->Calculate_Original->Size = System::Drawing::Size(119, 23);
			this->Calculate_Original->TabIndex = 7;
			this->Calculate_Original->Text = L"Calculate Original";
			this->Calculate_Original->UseVisualStyleBackColor = true;
			this->Calculate_Original->Click += gcnew System::EventHandler(this, &MyForm::button1_Click);
			// 
			// Calculate_OMP
			// 
			this->Calculate_OMP->Location = System::Drawing::Point(4, 15);
			this->Calculate_OMP->Name = L"Calculate_OMP";
			this->Calculate_OMP->Size = System::Drawing::Size(119, 36);
			this->Calculate_OMP->TabIndex = 8;
			this->Calculate_OMP->Text = L"Calculate OMP";
			this->Calculate_OMP->UseVisualStyleBackColor = true;
			this->Calculate_OMP->Click += gcnew System::EventHandler(this, &MyForm::Calculate_OMP_Click);
			// 
			// Calculate_CUDA
			// 
			this->Calculate_CUDA->Location = System::Drawing::Point(4, 17);
			this->Calculate_CUDA->Name = L"Calculate_CUDA";
			this->Calculate_CUDA->Size = System::Drawing::Size(118, 35);
			this->Calculate_CUDA->TabIndex = 9;
			this->Calculate_CUDA->Text = L"Calculate CUDA";
			this->Calculate_CUDA->UseVisualStyleBackColor = true;
			this->Calculate_CUDA->Click += gcnew System::EventHandler(this, &MyForm::button3_Click);
			// 
			// label3
			// 
			this->label3->AutoSize = true;
			this->label3->Location = System::Drawing::Point(15, 11);
			this->label3->Name = L"label3";
			this->label3->Size = System::Drawing::Size(71, 13);
			this->label3->TabIndex = 10;
			this->label3->Text = L"Time Original:";
			this->label3->Click += gcnew System::EventHandler(this, &MyForm::label3_Click);
			// 
			// label4
			// 
			this->label4->AutoSize = true;
			this->label4->Location = System::Drawing::Point(15, 68);
			this->label4->Name = L"label4";
			this->label4->Size = System::Drawing::Size(60, 13);
			this->label4->TabIndex = 11;
			this->label4->Text = L"Time OMP:";
			this->label4->Click += gcnew System::EventHandler(this, &MyForm::label4_Click);
			// 
			// label5
			// 
			this->label5->AutoSize = true;
			this->label5->Location = System::Drawing::Point(15, 126);
			this->label5->Name = L"label5";
			this->label5->Size = System::Drawing::Size(61, 13);
			this->label5->TabIndex = 12;
			this->label5->Text = L"Time Cuda:";
			// 
			// label6
			// 
			this->label6->AutoSize = true;
			this->label6->Location = System::Drawing::Point(12, 460);
			this->label6->Name = L"label6";
			this->label6->Size = System::Drawing::Size(63, 13);
			this->label6->TabIndex = 13;
			this->label6->Text = L"Min Energy:";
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
			this->label7->Size = System::Drawing::Size(52, 13);
			this->label7->TabIndex = 16;
			this->label7->Text = L"Schedule";
			// 
			// label8
			// 
			this->label8->AutoSize = true;
			this->label8->Location = System::Drawing::Point(225, 10);
			this->label8->Name = L"label8";
			this->label8->Size = System::Drawing::Size(67, 13);
			this->label8->TabIndex = 18;
			this->label8->Text = L"Num threads";
			// 
			// SchedComboBox
			// 
			this->SchedComboBox->FormattingEnabled = true;
			this->SchedComboBox->Items->AddRange(gcnew cli::array< System::Object^  >(3) { L"static", L"guided", L"dynamic" });
			this->SchedComboBox->Location = System::Drawing::Point(132, 25);
			this->SchedComboBox->Name = L"SchedComboBox";
			this->SchedComboBox->Size = System::Drawing::Size(90, 21);
			this->SchedComboBox->TabIndex = 19;
			// 
			// NumThreadsComboBox
			// 
			this->NumThreadsComboBox->FormattingEnabled = true;
			this->NumThreadsComboBox->Location = System::Drawing::Point(228, 25);
			this->NumThreadsComboBox->Name = L"NumThreadsComboBox";
			this->NumThreadsComboBox->Size = System::Drawing::Size(89, 21);
			this->NumThreadsComboBox->TabIndex = 20;
			// 
			// chunkNumericUpDown
			// 
			this->chunkNumericUpDown->Location = System::Drawing::Point(323, 25);
			this->chunkNumericUpDown->Maximum = System::Decimal(gcnew cli::array< System::Int32 >(4) { 4096, 0, 0, 0 });
			this->chunkNumericUpDown->Minimum = System::Decimal(gcnew cli::array< System::Int32 >(4) { 1, 0, 0, 0 });
			this->chunkNumericUpDown->Name = L"chunkNumericUpDown";
			this->chunkNumericUpDown->Size = System::Drawing::Size(92, 20);
			this->chunkNumericUpDown->TabIndex = 21;
			this->chunkNumericUpDown->Value = System::Decimal(gcnew cli::array< System::Int32 >(4) { 1, 0, 0, 0 });
			this->chunkNumericUpDown->ValueChanged += gcnew System::EventHandler(this, &MyForm::chunkNumericUpDown_ValueChanged);
			// 
			// label9
			// 
			this->label9->AutoSize = true;
			this->label9->Location = System::Drawing::Point(320, 10);
			this->label9->Name = L"label9";
			this->label9->Size = System::Drawing::Size(44, 13);
			this->label9->TabIndex = 22;
			this->label9->Text = L"Chunck";
			// 
			// label10
			// 
			this->label10->AutoSize = true;
			this->label10->Location = System::Drawing::Point(577, 445);
			this->label10->Name = L"label10";
			this->label10->Size = System::Drawing::Size(60, 13);
			this->label10->TabIndex = 23;
			this->label10->Text = L"RESULTS:";
			// 
			// panel1
			// 
			this->panel1->BorderStyle = System::Windows::Forms::BorderStyle::FixedSingle;
			this->panel1->Controls->Add(this->label17);
			this->panel1->Controls->Add(this->label14);
			this->panel1->Controls->Add(this->label5);
			this->panel1->Controls->Add(this->label3);
			this->panel1->Controls->Add(this->label4);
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
			this->label14->Click += gcnew System::EventHandler(this, &MyForm::label14_Click);
			// 
			// panel2
			// 
			this->panel2->BorderStyle = System::Windows::Forms::BorderStyle::FixedSingle;
			this->panel2->Controls->Add(this->Calculate_Original);
			this->panel2->Location = System::Drawing::Point(15, 510);
			this->panel2->Name = L"panel2";
			this->panel2->Size = System::Drawing::Size(127, 33);
			this->panel2->TabIndex = 25;
			// 
			// label11
			// 
			this->label11->AutoSize = true;
			this->label11->Location = System::Drawing::Point(11, 494);
			this->label11->Name = L"label11";
			this->label11->Size = System::Drawing::Size(88, 13);
			this->label11->TabIndex = 26;
			this->label11->Text = L"Original Algorithm";
			this->label11->Click += gcnew System::EventHandler(this, &MyForm::label11_Click);
			// 
			// panel3
			// 
			this->panel3->BorderStyle = System::Windows::Forms::BorderStyle::FixedSingle;
			this->panel3->Controls->Add(this->SchedComboBox);
			this->panel3->Controls->Add(this->Calculate_OMP);
			this->panel3->Controls->Add(this->label7);
			this->panel3->Controls->Add(this->label8);
			this->panel3->Controls->Add(this->NumThreadsComboBox);
			this->panel3->Controls->Add(this->label9);
			this->panel3->Controls->Add(this->chunkNumericUpDown);
			this->panel3->Location = System::Drawing::Point(15, 572);
			this->panel3->Name = L"panel3";
			this->panel3->Size = System::Drawing::Size(432, 65);
			this->panel3->TabIndex = 27;
			// 
			// label12
			// 
			this->label12->AutoSize = true;
			this->label12->Location = System::Drawing::Point(12, 556);
			this->label12->Name = L"label12";
			this->label12->Size = System::Drawing::Size(77, 13);
			this->label12->TabIndex = 28;
			this->label12->Text = L"OMP Algorithm";
			// 
			// pictureBox4
			// 
			this->pictureBox4->BorderStyle = System::Windows::Forms::BorderStyle::FixedSingle;
			this->pictureBox4->Location = System::Drawing::Point(1148, 460);
			this->pictureBox4->Name = L"pictureBox4";
			this->pictureBox4->Size = System::Drawing::Size(562, 392);
			this->pictureBox4->SizeMode = System::Windows::Forms::PictureBoxSizeMode::Zoom;
			this->pictureBox4->TabIndex = 29;
			this->pictureBox4->TabStop = false;
			this->pictureBox4->Click += gcnew System::EventHandler(this, &MyForm::pictureBox4_Click);
			// 
			// label13
			// 
			this->label13->AutoSize = true;
			this->label13->Location = System::Drawing::Point(1145, 444);
			this->label13->Name = L"label13";
			this->label13->Size = System::Drawing::Size(71, 13);
			this->label13->TabIndex = 30;
			this->label13->Text = L"Map direction";
			this->label13->Click += gcnew System::EventHandler(this, &MyForm::label13_Click);
			// 
			// panel4
			// 
			this->panel4->BorderStyle = System::Windows::Forms::BorderStyle::FixedSingle;
			this->panel4->Controls->Add(this->Calculate_CUDA);
			this->panel4->Location = System::Drawing::Point(15, 670);
			this->panel4->Name = L"panel4";
			this->panel4->Size = System::Drawing::Size(432, 68);
			this->panel4->TabIndex = 31;
			// 
			// label15
			// 
			this->label15->AutoSize = true;
			this->label15->Location = System::Drawing::Point(12, 654);
			this->label15->Name = L"label15";
			this->label15->Size = System::Drawing::Size(84, 13);
			this->label15->TabIndex = 33;
			this->label15->Text = L"CUDA Calculate";
			this->label15->Click += gcnew System::EventHandler(this, &MyForm::label15_Click);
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
			this->Controls->Add(this->label13);
			this->Controls->Add(this->pictureBox4);
			this->Controls->Add(this->label12);
			this->Controls->Add(this->panel3);
			this->Controls->Add(this->label11);
			this->Controls->Add(this->panel2);
			this->Controls->Add(this->panel1);
			this->Controls->Add(this->label10);
			this->Controls->Add(this->textBox1);
			this->Controls->Add(this->label6);
			this->Controls->Add(this->label2);
			this->Controls->Add(this->label1);
			this->Controls->Add(this->F);
			this->Controls->Add(this->pictureBox3);
			this->Controls->Add(this->pictureBox2);
			this->Controls->Add(this->pictureBox1);
			this->Controls->Add(this->menuStrip1);
			this->FormBorderStyle = System::Windows::Forms::FormBorderStyle::FixedSingle;
			this->MainMenuStrip = this->menuStrip1;
			this->Name = L"MyForm";
			this->Text = L"MyForm";
			this->Load += gcnew System::EventHandler(this, &MyForm::MyForm_Load);
			this->menuStrip1->ResumeLayout(false);
			this->menuStrip1->PerformLayout();
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->pictureBox1))->EndInit();
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->pictureBox2))->EndInit();
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->pictureBox3))->EndInit();
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->chunkNumericUpDown))->EndInit();
			this->panel1->ResumeLayout(false);
			this->panel1->PerformLayout();
			this->panel2->ResumeLayout(false);
			this->panel3->ResumeLayout(false);
			this->panel3->PerformLayout();
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->pictureBox4))->EndInit();
			this->panel4->ResumeLayout(false);
			this->ResumeLayout(false);
			this->PerformLayout();

		}
#pragma endregion
	private: System::Void MyForm_Load(System::Object^ sender, System::EventArgs^ e) {

		int max_threads = omp_get_max_threads();
		for (int i = 1; i <= max_threads; i++)
		{
			NumThreadsComboBox->Items->Add(i.ToString());
		}
		NumThreadsComboBox->SelectedIndex = max_threads - 1;
		SchedComboBox->SelectedIndex = 0;
	}

	private: System::Void label1_Click(System::Object^ sender, System::EventArgs^ e) {
	}

		   

private: System::Void button3_Click(System::Object^ sender, System::EventArgs^ e) {
}
private: System::Void label3_Click(System::Object^ sender, System::EventArgs^ e) {
}
private: System::Void label4_Click(System::Object^ sender, System::EventArgs^ e) {
}
private: System::Void fileToolStripMenuItem_Click(System::Object^ sender, System::EventArgs^ e) {
}



	   // Код для обработки события нажатия на пункт меню "Open"
private: System::Void openToolStripMenuItem_Click(System::Object^ sender, System::EventArgs^ e) {
	 openFileDialog1->Filter = "Images (bmp, jpg, jpeg, png) |* .jpg; *.bmp; *.jpeg; *.png";
	 openFileDialog1->Title = "Select image file";
	 if (openFileDialog1->ShowDialog() == System::Windows::Forms::DialogResult::OK)
	 {
		 pictureBox1->Image = Bitmap::FromFile(openFileDialog1 -> FileName);
	 }
}



	   // Код для обработки события нажатия на пункт меню "Save"
private: System::Void saveToolStripMenuItem_Click(System::Object^ sender, System::EventArgs^ e) {
	saveFileDialog1->Title = "Save image";
	saveFileDialog1->Filter = "Images (*.bmp, *.jpg, *.jpeg, *.png) | *.jpg; *.bmp; *.jpeg; *.png";
	if (saveFileDialog1->ShowDialog() == System::Windows::Forms::DialogResult::OK)
	{
		Bitmap^ bitmap = gcnew Bitmap(pictureBox2->Image);
		bitmap->Save(saveFileDialog1->FileName);

		Bitmap^ bitmap2 = gcnew Bitmap(pictureBox3->Image);
		String^ path = System::IO::Path::Combine(
			System::IO::Path::GetDirectoryName(saveFileDialog1->FileName),
			System::IO::Path::GetFileNameWithoutExtension(saveFileDialog1->FileName) + "_2" +
			System::IO::Path::GetExtension(saveFileDialog1->FileName));
		bitmap2->Save(path);

		Bitmap^ bitmap3 = gcnew Bitmap(pictureBox4->Image);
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


	   // Код для обработки события нажатия на кнопку "Calculate Original"
private: System::Void button1_Click(System::Object^ sender, System::EventArgs^ e) {
	Bitmap^ image_src = gcnew Bitmap(pictureBox1->Image);
	Bitmap^ image_dst_edge = gcnew Bitmap(image_src->Width, image_src->Height);
	Bitmap^ image_dst_line = gcnew Bitmap(image_src->Width, image_src->Height);

	Bitmap ^ image_map_direction = gcnew Bitmap(image_src->Width, image_src->Height);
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

	label3->Text = "Time Original: " + System::String::Format("{0:F4}", time / 1000.0) + " s;\n"
		+ "Time Create Map Direction: " + System::String::Format("{0:F4}", time_create_map / 1000.0) + " s";

	pictureBox2->Image = image_dst_edge;
	pictureBox3->Image = image_dst_line;
	pictureBox4->Image = image_map_direction;

	free(angle_frei_chen);
}


	   // Код для обработки события нажатия на кнопку "Calculate OMP"
private: System::Void Calculate_OMP_Click(System::Object^ sender, System::EventArgs^ e) {
	Bitmap^ image_src = gcnew Bitmap(pictureBox1->Image);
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
	double time = std::chrono::duration<double, std::milli>(end - start).count();

	start = std::chrono::high_resolution_clock::now();
	double transfer_time_create_map = omp_create_map_direction(image_map_direction, angle_frei_chen);
	end = std::chrono::high_resolution_clock::now();
	double time_create_map = std::chrono::duration<double, std::milli>(end - start).count();

	label4->Text = "Time OMP: " + System::String::Format("{0:F4}", (time - transfer_time_operator_frei_chen) / 1000.0) + " s;\n"
		+ "Time Create Map Direction OMP: " + System::String::Format("{0:F4}", (time_create_map - transfer_time_create_map) / 1000.0) + " s";

	pictureBox2->Image = image_dst_edge;
	pictureBox3->Image = image_dst_line;
	pictureBox4->Image = image_map_direction;

	free(angle_frei_chen);
}


private: System::Void chunkNumericUpDown_ValueChanged(System::Object^ sender, System::EventArgs^ e) {

}
private: System::Void label11_Click(System::Object^ sender, System::EventArgs^ e) {
}
private: System::Void label13_Click(System::Object^ sender, System::EventArgs^ e) {
}
private: System::Void label15_Click(System::Object^ sender, System::EventArgs^ e) {
}
private: System::Void pictureBox4_Click(System::Object^ sender, System::EventArgs^ e) {
}
private: System::Void label14_Click(System::Object^ sender, System::EventArgs^ e) {
}
};
}
