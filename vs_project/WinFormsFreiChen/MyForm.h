#pragma once
#include <cmath>
#include <chrono>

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

	private:
		float MIN_ENERGY = 800.0f;

	private: void seq_operator_frei_chen(Bitmap^ image_src, Bitmap^ image_dst_edge, Bitmap^ image_dst_line, array<double>^ angle_frei_chen)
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
						float p = (float)((pixel.R + pixel.G + pixel.B) / 3.0f);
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
			this->menuStrip1->SuspendLayout();
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->pictureBox1))->BeginInit();
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->pictureBox2))->BeginInit();
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->pictureBox3))->BeginInit();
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
			this->pictureBox1->Location = System::Drawing::Point(12, 50);
			this->pictureBox1->Name = L"pictureBox1";
			this->pictureBox1->Size = System::Drawing::Size(562, 392);
			this->pictureBox1->SizeMode = System::Windows::Forms::PictureBoxSizeMode::Zoom;
			this->pictureBox1->TabIndex = 1;
			this->pictureBox1->TabStop = false;
			// 
			// pictureBox2
			// 
			this->pictureBox2->Location = System::Drawing::Point(580, 50);
			this->pictureBox2->Name = L"pictureBox2";
			this->pictureBox2->Size = System::Drawing::Size(562, 392);
			this->pictureBox2->SizeMode = System::Windows::Forms::PictureBoxSizeMode::Zoom;
			this->pictureBox2->TabIndex = 2;
			this->pictureBox2->TabStop = false;
			// 
			// pictureBox3
			// 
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
			this->Calculate_Original->Location = System::Drawing::Point(15, 492);
			this->Calculate_Original->Name = L"Calculate_Original";
			this->Calculate_Original->Size = System::Drawing::Size(119, 23);
			this->Calculate_Original->TabIndex = 7;
			this->Calculate_Original->Text = L"Calculate Original";
			this->Calculate_Original->UseVisualStyleBackColor = true;
			this->Calculate_Original->Click += gcnew System::EventHandler(this, &MyForm::button1_Click);
			// 
			// Calculate_OMP
			// 
			this->Calculate_OMP->Location = System::Drawing::Point(15, 521);
			this->Calculate_OMP->Name = L"Calculate_OMP";
			this->Calculate_OMP->Size = System::Drawing::Size(119, 23);
			this->Calculate_OMP->TabIndex = 8;
			this->Calculate_OMP->Text = L"Calculate OMP";
			this->Calculate_OMP->UseVisualStyleBackColor = true;
			// 
			// Calculate_CUDA
			// 
			this->Calculate_CUDA->Location = System::Drawing::Point(15, 550);
			this->Calculate_CUDA->Name = L"Calculate_CUDA";
			this->Calculate_CUDA->Size = System::Drawing::Size(119, 23);
			this->Calculate_CUDA->TabIndex = 9;
			this->Calculate_CUDA->Text = L"Calculate CUDA";
			this->Calculate_CUDA->UseVisualStyleBackColor = true;
			this->Calculate_CUDA->Click += gcnew System::EventHandler(this, &MyForm::button3_Click);
			// 
			// label3
			// 
			this->label3->AutoSize = true;
			this->label3->Location = System::Drawing::Point(180, 497);
			this->label3->Name = L"label3";
			this->label3->Size = System::Drawing::Size(69, 13);
			this->label3->TabIndex = 10;
			this->label3->Text = L"Time original:";
			this->label3->Click += gcnew System::EventHandler(this, &MyForm::label3_Click);
			// 
			// label4
			// 
			this->label4->AutoSize = true;
			this->label4->Location = System::Drawing::Point(180, 526);
			this->label4->Name = L"label4";
			this->label4->Size = System::Drawing::Size(60, 13);
			this->label4->TabIndex = 11;
			this->label4->Text = L"Time OMP:";
			this->label4->Click += gcnew System::EventHandler(this, &MyForm::label4_Click);
			// 
			// label5
			// 
			this->label5->AutoSize = true;
			this->label5->Location = System::Drawing::Point(180, 555);
			this->label5->Name = L"label5";
			this->label5->Size = System::Drawing::Size(61, 13);
			this->label5->TabIndex = 12;
			this->label5->Text = L"Time Cuda:";
			// 
			// label6
			// 
			this->label6->AutoSize = true;
			this->label6->Location = System::Drawing::Point(21, 460);
			this->label6->Name = L"label6";
			this->label6->Size = System::Drawing::Size(63, 13);
			this->label6->TabIndex = 13;
			this->label6->Text = L"Min Energy:";
			// 
			// textBox1
			// 
			this->textBox1->Location = System::Drawing::Point(91, 460);
			this->textBox1->Name = L"textBox1";
			this->textBox1->Size = System::Drawing::Size(100, 20);
			this->textBox1->TabIndex = 14;
			this->textBox1->Text = L"800";
			this->textBox1->TextChanged += gcnew System::EventHandler(this, &MyForm::textBox1_TextChanged);
			// 
			// MyForm
			// 
			this->AutoScaleDimensions = System::Drawing::SizeF(6, 13);
			this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::Font;
			this->ClientSize = System::Drawing::Size(1718, 585);
			this->Controls->Add(this->textBox1);
			this->Controls->Add(this->label6);
			this->Controls->Add(this->label5);
			this->Controls->Add(this->label4);
			this->Controls->Add(this->label3);
			this->Controls->Add(this->Calculate_CUDA);
			this->Controls->Add(this->Calculate_OMP);
			this->Controls->Add(this->Calculate_Original);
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
			this->ResumeLayout(false);
			this->PerformLayout();

		}
#pragma endregion
	private: System::Void MyForm_Load(System::Object^ sender, System::EventArgs^ e) {
	}
	private: System::Void label1_Click(System::Object^ sender, System::EventArgs^ e) {
	}

private: System::Void button1_Click(System::Object^ sender, System::EventArgs^ e) {
	Bitmap^ image_src = gcnew Bitmap(pictureBox1->Image);
	Bitmap^ image_dst_edge = gcnew Bitmap(image_src->Width, image_src->Height);
	Bitmap^ image_dst_line = gcnew Bitmap(image_src->Width, image_src->Height);

	array<double>^ angle_frei_chen = gcnew array<double>(image_src->Width * image_src->Height);

	auto start = std::chrono::high_resolution_clock::now();

	seq_operator_frei_chen(image_src, image_dst_edge, image_dst_line, angle_frei_chen);

	auto end = std::chrono::high_resolution_clock::now();

	double time = std::chrono::duration<double, std::milli>(end - start).count();

	label3->Text = "Time Original: " + System::String::Format("{0:F4}", time / 1000.0) + " s";

	pictureBox2->Image = image_dst_edge;
	pictureBox3->Image = image_dst_line;
}

private: System::Void button3_Click(System::Object^ sender, System::EventArgs^ e) {
}
private: System::Void label3_Click(System::Object^ sender, System::EventArgs^ e) {
}
private: System::Void label4_Click(System::Object^ sender, System::EventArgs^ e) {
}
private: System::Void fileToolStripMenuItem_Click(System::Object^ sender, System::EventArgs^ e) {
}
private: System::Void openToolStripMenuItem_Click(System::Object^ sender, System::EventArgs^ e) {
	 openFileDialog1->Filter = "Images (bmp, jpg, jpeg, png) |* .jpg; *.bmp; *.jpeg; *.png";
	 openFileDialog1->Title = "Select image file";
	 if (openFileDialog1->ShowDialog() == System::Windows::Forms::DialogResult::OK)
	 {
		 pictureBox1->Image = Bitmap::FromFile(openFileDialog1 -> FileName);
	 }
}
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
	}
}
private: System::Void textBox1_TextChanged(System::Object^ sender, System::EventArgs^ e) {
	float value;
	if (System::Single::TryParse(textBox1->Text, value))
	{
		MIN_ENERGY = value;
	}
}
};
}
