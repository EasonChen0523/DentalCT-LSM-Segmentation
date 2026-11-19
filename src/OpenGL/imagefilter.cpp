#include "StdAfx.h"
#include "ImageFilter.h"

Frequency_2DImage::Frequency_2DImage(void)
{
	this->width = 0;
	this->height = 0;
	this->status = FALSE;
	Real = NULL;
	Imaginary = NULL;
	Spectrum = NULL;
}

Frequency_2DImage::~Frequency_2DImage(void)
{
	//if(Real)
	//	delete []Real;
	//if(Imaginary)
	//	delete []Imaginary;
	//if(Spectrum)
	//	delete []Spectrum;
	//else{}
}

Frequency_2DImage::Frequency_2DImage(int X, int Y)
{
	this->width = X;
	this->height = Y;
	
	Real = new double[X*Y];
	Imaginary = new double[X*Y];
	Spectrum = new short[X*Y];

	for(int i = 0; i<X*Y; i++)
		Real[i] = Imaginary[i] = Spectrum[i] = 1;

	status = TRUE;
}

int Frequency_2DImage::Size_X()
{return (this->width);}

int Frequency_2DImage::Size_Y()
{return (this->height);}

double* Frequency_2DImage::GetRealPart(void)
{
	if(status)
		return Real;
	else
		return NULL;
}

double* Frequency_2DImage::GetImaginaryPart(void)
{
	if(status)
		return Imaginary;
	else
		return NULL;
}

short* Frequency_2DImage::GetSpectrum(void)
{
	if(status)
		return Spectrum;
	else
		return NULL;
}

bool Frequency_2DImage::CalSpectrum(void)
{
	if(status)
	{
		for(int i = 0; i<this->width*this->height; i++)
			Spectrum[i] = (short)sqrt(Real[i]*Real[i] + Imaginary[i]*Imaginary[i]);

		return TRUE;
	}
	else
		return FALSE;
}

bool Frequency_2DImage::Initialize(int X, int Y)
{
	if(!status)
	{
		width = X;
		height = Y;
		Real = new double[X*Y];
		Imaginary= new double[X*Y];
		Spectrum = new short[X*Y];

		status = TRUE;

		return TRUE;
	}
	else
		return FALSE;

}

bool Frequency_2DImage::Release(void)
{
	if(status)
	{
		width = height = 0;
		delete []Real;
		delete []Imaginary;
		delete []Spectrum;
		status = FALSE;

		return TRUE;
	}

	else
		return FALSE;
}

bool Frequency_2DImage::NotEmpty(void)
{
	return status;
}

//===================全新的類別!!====================//
GS_Image::GS_Image(void)
{
	Spatial_status = Frequency_status = FALSE;
	width = height = 0;
	Spatial_Data = Spectrum = NULL;
	Real = Imaginary = NULL;
}

GS_Image::~GS_Image(void)
{
	if(Spatial_Data != NULL)
		delete [] Spatial_Data;

	if(Spectrum != NULL)
		delete [] Spectrum;

	if(Real != NULL)
		delete [] Real;

	if(Imaginary != NULL)
		delete []Imaginary;
}

bool GS_Image::Init_Spatial(int X, int Y)
{
	if(Spatial_Data == NULL)
	{
		this->Spatial_Data = new short[X*Y];
		this->Spatial_status = TRUE;
		return TRUE;
	}
	else
	{return FALSE;}
}

bool GS_Image::Release_Spatial(void)
{
	if(Spatial_Data != NULL)
	{
		delete [] Spatial_Data; Spatial_Data = NULL;
		this->Spatial_status = FALSE;
		return TRUE;
	}
	else 
		return FALSE;
}

bool GS_Image::Init_Frequency(int X, int Y)
{
	if(this->Real == NULL && this->Imaginary == NULL)
	{
		this->Real = new double[X*Y]; 
		this->Imaginary = new double[X*Y]; 
		this->Frequency_status = TRUE;
		return TRUE;
	}
	else
	{return FALSE;}
}

bool GS_Image::Release_Frequency(void)
{
	if(Real != NULL && Imaginary != NULL)
	{
		delete [] Real; Real = NULL;
		delete [] Imaginary; Imaginary = NULL;
		return TRUE;
	}
	else 
		return FALSE;
}
short* GS_Image::GetSpatialData(void)
{
	return (this->Spatial_Data);
}

double* GS_Image::GetFrequencyReal(void)
{
	return (this->Real);
}

double* GS_Image::GetFrequencyImaginary(void)
{
	return (this->Imaginary);
}

short* GS_Image::GetFrequencySpectrum(void)
{
	return (this->Spectrum);
}

//===================================================//

ImageFilter::ImageFilter(void)
{
	//影像處理作業3
	//Precision = 360;

	//My_Cos = new double[Precision];
	//My_Sin = new double[Precision];

	//double Pi = 3.14159;
	//double Delta = 2*Pi/Precision;

	//for(int i=0 ;i<Precision; i++)
	//{
	//	My_Cos[i] = cos(Delta*i);
	//	My_Sin[i] = sin(Delta*i);
	//}
}

ImageFilter::~ImageFilter(void)
{
	//影像處理作業3
	//delete []My_Cos;
	//delete []My_Sin;
}

void ImageFilter::FilterGrayscale(unsigned char* RGBsource, unsigned short* Gray, int width, int height)
{
	for(int i=0 ;i<width ;i++)
	{
		for(int j=0 ;j<height ;j++)
		{
				Gray[i*height+j] 
					= RGB_GrayScale(RGBsource[(i*height)*3+(j*3  )],
									RGBsource[(i*height)*3+(j*3+1)],
									RGBsource[(i*height)*3+(j*3+2)]);
		}
	}
}

void ImageFilter::FilterGrayscale(int* RGBsource, unsigned short* Gray, int width, int height)
{
	for(int i=0 ;i<width ;i++)
	{
		for(int j=0 ;j<height ;j++)
		{
			Gray[i*height+j] 
			= RGB_GrayScale(RGBsource[(i*height)*3+(j*3  )],
				RGBsource[(i*height)*3+(j*3+1)],
				RGBsource[(i*height)*3+(j*3+2)]);
		}
	}
}
unsigned short ImageFilter::RGB_GrayScale(int R,int G,int B)
{
	return unsigned short(0.3*(float)R + 0.59*(float)G + 0.11*(float)B);
}

void ImageFilter::FilterMeanmethod(unsigned short* source, int width, int height)
{

		Kernel Mean;    //宣告平滑化遮罩
		Mean.size = 3;  //設定遮罩大小
		Mean.element = new float[Mean.size * Mean.size];  //配置記憶體給遮罩元素

		//設定平滑化遮罩的矩陣元素
		Mean.element[0] = float(1.0/9);
		Mean.element[1] = float(1.0/9);
		Mean.element[2] = float(1.0/9);
		Mean.element[3] = float(1.0/9);
		Mean.element[4] = float(1.0/9);
		Mean.element[5] = float(1.0/9);
		Mean.element[6] = float(1.0/9);
		Mean.element[7] = float(1.0/9);
		Mean.element[8] = float(1.0/9);

		//source = FilterKernel(source, width, height, Mean.element, Mean.size);
		FilterKernel(source, width, height, Mean.element, Mean.size);

		delete[] Mean.element;
}

void ImageFilter::FilterArithmeticMean(unsigned short* Image, int size_X,int size_Y, int m,int n)
{
	unsigned short* TempImage = new unsigned short[size_X*size_Y];
	unsigned short Temp;

	for(int j = 0; j<size_Y; j++)
	{
		for(int i = 0; i<size_X; i++)
		{TempImage[i + j*size_X] = 0;}
	}

	for(int y = (n-1)/2; y < size_Y-(n-1)/2; y++)
	{
		for(int x = (m-1)/2; x < size_X-(m-1)/2; x++)
		{
			//TempImage[x + y*size_X] = 0;
			Temp = 0;

			for(int t = -(n-1)/2; t<=(n-1)/2; t++)
			{
				for(int s = -(m-1)/2; s<=(m-1)/2; s++)
				{
					Temp += Image[(x+s) + (y+t)*size_X];
				}
			}

			TempImage[x + y*size_X] = (unsigned short)((float)Temp/(m*n));
		}
	}

	memcpy(Image, TempImage, size_X*size_Y*sizeof(short));

	delete []TempImage;
}
 
void ImageFilter::FilterGeometricMean(unsigned short* Image,int size_X, int size_Y, int m, int n)  //Problem：數值超過可存範圍
{
	unsigned short* TempImage = new unsigned short[size_X*size_Y];
	unsigned int Temp;

	for(int i = 0; i<size_X*size_Y; i++)
		TempImage[i] = 0;

	for(int y = (n-1)/2; y < size_Y-(n-1)/2; y++)
	{
		for(int x = (m-1)/2; x < size_X-(m-1)/2; x++)
		{
			//TempImage[x + y*size_X] = 0;
			Temp = 1;

			for(int t = -(n-1)/2; t<=(n-1)/2; t++)
			{
				for(int s = -(m-1)/2; s<=(m-1)/2; s++)
				{
					Temp *= Image[(x+s) + (y+t)*size_X];
				}
			}

			TempImage[x + y*size_X] = (unsigned short)pow(double(Temp), 1.0/(m*n));
		}
	}

	memcpy(Image, TempImage, size_X*size_Y*sizeof(short));

	delete []TempImage;
}

void ImageFilter::FilterHarmonicMean(unsigned short* Image,int size_X ,int size_Y, int m, int n)
{
	unsigned short* TempImage = new unsigned short[size_X*size_Y];
	double Temp;

	//============================初始化暫存影像==================================//
	for(int i = 0; i<size_X*size_Y; i++)
		TempImage[i] = 0;

	for(int y = (n-1)/2; y < size_Y-(n-1)/2; y++)
	{
		for(int x = (m-1)/2; x < size_X-(m-1)/2; x++)
		{
			Temp = 0;

			for(int t = -(n-1)/2; t<=(n-1)/2; t++)
			{
				for(int s = -(m-1)/2; s<=(m-1)/2; s++)
				{
					Temp += 1.0/(double)Image[(x+s) + (y+t)*size_X];
				}
			}
		/*	if((m*n)/Temp > 200.0)
			{TempImage[x + y*size_X] = 255;}
			else
			{TempImage[x + y*size_X] = (unsigned short)((m*n)/Temp);}*/
			TempImage[x + y*size_X] = (unsigned short)((m*n)/Temp);
		}
	}

	//=======================將結果影像覆蓋原始影像==============================//
	memcpy(Image, TempImage, size_X*size_Y*sizeof(short));

	delete []TempImage;
}

void ImageFilter::FilterContraHarmonicMean(unsigned short* Image, int size_X, int size_Y, int m, int n, double Q)
{
	unsigned short* TempImage = new unsigned short[size_X*size_Y];
	double Temp1;
	double Temp2;

	//============================初始化暫存影像==================================//
	for(int i = 0; i<size_X*size_Y; i++)
		TempImage[i] = 0;

	for(int y = (n-1)/2; y < size_Y-(n-1)/2; y++)
	{
		for(int x = (m-1)/2; x < size_X-(m-1)/2; x++)
		{
			Temp1 = Temp2 = 0;

			for(int t = -(n-1)/2; t<=(n-1)/2; t++)
			{
				for(int s = -(m-1)/2; s<=(m-1)/2; s++)
				{
					Temp1 += pow( (double)Image[(x+s) + (y+t)*size_X], Q);
					Temp2 += pow( (double)Image[(x+s) + (y+t)*size_X], Q+1.0);
				}
			}
		
			TempImage[x + y*size_X] = (unsigned short)(Temp2 / Temp1);
		}
	}
	//=======================將結果影像覆蓋原始影像==============================//
	memcpy(Image, TempImage, size_X*size_Y*sizeof(short));

	delete []TempImage;
}

void ImageFilter::FilterMeanmethod_2(unsigned short* Image,int width, int height)
{
	Kernel Mean;    //宣告平滑化遮罩
	Mean.size = 3;  //設定遮罩大小
	Mean.element = new float[Mean.size * Mean.size];  //配置記憶體給遮罩元素

	//設定平滑化遮罩的矩陣元素
	Mean.element[0] = float(1.0/16);
	Mean.element[1] = float(2.0/16);
	Mean.element[2] = float(1.0/16);
	Mean.element[3] = float(2.0/16);
	Mean.element[4] = float(4.0/16);
	Mean.element[5] = float(2.0/16);
	Mean.element[6] = float(1.0/16);
	Mean.element[7] = float(2.0/16);
	Mean.element[8] = float(1.0/16);

	//source = FilterKernel(source, width, height, Mean.element, Mean.size);
	FilterKernel(Image, width, height, Mean.element, Mean.size);

	delete[] Mean.element;
}

void ImageFilter::FilterPolar(unsigned short* source, int width, int height , int threshold)
{
	int x = width;
	int y = height;

	for (int i=0; i<x; i++)
	{
		for (int j=0; j<y; j++)
		{
			if (source[(i)*y+(j)]>threshold)
				source[(i)*y+(j)] = 255;
			else if(source[(i)*y+(j)]<=threshold)
				source[(i)*y+(j)] = 0;
			else{}

		/*	if(source[(i)*y+(j)]!=0 && source[(i)*y+(j)]!=255)
				int a = source[(i)*y+(j)];*/
		}
	}
}

void ImageFilter::FilterLaplacian(unsigned short* source, int width, int height)
{
		Kernel Laplacian;    //宣告拉普拉斯遮罩
		Laplacian.size = 3;  //設定遮罩大小
		Laplacian.element = new float[Laplacian.size * Laplacian.size];  //配置記憶體給遮罩元素

		//設定平滑化遮罩的矩陣元素
		Laplacian.element[0] = 0;
		Laplacian.element[1] = -1;
		Laplacian.element[2] = 0;
		Laplacian.element[3] = -1;
		Laplacian.element[4] =4;
		Laplacian.element[5] = -1;
		Laplacian.element[6] = 0;
		Laplacian.element[7] = -1;
		Laplacian.element[8] = 0;

		//source = FilterKernel(source, width, height, Laplacian.element, Laplacian.size);
		FilterKernel(source, width, height, Laplacian.element, Laplacian.size);

		delete[] Laplacian.element;
}

void ImageFilter::FilterOptimization(unsigned short* source, int width, int height)
{
	this->FilterMeanmethod(source, width, height);
	this->FilterPolar(source, 50, width, height);
	this->FilterLaplacian(source, width, height);

	for(int i=0; i<width; i++)
	{
		for (int j=0; j<height; j++)
		{
			if (source[i*height+j]!=0 && source[i*height+j]!=255)
				int x = source[i*height+j];
		}
	}
}

void ImageFilter::FilterKernel(unsigned short* image, int width, int height, float* kernel, int k_size)
{
	short* temp_image = new short[width*height];
	int a = (k_size-1)/2;
	int b = (k_size-1)/2;

	for(int i=0; i<height; i++)
	{
		for(int j=0; j<width; j++) 
		{
			temp_image[i*width+j] = 0;
		}
	}

	//============對影像的每個點作遮罩運算=============//
	for(int i=b; i<height-b; i++)
	{
		for(int j=a; j<width-a; j++)
		{
			/*temp_image[i*width+j]  	
				= unsigned short((float)image[(i-1)*width+(j-1)]*kernel[0]
				               + (float)image[(i-1)*width+(j  )]*kernel[1]
				               + (float)image[(i-1)*width+(j+1)]*kernel[2]
				               + (float)image[(i  )*width+(j-1)]*kernel[3]
				               + (float)image[(i  )*width+(j  )]*kernel[4]
				               + (float)image[(i  )*width+(j+1)]*kernel[5]
				               + (float)image[(i+1)*width+(j-1)]*kernel[6]
				               + (float)image[(i+1)*width+(j  )]*kernel[7]
				               + (float)image[(i+1)*width+(j+1)]*kernel[8]);*/
			short A11 = short(image[(i-1)*width+(j-1)]*kernel[0]);
			short A12 = short(image[(i-1)*width+(j  )]*kernel[1]);
			short A13 = short(image[(i-1)*width+(j+1)]*kernel[2]);
			short A21 = short(image[(i  )*width+(j-1)]*kernel[3]);
			short A22 = short(image[(i  )*width+(j  )]*kernel[4]);
			short A23 = short(image[(i  )*width+(j+1)]*kernel[5]);
			short A31 = short(image[(i+1)*width+(j-1)]*kernel[6]);
			short A32 = short(image[(i+1)*width+(j  )]*kernel[7]);
			short A33 = short(image[(i+1)*width+(j+1)]*kernel[8]);

			temp_image[i*width+j] = A11 + A12 + A13 + A21 + A22 + A23 + A31 + A32 + A33;

			/*if(temp_image[i*width+j]<0 || temp_image[i*width+j]>255)
				int x = temp_image[i*width+j];*/
		}
	}

	//================避免灰階值落在 0~255 之外==================//
	for(int i=0; i<height; i++)
	{
		for(int j=0; j<width; j++) 
		{
			if(temp_image[i*width+j]<0)
				image[i*width+j] = 0;
			else if(temp_image[i*width+j]>255)
				image[i*width+j] = 255;
			else
				image[i*width+j] = temp_image[i*width+j];
		}
	}

	delete[] temp_image;
}

void ImageFilter::FilterBinaryDilation(unsigned short* image, int width, int height)
{
	unsigned short* temp_image = new unsigned short[width*height];

	for(int i=0; i<width; i++)
	{
		for(int j=0; j<height; j++) 
			temp_image[i*height+j] = 0;
	}
	
	//Binary image Dilation process=====================
	for(int i=1; i<width-1; i++)  
	{
		for(int j=1; j<height-1; j++) 
		{
			if(image[i*height+j] > 0)
			{
				temp_image[(i-1)*height+(j-1)] = 255;
				temp_image[(i-1)*height+(j  )] = 255;
				temp_image[(i-1)*height+(j+1)] = 255;
				temp_image[(i  )*height+(j-1)] = 255;
				temp_image[(i  )*height+(j+1)] = 255;
				temp_image[(i+1)*height+(j-1)] = 255;
				temp_image[(i+1)*height+(j  )] = 255;
				temp_image[(i+1)*height+(j+1)] = 255;
			}
		}
	}
	//==================================================

	for(int i=0; i<width; i++)
	{
		for(int j=0; j<height; j++) 
			image[i*height+j] = temp_image[i*height+j];
	}

	delete[] temp_image;
}

void ImageFilter::FilterBinaryErosion(unsigned short* image, int width, int height)
{
	unsigned short* temp_image = new unsigned short[width*height];

	for(int i=0; i<width; i++)
	{
		for(int j=0; j<height; j++) 
			temp_image[i*height+j] = 0;
	}
	
	//Binary image Erosion process=====================
	for(int i=1; i<width-1; i++)  
	{
		for(int j=1; j<height-1; j++) 
		{
			if((image[(i-1)*height+(j-1)] > 0)
			 &&(image[(i-1)*height+(j  )] > 0)
			 &&(image[(i-1)*height+(j+1)] > 0)
			 &&(image[(i  )*height+(j-1)] > 0)
			 &&(image[(i  )*height+(j  )] > 0)
			 &&(image[(i  )*height+(j+1)] > 0)
			 &&(image[(i+1)*height+(j-1)] > 0)
			 &&(image[(i+1)*height+(j  )] > 0)
			 &&(image[(i+1)*height+(j+1)] > 0))
			{
				temp_image[(i  )*height+(j  )] = 255;
			}
		}
	}
	//==================================================

	for(int i=0; i<width; i++)
	{
		for(int j=0; j<height; j++) 
			image[i*height+j] = temp_image[i*height+j];
	}

	delete[] temp_image;
}

/*unsigned short**/void ImageFilter::FilterBinary_HaMT(unsigned short* image, int width,int height, float* strucment, int s_size, unsigned short* HaMTimage)
{
	int x = width;
	int y = height;
	int z = s_size;
	int offset = (z-1)/2;  //kernel operation overlap
	int match = 0;             //
	int goal = 0;   

	//unsigned short* HaMTimage = new unsigned short[x * y];
	//HaMTimage = new unsigned short[x * y];

	for(int i=0; i<x; i++)
	{
		for(int j=0; j<y; j++) 
			HaMTimage[i*y+j] = 0;
	}

	//======================Hit & Miss Transform Process========================
	for(int i=offset; i<x-offset; i++)
	{
		for(int j=offset; j<y-offset; j++) 
		{
			for(int m=0; m<z; m++)
			{
				for(int n=0; n<z; n++)
				{
					if(strucment[m*z + n] != -1)
					{
						if( image[((i-offset)+(m))*y+((j-offset)+(n))] == strucment[m*z + n])
							match++;
					}
					else if(strucment[m*z + n] == -1)
					{goal++;}
					else{}
				}
			}

			if(match == z*z - goal)
				HaMTimage[i*y+j] = 255;
			else
				HaMTimage[i*y+j] = 0;

			match = 0;
			goal = 0;
		}
	}
	//==========================================================================
}

void ImageFilter::FilterBinary_ORing(CArray<unsigned short*, unsigned short*> image_list, unsigned short* result, int width, int height)
{
	int x = width;
	int y = height;
	int z = int(image_list.GetSize());

	for(int k = 0; k<z; k++)
	{
		for(int i = 0; i<x; i++)
		{
			for(int j = 0; j<y; j++)
			{
				if(image_list[k][(i*y+j)] == 255)
					result[i*y+j] =255 ; 
			}
		}
	}
}

void ImageFilter::FilterHistogramEqualization(unsigned short* Image, int size_X, int size_Y)
{
	int n = size_X*size_Y;    //影像的pixel數目
	int L = 256;              //灰階度
	float s_k;                  //計算均化後的灰階值
	float* n_k = new float[L];  //統計每個灰階值的數目

	//初始 Histogram 陣列
	for(int i = 0; i<L; i++)  
	{n_k[i] = 0;}

	//統計 Histogram
	for(int i = 0; i<size_X; i++)  
	{
		for(int j = 0; j<size_Y; j++)
		{
			n_k[Image[i*size_Y+j]]++;  
		}
	}

	// Histogram Normalize

	//float a = 0;
	for(int i = 0; i<L; i++)  
	{
		n_k[i] = n_k[i]/n;
		//a = a+n_k[i];
	}
	//float b = a;

	// Histogram 均化
	for(int i = 0; i<size_X; i++)  
	{
		for(int j = 0; j<size_Y; j++)
		{
			s_k = 0;
			for(int k = 0; k<=Image[i*size_Y+j]; k++)  
			{
				s_k = s_k+n_k[k];     //計算每個 pixel 的 T(r)
			}
			Image[i*size_Y+j] = (int)(s_k*(L-1));  //更新每個 pixel 的 灰階值
		}
	}

	delete []n_k;
}

void ImageFilter::FilterHistogramEqualization_f(double* Image, int size_X, int size_Y)
{
	int n = size_X*size_Y;    //影像的pixel數目
	int L = 256;              //灰階度
	float s_k;                  //計算均化後的灰階值
	float* n_k = new float[L];  //統計每個灰階值的數目

	//初始 Histogram 陣列
	for(int i = 0; i<L; i++)  
	{n_k[i] = 0;}

	//統計 Histogram
	for(int i = 0; i<size_X; i++)  
	{
		for(int j = 0; j<size_Y; j++)
		{
			n_k[(int)(Image[i*size_Y+j]+0.5)]++;  // 將 double 轉為整數值
		}
	}

	// Histogram Normalize

	//float a = 0;
	for(int i = 0; i<L; i++)  
	{
		n_k[i] = n_k[i]/n;
		//a = a+n_k[i];
	}
	//float b = a;

	// Histogram 均化
	for(int i = 0; i<size_X; i++)  
	{
		for(int j = 0; j<size_Y; j++)
		{
			s_k = 0;
			for(int k = 0; k<=(int)(Image[i*size_Y+j]+0.5); k++)  
			{
				s_k = s_k+n_k[k];     //計算每個 pixel 的 T(r)
			}
			Image[i*size_Y+j] = (s_k*(L-1));  //更新每個 pixel 的 灰階值
		}
	}

	delete []n_k;
}

void ImageFilter::FilterHigh_boost(unsigned short* Image, int size_X, int size_Y, float A)
{
	//定義標準Laplacian Mask
	Kernel M; 
	M.size = 3;
	M.element = new float[M.size*M.size];

	M.element[0] = 0;  M.element[1] = -1;  M.element[2] = 0;
	M.element[3] =-1;  M.element[4] =A+4;  M.element[5] =-1;
	M.element[6] = 0;  M.element[7] = -1;  M.element[8] = 0;

	this->FilterKernel(Image, size_X, size_Y, M.element, M.size);

	delete []M.element;
}

void ImageFilter::FilterGradient(unsigned short* Image,int size_X,int size_Y)
{
	//定義 Gradient Mask
	Kernel M; 
	M.size = 3;
	M.element = new float[M.size*M.size];

	M.element[0] =-1;  M.element[1] =  0;  M.element[2] = 1;
	M.element[3] =-2;  M.element[4] =  1;  M.element[5] = 2;
	M.element[6] =-1;  M.element[7] =  0;  M.element[8] = 1;

	this->FilterKernel(Image, size_X, size_Y, M.element, M.size);

	delete []M.element;
}

void ImageFilter::FilterGradient_CenDiff(unsigned short* Image,int size_X,int size_Y)
{
	double dx, dy, d;
	int n = size_X*size_Y;
	unsigned short* Result = new unsigned short[n];

	for (int i=0; i<n; i++)
		Result[i] = 0;

	for (int i=1; i<size_X-1; i++)
	{
		for (int j=1; j<size_Y-1; j++)
		{
			dx = Image[i+1 + j*size_X] - Image[i-1 + j*size_X];
			//dx = Image[i+1 + j*size_X] - Image[i + j*size_X];
			dx = dx/2;

			dy = Image[i + (j+1)*size_X] - Image[i + (j-1)*size_X];
			//dy = Image[i + (j+1)*size_X] - Image[i + (j)*size_X];
			dy = dy/2;

			d = sqrt(dx*dx + dy*dy);
			
			Result[i + j*size_X] = int(d+0.5);
		}
	}

	memcpy(Image, Result, n*sizeof(unsigned short));
	delete[] Result;
}

void ImageFilter::FilterMedian(unsigned short* Image, int size_X,int size_Y)
{
	//存取排序後的灰階值
	Kernel M; 
	M.size = 8;
	M.element = new float[M.size];

	int a = 1;
	int b = 1;

	int width = size_X;
	int height = size_Y;

	unsigned short* Temp_Image = new unsigned short[size_X*size_Y];
	unsigned short Temp_Pixel;
	
	//中值化運算
	for(int i=b; i<height-b; i++)
	{
		for(int j=a; j<width-a; j++)
		{
			M.element[0] = Image[(i-1)*width+(j-1)];  M.element[1] = Image[(i-1)*width+(j  )];  M.element[2] = Image[(i-1)*width+(j+1)];
			M.element[3] = Image[(i  )*width+(j-1)];                                            M.element[4] = Image[(i  )*width+(j+1)];
			M.element[5] = Image[(i+1)*width+(j-1)];  M.element[6] = Image[(i+1)*width+(j  )];  M.element[7] = Image[(i+1)*width+(j+1)];

			//將3X3範圍內的灰階值排序，從小到大
			for(int k = 0; k<M.size-1; k++)
			{
				for(int l = k+1; l<M.size; l++)
				{
					if(M.element[k]>M.element[l])
					{
						Temp_Pixel = (unsigned short)M.element[k];
						M.element[k] = M.element[l];
						M.element[l] = Temp_Pixel;
					}
				}
			}
			//==================================//

			Temp_Image[i*width+j] = (unsigned short)M.element[M.size/2 - 1];
		}
	}

	for(int i=b; i<height-b; i++)
	{
		for(int j=a; j<width-a; j++)
		{
			Image[i*width+j] = Temp_Image[i*width+j];
		}
	}

	delete []Temp_Image;
	delete []M.element;
}

void ImageFilter::FilterAdaptiveMedian(unsigned short* Image, int size_X,int size_Y, int S_max)
{
	unsigned short* TempImage = new unsigned short[size_X*size_Y];
	unsigned short* SubImage;

	unsigned short Z_min, Z_max, Z_med, Z_xy;
	//unsigned short A1, A2, B1, B2;

	int m,n; //SubImage size 

	for(int i = 0; i<size_X*size_Y; i++)
		TempImage[i] = 0;

	for(int y = 0; y<size_Y; y++)
	{
		for(int x = 0; x<size_X; x++)
		{
			Z_xy = Image[(x)+(y)*size_X];

			m=n=1;

			do{
				m=m+2; n=n+2;

				if(m*n > S_max)
				{
					//TempImage[(x)+(y)*size_X] = Z_xy;
					break;
				}
			//========================適應性中值化 Level A==========================//
				SubImage = new unsigned short[m*n];

				//決定SubImage
				for(int t = -(n-1)/2; t<= (n-1)/2; t++)
				{
					for(int s = -(m-1)/2; s<= (m-1)/2; s++)
					{
						//若超出影像範圍, 給予f(x,y)之灰階值
						if( (x+s)<0 || (x+s)>=size_X || (y+t)<0 || (y+t)>=size_Y )
							SubImage[(s+(m-1)/2) + (t+(n-1)/2)*m] = Image[(x)+(y)*size_X];

						else
							SubImage[(s+(m-1)/2) + (t+(n-1)/2)*m] = Image[(s+x)+(t+y)*size_X];
					}
				}

				//將SubImage{}由大到小排序
				for(int i=0; i<m*n-1; i++)
				{
					for(int j=i+1; j<m*n; j++)
					{
						if(SubImage[i]<SubImage[j])
						{
							unsigned short TempSub = SubImage[i];
							SubImage[i] = SubImage[j];
							SubImage[j] = TempSub;
						}
					}
				}

				//決定Z_min, Z_max, Z_med
				Z_min = SubImage[m*n-1];    Z_max = SubImage[0];    Z_med = SubImage[(m*n-1)/2];  

				delete []SubImage;

			}while((Z_med-Z_min)<=0 || (Z_med-Z_max)>=0);

			//============================Level B==============================//
		
			if(m*n > S_max)
			{
				TempImage[(x)+(y)*size_X] = Z_xy;
				//break;
			}

		    else if((Z_xy - Z_min)>0 && (Z_xy - Z_max)<0)
			{ TempImage[(x)+(y)*size_X] = Z_xy;}

			else 
			{ TempImage[(x)+(y)*size_X] = Z_med;}
		}
	}

	memcpy(Image, TempImage, size_X*size_Y*sizeof(unsigned short));

	delete []TempImage;
}

void ImageFilter::FilterNegative(unsigned short* Image, int size_X, int size_Y)
{
	int L = 256;  //影像灰階度範圍

	for(int i = 0; i<size_Y; i++)
	{
		for(int j = 0; j<size_X; j++)
		{
			Image[i*size_X+j] = (L-1)-Image[i*size_X+j];
		}
	}

}

void ImageFilter::FilterPower_Law_Transform(unsigned short* Image, int size_X, int size_Y, double eps, double gamma)
{
	double L = 256;
	double base;
	double C = (L-1)/pow((L-1+eps), gamma);

	for(int i = 0; i<size_Y; i++)
	{
		for(int j = 0; j<size_X; j++)
		{
			base = Image[i*size_X+j] + eps;
			Image[i*size_X+j] = unsigned short(C*pow(base, gamma));
		}
	}
}

void ImageFilter::RegionGrowing(unsigned short* Image, int width, int height, ImageCoord* Seeds, int Num_Seeds, int Threshold)
{
	bool **CheckTable;  // 當(i,j)是區域元素時, 令[i][j] = true
	CheckTable = new bool*[width];
	for(int i=0; i<width; i++)
		CheckTable[i] = new bool[height];
	

	ImageRegion* Regions = new ImageRegion[Num_Seeds];
	vector<ImageCoord>* Region = new vector<ImageCoord>[Num_Seeds];
	unsigned int n_Grow;
	unsigned short* Result = new unsigned short[width*height];
	ImageCoord T, Neighbor;
	vector<int> loop_reducer;

	//memcpy(Result, Image, width*height*sizeof(unsigned short));
	int size = width*height;

	for(int i=0; i<width; i++)
	{
		for(int j=0; j<height; j++)
		{
			CheckTable[i][j]=false;
		}
	}

	for(int i=0; i<size; i++)
		Result[i] = 255;


	// 為每個種子點設一個區域
	for(int i=0; i<Num_Seeds; i++)
	{
		Regions[i].AddElement(Seeds[i]);
		CheckTable[Seeds[i].x][Seeds[i].y]=true;
		loop_reducer.push_back(0);
		
		// 第i個區域成長，直到成長完才處理第i+1個區域
		do 
		{
			n_Grow = 0;

			// 待完成
			int l = (int)loop_reducer.size()-1;
			int m = loop_reducer[l];
			int n = (int)Regions[i].Ele_Num;
			loop_reducer.push_back(n);

			for(int j=m; j<n; j++)
			{
				T = Regions[i].Elements[j];

				Neighbor.x = T.x;
				Neighbor.y = T.y+1;
				
				// Check Uper pixel
				if( ((int)Neighbor.y >= 0 && (int)Neighbor.y < height) && ((int)Neighbor.x >= 0 && (int)Neighbor.x < width) )
				{
					if( (abs(Image[(Neighbor.y)*width+Neighbor.x]-Image[T.y*width+T.x])<=Threshold ) )
					{

						// 若不是區域內的已存在像素，則加入到區域中
						//if( Regions[i].IsMember(Neighbor) == false )
						//{
						//	Regions[i].AddElement(Neighbor);
						//	n_Grow++;
						//}

						if( CheckTable[Neighbor.x][Neighbor.y] == false)
						{
							Regions[i].AddElement(Neighbor);
							CheckTable[Neighbor.x][Neighbor.y] = true;
							n_Grow++;
						}
					}
				}

				Neighbor.x = T.x;
				Neighbor.y = T.y-1;

				// Check Lower pixel
				if( (Neighbor.y >= 0 && Neighbor.y < height) && (Neighbor.x >= 0 && Neighbor.x < width) ) 
				{
					if( (abs(Image[(Neighbor.y)*width+Neighbor.x]-Image[T.y*width+T.x])<=Threshold ) )
					{
						//Neighbor.x = T.x;
						//Neighbor.y = T.y-1;
						
						//if( Regions[i].IsMember(Neighbor) == false )
						//{
						//	Regions[i].AddElement(Neighbor);
						//	n_Grow++;
						//}

						if( CheckTable[Neighbor.x][Neighbor.y] == false)
						{
							Regions[i].AddElement(Neighbor);
							CheckTable[Neighbor.x][Neighbor.y] = true;
							n_Grow++;
						}
					}
				}

				Neighbor.x = T.x-1;
				Neighbor.y = T.y;

				// Check Left pixel
				if( (Neighbor.y >= 0 && Neighbor.y < height) && (Neighbor.x >= 0 && Neighbor.x < width) )
				{
					if( (abs(Image[(Neighbor.y)*width+Neighbor.x]-Image[T.y*width+T.x])<=Threshold ) )
					{
						//Neighbor.x = T.x-1;
						//Neighbor.y = T.y;
						
						//if( Regions[i].IsMember(Neighbor) == false )
						//{
						//	Regions[i].AddElement(Neighbor);
						//	n_Grow++;
						//}

						if( CheckTable[Neighbor.x][Neighbor.y] == false)
						{
							Regions[i].AddElement(Neighbor);
							CheckTable[Neighbor.x][Neighbor.y] = true;
							n_Grow++;
						}
					}
				}

				Neighbor.x = T.x+1;
				Neighbor.y = T.y;

				// Check Right pixel
				if( (Neighbor.y >= 0 && Neighbor.y < height) && (Neighbor.x >= 0 && Neighbor.x < width) )
				{
					if( (abs(Image[(Neighbor.y)*width+Neighbor.x]-Image[T.y*width+T.x])<Threshold ) )
					{
						//Neighbor.x = T.x+1;
						//Neighbor.y = T.y;
					
						//if( Regions[i].IsMember(Neighbor) == false )
						//{
						//	Regions[i].AddElement(Neighbor);
						//	n_Grow++;
						//}

						if( CheckTable[Neighbor.x][Neighbor.y] == false)
						{
							Regions[i].AddElement(Neighbor);
							CheckTable[Neighbor.x][Neighbor.y] = true;
							n_Grow++;
						}
					}
				}

			}

		} while(n_Grow != 0);
		//loop_reducer.clear();

		int n = Regions[i].Ele_Num;
		//int m = loop_reducer[(int)loop_reducer.size()-2];

		for (int k=0; k<n; k++)
		{
			ImageCoord C = Regions[i].Elements[k];	
			Result[C.x+(C.y*width)] = 0;
		}

		loop_reducer.clear();
	}

	memcpy(Image, Result, width*height*sizeof(unsigned short));
	delete[] Result;
	delete[] Region;
	delete[] Regions;

	for(int i=0; i<width; i++)
		delete[] CheckTable[i];
	delete[] CheckTable;
}

void ImageFilter::CorrectRegionGrowing(unsigned short* Image, int width, int height, ImageCoord* Seeds, int Num_Seeds, int Threshold)
{
	bool **CheckTable;  // 當(i,j)是區域元素時, 令[i][j] = true
	CheckTable = new bool*[width];
	for(int i=0; i<width; i++)
		CheckTable[i] = new bool[height];


	ImageRegion* Regions = new ImageRegion[Num_Seeds];
	//vector<ImageCoord>* Region = new vector<ImageCoord>[Num_Seeds];
	unsigned int n_Grow;   // 紀錄每次迭代的像素增加數目
	unsigned short* Result = new unsigned short[width*height];   // 區域成長後的影像
	ImageCoord T, Neighbor;     // T是區域內的像素
	vector<int> loop_reducer;   // 減少每次迭代的判斷數目

	//memcpy(Result, Image, width*height*sizeof(unsigned short));
	int size = width*height;

	for(int i=0; i<width; i++)
	{
		for(int j=0; j<height; j++)
		{
			CheckTable[i][j]=false;
		}
	}

	for(int i=0; i<size; i++)
		Result[i] = 255;


	// 為每個種子點設一個區域
	for(int i=0; i<Num_Seeds; i++)
	{
		Regions[i].AddElement(Seeds[i]);
		CheckTable[Seeds[i].x][Seeds[i].y]=true;
		loop_reducer.push_back(0);

		// 第i個區域成長，直到成長完才處理第i+1個區域
		do 
		{
			n_Grow = 0;

			// 待完成
			int l = (int)loop_reducer.size()-1;
			int m = loop_reducer[l];
			int n = (int)Regions[i].Ele_Num;
			loop_reducer.push_back(n);

			for(int j=m; j<n; j++)
			{
				T = Regions[i].Elements[j];

				Neighbor.x = T.x;
				Neighbor.y = T.y+1;

				// Check Uper pixel
				if( ((int)Neighbor.y >= 0 && (int)Neighbor.y < height) && ((int)Neighbor.x >= 0 && (int)Neighbor.x < width) )
				{
					if( Image[(Neighbor.y)*width+Neighbor.x] > Threshold )
					{

						// 若不是區域內的已存在像素，則加入到區域中
						//if( Regions[i].IsMember(Neighbor) == false )
						//{
						//	Regions[i].AddElement(Neighbor);
						//	n_Grow++;
						//}

						if( CheckTable[Neighbor.x][Neighbor.y] == false)
						{
							Regions[i].AddElement(Neighbor);
							CheckTable[Neighbor.x][Neighbor.y] = true;
							n_Grow++;
						}
					}
				}

				Neighbor.x = T.x;
				Neighbor.y = T.y-1;

				// Check Lower pixel
				if( (Neighbor.y >= 0 && Neighbor.y < height) && (Neighbor.x >= 0 && Neighbor.x < width) ) 
				{
					if( Image[(Neighbor.y)*width+Neighbor.x] > Threshold )
					{
						//Neighbor.x = T.x;
						//Neighbor.y = T.y-1;

						//if( Regions[i].IsMember(Neighbor) == false )
						//{
						//	Regions[i].AddElement(Neighbor);
						//	n_Grow++;
						//}

						if( CheckTable[Neighbor.x][Neighbor.y] == false)
						{
							Regions[i].AddElement(Neighbor);
							CheckTable[Neighbor.x][Neighbor.y] = true;
							n_Grow++;
						}
					}
				}

				Neighbor.x = T.x-1;
				Neighbor.y = T.y;

				// Check Left pixel
				if( (Neighbor.y >= 0 && Neighbor.y < height) && (Neighbor.x >= 0 && Neighbor.x < width) )
				{
					if( (Image[(Neighbor.y)*width+Neighbor.x] > Threshold ) )
					{
						//Neighbor.x = T.x-1;
						//Neighbor.y = T.y;

						//if( Regions[i].IsMember(Neighbor) == false )
						//{
						//	Regions[i].AddElement(Neighbor);
						//	n_Grow++;
						//}

						if( CheckTable[Neighbor.x][Neighbor.y] == false)
						{
							Regions[i].AddElement(Neighbor);
							CheckTable[Neighbor.x][Neighbor.y] = true;
							n_Grow++;
						}
					}
				}

				Neighbor.x = T.x+1;
				Neighbor.y = T.y;

				// Check Right pixel
				if( (Neighbor.y >= 0 && Neighbor.y < height) && (Neighbor.x >= 0 && Neighbor.x < width) )
				{
					if( Image[(Neighbor.y)*width+Neighbor.x] > Threshold )
					{
						//Neighbor.x = T.x+1;
						//Neighbor.y = T.y;

						//if( Regions[i].IsMember(Neighbor) == false )
						//{
						//	Regions[i].AddElement(Neighbor);
						//	n_Grow++;
						//}

						if( CheckTable[Neighbor.x][Neighbor.y] == false)
						{
							Regions[i].AddElement(Neighbor);
							CheckTable[Neighbor.x][Neighbor.y] = true;
							n_Grow++;
						}
					}
				}

			}

		} while(n_Grow != 0);
		//loop_reducer.clear();

		int n = Regions[i].Ele_Num;
		//int m = loop_reducer[(int)loop_reducer.size()-2];

		for (int k=0; k<n; k++)
		{
			ImageCoord C = Regions[i].Elements[k];	
			Result[C.x+(C.y*width)] = 0;
		}

		loop_reducer.clear();
	}

	memcpy(Image, Result, width*height*sizeof(unsigned short));
	delete[] Result;
	//delete[] Region;
	delete[] Regions;

	for(int i=0; i<width; i++)
		delete[] CheckTable[i];
	delete[] CheckTable;
}

void ImageFilter::CorrectRegionGrowing(unsigned short* Image, int width, int height, ImageCoord* Seeds, int Num_Seeds, int Threshold, ImageRegion* Regions)
{
	bool **CheckTable;  // 當(i,j)是區域元素時, 令[i][j] = true
	CheckTable = new bool*[width];
	for(int i=0; i<width; i++)
		CheckTable[i] = new bool[height];


	//ImageRegion* Regions = new ImageRegion[Num_Seeds];
	unsigned int n_Grow;   // 紀錄每次迭代的像素增加數目
	unsigned short* Result = new unsigned short[width*height];   // 區域成長後的影像
	ImageCoord T, Neighbor;     // T是區域內的像素
	vector<int> loop_reducer;   // 減少每次迭代的判斷數目

	int size = width*height;

	for(int i=0; i<width; i++)
	{
		for(int j=0; j<height; j++)
		{
			CheckTable[i][j]=false;
		}
	}

	for(int i=0; i<size; i++)
		Result[i] = 255;


	// 為每個種子點設一個區域
	for(int i=0; i<Num_Seeds; i++)
	{
		Regions[i].AddElement(Seeds[i]);
		CheckTable[Seeds[i].x][Seeds[i].y]=true;
		loop_reducer.push_back(0);

		// 第i個區域成長，直到成長完才處理第i+1個區域
		do 
		{
			n_Grow = 0;

			// 待完成
			int l = (int)loop_reducer.size()-1;
			int m = loop_reducer[l];
			int n = (int)Regions[i].Ele_Num;
			loop_reducer.push_back(n);

			for(int j=m; j<n; j++)
			{
				T = Regions[i].Elements[j];

				Neighbor.x = T.x;
				Neighbor.y = T.y+1;

				// Check Uper pixel
				if( ((int)Neighbor.y >= 0 && (int)Neighbor.y < height) && ((int)Neighbor.x >= 0 && (int)Neighbor.x < width) )
				{
					if( Image[(Neighbor.y)*width+Neighbor.x] > Threshold )
					{
						if( CheckTable[Neighbor.x][Neighbor.y] == false)
						{
							Regions[i].AddElement(Neighbor);
							CheckTable[Neighbor.x][Neighbor.y] = true;
							n_Grow++;
						}
					}
				}

				Neighbor.x = T.x;
				Neighbor.y = T.y-1;

				// Check Lower pixel
				if( (Neighbor.y >= 0 && Neighbor.y < height) && (Neighbor.x >= 0 && Neighbor.x < width) ) 
				{
					if( Image[(Neighbor.y)*width+Neighbor.x] > Threshold )
					{
						if( CheckTable[Neighbor.x][Neighbor.y] == false)
						{
							Regions[i].AddElement(Neighbor);
							CheckTable[Neighbor.x][Neighbor.y] = true;
							n_Grow++;
						}
					}
				}

				Neighbor.x = T.x-1;
				Neighbor.y = T.y;

				// Check Left pixel
				if( (Neighbor.y >= 0 && Neighbor.y < height) && (Neighbor.x >= 0 && Neighbor.x < width) )
				{
					if( (Image[(Neighbor.y)*width+Neighbor.x] > Threshold ) )
					{

						if( CheckTable[Neighbor.x][Neighbor.y] == false)
						{
							Regions[i].AddElement(Neighbor);
							CheckTable[Neighbor.x][Neighbor.y] = true;
							n_Grow++;
						}
					}
				}

				Neighbor.x = T.x+1;
				Neighbor.y = T.y;

				// Check Right pixel
				if( (Neighbor.y >= 0 && Neighbor.y < height) && (Neighbor.x >= 0 && Neighbor.x < width) )
				{
					if( Image[(Neighbor.y)*width+Neighbor.x] > Threshold )
					{
						if( CheckTable[Neighbor.x][Neighbor.y] == false)
						{
							Regions[i].AddElement(Neighbor);
							CheckTable[Neighbor.x][Neighbor.y] = true;
							n_Grow++;
						}
					}
				}

			}

		} while(n_Grow != 0);

		int n = Regions[i].Ele_Num;

		for (int k=0; k<n; k++)
		{
			ImageCoord C = Regions[i].Elements[k];	
			Result[C.x+(C.y*width)] = 0;
		}

		loop_reducer.clear();
	}

	memcpy(Image, Result, width*height*sizeof(unsigned short));
	delete[] Result;
	//delete[] Regions;

	for(int i=0; i<width; i++)
		delete[] CheckTable[i];
	delete[] CheckTable;
}

void ImageFilter::CorrectRegionGrowing(unsigned short* Image, int width, int height, ImageCoord* Seeds, int Num_Seeds, unsigned int* Thresholds, ImageRegion* Regions)
{
	bool **CheckTable;  // 當(i,j)是區域元素時, 令[i][j] = true
	CheckTable = new bool*[width];
	for(int i=0; i<width; i++)
		CheckTable[i] = new bool[height];


	//ImageRegion* Regions = new ImageRegion[Num_Seeds];
	unsigned int n_Grow;   // 紀錄每次迭代的像素增加數目
	unsigned short* Result = new unsigned short[width*height];   // 區域成長後的影像
	ImageCoord T, Neighbor;     // T是區域內的像素
	vector<int> loop_reducer;   // 減少每次迭代的判斷數目

	int size = width*height;

	for(int i=0; i<width; i++)
	{
		for(int j=0; j<height; j++)
		{
			CheckTable[i][j]=false;
		}
	}

	for(int i=0; i<size; i++)
		Result[i] = 255;


	// 為每個種子點設一個區域
	for(int i=0; i<Num_Seeds; i++)
	{
		Regions[i].AddElement(Seeds[i]);
		CheckTable[Seeds[i].x][Seeds[i].y]=true;
		loop_reducer.push_back(0);

		// 第i個區域成長，直到成長完才處理第i+1個區域
		do 
		{
			n_Grow = 0;

			// 待完成
			int l = (int)loop_reducer.size()-1;
			int m = loop_reducer[l];
			int n = (int)Regions[i].Ele_Num;
			loop_reducer.push_back(n);

			for(int j=m; j<n; j++)
			{
				T = Regions[i].Elements[j];

				Neighbor.x = T.x;
				Neighbor.y = T.y+1;

				// Check Uper pixel
				if( ((int)Neighbor.y >= 0 && (int)Neighbor.y < height) && ((int)Neighbor.x >= 0 && (int)Neighbor.x < width) )
				{
					if( Image[(Neighbor.y)*width+Neighbor.x] > Thresholds[i] )
					{
						if( CheckTable[Neighbor.x][Neighbor.y] == false)
						{
							Regions[i].AddElement(Neighbor);
							CheckTable[Neighbor.x][Neighbor.y] = true;
							n_Grow++;
						}
					}
				}

				Neighbor.x = T.x;
				Neighbor.y = T.y-1;

				// Check Lower pixel
				if( (Neighbor.y >= 0 && Neighbor.y < height) && (Neighbor.x >= 0 && Neighbor.x < width) ) 
				{
					if( Image[(Neighbor.y)*width+Neighbor.x] > Thresholds[i] )
					{
						if( CheckTable[Neighbor.x][Neighbor.y] == false)
						{
							Regions[i].AddElement(Neighbor);
							CheckTable[Neighbor.x][Neighbor.y] = true;
							n_Grow++;
						}
					}
				}

				Neighbor.x = T.x-1;
				Neighbor.y = T.y;

				// Check Left pixel
				if( (Neighbor.y >= 0 && Neighbor.y < height) && (Neighbor.x >= 0 && Neighbor.x < width) )
				{
					if( (Image[(Neighbor.y)*width+Neighbor.x] > Thresholds[i] ) )
					{

						if( CheckTable[Neighbor.x][Neighbor.y] == false)
						{
							Regions[i].AddElement(Neighbor);
							CheckTable[Neighbor.x][Neighbor.y] = true;
							n_Grow++;
						}
					}
				}

				Neighbor.x = T.x+1;
				Neighbor.y = T.y;

				// Check Right pixel
				if( (Neighbor.y >= 0 && Neighbor.y < height) && (Neighbor.x >= 0 && Neighbor.x < width) )
				{
					if( Image[(Neighbor.y)*width+Neighbor.x] > Thresholds[i] )
					{
						if( CheckTable[Neighbor.x][Neighbor.y] == false)
						{
							Regions[i].AddElement(Neighbor);
							CheckTable[Neighbor.x][Neighbor.y] = true;
							n_Grow++;
						}
					}
				}

			}

		} while(n_Grow != 0);

		int n = Regions[i].Ele_Num;

		for (int k=0; k<n; k++)
		{
			ImageCoord C = Regions[i].Elements[k];	
			Result[C.x+(C.y*width)] = 0;
		}

		loop_reducer.clear();
	}

	memcpy(Image, Result, width*height*sizeof(unsigned short));
	delete[] Result;
	//delete[] Regions;

	for(int i=0; i<width; i++)
		delete[] CheckTable[i];
	delete[] CheckTable;
}

//void ImageFilter::SearchRegionContour(unsigned short* image, int width, int height, ImageRegion* Region, ImageRegion* Contour, unsigned short threshold)
//{
//	CString str;
//	int Dir_x, Dir_y;
//	Dir_x = Dir_y = 0;
//	unsigned int DirIdx = 0;
//	ImageCoord startnode, Pixel; //輪廓巡邊搜尋的起點
//	ImageCoord currentnode, lastnode;
//	//ImageCoord P1, P2, P3, P4;
//	int P1_x, P1_y;
//	int P2_x, P2_y;
//	int P3_x, P3_y;
//	int P4_x, P4_y;
//	unsigned int Idx1, Idx2, Idx3, Idx4;
//	startnode = Region->Elements[0];
//
//	int n = Region->Ele_Num;
//
//	for (int i=1; i<n; i++)  //設定四近鄰尋邊的起點
//	{
//		Pixel = Region->Elements[i];
//		if (startnode.y < Pixel.y)
//		{
//			startnode = Pixel;
//		}
//	}
//	
//	currentnode = startnode; // 當前所在節點
//	currentnode.y+=1;
//	lastnode = currentnode;  // 前刻所在節點
//
//	//=========== 決定初始前進方向 ==============
//	P1_x = currentnode.x-1;
//	P1_y = currentnode.y;
//	Idx1 = P1_x+P1_y*width;
//	//int g1 = image[Idx1];
//
//	P2_x = currentnode.x;
//	P2_y = currentnode.y;
//	Idx2 = P2_x+P2_y*width;
//	//int g2 = image[Idx2];
//
//	P3_x = currentnode.x-1;
//	P3_y = currentnode.y-1;
//	Idx3 = P3_x+P3_y*width;
//	//int g3 = image[Idx3];
//
//	P4_x = currentnode.x;
//	P4_y = currentnode.y-1;
//	Idx4 = P4_x+P4_y*width;
//	//int g4 = image[Idx4];
//
//	if( (image[Idx2]<=threshold) && (image[Idx4>threshold]) ){
//		currentnode.x+=1;
//	}
//	else if( (image[Idx1]<=threshold) && (image[Idx2]>threshold) ){
//		currentnode.y+=1;
//	}
//	else if( (image[Idx3]<=threshold) && (image[Idx1]>threshold) ){
//		currentnode.x-=1;
//	}
//	else{
//		currentnode.y-=1;
//	}
//
//	//=========== 四近鄰尋邊 , 尋邊方向的右側為區域內部===========
//	do
//	{
//		Dir_x = currentnode.x-lastnode.x;
//		Dir_y = currentnode.y-lastnode.y;
//
//		lastnode = currentnode;
//
//		if(Dir_x == 1 && Dir_y == 0)
//			DirIdx = 1;
//		else if(Dir_x == 0 && Dir_y == 1)
//			DirIdx = 2;
//		else if(Dir_x == -1 && Dir_y == 0)
//			DirIdx = 3;
//		else if(Dir_x == 0 && Dir_y == -1)
//			DirIdx = 4;
//		else{}
//		
//		P1_x = currentnode.x-1;
//		P1_y = currentnode.y;
//		Idx1 = P1_x+P1_y*width;
//		//int g1 = image[Idx1];
//
//		P2_x = currentnode.x;
//		P2_y = currentnode.y;
//		Idx2 = P2_x+P2_y*width;
//		//int g2 = image[Idx2];
//
//		P3_x = currentnode.x-1;
//		P3_y = currentnode.y-1;
//		Idx3 = P3_x+P3_y*width;
//		//int g3 = image[Idx3];
//
//		P4_x = currentnode.x;
//		P4_y = currentnode.y-1;
//		Idx4 = P4_x+P4_y*width;
//		//int g4 = image[Idx4];
//
//		switch (DirIdx)
//		{
//		case 1: //由左進入
//			if( (IsOutside(width, height, P2_x, P2_y)&&IsOutside(width, height, P4_x, P4_y)) || ((image[Idx3]>threshold)&&(image[Idx4]<=threshold)) )
//				currentnode.y-=1;
//			else if( (IsOutside(width, height, P1_x, P1_y)&&IsOutside(width, height, P2_x, P2_y)) || ((image[Idx4]>threshold)&&(image[Idx2]<=threshold)))
//				currentnode.x+=1;
//			else
//				currentnode.y+=1;
//
//			Contour->AddElement(currentnode);  // 將輪廓像素座標存入容器中
//
//			break;
//		case 2: //由下進入
//			if( (IsOutside(width, height, P1_x, P1_y)&&IsOutside(width, height, P2_x, P2_y)) || ((image[Idx4]>threshold)&&(image[Idx2]<=threshold)) )
//				currentnode.x+=1;
//			else if( (IsOutside(width, height, P1_x, P1_y)&&IsOutside(width, height, P3_x, P3_y)) || ((image[Idx2]>threshold)&&(image[Idx1]<=threshold)))
//				currentnode.y+=1;
//			else
//				currentnode.x-=1;
//			
//			Contour->AddElement(currentnode);  // 將輪廓像素座標存入容器中
//			break;
//		case 3: //由右進入
//			if( (IsOutside(width, height, P1_x, P1_y)&&IsOutside(width, height, P3_x, P3_y)) || ((image[Idx2]>threshold)&&(image[Idx1]<=threshold)) )
//				currentnode.y+=1;
//			else if( (IsOutside(width, height, P3_x, P3_y)&&IsOutside(width, height, P4_x, P4_y)) || ((image[Idx1]>threshold)&&(image[Idx3]<=threshold)))
//				currentnode.x-=1;
//			else
//				currentnode.y-=1;
//		
//			Contour->AddElement(currentnode);  // 將輪廓像素座標存入容器中
//			break;
//		case 4: //由上進入
//			if( (IsOutside(width, height, P3_x, P3_y)&&IsOutside(width, height, P4_x, P4_y)) || ((image[Idx1]>threshold)&&(image[Idx3]<=threshold)) )
//				currentnode.x-=1;
//			else if( (IsOutside(width, height, P2_x, P2_y)&&IsOutside(width, height, P4_x, P4_y)) || ((image[Idx3]>threshold)&&(image[Idx4]<=threshold)))
//				currentnode.y-=1;
//			else
//				currentnode.x+=1;
//			
//			Contour->AddElement(currentnode);  // 將輪廓像素座標存入容器中
//			break;
//		default:
//			AfxMessageBox(_T("區域輪廓搜尋發生錯誤!"));
//			break;
//		}
//
//	}while(currentnode.x != startnode.x && currentnode.y != startnode.y);
//}

//void ImageFilter::SearchRegionContour_2(unsigned short* image, int width, int height, ImageRegion* Region, ImageRegion* Contour, unsigned short threshold)
//{
//	CString str;
//	int Dir_x, Dir_y;
//	Dir_x = Dir_y = 0;
//	unsigned int DirIdx = 0;
//	ImageCoord startnode, Pixel; //輪廓巡邊搜尋的起點
//	ImageCoord currentnode, lastnode;
//	//ImageCoord P1, P2, P3, P4;
//	int P1_x, P1_y;
//	int P2_x, P2_y;
//	int P3_x, P3_y;
//	int P4_x, P4_y;
//	unsigned int Idx1, Idx2, Idx3, Idx4;
//	int P5_x, P5_y;
//	int P6_x, P6_y;
//	int P7_x, P7_y;
//	int P8_x, P8_y;
//	unsigned int Idx5, Idx6, Idx7, Idx8;
//	bool End = false;
//
//	startnode = Region->Elements[0];
//
//	int n = Region->Ele_Num;
//
//	for (int i=1; i<n; i++)  //設定四近鄰尋邊的起點
//	{
//		Pixel = Region->Elements[i];
//		if (startnode.y < Pixel.y)
//		{
//			startnode = Pixel;
//		}
//	}
//
//	currentnode = startnode; // 當前所在
//	lastnode = currentnode;  // 前刻所在
//
//	//=========== 決定初始前進方向 ==============
//	//右上
//	P1_x = currentnode.x+1;
//	P1_y = currentnode.y+1;
//	Idx1 = P1_x+P1_y*width;
//	int g1 = image[Idx1];
//
//	//右下
//	P2_x = currentnode.x+1;
//	P2_y = currentnode.y-1;
//	Idx2 = P2_x+P2_y*width;
//	int g2 = image[Idx2];
//
//	//左下
//	P3_x = currentnode.x-1;
//	P3_y = currentnode.y-1;
//	Idx3 = P3_x+P3_y*width;
//	int g3 = image[Idx3];
//
//	//左上
//	P4_x = currentnode.x-1;
//	P4_y = currentnode.y+1;
//	Idx4 = P4_x+P4_y*width;
//	int g4 = image[Idx4];
//
//	//右
//	P5_x = currentnode.x+1;
//	P5_y = currentnode.y;
//	Idx5 = P5_x+P5_y*width;
//	int g5 = image[Idx5];
//
//	//下
//	P6_x = currentnode.x;
//	P6_y = currentnode.y-1;
//	Idx6 = P6_x+P6_y*width;
//	int g6 = image[Idx6];
//
//	//左
//	P7_x = currentnode.x-1;
//	P7_y = currentnode.y;
//	Idx7 = P7_x+P7_y*width;
//	int g7 = image[Idx7];
//
//	//上
//	P8_x = currentnode.x;
//	P8_y = currentnode.y+1;
//	Idx8 = P8_x+P8_y*width;
//	int g8 = image[Idx8];
//
//	if( (image[Idx2]>threshold) && (image[Idx5]>threshold) && (image[Idx1<=threshold]) ){
//		currentnode.x+=1;
//	}
//	else if( (image[Idx1]>threshold) && (image[Idx8]>threshold) && (image[Idx4]<=threshold) ){
//		currentnode.y+=1;
//	}
//	else if( (image[Idx4]>threshold) && (image[Idx7]>threshold) && (image[Idx3]<=threshold) ){
//		currentnode.x-=1;
//	}
//	else if( (image[Idx3]>threshold) && (image[Idx6]>threshold) && (image[Idx2]<=threshold) ){
//		currentnode.y-=1;
//	}
//	else//AfxMessageBox(_T("Error!"));
//	{
//		startnode.y -= 1;
//		currentnode = startnode; // 當前所在
//		lastnode = currentnode;  // 前刻所在
//
//		//右上
//		P1_x = currentnode.x+1;
//		P1_y = currentnode.y+1;
//		Idx1 = P1_x+P1_y*width;
//		int g1 = image[Idx1];
//
//		//右下
//		P2_x = currentnode.x+1;
//		P2_y = currentnode.y-1;
//		Idx2 = P2_x+P2_y*width;
//		int g2 = image[Idx2];
//
//		//左下
//		P3_x = currentnode.x-1;
//		P3_y = currentnode.y-1;
//		Idx3 = P3_x+P3_y*width;
//		int g3 = image[Idx3];
//
//		//左上
//		P4_x = currentnode.x-1;
//		P4_y = currentnode.y+1;
//		Idx4 = P4_x+P4_y*width;
//		int g4 = image[Idx4];
//
//		//右
//		P5_x = currentnode.x+1;
//		P5_y = currentnode.y;
//		Idx5 = P5_x+P5_y*width;
//		int g5 = image[Idx5];
//
//		//下
//		P6_x = currentnode.x;
//		P6_y = currentnode.y-1;
//		Idx6 = P6_x+P6_y*width;
//		int g6 = image[Idx6];
//
//		//左
//		P7_x = currentnode.x-1;
//		P7_y = currentnode.y;
//		Idx7 = P7_x+P7_y*width;
//		int g7 = image[Idx7];
//
//		//上
//		P8_x = currentnode.x;
//		P8_y = currentnode.y+1;
//		Idx8 = P8_x+P8_y*width;
//		int g8 = image[Idx8];
//
//		if( (image[Idx2]>threshold) && (image[Idx5]>threshold) && (image[Idx1<=threshold]) ){
//			currentnode.x+=1;
//		}
//		else if( (image[Idx1]>threshold) && (image[Idx8]>threshold) && (image[Idx4]<=threshold) ){
//			currentnode.y+=1;
//		}
//		else if( (image[Idx4]>threshold) && (image[Idx7]>threshold) && (image[Idx3]<=threshold) ){
//			currentnode.x-=1;
//		}
//		else if( (image[Idx3]>threshold) && (image[Idx6]>threshold) && (image[Idx2]<=threshold) ){
//			currentnode.y-=1;
//		}
//		else
//			AfxMessageBox(_T("Error!"));
//	}
//		
//
//	Contour->AddElement(currentnode);  // 將輪廓像素座標存入容器中
//
//	//=========== 四近鄰尋邊 , 尋邊方向的右側為區域內部===========
//	do
//	{
//		Dir_x = currentnode.x-lastnode.x;
//		Dir_y = currentnode.y-lastnode.y;
//
//		lastnode = currentnode;
//
//		if(Dir_x == 1 && Dir_y == 0)
//			DirIdx = 1;
//		else if(Dir_x == 0 && Dir_y == 1)
//			DirIdx = 2;
//		else if(Dir_x == -1 && Dir_y == 0)
//			DirIdx = 3;
//		else if(Dir_x == 0 && Dir_y == -1)
//			DirIdx = 4;
//		else{}
//
//		//右上
//		P1_x = currentnode.x+1;
//		P1_y = currentnode.y+1;
//		Idx1 = P1_x+P1_y*width;
//		int g1 = image[Idx1];
//
//		//右下
//		P2_x = currentnode.x+1;
//		P2_y = currentnode.y-1;
//		Idx2 = P2_x+P2_y*width;
//		int g2 = image[Idx2];
//
//		//左下
//		P3_x = currentnode.x-1;
//		P3_y = currentnode.y-1;
//		Idx3 = P3_x+P3_y*width;
//		int g3 = image[Idx3];
//
//		//左上
//		P4_x = currentnode.x-1;
//		P4_y = currentnode.y+1;
//		Idx4 = P4_x+P4_y*width;
//		int g4 = image[Idx4];
//
//		////右
//		//P5_x = currentnode.x+1;
//		//P5_y = currentnode.y;
//		//Idx5 = P5_x+P5_y*width;
//		//int g5 = image[Idx5];
//
//		////下
//		//P6_x = currentnode.x;
//		//P6_y = currentnode.y-1;
//		//Idx6 = P6_x+P6_y*width;
//		//int g6 = image[Idx6];
//
//		////左
//		//P7_x = currentnode.x-1;
//		//P7_y = currentnode.y;
//		//Idx7 = P7_x+P7_y*width;
//		//int g7 = image[Idx7];
//
//		////上
//		//P8_x = currentnode.x;
//		//P8_y = currentnode.y+1;
//		//Idx8 = P8_x+P8_y*width;
//		//int g8 = image[Idx8];
//
//		switch (DirIdx)
//		{
//		case 1: //由左進入
//			if( ((image[Idx3]>threshold)/*&&(image[Idx6]>threshold)*/&&(image[Idx2]<=threshold)) )
//				currentnode.y-=1;
//			else if( ((image[Idx2]>threshold)/*&&(image[Idx5]>threshold)*/&&(image[Idx1]<=threshold)) )
//				currentnode.x+=1;
//			else if ( ((image[Idx1]>threshold)/*&&(image[Idx8]>threshold)*/&&(image[Idx4]<=threshold)) )
//				currentnode.y+=1;
//			else
//				End = true;
//				//currentnode.x-=1;
//
//			Contour->AddElement(currentnode);  // 將輪廓像素座標存入容器中
//
//			break;
//		case 2: //由下進入
//			if( ((image[Idx2]>threshold)/*&&(image[Idx5]>threshold)*/&&(image[Idx1]<=threshold)) )
//				currentnode.x+=1;
//			else if( ((image[Idx1]>threshold)/*&&(image[Idx8]>threshold)*/&&(image[Idx4]<=threshold)))
//				currentnode.y+=1;
//			else if( ((image[Idx4]>threshold)/*&&(image[Idx7]>threshold)*/&&(image[Idx3]<=threshold)) )
//				currentnode.x-=1;
//			else
//				End = true;
//				//currentnode.y-=1;
//
//			Contour->AddElement(currentnode);  // 將輪廓像素座標存入容器中
//			break;
//		case 3: //由右進入
//			if( ((image[Idx1]>threshold)/*&&(image[Idx8]>threshold)*/&&(image[Idx4]<=threshold)) )
//				currentnode.y+=1;
//			else if( ((image[Idx4]>threshold)/*&&(image[Idx7]>threshold)*/&&(image[Idx3]<=threshold)) )
//				currentnode.x-=1;
//			else if( ((image[Idx3]>threshold)/*&&(image[Idx6]>threshold)*/&&(image[Idx2]<=threshold)) )
//				currentnode.y-=1;
//			else
//				End = true;
//				//currentnode.x+=1;
//
//			Contour->AddElement(currentnode);  // 將輪廓像素座標存入容器中
//			break;
//		case 4: //由上進入
//			if( ((image[Idx4]>threshold)/*&&(image[Idx7]>threshold)*/&&(image[Idx3]<=threshold)) )
//				currentnode.x-=1;
//			else if( ((image[Idx3]>threshold)/*&&(image[Idx6]>threshold)*/&&(image[Idx2]<=threshold)) )
//				currentnode.y-=1;
//			else if( ((image[Idx2]>threshold)/*&&(image[Idx5]>threshold)*/&&(image[Idx1]<=threshold)) )
//				currentnode.x+=1;
//			else
//				End = true;
//				//currentnode.y+=1;
//
//			Contour->AddElement(currentnode);  // 將輪廓像素座標存入容器中
//			break;
//		default:
//			AfxMessageBox(_T("區域輪廓搜尋發生錯誤!"));
//			break;
//		}
//
//	}while( (currentnode.x != startnode.x || currentnode.y != startnode.y) && End != true);
//}

void ImageFilter::SearchRegionContour_3(unsigned short* image, int width, int height, ImageRegion* Region, ImageRegion* Contour, unsigned short threshold)
{
	CString str;
	int Dir_x, Dir_y;
	Dir_x = Dir_y = 0;
	unsigned int DirIdx = 0;
	ImageCoord startnode, Pixel; //輪廓巡邊搜尋的起點
	ImageCoord currentnode, lastnode;
	//ImageCoord P1, P2, P3, P4;
	int P1_x, P1_y;
	int P2_x, P2_y;
	int P3_x, P3_y;
	int P4_x, P4_y;
	unsigned int Idx1, Idx2, Idx3, Idx4;
	startnode = Region->Elements[0];

	// 測試當idx超出邊界
	//int x1 = image[-1];
	//int x2 = image[width*height+1];
	//

	int n = Region->Ele_Num;

	for (int i=1; i<n; i++)  //設定四近鄰尋邊的起點
	{
		Pixel = Region->Elements[i];
		if (startnode.y < Pixel.y)
		{
			startnode = Pixel;
		}
	}

	startnode.y+=1;
	currentnode = startnode; // 當前所在節點
	lastnode = currentnode;  // 前刻所在節點

	//=========== 決定初始前進方向 ==============
	P1_x = currentnode.x;
	P1_y = currentnode.y;
	Idx1 = P1_x+P1_y*width;
	//int g1 = image[Idx1];

	P2_x = currentnode.x;
	P2_y = currentnode.y-1;
	Idx2 = P2_x+P2_y*width;
	//int g2 = image[Idx2];

	P3_x = currentnode.x-1;
	P3_y = currentnode.y-1;
	Idx3 = P3_x+P3_y*width;
	//int g3 = image[Idx3];

	P4_x = currentnode.x-1;
	P4_y = currentnode.y;
	Idx4 = P4_x+P4_y*width;
	//int g4 = image[Idx4];

	if( (image[Idx2]>threshold) && (image[Idx1]<=threshold) ){
		currentnode.x+=1;
	}
	else if( (image[Idx2]<=threshold) && (image[Idx3]>threshold) ){
		currentnode.y-=1;
	}
	else if( (image[Idx3]<=threshold) && (image[Idx4]>threshold) ){
		currentnode.x-=1;
	}
	else if( (image[Idx4]<=threshold) && (image[Idx1]>threshold) ){
		currentnode.y+=1;
	}
	else
		AfxMessageBox(_T("Error!"));

	//=========== 四近鄰尋邊 , 尋邊方向的右側為區域內部===========
	do
	{
		Dir_x = currentnode.x-lastnode.x;
		Dir_y = currentnode.y-lastnode.y;

		lastnode = currentnode;

		if(Dir_x == 1 && Dir_y == 0)
			DirIdx = 1;
		else if(Dir_x == 0 && Dir_y == 1)
			DirIdx = 2;
		else if(Dir_x == -1 && Dir_y == 0)
			DirIdx = 3;
		else if(Dir_x == 0 && Dir_y == -1)
			DirIdx = 4;
		else{DirIdx = 0;}

		P1_x = currentnode.x;
		P1_y = currentnode.y;
		Idx1 = P1_x+P1_y*width;
		//int g1 = image[Idx1];

		P2_x = currentnode.x;
		P2_y = currentnode.y-1;
		Idx2 = P2_x+P2_y*width;
		//int g2 = image[Idx2];

		P3_x = currentnode.x-1;
		P3_y = currentnode.y-1;
		Idx3 = P3_x+P3_y*width;
		//int g3 = image[Idx3];

		P4_x = currentnode.x-1;
		P4_y = currentnode.y;
		Idx4 = P4_x+P4_y*width;
		//int g4 = image[Idx4];

		switch (DirIdx)
		{
		case 1: //由左進入
			if( (image[Idx3]>threshold)&&(image[Idx2]<=threshold) )
				currentnode.y-=1;
			else if( (image[Idx2]>threshold)&&(image[Idx1]<=threshold) )
				currentnode.x+=1;
			else if( (image[Idx1]>threshold)&&(image[Idx4]<=threshold) )
				currentnode.y+=1;
			else{}

			Contour->AddElement(currentnode);  // 將輪廓像素座標存入容器中

			break;
		case 2: //由下進入
			if( (image[Idx2]>threshold)&&(image[Idx1]<=threshold) )
				currentnode.x+=1;
			else if( (image[Idx1]>threshold)&&(image[Idx4]<=threshold) )
				currentnode.y+=1;
			else if( (image[Idx4]>threshold)&&(image[Idx3]<=threshold) )
				currentnode.x-=1;
			else{}

			Contour->AddElement(currentnode);  // 將輪廓像素座標存入容器中
			break;
		case 3: //由右進入
			if( (image[Idx1]>threshold)&&(image[Idx4]<=threshold) )
				currentnode.y+=1;
			else if( (image[Idx4]>threshold)&&(image[Idx3]<=threshold) )
				currentnode.x-=1;
			else if( (image[Idx3]>threshold)&&(image[Idx2]<=threshold) )
				currentnode.y-=1;
			else{}

			Contour->AddElement(currentnode);  // 將輪廓像素座標存入容器中
			break;
		case 4: //由上進入
			if( (image[Idx4]>threshold)&&(image[Idx3]<=threshold) )
				currentnode.x-=1;
			else if( (image[Idx3]>threshold)&&(image[Idx2]<=threshold) )
				currentnode.y-=1;
			else if( (image[Idx2]>threshold)&&(image[Idx1]<=threshold) )
				currentnode.x+=1;
			else{}

			Contour->AddElement(currentnode);  // 將輪廓像素座標存入容器中
			break;
		default:
			AfxMessageBox(_T("區域輪廓搜尋發生錯誤!"));
			break;
		}

	}while(currentnode.x != startnode.x || currentnode.y != startnode.y/*Contour->Ele_Num<100*/);

	int n1 = (int)Contour->Elements.size();
	int n2 = Contour->Ele_Num;
}

void ImageFilter::CorrectRegionGrowing_withoutFlowing(unsigned short* Image, int w, int h, ImageCoord* Seeds, int seednum, int T_i, int T_t)
{
	int T;
	T = T_i;
	//ImageRegion LastR;
	ImageRegion CurrnetR;
	ImageRegion FlowingR;
	vector<ImageCoord> FlowSeeds;
	ImageCoord P;

	int LastR_area, CurrentR_area;
	float AreaRatio;
	float Flow = 4.0/3;
	LastR_area = 1;
	CurrentR_area = 1;
	AreaRatio = CurrentR_area/LastR_area;

	do 
	{
		CurrnetR.Elements.clear();
		CorrectRegionGrowing(Image, w, h, Seeds, 1, T, &CurrnetR);
		LastR_area = CurrentR_area;
		CurrentR_area = CurrnetR.Ele_Num;
		AreaRatio = CurrentR_area/LastR_area;
		T--;

		if (AreaRatio > Flow)
		{
			FlowSeeds.clear();
		}
	} while (T == T_t);
}

void ImageFilter::DeleteRegionPole(int width, int height, int seednum, ImageRegion* GrowRegions)
{
	ImageCoord* TempRegion;
	ImageCoord P;
	int n, s;

	for(int i=0; i<seednum; i++)  // 對每個區域
	{
		n = (int)GrowRegions[i].Elements.size();

		TempRegion = new ImageCoord[n];
		for (int j=0; j<n; j++)
		{
			TempRegion[j] = GrowRegions[i].Elements[j];  // 複製區域的像素成員到暫存容器中
		}

		GrowRegions[i].Elements.clear(); // 清除原始區域, 準備刪除邊界像素
		GrowRegions[i].Ele_Num = 0;

		for (int k=0; k<n; k++)
		{
			P = TempRegion[k];

			if( ( P.x < (width-1) && P.x > 0) && (P.y < (height-1) && P.y > 0) ) //排除落在影像邊界上的區域像素
				GrowRegions[i].AddElement(TempRegion[k]);
		}

		delete[] TempRegion;
	}
}

void ImageFilter::SetImageBoundary(unsigned short* Image, int w, int h)
{
	for (int i=0; i<w; i++)
	{
		Image[i] = 0;
		Image[i + w*(h-1)] = 0;
	}

	for (int j=0; j<h; j++)
	{
		Image[j*w] = 0;
		Image[j*w + (w-1)] = 0;
	}
}

void ImageFilter::SetImageBoundary(unsigned char* Image, int w, int h)
{
	for (int i=0; i<w; i++)
	{
		Image[i] = 0;
		Image[i + w*(h-1)] = 0;
	}

	for (int j=0; j<h; j++)
	{
		Image[j*w] = 0;
		Image[j*w + (w-1)] = 0;
	}
}

void ImageFilter::RegionGrowing_8(unsigned short* Image, int w, int h, ImageCoord* Seeds, int seednum, int threshold)
{
	bool **CheckTable;
	CheckTable = new bool*[w];
	for(int i=0; i<h; i++)
		CheckTable[i] = new bool[h];

	ImageRegion* Regions = new ImageRegion[seednum];
	vector<ImageCoord>* Region = new vector<ImageCoord>[seednum];
	unsigned int n_Grow;
	unsigned short* Result = new unsigned short[w*h];
	ImageCoord T, Neighbor;
	vector<int> loop_reducer;

	//memcpy(Result, Image, width*height*sizeof(unsigned short));
	int size = w*h;

	for(int i=0; i<size; i++)
		Result[i] = 255;


	// 為每個種子點設一個區域
	for(int i=0; i<seednum; i++)
	{
		Regions[i].AddElement(Seeds[i]);
		loop_reducer.push_back(0);

		// 第i個區域成長，直到成長完才處理第i+1個區域
		do 
		{
			n_Grow = 0;

			// 待完成
			int l = (int)loop_reducer.size()-1;
			int m = loop_reducer[l];
			int n = (int)Regions[i].Ele_Num;
			loop_reducer.push_back(n);

			for(int j=m; j<n; j++)
			{
				T = Regions[i].Elements[j];

				Neighbor.x = T.x;
				Neighbor.y = T.y+1;

				// Check Uper pixel
				if( (Neighbor.y >= 0 && Neighbor.y < h) && (Neighbor.x >= 0 && Neighbor.x < w) )
				{
					if( (abs(Image[(Neighbor.y)*w+Neighbor.x]-Image[T.y*w+T.x])<=threshold ) )
					{
						// 若不是區域內的已存在像素，則加入到區域中
						if( Regions[i].IsMember(Neighbor) == false )
						{
							Regions[i].AddElement(Neighbor);
							n_Grow++;
						}
					}
				}

				Neighbor.x = T.x;
				Neighbor.y = T.y-1;

				// Check Lower pixel
				if( (Neighbor.y >= 0 && Neighbor.y < h) && (Neighbor.x >= 0 && Neighbor.x < w) ) 
				{
					if( (abs(Image[(Neighbor.y)*w+Neighbor.x]-Image[T.y*w+T.x])<=threshold ) )
					{
						if( Regions[i].IsMember(Neighbor) == false )
						{
							Regions[i].AddElement(Neighbor);
							n_Grow++;
						}
					}
				}

				Neighbor.x = T.x-1;
				Neighbor.y = T.y;

				// Check Left pixel
				if( (Neighbor.y >= 0 && Neighbor.y < h) && (Neighbor.x >= 0 && Neighbor.x < w) )
				{
					if( (abs(Image[(Neighbor.y)*w+Neighbor.x]-Image[T.y*w+T.x])<=threshold ) )
					{
						if( Regions[i].IsMember(Neighbor) == false )
						{
							Regions[i].AddElement(Neighbor);
							n_Grow++;
						}
					}
				}

				Neighbor.x = T.x+1;
				Neighbor.y = T.y;

				// Check Right pixel
				if( (Neighbor.y >= 0 && Neighbor.y < h) && (Neighbor.x >= 0 && Neighbor.x < w) )
				{
					if( (abs(Image[(Neighbor.y)*w+Neighbor.x]-Image[T.y*w+T.x])<threshold ) )
					{
						if( Regions[i].IsMember(Neighbor) == false )
						{
							Regions[i].AddElement(Neighbor);
							n_Grow++;
						}
					}
				}

				Neighbor.x = T.x+1;
				Neighbor.y = T.y+1;

				// Check Right pixel
				if( (Neighbor.y >= 0 && Neighbor.y < h) && (Neighbor.x >= 0 && Neighbor.x < w) )
				{
					if( (abs(Image[(Neighbor.y)*w+Neighbor.x]-Image[T.y*w+T.x])<threshold ) )
					{
						if( Regions[i].IsMember(Neighbor) == false )
						{
							Regions[i].AddElement(Neighbor);
							n_Grow++;
						}
					}
				}

				Neighbor.x = T.x+1;
				Neighbor.y = T.y-1;

				// Check Right pixel
				if( (Neighbor.y >= 0 && Neighbor.y < h) && (Neighbor.x >= 0 && Neighbor.x < w) )
				{
					if( (abs(Image[(Neighbor.y)*w+Neighbor.x]-Image[T.y*w+T.x])<threshold ) )
					{
						if( Regions[i].IsMember(Neighbor) == false )
						{
							Regions[i].AddElement(Neighbor);
							n_Grow++;
						}
					}
				}

				Neighbor.x = T.x-1;
				Neighbor.y = T.y+1;

				// Check Right pixel
				if( (Neighbor.y >= 0 && Neighbor.y < h) && (Neighbor.x >= 0 && Neighbor.x < w) )
				{
					if( (abs(Image[(Neighbor.y)*w+Neighbor.x]-Image[T.y*w+T.x])<threshold ) )
					{
						if( Regions[i].IsMember(Neighbor) == false )
						{
							Regions[i].AddElement(Neighbor);
							n_Grow++;
						}
					}
				}

				Neighbor.x = T.x-1;
				Neighbor.y = T.y-1;

				// Check Right pixel
				if( (Neighbor.y >= 0 && Neighbor.y < h) && (Neighbor.x >= 0 && Neighbor.x < w) )
				{
					if( (abs(Image[(Neighbor.y)*w+Neighbor.x]-Image[T.y*w+T.x])<threshold ) )
					{
						if( Regions[i].IsMember(Neighbor) == false )
						{
							Regions[i].AddElement(Neighbor);
							n_Grow++;
						}
					}
				}

			}

		} while(n_Grow != 0);
		loop_reducer.clear();

		int n = Regions[i].Ele_Num;
		for (int k=0; k<n; k++)
		{
			ImageCoord C = Regions[i].Elements[k];	
			Result[C.x+(C.y*w)] = 0;
		}
	}

	memcpy(Image, Result, w*h*sizeof(unsigned short));
	delete[] Result;
	delete[] Region;
	delete[] Regions;

	for(int i=0; i<w; i++)
		delete[] CheckTable[i];
	delete[] CheckTable;
}

void ImageFilter::AdaptiveRegionGrowing(unsigned short* Image, int w, int h, ImageCoord* Seeds, int seednum)
{
	CString str;

	bool **CheckTable;
	CheckTable = new bool*[w];
	for(int i=0; i<w; i++)
		CheckTable[i] = new bool[h];

	ImageRegion* Regions = new ImageRegion[seednum];
	vector<ImageCoord>* Region = new vector<ImageCoord>[seednum];
	unsigned int n_Grow;
	unsigned short* Result = new unsigned short[w*h];
	ImageCoord T, Neighbor;
	vector<int> loop_reducer;
	vector<int>* RegionSize = new vector<int>[seednum];

	unsigned short sort_pixels[9];
	unsigned short sort_temp;
	float mean;
	double ud, ld;              // Upper Deviation, Lower Deviation
	double T_upper, T_lower;    // Upper Threshold, Lower Threshold
	double weight = 1.5;

	int l_p_2_sum, l_p_sum, n_l;
	int u_p_2_sum, u_p_sum, n_u;
	float l_average, u_average;

	int size = w*h;

	for(int i=0; i<size; i++)
		Result[i] = 255;
	memcpy(Result, Image, w*h*sizeof(short));

	for (int i=0; i<w; i++)
	{
		for (int j=0; j<h; j++)
		{
			CheckTable[i][j] = false;
		}
	}


	// 為每個種子點設一個區域
	for(int i=0; i<seednum; i++)
	{
		Regions[i].AddElement(Seeds[i]);
		loop_reducer.push_back(0);
		RegionSize[i].push_back(Regions[i].Ele_Num);

		//====== Initialize of Adaptive Region Growing , find mean & lower deviation & upper deviation =======
		for(int a=-1; a<=1; a++)
		{
			for(int b=-1; b<=1; b++)
			{
				int idx = (Seeds[i].x+a)+(Seeds[i].y+b)*w;

				//sort_pixels.push_back(Image[ (Seeds[i].x+i)+(Seed[i].y+j)*w ]);
				sort_pixels[(a+1)*3+(b+1)] = Image[ idx ];
			}
		}
			//====== sorting pixels form Low to High by bubble sort =======
			for(int c=0; c<8; c++)
			{
				for(int d=c+1; d<9; d++)
				{
					if( sort_pixels[c] > sort_pixels[d])
					{
						sort_temp = sort_pixels[c];
						sort_pixels[c] = sort_pixels[d];
						sort_pixels[d] = sort_temp;
					}
				}
			}
			//=============================================================

		mean = sort_pixels[4];  // mean = median of 3x3 region around seed point
		l_p_2_sum = l_p_sum = u_p_2_sum = u_p_sum = n_l = n_u = 0;
		
			//==================== Calculate ud & ld =====================//
			for(int e=0; e<9; e++)
			{
				if(sort_pixels[e] > mean)
				{
					u_p_sum = u_p_sum + sort_pixels[e];
					u_p_2_sum = u_p_2_sum + sort_pixels[e]*sort_pixels[e];
					n_u++;
				}

				if(sort_pixels[e] < mean)
				{
					l_p_sum = l_p_sum + sort_pixels[e];
					l_p_2_sum = l_p_2_sum + sort_pixels[e]*sort_pixels[e];
					n_l++;
				}
			}

			if(n_u == 0)
				ud = 0;
			else
			{
				u_average = u_p_sum/n_u;
				ud = sqrt( u_p_2_sum/n_u - u_average*u_average );
				
			}

			if(n_l == 0)
				ld = 0;
			else
			{
				l_average = l_p_sum/n_l;
				ld = sqrt( l_p_2_sum/n_l - l_average*l_average );				
			}

			T_upper = mean + (weight*ud + 10/sqrt((double)Regions[i].Ele_Num));
			T_lower = mean - (weight*ld + 10/sqrt((double)Regions[i].Ele_Num));

			//T_upper = mean + weight*ud;
			//T_lower = mean - weight*ld;

			//str.Format(_T("T_upper = %f, T_lower = %f"), T_upper, T_lower);
			//AfxMessageBox(str);
			
			//============================================================//

		//==================================================================================================//

		// 第i個區域成長，直到成長完才處理第i+1個區域
		do 
		{
			//========================== re-compute homogeneity when Region size is doubled ============================
			if( (int)Regions[i].Ele_Num >= 2 /*&& (int)Regions[i].Ele_Num/RegionSize[i][RegionSize[i].size()-1] >= 2*/) 
			{
				//int t1 = (int)Regions[i].Ele_Num;
				//int t2 = RegionSize[i][RegionSize[i].size()-1];

				//RegionSize[i].push_back((int)Regions[i].Ele_Num);

				unsigned short* pixels = new unsigned short[(int)Regions[i].Ele_Num];
				ImageCoord ele;

				l_p_sum = l_p_2_sum = u_p_sum = u_p_2_sum = n_l = n_u = 0;

				for (int x=0; x<(int)Regions[i].Ele_Num; x++)
				{
					ele = Regions[i].Elements[x];
					pixels[x] = Image[ele.x+ele.y*w];
				}

				// Sorting from low to high
				for (int y=0; y<(int)Regions[i].Ele_Num-1; y++)
				{
					for (int z=y+1; z<(int)Regions[i].Ele_Num; z++)
					{
						if(pixels[y]>pixels[z])
						{
							sort_temp = pixels[y];
							pixels[y] = pixels[z];
							pixels[z] = sort_temp;
						}
					}
				}

				if( (int)Regions[i].Ele_Num%2 == 1)  // For odd sequence
					mean = pixels[ ((int)Regions[i].Ele_Num-1)/2 ];
				else                                 // For even sequence
					mean = (pixels[ (int)Regions[i].Ele_Num/2 ]+pixels[ (int)Regions[i].Ele_Num/2-1 ])/2.0;

				// Calculate ud & ld
				for(unsigned int x=0; x<Regions[i].Ele_Num; x++)
				{
					if(pixels[x] < mean)
					{
						l_p_sum += pixels[x];
						l_p_2_sum += pixels[x]*pixels[x];
						n_l++;
					}

					if(pixels[x] > mean)
					{
						u_p_sum += pixels[x];
						u_p_2_sum += pixels[x]*pixels[x];
						n_u++;
					}
				}

					if(n_l == 0)
						ld = 0;
					else
					{
						l_average = l_p_sum/n_l;
						ld = sqrt(l_p_2_sum/n_l-l_average*l_average);
					}

					if(n_u == 0)
						ud = 0;
					else
					{
						u_average = u_p_sum/n_u;
						ud = sqrt(u_p_2_sum/n_u-u_average*u_average);
					}
					
					T_upper = mean + (weight*ud + 10/sqrt((double)Regions[i].Ele_Num));
					T_lower = mean - (weight*ld + 10/sqrt((double)Regions[i].Ele_Num));

					//T_upper = mean + weight*ud;
					//T_lower = mean - weight*ld;

					//str.Format(_T("T_upper = %f, T_lower = %f"), T_upper, T_lower);
					//AfxMessageBox(str);

					delete[] pixels;
				}

			n_Grow = 0;

			// 待完成
			int l = (int)loop_reducer.size()-1;
			int m = loop_reducer[l];
			int n = (int)Regions[i].Ele_Num;
			loop_reducer.push_back(n);

			for(int j=m; j<n; j++)
			{
				T = Regions[i].Elements[j];

				Neighbor.x = T.x;
				Neighbor.y = T.y+1;

				// Check Uper pixel
				if( (Neighbor.y >= 0 && Neighbor.y < h) && (Neighbor.x >= 0 && Neighbor.x < w) )
				{
					if( T_lower <= Image[(Neighbor.y)*w+Neighbor.x] && T_upper >= Image[(Neighbor.y)*w+Neighbor.x] )
					{
						// 若不是區域內的已存在像素，則加入到區域中
						if( CheckTable[Neighbor.x][Neighbor.y] == false )
						{
							Regions[i].AddElement(Neighbor);
							CheckTable[Neighbor.x][Neighbor.y] = true;
							n_Grow++;
						}
					}
				}

				Neighbor.x = T.x;
				Neighbor.y = T.y-1;

				// Check Lower pixel
				if( (Neighbor.y >= 0 && Neighbor.y < h) && (Neighbor.x >= 0 && Neighbor.x < w) )
				{
					if( T_lower <= Image[(Neighbor.y)*w+Neighbor.x] && T_upper >= Image[(Neighbor.y)*w+Neighbor.x] )
					{
						// 若不是區域內的已存在像素，則加入到區域中
						if( CheckTable[Neighbor.x][Neighbor.y] == false )
						{
							Regions[i].AddElement(Neighbor);
							CheckTable[Neighbor.x][Neighbor.y] = true;
							n_Grow++;
						}
					}
				}

				Neighbor.x = T.x-1;
				Neighbor.y = T.y;

				// Check Left pixel
				if( (Neighbor.y >= 0 && Neighbor.y < h) && (Neighbor.x >= 0 && Neighbor.x < w) )
				{
					if( T_lower <= Image[(Neighbor.y)*w+Neighbor.x] && T_upper >= Image[(Neighbor.y)*w+Neighbor.x] )
					{
						// 若不是區域內的已存在像素，則加入到區域中
						if( CheckTable[Neighbor.x][Neighbor.y] == false )
						{
							Regions[i].AddElement(Neighbor);
							CheckTable[Neighbor.x][Neighbor.y] = true;
							n_Grow++;
						}
					}
				}

				Neighbor.x = T.x+1;
				Neighbor.y = T.y;

				// Check Right pixel
				if( (Neighbor.y >= 0 && Neighbor.y < h) && (Neighbor.x >= 0 && Neighbor.x < w) )
				{
					if( T_lower <= Image[(Neighbor.y)*w+Neighbor.x] && T_upper >= Image[(Neighbor.y)*w+Neighbor.x] )
					{
						// 若不是區域內的已存在像素，則加入到區域中
						if( CheckTable[Neighbor.x][Neighbor.y] == false )
						{
							Regions[i].AddElement(Neighbor);
							CheckTable[Neighbor.x][Neighbor.y] = true;
							n_Grow++;
						}
					}
				}

			}

		} while(n_Grow != 0);
		loop_reducer.clear();

		int n = Regions[i].Ele_Num;
		for (int k=0; k<n; k++)
		{
			ImageCoord C = Regions[i].Elements[k];	
			Result[C.x+(C.y*w)] = 255;
		}
	}

	memcpy(Image, Result, w*h*sizeof(unsigned short));
	delete[] Result;
	delete[] Region;
	delete[] Regions;
	delete[] RegionSize;

	for(int i=0; i<w; i++)
		delete[] CheckTable[i];
	delete[] CheckTable;
}

void ImageFilter::StdDeviationTransform(unsigned short* Image, int w, int h, int f_size)
{
	int a = (f_size-1)/2;
	int b = (f_size-1)/2;
	float* StdDev = new float[w*h];
	unsigned short* Result = new unsigned short[w*h];
	
	int p_2_sum, p_sum, n_pixel;
	float average, std_deviation;
	unsigned short pixel;

	for(int j=0; j<h; j++)
	{
		for(int i=0; i<w; i++)
		{
			p_2_sum = 0;
			p_sum = 0;
			n_pixel = 0;

			//==== 計算(i,j)處的標準差 =====
			for(int x=-a; x<=a; x++)
			{
				for(int y=-b; y<=b; y++)
				{

					if( (i+x) < w && (i+x) >=0 && (j+y) < h && (j+y)>=0)
					{
						pixel = Image[(i+x)+(j+y)*w];
						p_2_sum += pixel*pixel;
						p_sum += pixel;
						n_pixel++;
					}
				}
			}

			average = p_sum/(float)n_pixel;
			//std_deviation = sqrt(p_2_sum/(float)n_pixel - average*average);
			StdDev[i+j*w] = sqrt(p_2_sum/(float)n_pixel - average*average);

			//==============================
		}
	}

	//============ 放大標準差到 0~ 255 之間 =============//
	
	float max = 0;
	int s = w*h;

	for(int i=0; i<s; i++)  // 找出
	{
		if(StdDev[i] > max)
			max = StdDev[i];
	}

	for(int i=0; i<s; i++)
	{
		StdDev[i] = StdDev[i]/max*255;
		Result[i] = (int)(StdDev[i]+0.5);

		//if(Result[i] < 0)
		//	Result[i] = 0;
		//if(Result[i] > 255)
		//	Result[i] = 255;
	}
	//===================================================//

	memcpy(Image, Result, w*h*sizeof(short));

	delete[] StdDev;
	delete[] Result;
}

void ImageFilter::StdDeviationStretch(unsigned short* Image, int w, int h, int f_size)
{
	unsigned short* copy = new unsigned short[w*h];
	memcpy(copy, Image, w*h*sizeof(short));

	StdDeviationTransform(copy, w, h, f_size);

	int s = w*h;

	for(int i=0; i<s; i++)
	{
		Image[i] += copy[i];
		if(Image[i] > 255)
			Image[i] = 255;
	}

	delete[] copy;
}

void ImageFilter::ImageHistogram(unsigned char* Image, int width, int height, int* Hito, int L)
{
	for(int k = 0; k<L; k++)
	{Hito[k] = 0;}

	for(int i = 0; i<height; i++)
	{
		for(int j = 0; j<width; j++)
		{
			Hito[(int)Image[i*width+j]]++;
		}
	}
}

void ImageFilter::ImageHistogram(unsigned short* Image, int width, int height, int* Hito, int L)
{
	for(int k = 0; k<L; k++)
	{Hito[k] = 0;}

	for(int i = 0; i<height; i++)
	{
		for(int j = 0; j<width; j++)
		{
			Hito[(int)Image[i*width+j]]++;
		}
	}
}

int ImageFilter::FindHistogramMin(int* Hito, int L)
{
	int Min;

	for (int i=L-1; i>=0; i--)
	{
		if( Hito[i]>0 )
		{
			Min = i;
		}
	}

	return Min;
}

int ImageFilter::CalHistogramDistriNum(int* Hito, int L)
{
	int n = 0;

	for (int i=0; i<L; i++)
	{
		if( Hito[i]>0 )
			n++;
	}

	return n;
}

void ImageFilter::ShiftHistogramMin2Zero(unsigned short* Image, int HistoMin, int size_X, int size_Y)
{
	int size = size_X*size_Y;

	for (int i=0; i<size; i++)
	{
		if ( Image[i]==HistoMin )
			Image[i] = 0;
	}
}

//===============================以下是因應作業三定義的新函式======================================//
void ImageFilter::Filter_2D_DFT(short* Image, double* R, double* I, int size_X, int size_Y)
{
	short* TempImage = new short[size_X*size_Y];  //暫存影像

	double R_uv, I_uv; 
	double Theta;

	int M = size_X;
	int N = size_Y;
	int size = M*N;
	int Index_xy;
	int Index_uv;

	this->uv_Image.Initialize(M, N); //將 uv domain 的 R&I 存入, 供 IDFT使用

	for(int v = 0; v<N; v++)
	{
		for(int u = 0; u<M; u++)
		{
			Index_uv = u + v*M;
			R_uv = 0;
			I_uv = 0;

			for(int y = 0; y<N; y++)
			{
				for(int x = 0; x<M; x++)
				{
					Index_xy = x + y*M;
					Theta = (u*x)/(double)M + (v*y)/(double)N;

					R_uv += (double)Image[Index_xy]*cos(2*3.14159*Theta);
					I_uv += (double)Image[Index_xy]*sin(2*3.14159*Theta);
				}
			}

			R_uv = R_uv/size;
			I_uv = -1*(I_uv/size);

			//uv_Image.GetRealPart()[Index_uv] = R_uv;
			//uv_Image.GetImaginaryPart()[Index_uv] = I_uv;
			R[Index_uv] = R_uv;
			I[Index_uv] = I_uv;

			TempImage[Index_uv] = (short)sqrt(R_uv*R_uv + I_uv*I_uv);
			
			/*if ((short)(R_uv*R_uv + I_uv*I_uv) > 255)
				TempImage[Index_uv] = 255;
			else 
				TempImage[Index_uv] = (short)(R_uv*R_uv + I_uv*I_uv);*/
		}
	}

	memcpy(Image, TempImage, M*N*sizeof(short));

	delete []TempImage;
}

//void ImageFilter::Filter_2D_DFT(short*, short, short)  //試圖加速版
//{
//	//留待有緣人
//}

void ImageFilter::Filter_2D_Center(short* Image, int size_X, int size_Y)
{
	short* TempImage = new short[size_X*size_Y];  //暫存影像

	for(int y = 0; y<size_Y; y++)
	{
		for(int x = 0; x<size_X; x++)
		{
			if((x+y)%2 != 0)
				TempImage[x + y*size_X] = Image[x + y*size_X]*(-1);
			else
				TempImage[x + y*size_X] = Image[x + y*size_X];
		}
	}

	for(int i = 0; i<size_X*size_Y; i++)
	{
		if(TempImage[i]>255 || TempImage[i]<0)
			int x = TempImage[i];
	}

	memcpy(Image, TempImage, size_X*size_Y*sizeof(short));

	delete []TempImage;
}

void ImageFilter::Filter_2D_IDFT(short* Image, double* R, double* I, int size_X, int size_Y)
{
	short* TempImage = new short[size_X*size_Y];  //暫存影像

	double R_xy, I_xy; 
	double R_w, I_w;
	double Theta;

	int size = size_X*size_Y;
	int Index_xy;
	int Index_uv;

	//================================================//
	for(int y = 0; y<size_Y; y++)
	{
		for(int x = 0; x<size_X; x++)
		{
			Index_xy = x + y*size_X;
			R_xy = 0;
			I_xy = 0;

			for(int v = 0; v<size_Y; v++)
			{
				for(int u = 0; u<size_X; u++)
				{
					Index_uv = u + v*size_X;
					Theta = (double)(u*x)/size_X + (double)(v*y)/size_Y;

					R_w = cos(2*3.14159*Theta);
					I_w = sin(2*3.14159*Theta);

					R_xy += (R[Index_uv]*R_w - I[Index_uv]*I_w);
					I_xy += (R[Index_uv]*I_w + I[Index_uv]*R_w);
					
					//R_xy += this->uv_Image.GetRealPart()[Index_uv]*R_w;
					//I_xy += (this->uv_Image.GetRealPart()[Index_uv] - this->uv_Image.GetImaginaryPart()[Index_uv])*I_w + this->uv_Image.GetImaginaryPart()[Index_uv]*R_w;
				}
			}

			//R_xy = R_xy/size;
			//I_xy = I_xy/size;
			//TempImage[Index_xy] = (short)sqrt(R_xy*R_xy + I_xy*I_xy);

			if (R_xy>0) 
			{TempImage[Index_xy] = (short)(R_xy+0.5);}
			else
			{TempImage[Index_xy] = (short)(R_xy-0.5);}
		}
	}
	//================================================//

	memcpy(Image, TempImage, size*sizeof(short));

	delete []TempImage;
}

void ImageFilter::FilterFreq_BrjFilter(double* R_uv, double* I_uv, float D0, float W, int size_X, int size_Y)
{
	double D; //distance from(u,v) to (M/2, N/2)
	double x,y;  

	for(int v=0; v<size_Y; v++)
	{
		for(int u=0; u<size_X; u++)
		{
			x = (double)u-size_X/2.0;
			y = (double)v-size_Y/2.0;
			D = sqrt((x)*(x) + (y)*(y));

			if(D<(D0+W/2.0) && D>(D0-W/2.0))
				R_uv[u+v*size_X] =I_uv[u+v*size_X] = 0;
			else{}
		}
	}

}

void ImageFilter::FilterFreq_HpFilter(double* R_uv, double* I_uv, float D0, int size_X, int size_Y)
{
	double x,y,D;

	for(int v=0; v<size_Y; v++)
	{
		for(int u=0; u<size_X; u++)
		{
			x = (double)u-size_X/2.0;
			y = (double)v-size_Y/2.0;
			D = sqrt((x)*(x) + (y)*(y));

			if(D < D0)
				R_uv[u+v*size_X] =I_uv[u+v*size_X] = 0;
			else{/*pass*/}
		}
	}
}

void ImageFilter::FilterFreq_LpFilter(double* R_uv, double* I_uv, float D0, int size_X, int size_Y)
{
	double x,y,D;

	for(int v=0; v<size_Y; v++)
	{
		for(int u=0; u<size_X; u++)
		{
			x = (double)u-size_X/2.0;
			y = (double)v-size_Y/2.0;
			D = sqrt((x)*(x) + (y)*(y));

			if(D > D0)
				R_uv[u+v*size_X] =I_uv[u+v*size_X] = 0;
			else{/*pass*/}
		}
	}
}

void ImageFilter::FilterNotchFilter(double* R_uv, double* I_uv, float D0, int size_X, int size_Y, int u0, int v0)
{
	double x1, y1, x2, y2, D1, D2;

	for(int v=0; v<size_Y; v++)
	{
		for(int u=0; u<size_X; u++)
		{
			x1 = (double)u-size_X/2.0 - (double)u0;
			y1 = (double)v-size_Y/2.0 - (double)v0;
			D1 = sqrt((x1)*(x1) + (y1)*(y1));

			x2 = (double)u-size_X/2.0 + (double)u0;
			y2 = (double)v-size_Y/2.0 + (double)v0;
			D2 = sqrt((x2)*(x2) + (y2)*(y2));

			//if((D1 > D0) && (D2 > D0))
			//	R_uv[u+v*size_X] =I_uv[u+v*size_X] = 0;

			if((D1 <= D0) || (D2 <= D0))
				R_uv[u+v*size_X] =I_uv[u+v*size_X] = 0;
			else{/*pass*/}
		}
	}
}

void ImageFilter::FilterED_Sobel(unsigned short* Image, int size_X, int size_Y)
{
	float Mask1[9], Mask2[9];
	int n = 3;
	short G_x, G_y;
	unsigned short* TempImage = new unsigned short[size_X*size_Y];
	memcpy(TempImage, Image, size_X*size_Y*sizeof(short));

	//=================Gx mask=====================//
	Mask1[0] = -1; Mask1[1] = -2; Mask1[2] = -1; 
	Mask1[3] =  0; Mask1[4] =  0; Mask1[5] =  0; 
	Mask1[6] =  1; Mask1[7] =  2; Mask1[8] =  1; 

	//=================Gy mask=====================//
	Mask2[0] = -1; Mask2[1] =  0; Mask2[2] =  1; 
	Mask2[3] = -2; Mask2[4] =  0; Mask2[5] =  2; 
	Mask2[6] = -1; Mask2[7] =  0; Mask2[8] =  1; 


	for (int y = (n-1)/2; y<size_Y-(n-1)/2; y++) 
	{
		for (int x = (n-1)/2; x<size_X-(n-1)/2; x++) 
		{
			G_x = G_y = 0;

			for (int j = -(n-1)/2; j<=(n-1)/2; j++) 
			{
				for (int i = -(n-1)/2; i<=(n-1)/2; i++) 
				{
					G_x+= (short)Mask1[i+(n-1)/2 + (j+(n-1)/2)*n]*Image[(x+i)+(y+j)*size_X];
					G_y+= (short)Mask2[i+(n-1)/2 + (j+(n-1)/2)*n]*Image[(x+i)+(y+j)*size_X];
				}
			}

			//=============================例外狀況處理===================================//
			if ((Abs(G_x)+Abs(G_y)) > 255) 
				TempImage[x+y*size_X] = 255;
	
			else
				TempImage[x+y*size_X] = (unsigned short)Abs(G_x)+(unsigned short)Abs(G_y);
		}
	}

	memcpy(Image, TempImage, size_X*size_Y*sizeof(short));

	delete []TempImage;
}

void ImageFilter::FilterED_Sobel_Diagonal(unsigned short* Image, int size_X, int size_Y)
{
	float Mask1[9], Mask2[9];
	int n = 3;
	short G_x, G_y;
	unsigned short* TempImage = new unsigned short[size_X*size_Y];
	memcpy(TempImage, Image, size_X*size_Y*sizeof(short));

	Mask1[0] =  0; Mask1[1] =  1; Mask1[2] =  2; 
	Mask1[3] = -1; Mask1[4] =  0; Mask1[5] =  1; 
	Mask1[6] = -2; Mask1[7] = -1; Mask1[8] =  0; 

	Mask2[0] = -2; Mask2[1] =  -1; Mask2[2] =  0; 
	Mask2[3] = -1; Mask2[4] =  0; Mask2[5] =  1; 
	Mask2[6] =  0; Mask2[7] =  1; Mask2[8] =  2; 

	for (int y = (n-1)/2; y<size_Y-(n-1)/2; y++) 
	{
		for (int x = (n-1)/2; x<size_X-(n-1)/2; x++) 
		{
			G_x = G_y = 0;

			for (int j = -(n-1)/2; j<=(n-1)/2; j++) 
			{
				for (int i = -(n-1)/2; i<=(n-1)/2; i++) 
				{
					G_x+= (short)Mask1[i+(n-1)/2 + (j+(n-1)/2)*n]*Image[(x+i)+(y+j)*size_X];
					G_y+= (short)Mask2[i+(n-1)/2 + (j+(n-1)/2)*n]*Image[(x+i)+(y+j)*size_X];
				}
			}

			if ((Abs(G_x)/*+Abs(G_y)*/) > 255) 
				TempImage[x+y*size_X] = 255;

			else
				TempImage[x+y*size_X] = (unsigned short)Abs(G_x)/*+(unsigned short)Abs(G_y)*/;
		}
	}

	memcpy(Image, TempImage, size_X*size_Y*sizeof(short));

	delete []TempImage;
}


void ImageFilter::FilterED_LoG_Approxi(unsigned short* Image, int size_X, int size_Y)
{
	float Mask1[25];
	int n = 5;
	short Mag;
	unsigned short* TempImage = new unsigned short[size_X*size_Y];
	memcpy(TempImage, Image, size_X*size_Y*sizeof(short));

	Mask1[ 0] =  0; Mask1[ 1] =  0; Mask1[ 2] = -1; Mask1[ 3] = 0, Mask1[ 4] = 0;
	Mask1[ 5] =  0; Mask1[ 6] = -1; Mask1[ 7] = -2; Mask1[ 8] =-1; Mask1[ 9] = 0; 
	Mask1[10] = -1; Mask1[11] = -2; Mask1[12] = 16; Mask1[13] =-2; Mask1[14] =-1; 
	Mask1[15] =  0; Mask1[16] = -1; Mask1[17] = -2; Mask1[18] =-1; Mask1[19] = 0; 
	Mask1[20] =  0; Mask1[21] =  0; Mask1[22] = -1; Mask1[23] = 0; Mask1[24] = 0; 


	for (int y = (n-1)/2; y<size_Y-(n-1)/2; y++) 
	{
		for (int x = (n-1)/2; x<size_X-(n-1)/2; x++) 
		{
			Mag = 0;

			for (int j = -(n-1)/2; j<=(n-1)/2; j++) 
			{
				for (int i = -(n-1)/2; i<=(n-1)/2; i++) 
				{
					Mag+= (short)Mask1[i+(n-1)/2 + (j+(n-1)/2)*n]*Image[(x+i)+(y+j)*size_X];
	
				}
			}

			if (Abs(Mag) > 255) 
				TempImage[x+y*size_X] = 255;

			else
				TempImage[x+y*size_X] = (unsigned short)Abs(Mag);
		}
	}

	memcpy(Image, TempImage, size_X*size_Y*sizeof(short));

	delete []TempImage;
}

void ImageFilter::FilterED_LoG( unsigned short* Image, int size_X, int size_Y, int LoG_size)
{
    //double Deviation;
	//double Gray_ave = 0;
	//double Result;

	unsigned short* TempImage = new unsigned short[size_X*size_Y];
	memcpy(TempImage, Image, size_X*size_Y*sizeof(short));

	double** LoG;

	LoG = new double*[LoG_size];
	for(int i=0; i<LoG_size; i++)
		LoG[i] = new double[LoG_size];

	//========計算影像的平均灰階值=========//
	//double Gray_sum=0;

	//for(int y=0; y<size_Y; y++)
	//{
	//	for(int x=0; x<size_X; x++)
	//	{
	//		Gray_sum+= Image[x + y*size_X];
	//	}
	//}

	//Gray_ave = Gray_sum/double(size_X*size_Y) + 0.5;
	////=====================================//

	////=========計算影像的 標準差===========//
	//int Image_size = size_X*size_Y;

	//for(int y=0; y<size_Y; y++)
	//{
	//	for(int x=0; x<size_X; x++)
	//	{
	//		Deviation+= ( (Image[x + y*size_X] - Gray_ave)*(Image[x + y*size_X] - Gray_ave) ) / double(Image_size);
	//	}
	//}
	//=====================================//


	//===========開始計算 LoG 值===========// 
	int n = LoG_size;

	for(int y=(n-1)/2; y < size_Y-(n-1)/2; y++)
	{
		for(int x=(n-1)/2; x < size_X-(n-1)/2; x++)
		{

			//==============================計算 Sub Image 的平均灰階值========================//
			/*double Gray_sum = 0;

			for (int j = -(n-1)/2; j<=(n-1)/2; j++) 
			{
				for (int i = -(n-1)/2; i<=(n-1)/2; i++) 
				{
					int u = x+i;
					int v = y+j;
					
					Gray_sum+= Image[u + v*size_X];
				}
			}

			double Gray_ave = Gray_sum/(n*n);*/

			//================================計算 Sub Image 的標準差=============================//

			/*double Deviation = 0;

			for (int j = -(n-1)/2; j<=(n-1)/2; j++) 
			{
				for (int i = -(n-1)/2; i<=(n-1)/2; i++) 
				{
					int u = x+i;
					int v = y+j;

					Deviation+= (Image[u + v*size_X] - Gray_ave)*(Image[u + v*size_X] - Gray_ave)/(n*n);
				}
			}*/
			//==================================計算 LoG 值=======================================//

			double Deviation = 0.4*0.4;
			double Result = 0;

			for (int j = -(n-1)/2; j<=(n-1)/2; j++) 
			{
				for (int i = -(n-1)/2; i<=(n-1)/2; i++) 
				{

					unsigned int r_qua = (j*j) + (i*i);

					double exp_order = -1*(r_qua/(2.0 * Deviation));

					//double LoG_coe = (-1*(r_qua - Deviation)/(Deviation*Deviation));

					double LoG_coe = (-1.0)*(r_qua - Deviation)/(Deviation*Deviation);

					LoG[j+(n-1)/2][i+(n-1)/2] = LoG_coe*exp(exp_order);

					Result+= LoG[j+(n-1)/2][i+(n-1)/2] * Image[(x+i)+(y+j)*size_X];
				}
			}
			//=============================例外狀況處理===============================//

			if(Result > 255)
				TempImage[(x)+(y)*size_X] = 255;

			else if(Result < 0)
				TempImage[(x)+(y)*size_X] = 0;

			else
				TempImage[(x)+(y)*size_X] = (short)Result;

		}
	}

	memcpy(Image, TempImage, size_X*size_Y*sizeof(short));
	//=====================================//

	delete []TempImage;

	for(int i=0; i<LoG_size; i++)
		delete []LoG[i];

	delete []LoG;
}

void ImageFilter::FilterED_Laplace(unsigned short* Image, int size_X, int size_Y)
{
	short* Result = new short[size_X*size_Y];

	for(int i=0; i<size_X*size_Y; i++)
		Result[i] = 0;

	for(int i=1; i<size_X-1; i++)
	{
		for(int j=1; j<size_Y-1; j++)
		{
			Result[i+j*size_X] = Image[(i+1)+j*size_X]
			                   + Image[(i-1)+j*size_X]
							   + Image[i+(j-1)*size_X]
							   + Image[i+(j+1)*size_X]
							   -4*Image[i+j*size_X];
		}
	}

	for(int i=0; i<size_X*size_Y; i++)
	{
		if(Result[i] < 0){
			Result[i] = -1*Result[i];
		}

		Image[i] = Result[i];
		//Image[i] = Image[i]*Image[i];
	}

	//memcpy(Image, Result, sizeof(short)*size_X*size_Y);
	delete[] Result;

}

double ImageFilter::SC_Interpolate(double f_a, double f_b, double a, double b, double x)
{
	double Result;
	double Coe1 = (x-a)/(b-a);

	Result = Coe1*(f_b - f_b) + f_a;

	return Result; 
}

double ImageFilter::Abs(double x)
{
	if(x<0)
		return (-1*x);
	else
		return x;
}

void ImageFilter::WORK(IP_Fcontroller ID, GrayScale* Image)
{
	switch (ID)
	{
	case IP_POWER_LAW:
		this->FilterPower_Law_Transform(Image->data, Image->width, Image->height, 0.0, 0.5);
		break;

	default:
		break;
	}
}

RegionElement::RegionElement()
{
	Up = Low = Right = Left = false;
	Coord.x = Coord.y = 0;
}

ImageRegion::ImageRegion()
{
	Elements.clear();
	Ele_Num = (int)Elements.size();
}

ImageRegion::~ImageRegion()
{}

void ImageRegion::AddElement(ImageCoord IC)
{
	Elements.push_back(IC);
	Ele_Num = (int)Elements.size();
}

bool ImageRegion::IsMember(ImageCoord IC)
{
	int count = 0;
	for (int i=0; i<Ele_Num; i++)
	{
		if( (Elements[i].x == IC.x)&&(Elements[i].y == IC.y) )
		{
			count++;
		}
	}

	if(count > 0)
		return true;
	else
		return false;
}

bool ImageFilter::IsOutside(unsigned int width, unsigned int height, int x, int y) //判斷像素座標是否超出影像範圍
{
	if( (x>=0||x<width) && (y>=0||y<height))
		return false;
	else
		return true;
}

//void ImageFilter::CalZeroLevelInnerContour(double* Phi, int w, int h, ImageRegion* InnerContour)
//{
//	ImageCoord P;
//	ImageRegion Region;
//
//	for (int i=0; i<w; i++)
//	{
//		for (int j=0; j<h; j++)
//		{
//			if( Phi[i+j*w]<0 ) // 當 Phi 值屬於區域內時, 紀錄影像座標
//			{
//				P.x = i;
//				P.y = j;
//				Region.AddElement(P);
//			}
//		}
//	}
//
//	int y_min = 0;
//	int StartIdx;
//	ImageCoord s, e, c;
//
//	int n = (int)Region.Elements.size();
//	for (int i=0; i<n; i++)
//	{
//		if(Region.Elements[i].y > y_min)
//		{
//			y_min = Region.Elements[i].y;
//			StartIdx = i;
//		}
//	}
//	s = Region.Elements[StartIdx];
//	e = s;
//	c = s;
//
//	//====== 尋邊 ==========================
//
//	// 初始尋邊
//	if( Phi[ (s.x) + (s.y-1)*w]>0 && Phi[ (s.x) + (s.y+1)*w]<0 )
//	{
//
//	}
//
//	else if( Phi[ (s.x-1) + (s.y)*w]>0 && Phi[ (s.x+1) + (s.y)*w]<0 )
//	{
//
//	}
//
//	else if( Phi[ (s.x) + (s.y-1)*w]<0 && Phi[ (s.x) + (s.y+1)*w]>0 )
//	{
//
//	}
//
//	else if( Phi[ (s.x-1) + (s.y)*w]<0 && Phi[ (s.x+1) + (s.y)*w]>0 )
//	{
//
//	}
//	else{}
//}

void ImageFilter::SearchRegionContour_4(unsigned short* image, int width, int height, ImageRegion* Contour)
{
	ImageCoord P;
	ImageRegion Region;
	
	Contour->Elements.clear();

	for (int i=0; i<width; i++)
	{
		for (int j=0; j<height; j++)
		{
			if( image[i+j*width]>0 ) // 當 Phi 值屬於區域內時, 紀錄影像座標
			{
				P.x = i;
				P.y = j;
				Region.AddElement(P);
			}
		}
	}

	// 尋找最外圍像素
	int n = (int)Region.Elements.size();
	int w = width;
	int count;

	for (int i=0; i<n; i++)
	{
		P = Region.Elements[i];
		count = 0;

		if( image[ (P.x-1) + (P.y-1) *w]==0 )
			count++;

		if( image[ (P.x  ) + (P.y-1) *w]==0 )
			count++;

		if( image[ (P.x+1) + (P.y-1) *w]==0 )
			count++;

		if( image[ (P.x-1) + (P.y  ) *w]==0 )
			count++;

		if( image[ (P.x+1) + (P.y  ) *w]==0 )
			count++;

		if( image[ (P.x-1) + (P.y+1) *w]==0 )
			count++;

		if( image[ (P.x  ) + (P.y+1) *w]==0 )
			count++;

		if( image[ (P.x+1) + (P.y+1) *w]==0 )
			count++;


		if(count > 0)
			Contour->AddElement(P);
	}
}

void ImageFilter::CalZeroLevelInnerContour_Random(double* Phi, int w, int h, ImageRegion* InnerContour)
{
	ImageCoord P;
	ImageRegion Region;

	InnerContour->Elements.clear();

	for (int i=0; i<w; i++)
	{
		for (int j=0; j<h; j++)
		{
			if( Phi[i+j*w]<0 ) // 當 Phi 值屬於區域內時, 紀錄影像座標
			{
				P.x = i;
				P.y = j;
				Region.AddElement(P);
			}
		}
	}

	// 尋找最外圍像素
	int n = (int)Region.Elements.size();
	int count;

	for (int i=0; i<n; i++)
	{
		P = Region.Elements[i];
		count = 0;

		if( Phi[ (P.x-1) + (P.y-1) *w]>0 )
			count++;

		if( Phi[ (P.x  ) + (P.y-1) *w]>0 )
			count++;

		if( Phi[ (P.x+1) + (P.y-1) *w]>0 )
			count++;

		if( Phi[ (P.x-1) + (P.y  ) *w]>0 )
			count++;
		
		if( Phi[ (P.x+1) + (P.y  ) *w]>0 )
			count++;

		if( Phi[ (P.x-1) + (P.y+1) *w]>0 )
			count++;

		if( Phi[ (P.x  ) + (P.y+1) *w]>0 )
			count++;

		if( Phi[ (P.x+1) + (P.y+1) *w]>0 )
			count++;


		if(count > 0)
			InnerContour->AddElement(P);
	}
}

void ImageFilter::SetInitialLevelSetMap(double* Phi, int w, int h)
{
	int n = w*h;

	for (int i=0; i<n; i++)
		Phi[i] = 1;
}

void ImageFilter::CalInitialLevelSetMap(double* Phi, int w, int h, double Rho)
{
	// 用 2D scan line 原理, 已知 boundary 處 Phi值=0

	bool InorOut = false;

	for (int j=0; j<h; j++)   // int i=0; i<(w-1); i++
	{
		InorOut = false;

		for (int i=0; i<(w-1); i++)
		{
			if( Phi[i+j*w] == 0 && Phi[(i+1)+j*w] > 0/* && i<(w-1) */)
				InorOut = !InorOut;

			if( Phi[i+j*w] != 0 && InorOut == false )
				Phi[i+j*w] = Rho;

			else if( Phi[i+j*w] != 0 && InorOut == true )
				Phi[i+j*w] = -1*Rho;

			else{/*unexpected bug*/}

			Phi[w*(j+1)] = Rho;
		}
	}

	//============== 演算法bug的後處理 ====================
	int y_max, y_min;

	// 找到 boundary 最高點
	y_max = 0;
	for (int i=0; i<w; i++)
	{
		for (int j=0; j<h; j++)
		{
			if( Phi[i+j*w] == 0 )
			{
				if(j>y_max)
					y_max = j;
			}
		}
	}
	// 找到 boundary 最低點
	y_min = y_max;
	for (int i=0; i<w; i++)
	{
		for (int j=0; j<h; j++)
		{
			if( Phi[i+j*w] == 0 )
			{
				if(j<y_min)
					y_min = j;
			}
		}
	}

	// 修正, 尚且堪用...
	for (int i=0; i<w; i++)
	{
		if( Phi[i+y_max*w] != 0)
			Phi[i+y_max*w] = Rho;

		if( Phi[i+y_min*w] != 0)
			Phi[i+y_min*w] = Rho;
	}

}

int ImageFilter::InterpolateFloatingContour(double* Phi, int w, int h, vector<ImageFloatingCoord>* Contour)
{
	CString str;

	int n;
	double g1, g2;
	double x1, y1, x2, y2, x3, y3;
	ImageFloatingCoord P;
	Contour->clear();

	// 搜尋 Zero level , 分4次
	for (int i=0; i<(w-1); i++)
	{
		for (int j=0; j<h; j++)
		{
			if( Phi[i + j*w]>0 && Phi[(i+1) + j*w]<0 ) // 輪廓左端
			{
				g1 = Phi[i + j*w];
				g2 = Phi[(i+1) + j*w];

				x1 = i     ;// y1 = j;
				x2 = (i+1) ;// y2 = j;

				x3 = x1 - g1*(x2-x1)/(g2-g1);
				y3 = j;
				P.x = x3;
				P.y = y3;
				Contour->push_back(P);
			}
		}
	}

	for (int i=0; i<w; i++)
	{
		for (int j=0; j<h-1; j++)
		{
			if( Phi[i + j*w]>0 && Phi[i + (j+1)*w]<0 ) // 輪廓上端
			{
				g1 = Phi[i + j*w];
				g2 = Phi[i + (j+1)*w];

				y1 = j;
				y2 = j+1;

				x3 = i;
				y3 = y1-g1*(y2-y1)/(g2-g1);
				P.x = x3;
				P.y = y3;
				Contour->push_back(P);
			}
		}
	}

	for (int i=1; i<w; i++)
	{
		for (int j=0; j<h; j++)
		{
			if( Phi[i + j*w]>0 && Phi[(i-1) + j*w]<0 ) // 輪廓右端
			{
				g1 = Phi[i + j*w];
				g2 = Phi[(i-1) + j*w];

				x1 = i     ;
				x2 = (i-1) ;

				x3 = x1 - g1*(x2-x1)/(g2-g1);
				y3 = j;
				P.x = x3;
				P.y = y3;
				Contour->push_back(P);
			}
		}
	}

	for (int i=0; i<w; i++)
	{
		for (int j=1; j<h; j++)
		{
			if( Phi[i + j*w]>0 && Phi[i + (j-1)*w]<0 ) // 輪廓下端
			{
				g1 = Phi[i + j*w];
				g2 = Phi[i + (j-1)*w];

				y1 = j;
				y2 = j-1;

				x3 = i;
				y3 = y1-g1*(y2-y1)/(g2-g1);
				P.x = x3;
				P.y = y3;
				Contour->push_back(P);
			}
		}
	}

	n = (int)Contour->size();

	return n;
}

void ImageFilter::CalContinuousPts2D(vector<ImageCoord>* Source, vector<ImageCoord>* Target)
{
	double d, dx, dy;
	ImageCoord P1, P2, P;
	int n = (int)Source->size();
	int m;
	CString str;

	for (int i=0; i<n-1; i++)
	{
		P1 = (*Source)[i];
		P2 = (*Source)[i+1];

		dx = (double)P2.x - (double)P1.x;  // 不轉換會有bug
		dy = (double)P2.y - (double)P1.y;  // 
		d = sqrt(dx*dx+dy*dy);

		//str.Format(_T("(x, y) = (%d, %d)"), P1.x, P1.y);
		//AfxMessageBox(str);

		dx = dx/d;
		dy = dy/d;

		Target->push_back(P1);

		m = (int)(d+0.5);
		for (int j=1; j<=m; j++)
		{
			P.x = P1.x+dx*j;
			P.y = P1.y+dy*j;
	
			Target->push_back(P);
		}
	}

		P1 = (*Source)[n-1];
		P2 = (*Source)[0];

		dx = (double)P2.x - (double)P1.x;  // 不轉換會有bug
		dy = (double)P2.y - (double)P1.y;  // 
		d = sqrt(dx*dx+dy*dy);

		dx = dx/d;
		dy = dy/d;

		Target->push_back(P1);

		m = (int)(d+0.5);
		for (int j=1; j<=m; j++)
		{
			P.x = P1.x+dx*j;
			P.y = P1.y+dy*j;

			Target->push_back(P);
		}
}

void ImageFilter::DefineInnerRegionofPhi( ImageCoord Seed, int size_X, int size_Y, double* Phi, double Rho) //前提是 Phi pixel 初始值為 Rho(positive)
{
	bool **CheckTable;  // 當(i,j)是區域元素時, 令[i][j] = true
	CheckTable = new bool*[size_X];
	for(int i=0; i<size_X; i++)
		CheckTable[i] = new bool[size_Y];

	unsigned int n_Grow;   // 紀錄每次迭代的像素增加數目
	//unsigned short* Result = new unsigned short[width*height];   // 區域成長後的影像
	vector<ImageCoord> Result;
	ImageCoord T, Neighbor;     // T是區域內的像素
	vector<int> loop_reducer;   // 減少每次迭代的判斷數目

	int size = size_X*size_Y;

	for(int i=0; i<size_X; i++)
	{
		for(int j=0; j<size_Y; j++)
		{
			CheckTable[i][j]=false;
		}
	}

		Result.push_back(Seed);
		CheckTable[Seed.x][Seed.y]=true;
		loop_reducer.push_back(0);

		do 
		{
			n_Grow = 0;

			// 待完成
			int l = (int)loop_reducer.size()-1;
			int m = loop_reducer[l];
			int n = (int)Result.size();
			loop_reducer.push_back(n);

			for(int j=m; j<n; j++)
			{
				T = Result[j];

				Neighbor.x = T.x;
				Neighbor.y = T.y+1;

				// Check Uper pixel
				if( ((int)Neighbor.y >= 0 && (int)Neighbor.y < size_Y) && ((int)Neighbor.x >= 0 && (int)Neighbor.x < size_X) )
				{
					if( Phi[(Neighbor.y)*size_X+Neighbor.x] > 0 )
					{
						if( CheckTable[Neighbor.x][Neighbor.y] == false)
						{
							Result.push_back(Neighbor);
							CheckTable[Neighbor.x][Neighbor.y] = true;
							n_Grow++;
						}
					}
				}

				Neighbor.x = T.x;
				Neighbor.y = T.y-1;

				// Check Lower pixel
				if( (Neighbor.y >= 0 && Neighbor.y < size_Y) && (Neighbor.x >= 0 && Neighbor.x < size_X) ) 
				{
					if( Phi[(Neighbor.y)*size_X+Neighbor.x] > 0 )
					{
						if( CheckTable[Neighbor.x][Neighbor.y] == false)
						{
							Result.push_back(Neighbor);
							CheckTable[Neighbor.x][Neighbor.y] = true;
							n_Grow++;
						}
					}
				}

				Neighbor.x = T.x-1;
				Neighbor.y = T.y;

				// Check Left pixel
				if( (Neighbor.y >= 0 && Neighbor.y < size_Y) && (Neighbor.x >= 0 && Neighbor.x < size_X) )
				{
					if( (Phi[(Neighbor.y)*size_X+Neighbor.x] > 0 ) )
					{

						if( CheckTable[Neighbor.x][Neighbor.y] == false)
						{
							Result.push_back(Neighbor);
							CheckTable[Neighbor.x][Neighbor.y] = true;
							n_Grow++;
						}
					}
				}

				Neighbor.x = T.x+1;
				Neighbor.y = T.y;

				// Check Right pixel
				if( (Neighbor.y >= 0 && Neighbor.y < size_Y) && (Neighbor.x >= 0 && Neighbor.x < size_X) )
				{
					if( Phi[(Neighbor.y)*size_X+Neighbor.x] > 0 )
					{
						if( CheckTable[Neighbor.x][Neighbor.y] == false)
						{
							Result.push_back(Neighbor);
							CheckTable[Neighbor.x][Neighbor.y] = true;
							n_Grow++;
						}
					}
				}

			}

		} while(n_Grow != 0);

		int n = (int)Result.size();
		ImageCoord C;

		for (int k=0; k<n; k++)
		{
			C = Result[k];	
			Phi[C.x+(C.y*size_X)] = -1*Rho;
		}

		loop_reducer.clear();


	for(int i=0; i<size_X; i++)
		delete[] CheckTable[i];
	delete[] CheckTable;
}

void ImageFilter::DefineInnerRegionofROIphi(ImageCoord Seed, int size_X, int size_Y, double* Phi, double Rho, ImageCoord Origin)  // 無用
{}

void DefineInitialLevelSet(vector<ImageCoord>* Boundary, ImageCoord Seed, int size_X, int size_Y, double* Phi, double Rho)
{
	bool **CheckTable;  // 當(i,j)是區域元素時, 令[i][j] = true
	CheckTable = new bool*[size_X];
	for(int i=0; i<size_X; i++)
		CheckTable[i] = new bool[size_Y];

	unsigned int n_Grow;   // 紀錄每次迭代的像素增加數目
	vector<ImageCoord> Result;
	ImageCoord T, Neighbor;     // T是區域內的像素
	vector<int> loop_reducer;   // 減少每次迭代的判斷數目

	int size = size_X*size_Y;
	int n = (int)Boundary->size();
	ImageCoord P;

	// 以防萬一的初始化
	for (int i=0; i<size; i++)
	{
		Phi[i] = 1.0;
	}
	for (int i=0; i<n; i++) // Set Boundary Level Value
	{
		P = (*Boundary)[i];
		Phi[P.x+P.y*size_X] = 0.0;
	}
	
	// 檢查表的初始化
	for(int i=0; i<size_X; i++)
	{
		for(int j=0; j<size_Y; j++)
		{
			CheckTable[i][j]=false;
		}
	}

	Result.push_back(Seed);
	CheckTable[Seed.x][Seed.y]=true;
	loop_reducer.push_back(0);

	do 
	{
		n_Grow = 0;

		// 待完成
		int l = (int)loop_reducer.size()-1;
		int m = loop_reducer[l];
		int n = (int)Result.size();
		loop_reducer.push_back(n);

		for(int j=m; j<n; j++)
		{
			T = Result[j];

			Neighbor.x = T.x;
			Neighbor.y = T.y+1;

			// Check Uper pixel
			if( ((int)Neighbor.y >= 0 && (int)Neighbor.y < size_Y) && ((int)Neighbor.x >= 0 && (int)Neighbor.x < size_X) )
			{
				if( Phi[(Neighbor.y)*size_X+Neighbor.x] > 0 )
				{
					if( CheckTable[Neighbor.x][Neighbor.y] == false)
					{
						Result.push_back(Neighbor);
						CheckTable[Neighbor.x][Neighbor.y] = true;
						n_Grow++;
					}
				}
			}

			Neighbor.x = T.x;
			Neighbor.y = T.y-1;

			// Check Lower pixel
			if( (Neighbor.y >= 0 && Neighbor.y < size_Y) && (Neighbor.x >= 0 && Neighbor.x < size_X) ) 
			{
				if( Phi[(Neighbor.y)*size_X+Neighbor.x] > 0 )
				{
					if( CheckTable[Neighbor.x][Neighbor.y] == false)
					{
						Result.push_back(Neighbor);
						CheckTable[Neighbor.x][Neighbor.y] = true;
						n_Grow++;
					}
				}
			}

			Neighbor.x = T.x-1;
			Neighbor.y = T.y;

			// Check Left pixel
			if( (Neighbor.y >= 0 && Neighbor.y < size_Y) && (Neighbor.x >= 0 && Neighbor.x < size_X) )
			{
				if( (Phi[(Neighbor.y)*size_X+Neighbor.x] > 0 ) )
				{

					if( CheckTable[Neighbor.x][Neighbor.y] == false)
					{
						Result.push_back(Neighbor);
						CheckTable[Neighbor.x][Neighbor.y] = true;
						n_Grow++;
					}
				}
			}

			Neighbor.x = T.x+1;
			Neighbor.y = T.y;

			// Check Right pixel
			if( (Neighbor.y >= 0 && Neighbor.y < size_Y) && (Neighbor.x >= 0 && Neighbor.x < size_X) )
			{
				if( Phi[(Neighbor.y)*size_X+Neighbor.x] > 0 )
				{
					if( CheckTable[Neighbor.x][Neighbor.y] == false)
					{
						Result.push_back(Neighbor);
						CheckTable[Neighbor.x][Neighbor.y] = true;
						n_Grow++;
					}
				}
			}

		}

	} while(n_Grow != 0);

	//int n = (int)Result.size();
	n = (int)Result.size();
	ImageCoord C;

	for (int k=0; k<n; k++) // Set Inner Region Level Value
	{
		C = Result[k];	
		Phi[C.x+(C.y*size_X)] = -1*Rho;
	}

	n = size_X*size_Y;

	for (int i=0; i<n; i++) // Set Outer Region Level Value
	{
		if( Phi[i]>0 )
			Phi[i] = Rho;
	}

	loop_reducer.clear();

	for(int i=0; i<size_X; i++)
		delete[] CheckTable[i];
	delete[] CheckTable;
}

void ImageFilter::SearchDiscs(vector<ImageCoord>* Pts, vector<int>* Discs_X, vector<int>* Discs_Y, int Radius, int w, int h)
{
	// Note : 暫不排除重複到的搜尋點
	CString str;

	ImageCoord P;
	ImageRegion Range;
	vector<int> Range_x; 
	vector<int> Range_y;
	double d;
	// 縮小搜索區
	for (int i=-Radius; i<Radius; i++)
	{
		for (int j=-Radius; j<Radius; j++)
		{
			d = i*i+j*j;
			d = sqrt(d);
			if( int(d+0.5) <= Radius )
			{
				Range_x.push_back(i);
				Range_y.push_back(j);
			}
		}
	}

	int n = (int)Pts->size();

	int n2 = (int)Range_x.size();
	int x,y;

	Discs_X->clear();
	Discs_Y->clear();

	for (int i=0; i<n; i++)
	{
		P = (*Pts)[i];

		for (int j=0; j<n2; j++)
		{
			x = (int)P.x;
			y = (int)P.y;

			x += Range_x[j];
			y += Range_y[j];

			if (((x>=0) && (x<w)) && ((y>=0) && (y<h)))
			{
				Discs_X->push_back(x);
				Discs_Y->push_back(y);
			}
		}
	}
}

void ImageFilter::CreateRangeMap(vector<int>* Discs_X, vector<int>* Discs_Y, bool* Map, int w, int h)
{
	int x,y;
	int n = w*h;

	for (int i=0; i<n; i++)
		Map[i] = FALSE;        // 初始化

	n = (int)Discs_X->size();
	for (int i=0; i<n; i++)
	{
		x = (*Discs_X)[i];
		y = (*Discs_Y)[i];

		Map[x+y*w] = TRUE;
	}

	int s=0;
	n = w*h;
	for (int i=0; i<n; i++)
	{
		if(Map[i] == TRUE)
			s++;
	}

	//CString str;
	//str.Format(_T("num = %d"), s);
	//AfxMessageBox(str);
}

void ImageFilter::CreateDiscinImage(unsigned short* Image, int w, int h, int Radius)
{
	CString str;
	vector<int> Range_x; 
	vector<int> Range_y;
	double d;
	// 縮小搜索區
	for (int i=-Radius; i<Radius; i++)
	{
		for (int j=-Radius; j<Radius; j++)
		{
			d = i*i+j*j;
			d = sqrt(d);
			if( int(d+0.5) <= Radius )
			{
				Range_x.push_back(i);
				Range_y.push_back(j);
				//str.Format(_T("d=%f, (%d,%d)"), d, i, j);
				//AfxMessageBox(str);
			}
		}
	}

	int x,y;
	ImageCoord Center;
	Center.x = w/2;
	Center.y = h/2;

	int n = (int)Range_x.size();
	for (int i=0; i<n; i++)
	{
		x = Center.x+Range_x[i];
		y = Center.y+Range_y[i];

		Image[x+y*w] = 255;
	}
}

void ImageFilter::CalLocalHistogram(unsigned short* Image, bool* Map, int w, int h, int* Hist)
{
	int n = w*h;
	int g;
	CString str;

	for (int i=0; i<256; i++ ) // Histogram 初始化
		Hist[i] = 0;

	for (int i=0; i<n; i++)
	{
		if ( Map[i] == TRUE )
		{
			g = Image[i];
			Hist[g]++;

		}
	}

}

void ImageFilter::HistogramPostProcess(int* Hist, int n)
{
	//vector<int> Zeros;
	int idx;

	for (int i=0; i<n; i++)  // 搜尋最大 0 分布
	{
		if ( Hist[i]>0 )
		{
			idx = i;
		}
	}

	// PostProcess
	for (int i=0; i<idx; i++)
	{
		if( Hist[i]==0 )
		{
			int j=i; // 向前搜尋最近的 nonzero 分布值
			while( Hist[i]==0 )
			{
				j++;
				if( Hist[j]>0 )
					Hist[i] = Hist[j];
			}
		}
	}

	for (int i=idx; i<n; i++)  // 將0分布修正為1
	{
		if( Hist[i] == 0 )
			Hist[i] = 1;
	}

}

void ImageFilter::HistogramPostProcess2(int* Hist, int n)
{
	//CString str;

	int idx1, idx2;

	for (int i=0; i<n; i++)  // 搜尋最大非 0 分布
	{
		if ( Hist[i]>0 )
		{
			idx1 = i;
		}
	}

	for (int i=n-1; i>=0; i--)  // 搜尋最小非 0 分布
	{
		if ( Hist[i]>0 )
		{
			idx2 = i;
		}
	}

	// PostProcess
	int x;
	for (int i=idx2; i<idx1; i++)
	{
		if( Hist[i]==0 )
		{
			int j=i; // 向前搜尋最近的 nonzero 分布值
			while( Hist[i]==0 )
			{
				j++;
				if( Hist[j]>0 )
				{
					x = Hist[j];
					Hist[i] = x;
				}
			}
		}
	}
}

void ImageFilter::HistogramPostProcess3(double* back, double* obj, int factor, int L)
{
	double modified = 1.0/factor;

	for (int i=0; i<L; i++)
	{
		if( back[i] == 0.0 )
			back[i] = modified;

		if ( obj[i] == 0.0 )
			obj[i] = modified;
	}
}

void ImageFilter::HistogramRemoveMin(double* Hist, int l)
{
	double Min = 1.0;

	// 搜尋非0最小值
	for (int i=0; i<l; i++)
	{
		if ( Hist[i]<Min && Hist[i]>0)
		{
			Min = Hist[i];
		}
	}

	// 修正非0最小值
	int x;
	for (int i=0; i<l; i++)
	{
		if( Hist[i] == Min)
		{
			int j=i; // 向前搜尋最近的 nonzero 分布值
			while( Hist[i]==Min )
			{
				j++;
				if( Hist[j]>Min )
				{
					x = Hist[j];
					Hist[i] = x;
				}
			}
		}
	}
}

int ImageFilter::FlippedHistogram(int* Histogram, int n)
{
	//int n = (int)Histogram->size(); // n = 256, 理論值
	int* FlippedHist = new int[n];
	int ProbabilityMax = 0;
	int Peak;

	// Find Peak & Copy to Pointer
	for (int i=0; i<n; i++)
	{
		if( Histogram[i]>ProbabilityMax )
		{
			ProbabilityMax = Histogram[i];
			Peak = i;
		}

		FlippedHist[i] = Histogram[i];
	}

	// Modify
	for (int i=(Peak+1); i<n; i++)
	{
		FlippedHist[i] = 2*FlippedHist[Peak]-FlippedHist[i];
	}

	// Copy to original Pointer
	for (int i=0; i<n; i++)
	{
		Histogram[i] = FlippedHist[i];
	}
	delete[] FlippedHist;

	int Max = 0;
	for (int i=0; i<n; i++)
	{
		if(Histogram[i]>Max)
			Max = Histogram[i];
	}

	return Max;
}

void ImageFilter::FlippedHistogram(double* Histogram, int n)
{
	//int n = (int)Histogram->size(); // n = 256, 理論值
	double* FlippedHist = new double[n];
	double ProbabilityMax = 0;
	int Peak;

	// Find Peak & Copy to Pointer
	for (int i=0; i<n; i++)
	{
		if( Histogram[i]>ProbabilityMax )
		{
			ProbabilityMax = Histogram[i];
			Peak = i;
		}

		FlippedHist[i] = Histogram[i];
	}

	// Modify
	for (int i=(Peak+1); i<n; i++)
	{
		FlippedHist[i] = 2*FlippedHist[Peak]-FlippedHist[i];
	}

	// Copy to original Pointer
	for (int i=0; i<n; i++)
	{
		Histogram[i] = FlippedHist[i];
	}
	delete[] FlippedHist;

}

void ImageFilter::HistogramNormalization(int* Hist, int Factor, int Num, double* NormalizedHist)
{
	for (int i=0; i<Num; i++)
	{
		NormalizedHist[i] = (double)Hist[i]/Factor;
	}
}

void ImageFilter::RegionCompensation(int n, ImageRegion* Regions, vector<ImageCoord>* Compensation, unsigned short* Image, int w, int h)
{
	int size = w*h;
	ImageCoord P;

	for (int i=0; i<size; i++)
		Image[i] = 0;

	for (int i=0; i<n; i++)
	{
		int n2 = (int)Regions[i].Elements.size();
		for (int j=0; j<n2; j++)
		{
			P = Regions[i].Elements[j];
			Image[P.x+P.y*w] = 255;
		}
	}

	int n3 = (int)(*Compensation).size();
	for (int i=0; i<n3; i++)
	{
		P = (*Compensation)[i];
		Image[P.x+P.y*w] = 255;
	}
}

void ImageFilter::UpdateIntensityPrior(unsigned short* image, double* Phi, int sizeX, int sizeY, int radius, vector<ImageCoord>* Contour, int* obj, int* bac, int* objarea, int* bacarea)
{
	int mapsize = 0;
	int contourmapsize = 0;
	CString str;

	vector<int> Xs;
	vector<int> Ys;
	SearchDiscs(Contour, &Xs, &Ys, radius, sizeX, sizeY); // 搜索 輪廓 周圍的帶狀範圍

	int n, x, y;
	ImageCoord P;
	bool* Map = new bool[sizeX*sizeY];  // 將帶狀範圍的座標紀錄在 矩形 Map 上
	bool* ContourMap = new bool[sizeX*sizeY];    // 將輪廓座標紀錄在 矩形 Map 上
	n = sizeX*sizeY;
	for (int i=0; i<n; i++)  // Map 初始化
	{	
		Map[i] = FALSE;
		ContourMap[i] = FALSE;
	}

	n = (int)Xs.size();
	for (int i=0; i<n; i++)  // 紀錄帶狀範圍(= 濾掉重複點)
	{
		x = Xs[i];
		y = Ys[i];
		Map[x+y*sizeX] = TRUE;

		if(Map[x+y*sizeX]==TRUE)
			mapsize++;
	}

	n = (int)Contour->size();
	for (int i=0; i<n; i++)
	{
		P = (*Contour)[i];
		ContourMap[P.x + P.y*sizeX] = TRUE; // 紀錄輪廓範圍座標

		if(ContourMap[P.x + P.y*sizeX])
			contourmapsize++;
	}
	
	n = sizeX*sizeY;
	bool* BackgroundMap = new bool[n];  // 紀錄 背景範圍 座標
	bool* ObjectMap = new bool[n];      // 紀錄 物體範圍 座標

	for (int i=0; i<n; i++)   // 初始化
	{
		BackgroundMap[i] = FALSE;
		ObjectMap[i] = FALSE;
	}

	//========================= 區分 Background & Object 範圍 ==============================
	// 以 Phi 為判斷依據, (前提是 Phi 必須正確無誤)

	// Background 區域
	for (int i=0; i<n; i++)
	{
		if(Phi[i]>0 && Map[i]==TRUE)
			BackgroundMap[i] = TRUE;

		if(Phi[i]<0 && Map[i]==TRUE && ContourMap[i]==FALSE)
			ObjectMap[i] = TRUE;
	}

	//===================== 計算 Background histogram & Object histogram ===========================
	CalLocalHistogram(image,  BackgroundMap, sizeX, sizeY, bac);
	CalLocalHistogram(image, ObjectMap, sizeX, sizeY, obj);

	//========================= 計算 Background & Object 像素數目 ============================
	*objarea = 0;
	*bacarea = 0;
	n = sizeX*sizeY;
	for (int i=0; i<n; i++)
	{
		if(BackgroundMap[i] == TRUE)
			*bacarea += 1;

		if(ObjectMap[i]==TRUE)
			*objarea += 1;
	}

	HistogramPostProcess2(bac, 256);
	HistogramPostProcess2(obj, 256);

	delete[] Map;
	delete[] ContourMap;
	delete[] BackgroundMap;
	delete[] ObjectMap;
}

void ImageFilter::UpdateIntensityPrior_Coupled(unsigned short* image, double* Phi1, double* Phi2, int sizeX, int sizeY, int radius, vector<ImageCoord>* Contour, int* obj, int* bac, int* objarea, int* bacarea)
{
	int mapsize = 0;
	int contourmapsize = 0;
	CString str;

	vector<int> Xs;
	vector<int> Ys;
	SearchDiscs(Contour, &Xs, &Ys, radius, sizeX, sizeY); // 搜索 輪廓 周圍的帶狀範圍

	int n, x, y;
	ImageCoord P;
	bool* Map = new bool[sizeX*sizeY];  // 將帶狀範圍的座標紀錄在 矩形 Map 上
	bool* ContourMap = new bool[sizeX*sizeY];    // 將輪廓座標紀錄在 矩形 Map 上
	n = sizeX*sizeY;
	for (int i=0; i<n; i++)  // Map 初始化
	{	
		Map[i] = FALSE;
		ContourMap[i] = FALSE;
	}

	n = (int)Xs.size();
	for (int i=0; i<n; i++)  // 紀錄帶狀範圍(= 濾掉重複點)
	{
		x = Xs[i];
		y = Ys[i];
		Map[x+y*sizeX] = TRUE;

		//if(Map[x+y*sizeX]==TRUE)
		//	mapsize++;
	}

	n = (int)Contour->size();
	for (int i=0; i<n; i++)
	{
		P = (*Contour)[i];
		ContourMap[P.x + P.y*sizeX] = TRUE; // 紀錄輪廓範圍座標

		//if(ContourMap[P.x + P.y*sizeX])
		//	contourmapsize++;
	}

	n = sizeX*sizeY;
	bool* BackgroundMap = new bool[n];  // 紀錄 背景範圍 座標
	bool* ObjectMap = new bool[n];      // 紀錄 物體範圍 座標

	for (int i=0; i<n; i++)   // 初始化
	{
		BackgroundMap[i] = FALSE;
		ObjectMap[i] = FALSE;
	}

	//========================= 區分 Background & Object 範圍 ==============================
	// 以 Phi 為判斷依據, (前提是 Phi 必須正確無誤)

	// Background 區域
	for (int i=0; i<n; i++)
	{
		if(Phi1[i]>0 && Phi2[i]>0 && Map[i]==TRUE) // 確保不會重疊到相鄰牙齒的內部區域 (higher intensity)
			BackgroundMap[i] = TRUE;

		if(Phi1[i]<0 && Map[i]==TRUE && ContourMap[i]==FALSE)
			ObjectMap[i] = TRUE;
	}

	//===================== 計算 Background histogram & Object histogram ===========================
	CalLocalHistogram(image,  BackgroundMap, sizeX, sizeY, bac);
	CalLocalHistogram(image, ObjectMap, sizeX, sizeY, obj);

	//========================= 計算 Background & Object 像素數目 ============================
	*objarea = 0;
	*bacarea = 0;
	n = sizeX*sizeY;
	for (int i=0; i<n; i++)
	{
		if(BackgroundMap[i] == TRUE)
			*bacarea += 1;

		if(ObjectMap[i]==TRUE)
			*objarea += 1;
	}

	HistogramPostProcess2(bac, 256);
	HistogramPostProcess2(obj, 256);

	delete[] Map;
	delete[] ContourMap;
	delete[] BackgroundMap;
	delete[] ObjectMap;
}

void ImageFilter::Thresholding(unsigned short* Image, int sizeX, int sizeY, int threshold)
{
	int n = sizeX*sizeY;

	for (int i=0; i<n; i++)
	{
		if (Image[i]<threshold)
			Image[i] = 0;
	}
}

void ImageFilter::Thresholding(unsigned char* Volume, int sizeX, int sizeY, int sizeZ, int threshold)
{
	int n = sizeX*sizeY*sizeZ;

	for (int i=0; i<n; i++)
	{
		if (Volume[i]<threshold)
			Volume[i] = 0;
	}
}
