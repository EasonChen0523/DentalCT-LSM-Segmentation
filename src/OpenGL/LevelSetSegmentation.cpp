#include "StdAfx.h"
#include "LevelSetSegmentation.h"

double Delta(double Phi, double Epsilon)
{
	double A;

	if(Phi<0) // 算絕對值
		Phi = Phi*(-1);

	if( Phi>Epsilon )	
		return 0;

	else
	{
		double a, b;

		a =1+ cos(3.1415926*Phi/Epsilon);
		b = a/(2*Epsilon);

		return b;
	}
}

double Heaviside(double Phi, double Epsilon)
{
	if( Phi>Epsilon )
		return 1;
	else if( Phi<-1*Epsilon )
		return 0;
	else
	{
		double pi, x, Result;

		pi = 3.1415926;
		x = pi*Phi/Epsilon;
		Result = 1+Phi/Epsilon+(1/pi*sin(x));
		Result = Result*0.5;

		return Result;
	}
}

double G_function(double gra_magnitude )
{
	double result;

	result = 1/(1+gra_magnitude *gra_magnitude );

	return result;
}

void EdgeIndicator(double* GM, double* EdgeMap, int sizeX, int sizeY)
{
	for (int i=0; i<sizeX; i++)
	{
		for (int j=0; j<sizeY; j++)
		{
			EdgeMap[i + j*sizeX] = 1/( 1 + GM[i+j*sizeX]*GM[i+j*sizeX] );
			//EdgeMap[i + j*sizeX] = 1/( 1 + GM[i+j*sizeX]*GM[i+j*sizeX]*GM[i+j*sizeX] );
		}
	}
}

void EdgeIndicator_dx(double* EdgeMap, double* EdgeDxMap, int sizeX, int sizeY)
{
	// 初始化
	for (int i=0; i<sizeX; i++)
	{
		for (int j=0; j<sizeY; j++)
		{
			EdgeDxMap[i + j*sizeX] = 0;
		}
	}

	// 中央差分法, 計算 x 方向偏微
	for (int i=1; i<sizeX-1; i++)
	{
		for (int j=1; j<sizeY-1; j++)
		{
			EdgeDxMap[i + j*sizeX] = EdgeMap[(i+1) + j*sizeX] - EdgeMap[(i-1) + j*sizeX];
			EdgeDxMap[i + j*sizeX] = EdgeDxMap[i + j*sizeX]/2.0;
		}
	}
}

void EdgeIndicator_dx(double* EdgeMap, double* EdgeDxMap, int sizeX, int sizeY, double DeltaX)
{
	// 初始化
	for (int i=0; i<sizeX; i++)
	{
		for (int j=0; j<sizeY; j++)
		{
			EdgeDxMap[i + j*sizeX] = 0;
		}
	}

	// 中央差分法, 計算 x 方向偏微
	for (int i=1; i<sizeX-1; i++)
	{
		for (int j=1; j<sizeY-1; j++)
		{
			EdgeDxMap[i + j*sizeX] = EdgeMap[(i+1) + j*sizeX] - EdgeMap[(i-1) + j*sizeX];
			EdgeDxMap[i + j*sizeX] = EdgeDxMap[i + j*sizeX]/(2.0*DeltaX);
		}
	}
}

void EdgeIndicator_dy(double* EdgeMap, double* EdgeDyMap, int sizeX, int sizeY)
{
	// 初始化
	for (int i=0; i<sizeX; i++)
	{
		for (int j=0; j<sizeY; j++)
		{
			EdgeDyMap[i + j*sizeX] = 0;
		}
	}

	// 中央差分法, 計算 y 方向偏微
	for (int i=1; i<sizeX-1; i++)
	{
		for (int j=1; j<sizeY-1; j++)
		{
			EdgeDyMap[i + j*sizeX] = EdgeMap[i + (j+1)*sizeX] - EdgeMap[i + (j-1)*sizeX];
			EdgeDyMap[i + j*sizeX] = EdgeDyMap[i + j*sizeX]/2.0;
		}
	}
}

void EdgeIndicator_dy(double* EdgeMap, double* EdgeDyMap, int sizeX, int sizeY, double DeltaY)
{
	// 初始化
	for (int i=0; i<sizeX; i++)
	{
		for (int j=0; j<sizeY; j++)
		{
			EdgeDyMap[i + j*sizeX] = 0;
		}
	}

	// 中央差分法, 計算 y 方向偏微
	for (int i=1; i<sizeX-1; i++)
	{
		for (int j=1; j<sizeY-1; j++)
		{
			EdgeDyMap[i + j*sizeX] = EdgeMap[i + (j+1)*sizeX] - EdgeMap[i + (j-1)*sizeX];
			EdgeDyMap[i + j*sizeX] = EdgeDyMap[i + j*sizeX]/(2.0*DeltaY);
		}
	}
}

//void ImageGradientMagnitude(unsigned char* Image, double* GM, int sizeX, int sizeY)
//{
//	double dx, dy;
//	double magnitude;
//	int n = sizeX*sizeY;
//	int i,j;

//	for(i=0; i<n; i++)
//	{	
//		GM[i] = 0;
//	}

//	for(i=1; i<sizeX-1; i++)
//	{
//		for(j=1; j<sizeY-1; j++)
//		{
//			dx = Image[(i+1)+j*sizeX]-Image[i+j*sizeX];
//			dy = Image[i+(j+1)*sizeX]-Image[i+j*sizeX];
//			magnitude = sqrt(dx*dx + dy*dy);
//			GM[i+j*sizeX] = magnitude;
//		}
//	}

//}


void ImageGradientMagnitude(unsigned short* Image, double* GM, int sizeX, int sizeY)
{
	double dx, dy;
	double magnitude;
	int i,j;
	int n;
	//CString str;

	n = sizeX*sizeY;
	for(i=0; i<n; i++)
	{	
		GM[i] = 0;
	}

	for(i=1; i<sizeX-1; i++)
	{
		for(j=1; j<sizeY-1; j++)
		{
			//dx = Image[(i+1)+j*sizeX]-Image[i+j*sizeX];
			//dy = Image[i+(j+1)*sizeX]-Image[i+j*sizeX];

			dx = Image[(i+1)+j*sizeX]-Image[(i-1)+j*sizeX];
			dx = dx/2.0;
			dy = Image[i+(j+1)*sizeX]-Image[i+(j-1)*sizeX];
			dy = dy/2.0;
			magnitude = sqrt(dx*dx + dy*dy);
			GM[i+j*sizeX] = magnitude;

			//if ( (dx!=0) || (dy!=0) )
			//{
			//	str.Format(_T("%f, %f"), dx, dy);
			//	AfxMessageBox(str);
			//}
		}
	}

}

void InitializeLevelSetFunc(double* Phi, int sizeX, int sizeY, int OffSet, double Rho)
{
	int i,j;

	for (i=0; i<sizeX; i++)
	{
		for (j=0; j<sizeY; j++)
		{
			if( (i==OffSet-1) && ((j>OffSet-1)&&(j<sizeY-OffSet)) )
			{
				Phi[i+j*sizeX] = 0;
			}

			if( (i==sizeX-OffSet) && ((j>OffSet-1)&&(j<sizeY-OffSet)) )
			{
				Phi[i+j*sizeX] = 0;
			}

			if( (j==OffSet-1) && ((i>=OffSet-1)&&(i<=sizeX-OffSet)) )
			{
				Phi[i+j*sizeX] = 0;
			}

			if( (j==sizeY-OffSet) && ((i>=OffSet-1)&&(i<=sizeX-OffSet)) )
			{
				Phi[i+j*sizeX] = 0;
			}


			if( ((i>OffSet-1)&&(i<sizeX-OffSet)) && ((j>OffSet-1)&&(j<sizeY-OffSet)) ) // in region
			{
				Phi[i+j*sizeX] = -1*Rho;
			}

			if( ((i<OffSet-1)||(i>sizeX-OffSet)) ) // out of region
			{
				Phi[i+j*sizeX] = Rho;
			}

			if( ((j<OffSet-1)||(j>sizeY-OffSet)) ) // out of region
			{
				Phi[i+j*sizeX] = Rho;
			}

			else{/*bug*/}
		}
	}
}

void InitializeLevelSetFunc_test(unsigned short* I, int sizeX, int sizeY, int Rho)
{
	int i,j;

	for (i=0; i<sizeX; i++)
	{
		for (j=0; j<sizeY; j++)
		{
			if( (i==49) && ((j>49)&&(j<sizeY-50)) )
			{
				I[i+j*sizeX] = 255;
			}

			if( (i==sizeX-50) && ((j>49)&&(j<sizeY-50)) )
			{
				I[i+j*sizeX] = 255;
			}

			if( (j==49) && ((i>=49)&&(i<=sizeX-50)) )
			{
				I[i+j*sizeX] = 255;
			}

			if( (j==sizeY-50) && ((i>=49)&&(i<=sizeX-50)) )
			{
				I[i+j*sizeX] = 255;
			}


			if( ((i>49)&&(i<sizeX-50)) && ((j>49)&&(j<sizeY-50)) ) // in region
			{
				I[i+j*sizeX] = 125;
			}

			if( ((i<49)||(i>sizeX-50)) ) // out of region
			{
				I[i+j*sizeX] = 60;
			}

			if( ((j<49)||(j>sizeY-50)) ) // out of region
			{
				I[i+j*sizeX] = 60;
			}
		}
	}
}

void LevelSetMethod(double mu, double lamda, double nu, double tau, double* Phi, double* ImageGradient, int sizeX, int sizeY)
{
	double termA, termB, termC;  // termA:Internal energy, termB+termC:external energy
	double dx, dy, ddx, ddy;
	double magnitude;   // Phi 梯度之絕對值
	double divergence;  // Phi 散度值
	double Div;
	double g, d;
	int i,j;
	//double** PhiGra = new double*[sizeX*sizeY];  // Phi的梯度絕對值Map
	//for (int i=0; i<sizeX*sizeY; i++)
	//	PhiGra[i] = new double[2];

	//double* PhiDiv = new double[sizeX*sizeY];  // Phi的散度Map
	//double* NewPhi = new double[sizeX*sizeY];  // 迭代後的Level set function

	double** PhiGra;
	double* PhiDiv;
	double* NewPhi;

	PhiGra= (double**)malloc(sizeX*sizeY*sizeof(double));  // Phi的梯度絕對值Map
	for (i=0; i<sizeX*sizeY; i++)
		PhiGra[i] = (double*)malloc(2*sizeof(double));

	PhiDiv = (double*)malloc(sizeX*sizeY*sizeof(double));
	NewPhi = (double*)malloc(sizeX*sizeY*sizeof(double));

	//CString str;

	//============ 計算 Phi 的梯度絕對值Map , Phi 的散度值Map=================
	// 設 Boarder = 0
	for(i=0; i<sizeX*sizeY; i++)
	{	
		//PhiGra[i] = 0;
		PhiGra[i][0] = 0;
		PhiGra[i][1] = 0;
		PhiDiv[i] = 0;
		NewPhi[i] = 0;
	}
	for(i=1; i<sizeX-1; i++)
	{
		for(j=1; j<sizeY-1; j++)
		{
			dx = Phi[(i+1)+j*sizeX]-Phi[i+j*sizeX];
			dy = Phi[i+(j+1)*sizeX]-Phi[i+j*sizeX];
			magnitude = sqrt(dx*dx + dy*dy);

			if(magnitude>0)  // normalize
			{
				dx = dx/magnitude;
				dy = dy/magnitude;
			}

			PhiGra[i+j*sizeX][0] = dx;
			PhiGra[i+j*sizeX][1] = dy;

			ddx = Phi[(i+1)+j*sizeX] - 2*Phi[i+j*sizeX] + Phi[(i-1)+j*sizeX];
			ddy = Phi[i+(j+1)*sizeX] - 2*Phi[i+j*sizeX] + Phi[i+(j-1)*sizeX];	
			divergence = ddx+ddy;
			PhiDiv[i+j*sizeX] = divergence ;
		}
	}
	//========================================================================

	//========================== 計算新的 Phi 函數 ===========================
	for(i=2; i<sizeX-2; i++)
	{
		for(j=2; j<sizeY-2; j++)
		{
			//magnitude = sqrt(G[i+j*w][0]*G[i+j*w][0]+G[i+j*w][1]*G[i+j*w][1]);
			Div = (PhiGra[(i+1)+j*sizeX][0] - PhiGra[i+j*sizeX][0]) + (PhiGra[i+(j+1)*sizeX][1] - PhiGra[i+j*sizeX][1]);

			//termA = mu*(PhiDiv[i+j*sizeX]-PhiDiv[i+j*sizeX]/PhiGra[i+j*sizeX]);
			//termA = mu*(PhiDiv[i+j*sizeX]-Div);
			//termB = lamda*Delta(Phi[i+j*sizeX], 1.5)*G_function(ImageGradient[i+j*sizeX])*(PhiDiv[i+j*sizeX]/PhiGra[i+j*sizeX]);

			g = G_function(ImageGradient[i+j*sizeX]);
			d = Delta(Phi[i+j*sizeX], 1.5);

			termA = mu*(PhiDiv[i+j*sizeX]-Div);
			termB = lamda*d*g*Div;
			termC = nu*g*d;

			//if( /*(termA+termB+termC)*/ g>0)
			//{
			//	str.Format(_T("g(I) = %f"), g);
			//	AfxMessageBox(str);
			//}

			NewPhi[i+j*sizeX] = Phi[i+j*sizeX] + (termA +termB +termC )*tau;
		}
	}

	memcpy(Phi, NewPhi, sizeX*sizeY*sizeof(double));

	//for (int i=0; i<sizeX*sizeY; i++)
	//	delete[] PhiGra[i];
	//delete[] PhiGra;
	//delete[] PhiDiv;
	//delete[] NewPhi;	

	for (i=0; i<sizeX*sizeY; i++)
		free(PhiGra[i]);
	free(PhiGra);
	free(PhiDiv);
	free(NewPhi);
}

void LevelSetMethod_CenDiffer(double mu, double lamda, double nu, double tau, double* Phi, double* ImageGradient, int sizeX, int sizeY)
{
	double termA, termB, termC;  // termA:Internal energy, termB+termC:external energy
	double dx, dy, ddx, ddy;
	double** NormalGraPhi;
	double* DivPhi;
	double* DivNormalGraPhi;
	double* NewPhi;
	double magnitude;
	double g, d;
	int i,j;

	NormalGraPhi = new double*[sizeX*sizeY];
	int n = sizeX*sizeY;
	for (i=0; i<n; i++)
		NormalGraPhi[i] = new double[2];

	DivPhi = new double[sizeX*sizeY];
	DivNormalGraPhi = new double[sizeX*sizeY];
	NewPhi = new double[sizeX*sizeY];

	for (i=0; i<n; i++){
		NormalGraPhi[i][0] = NormalGraPhi[i][1] = 0;
		DivPhi[i] = 0;
	}

	for (i=1; i<sizeX-1; i++) // 
	{
		for (j=1; j<sizeY-1; j++)
		{
			//=================== 計算 Phi 的 normalized gradient =======================
			dx = ( Phi[(i+1)+j*sizeX] - Phi[(i-1)+j*sizeX] )/2;
			dy = ( Phi[i+(j+1)*sizeX] - Phi[i+(j-1)*sizeX] )/2;
			magnitude = sqrt(dx*dx + dy*dy);

			if(magnitude>0)  // Normalization 
			{
				NormalGraPhi[i+j*sizeX][0] = dx/magnitude;
				NormalGraPhi[i+j*sizeX][1] = dy/magnitude;
			}

			//=================== 計算 Phi 的 divergence =======================
			ddx = Phi[(i+1)+j*sizeX] - 2*Phi[i+j*sizeX] + Phi[(i-1)+j*sizeX];
			ddy = Phi[i+(j+1)*sizeX] - 2*Phi[i+j*sizeX] + Phi[i+(j-1)*sizeX];
			DivPhi[i+j*sizeX] = ddx+ddy;
		}
	}

	//for (i=2; i<sizeX-2; i++) // 中央差分法, 求 Divergence of Phi
	//{
	//	for (j=2; j<sizeY-2; j++)
	//	{
	//		//=================== 計算 Phi 的 divergence =======================
	//		ddx = Phi[(i+2)+j*sizeX] - 2*Phi[i+j*sizeX] + Phi[(i-2)+j*sizeX];
	//		ddy = Phi[i+(j+2)*sizeX] - 2*Phi[i+j*sizeX] + Phi[i+(j-2)*sizeX];
	//		DivPhi[i+j*sizeX] = (ddx+ddy);
	//	}
	//}

	for (i=1; i<sizeX-1; i++) // 
	{
		for (j=1; j<sizeY-1; j++)
		{
			//=================== 計算 Phi 的 divergence of normalized gradient =======================
			DivNormalGraPhi[i+j*sizeX] = ( NormalGraPhi[(i+1)+j*sizeX][0] - NormalGraPhi[(i-1)+j*sizeX][0] )/2 + ( NormalGraPhi[i+(j+1)*sizeX][1] - NormalGraPhi[i+(j-1)*sizeX][1] )/2;
		}
	}

	for (i=0; i<n; i++)
	{
		d = Delta(Phi[i], 1.5);
		g = G_function(ImageGradient[i]);

		termA = mu*(DivPhi[i] - DivNormalGraPhi[i]);
		termB = lamda*d*g*DivNormalGraPhi[i];
		termC = nu*g*d;

		NewPhi[i] = Phi[i]+(termA + termB + termC)*tau;
		//NewPhi[i] = Phi[i]+(termB + termC)*tau;
	}
	memcpy(Phi, NewPhi, n*sizeof(double));

	for (i=0; i<n; i++)
		delete[] NormalGraPhi[i];

	delete[] NormalGraPhi;

	delete[] DivPhi;
	delete[] DivNormalGraPhi;
	delete[] NewPhi;
}

void LevelSetMethod_CenDiffer(double mu, double lamda, double nu, double tau, double* Phi, double* Edge, int sizeX, int sizeY, int nothing)
{
	double termA, termB, termC;  // termA:Internal energy, termB+termC:external energy
	double dx, dy, ddx, ddy;
	double** NormalGraPhi;
	double* DivPhi;
	double* DivNormalGraPhi;

	double** GnormalgraPhi;
	double* DivGnormalgraPhi;

	double* NewPhi;
	double magnitude;
	double g, g_dx, g_dy, Nx, Ny, d;
	int i,j;

	NormalGraPhi = new double*[sizeX*sizeY];
	GnormalgraPhi = new double*[sizeX*sizeY];
	int n = sizeX*sizeY;
	for (i=0; i<n; i++){
		NormalGraPhi[i] = new double[2];
		GnormalgraPhi[i] = new double[2];
	}

	DivPhi = new double[sizeX*sizeY];
	DivNormalGraPhi = new double[sizeX*sizeY];
	DivGnormalgraPhi = new double[sizeX*sizeY];
	NewPhi = new double[sizeX*sizeY];

	// 初始化 = 0
	for (i=0; i<n; i++){
		NormalGraPhi[i][0] = 0;
		NormalGraPhi[i][1] = 0;
		GnormalgraPhi[i][0] = 0;
		GnormalgraPhi[i][1] = 0;
		
		DivPhi[i] = 0;

		DivNormalGraPhi[i] = 0;
		DivGnormalgraPhi[i] = 0;
	}

	for (i=1; i<sizeX-1; i++) // 
	{
		for (j=1; j<sizeY-1; j++)
		{
			//=================== 計算 Phi 的 normalized gradient =======================
			dx = ( Phi[(i+1)+j*sizeX] - Phi[(i-1)+j*sizeX] )/2;  // Phi 的 x 方向梯度, 中央差分法
			dy = ( Phi[i+(j+1)*sizeX] - Phi[i+(j-1)*sizeX] )/2;  // Phi 的 y 方向梯度, 中央差分法
			magnitude = sqrt(dx*dx + dy*dy);  // 計算 Phi(x,y) 的 梯度絕對值

			if(magnitude>0)  // Normalization , 計算出 Phi 的梯度後, 將其單位化
			{
				NormalGraPhi[i+j*sizeX][0] = dx/magnitude;  
				NormalGraPhi[i+j*sizeX][1] = dy/magnitude;

				////=== 另一種公式 (出乎意料的是...效果比較好)===
				GnormalgraPhi[i+j*sizeX][0] = NormalGraPhi[i+j*sizeX][0]*Edge[i+j*sizeX];
				GnormalgraPhi[i+j*sizeX][1] = NormalGraPhi[i+j*sizeX][1]*Edge[i+j*sizeX];
			}
			else
			{
				NormalGraPhi[i+j*sizeX][0] = dx;  // 0
				NormalGraPhi[i+j*sizeX][1] = dy;  // 0

				////=== 另一種公式 (出乎意料的是...效果比較好)===
				GnormalgraPhi[i+j*sizeX][0] = NormalGraPhi[i+j*sizeX][0]*Edge[i+j*sizeX];
				GnormalgraPhi[i+j*sizeX][1] = NormalGraPhi[i+j*sizeX][1]*Edge[i+j*sizeX];
			}

			//=================== 計算 Phi 的 divergence =======================
			ddx = Phi[(i+1)+j*sizeX] - 2*Phi[i+j*sizeX] + Phi[(i-1)+j*sizeX];  // 散度分量
			ddy = Phi[i+(j+1)*sizeX] - 2*Phi[i+j*sizeX] + Phi[i+(j-1)*sizeX];  // 散度分量
			DivPhi[i+j*sizeX] = ddx+ddy;  // 散度分量相加
		}
	}

	//=================== 計算 Phi 的 divergence of normalized gradient (可能有bug)=======================
	for (i=2; i<sizeX-2; i++) // 
	{
		for (j=2; j<sizeY-2; j++)
		{
			DivNormalGraPhi[i+j*sizeX] = ( NormalGraPhi[(i+1)+j*sizeX][0] - NormalGraPhi[(i-1)+j*sizeX][0] )/2 + ( NormalGraPhi[i+(j+1)*sizeX][1] - NormalGraPhi[i+(j-1)*sizeX][1] )/2;
			DivGnormalgraPhi[i+j*sizeX] = ( GnormalgraPhi[(i+1)+j*sizeX][0] - GnormalgraPhi[(i-1)+j*sizeX][0] )/2 + ( GnormalgraPhi[i+(j+1)*sizeX][1] - GnormalgraPhi[i+(j-1)*sizeX][1] )/2;
		}
	}

	for (i=0; i<n; i++)
	{
		d = Delta(Phi[i], 1.5);
		g = Edge[i];
		//g_dx = EdgeDx[i];
		//g_dy = EdgeDy[i];
		Nx = NormalGraPhi[i][0];
		Ny = NormalGraPhi[i][1];
		termA = mu*(DivPhi[i] - DivNormalGraPhi[i]);
		//termB = lamda*d*(g*DivNormalGraPhi[i] + g_dx*Nx + g_dy*Ny); // 展開式的效果不好
		termB = lamda*d*(DivGnormalgraPhi[i]);  // 另一種coding法的公式
		termC = nu*g*d;
		NewPhi[i] = Phi[i]+(termA + termB + termC)*tau;
	}

	memcpy(Phi, NewPhi, n*sizeof(double));

	for (i=0; i<n; i++){
		delete[] NormalGraPhi[i];
		delete[] GnormalgraPhi[i];
	}

	delete[] NormalGraPhi;
	delete[] GnormalgraPhi;
	delete[] DivPhi;
	delete[] DivNormalGraPhi;
	delete[] DivGnormalgraPhi;
	delete[] NewPhi;
}

void LevelSetMethod_CenDiffer(double mu, double lamda, double nu, double tau, double* Phi, double* Edge, double* EdgeDx, double*EdgeDy, int sizeX, int sizeY, double DeltaX, double DeltaY)
{
	double termA, termB, termC;  // termA:Internal energy, termB+termC:external energy
	double dx, dy, ddx, ddy;
	double** NormalGraPhi;
	double* DivPhi;
	double* DivNormalGraPhi;
	double* NewPhi;
	double magnitude;
	double g, g_dx, g_dy, Nx, Ny, d;
	int i,j;

	NormalGraPhi = new double*[sizeX*sizeY];
	int n = sizeX*sizeY;
	for (i=0; i<n; i++)
		NormalGraPhi[i] = new double[2];

	DivPhi = new double[sizeX*sizeY];
	DivNormalGraPhi = new double[sizeX*sizeY];
	NewPhi = new double[sizeX*sizeY];

	// 初始化 = 0
	for (i=0; i<n; i++){
		NormalGraPhi[i][0] = NormalGraPhi[i][1] = 0;
		DivPhi[i] = 0;
	}

	for (i=1; i<sizeX-1; i++) // 
	{
		for (j=1; j<sizeY-1; j++)
		{
			//=================== 計算 Phi 的 normalized gradient =======================
			dx = ( Phi[(i+1)+j*sizeX] - Phi[(i-1)+j*sizeX] )/(2*DeltaX);  // Phi 的 x 方向梯度, 中央差分法
			dy = ( Phi[i+(j+1)*sizeX] - Phi[i+(j-1)*sizeX] )/(2*DeltaY);  // Phi 的 y 方向梯度, 中央差分法
			magnitude = sqrt(dx*dx + dy*dy);  // 計算 Phi(x,y) 的 梯度絕對值

			if(magnitude>0)  // Normalization , 計算出 Phi 的梯度後, 將其單位化
			{
				NormalGraPhi[i+j*sizeX][0] = dx/magnitude;  
				NormalGraPhi[i+j*sizeX][1] = dy/magnitude;
			}

			//=================== 計算 Phi 的 divergence =======================
			ddx = Phi[(i+1)+j*sizeX] - 2*Phi[i+j*sizeX] + Phi[(i-1)+j*sizeX];  // 散度分量
			ddy = Phi[i+(j+1)*sizeX] - 2*Phi[i+j*sizeX] + Phi[i+(j-1)*sizeX];  // 散度分量
			DivPhi[i+j*sizeX] = (ddx+ddy)/(DeltaX*DeltaY);  // 散度分量相加
		}
	}

	//=================== 計算 Phi 的 divergence of normalized gradient (可能有bug)=======================
	for (i=1; i<sizeX-1; i++) // 
	{
		for (j=1; j<sizeY-1; j++)
		{
			DivNormalGraPhi[i+j*sizeX] = ( NormalGraPhi[(i+1)+j*sizeX][0] - NormalGraPhi[(i-1)+j*sizeX][0] )/(2*DeltaX) + ( NormalGraPhi[i+(j+1)*sizeX][1] - NormalGraPhi[i+(j-1)*sizeX][1] )/(2*DeltaY);
		}
	}

	for (i=0; i<n; i++)
	{
		d = Delta(Phi[i], 1.5);
		g = Edge[i];
		g_dx = EdgeDx[i];
		g_dy = EdgeDy[i];
		Nx = NormalGraPhi[i][0];
		Ny = NormalGraPhi[i][1];

		termA = mu*(DivPhi[i] - DivNormalGraPhi[i]);
		//termB = lamda*d*g*DivNormalGraPhi[i];
		termB = lamda*d*(g*DivNormalGraPhi[i] + g_dx*Nx + g_dy*Ny);
		termC = nu*g*d;

		NewPhi[i] = Phi[i]+(termA + termB + termC)*tau;
		//NewPhi[i] = Phi[i]+(termB + termC)*tau;
	}
	memcpy(Phi, NewPhi, n*sizeof(double));

	for (i=0; i<n; i++)
		delete[] NormalGraPhi[i];

	delete[] NormalGraPhi;
	delete[] DivPhi;
	delete[] DivNormalGraPhi;
	delete[] NewPhi;
}

void LevelSetMethod_Iprior(double mu, double lamda, double nu_s, double nu_e, double tau, double* Phi, double* Edge, double* EdgeDx, double*EdgeDy, int sizeX, int sizeY, double* Pa, double* Pb, int GrayRange, unsigned short* GrayImage)
{
	//=============== 2011/05/25, 適應性參數 , Adaptive Shrinking Force =====================
	CString str;
	double termA, termB, termC;  // termA:Internal energy, termB+termC:external energy
	double dx, dy, ddx, ddy;
	double** NormalGraPhi;
	double* DivPhi;
	double* DivNormalGraPhi;
	double* NewPhi;
	double magnitude;
	double g, g_dx, g_dy, Nx, Ny, d, nu;
	int i,j;
	double SorE;
	int II;

	NormalGraPhi = new double*[sizeX*sizeY];
	int n = sizeX*sizeY;
	for (i=0; i<n; i++)
		NormalGraPhi[i] = new double[2];

	DivPhi = new double[sizeX*sizeY];
	DivNormalGraPhi = new double[sizeX*sizeY];
	NewPhi = new double[sizeX*sizeY];

	// 初始化 = 0
	for (i=0; i<n; i++){
		NormalGraPhi[i][0] = NormalGraPhi[i][1] = 0;
		DivPhi[i] = 0;
	}

	for (i=1; i<sizeX-1; i++) // 
	{
		for (j=1; j<sizeY-1; j++)
		{
			//=================== 計算 Phi 的 normalized gradient =======================
			dx = ( Phi[(i+1)+j*sizeX] - Phi[(i-1)+j*sizeX] )/2;  // Phi 的 x 方向梯度, 中央差分法
			dy = ( Phi[i+(j+1)*sizeX] - Phi[i+(j-1)*sizeX] )/2;  // Phi 的 y 方向梯度, 中央差分法
			magnitude = sqrt(dx*dx + dy*dy);  // 計算 Phi(x,y) 的 梯度絕對值

			if(magnitude>0)  // Normalization , 計算出 Phi 的梯度後, 將其單位化
			{
				NormalGraPhi[i+j*sizeX][0] = dx/magnitude;  
				NormalGraPhi[i+j*sizeX][1] = dy/magnitude;
			}

			//=================== 計算 Phi 的 divergence =======================
			ddx = Phi[(i+1)+j*sizeX] - 2*Phi[i+j*sizeX] + Phi[(i-1)+j*sizeX];  // 散度分量
			ddy = Phi[i+(j+1)*sizeX] - 2*Phi[i+j*sizeX] + Phi[i+(j-1)*sizeX];  // 散度分量
			DivPhi[i+j*sizeX] = ddx+ddy;  // 散度分量相加
		}
	}

	//=================== 計算 Phi 的 divergence of normalized gradient (可能有bug)=======================
	for (i=1; i<sizeX-1; i++) // 
	{
		for (j=1; j<sizeY-1; j++)
		{
			DivNormalGraPhi[i+j*sizeX] = ( NormalGraPhi[(i+1)+j*sizeX][0] - NormalGraPhi[(i-1)+j*sizeX][0] )/2 + ( NormalGraPhi[i+(j+1)*sizeX][1] - NormalGraPhi[i+(j-1)*sizeX][1] )/2;
		}
	}

	// ================== 計算每個 Pixel 在下間點的 Phi值 , 並加入 Adaptive nu ====================
	for (i=0; i<n; i++)
	{
		d = Delta(Phi[i], 1.5);
		g = Edge[i];
		g_dx = EdgeDx[i];
		g_dy = EdgeDy[i];
		Nx = NormalGraPhi[i][0];
		Ny = NormalGraPhi[i][1];
		II = GrayImage[i];
		SorE = log10(Pb[II]/Pa[II]);

		//if( SorE<0 )
		//{
		//	str.Format(_T("log()=%f"), SorE);
		//	AfxMessageBox(str);
		//}

		if(SorE>=0)
			nu = nu_s;
		else
			nu = nu_e;

		termA = mu*(DivPhi[i] - DivNormalGraPhi[i]);
		termB = lamda*d*(g*DivNormalGraPhi[i] + g_dx*Nx + g_dy*Ny);
		termC = nu*g*d;
		//termC = SorE*g*d;

		NewPhi[i] = Phi[i]+(termA + termB + termC)*tau;
	}
	memcpy(Phi, NewPhi, n*sizeof(double));

	for (i=0; i<n; i++)
		delete[] NormalGraPhi[i];

	delete[] NormalGraPhi;
	delete[] DivPhi;
	delete[] DivNormalGraPhi;
	delete[] NewPhi;
}

void LevelSetMethod_Iprior_2(double mu, double lamda, double nu_s, double nu_e, double tau, double* Phi, double* Edge, int sizeX, int sizeY, double* Pa, double* Pb, int GrayRange, unsigned short* GrayImage)
{
	//=============== 2011/05/25, 適應性參數 , Adaptive Shrinking Force =====================
	CString str;
	double termA, termB, termC;  // termA:Internal energy, termB+termC:external energy
	double dx, dy, ddx, ddy;
	double** NormalGraPhi;
	double** GnormalgraPhi;
	double* DivPhi;
	double* DivNormalGraPhi;
	double* DivGnormalgraPhi;
	double* NewPhi;
	double magnitude;
	double g, g_dx, g_dy, Nx, Ny, d, nu;
	int i,j;
	double SorE;
	int II;

	NormalGraPhi = new double*[sizeX*sizeY];
	GnormalgraPhi = new double*[sizeX*sizeY];
	int n = sizeX*sizeY;
	for (i=0; i<n; i++){
		NormalGraPhi[i] = new double[2];
		GnormalgraPhi[i] = new double[2];
	}

	DivPhi = new double[sizeX*sizeY];
	DivNormalGraPhi = new double[sizeX*sizeY];
	DivGnormalgraPhi = new double[sizeX*sizeY];
	NewPhi = new double[sizeX*sizeY];

	// 初始化 = 0
	for (i=0; i<n; i++){
		NormalGraPhi[i][0] = NormalGraPhi[i][1] = 0;
		GnormalgraPhi[i][0] = GnormalgraPhi[i][1] = 0;
		DivGnormalgraPhi[i] = 0;
		DivNormalGraPhi[i] = 0;
		DivPhi[i] = 0;
	}

	for (i=1; i<sizeX-1; i++) // 
	{
		for (j=1; j<sizeY-1; j++)
		{
			//=================== 計算 Phi 的 normalized gradient =======================
			dx = ( Phi[(i+1)+j*sizeX] - Phi[(i-1)+j*sizeX] )/2;  // Phi 的 x 方向梯度, 中央差分法
			dy = ( Phi[i+(j+1)*sizeX] - Phi[i+(j-1)*sizeX] )/2;  // Phi 的 y 方向梯度, 中央差分法
			magnitude = sqrt(dx*dx + dy*dy);  // 計算 Phi(x,y) 的 梯度絕對值

			if(magnitude>0)  // Normalization , 計算出 Phi 的梯度後, 將其單位化
			{
				NormalGraPhi[i+j*sizeX][0] = dx/magnitude;  
				NormalGraPhi[i+j*sizeX][1] = dy/magnitude;

				GnormalgraPhi[i+j*sizeX][0] = NormalGraPhi[i+j*sizeX][0]*Edge[i+j*sizeX];
				GnormalgraPhi[i+j*sizeX][1] = NormalGraPhi[i+j*sizeX][1]*Edge[i+j*sizeX];
			}

			//=================== 計算 Phi 的 divergence =======================
			ddx = Phi[(i+1)+j*sizeX] - 2*Phi[i+j*sizeX] + Phi[(i-1)+j*sizeX];  // 散度分量
			ddy = Phi[i+(j+1)*sizeX] - 2*Phi[i+j*sizeX] + Phi[i+(j-1)*sizeX];  // 散度分量
			DivPhi[i+j*sizeX] = ddx+ddy;  // 散度分量相加
		}
	}

	//=================== 計算 Phi 的 divergence of normalized gradient (可能有bug)=======================
	for (i=1; i<sizeX-1; i++) // 
	{
		for (j=1; j<sizeY-1; j++)
		{
			DivNormalGraPhi[i+j*sizeX] = ( NormalGraPhi[(i+1)+j*sizeX][0] - NormalGraPhi[(i-1)+j*sizeX][0] )/2 + ( NormalGraPhi[i+(j+1)*sizeX][1] - NormalGraPhi[i+(j-1)*sizeX][1] )/2;
			DivGnormalgraPhi[i+j*sizeX] = ( GnormalgraPhi[(i+1)+j*sizeX][0] - GnormalgraPhi[(i-1)+j*sizeX][0] )/2 + ( GnormalgraPhi[i+(j+1)*sizeX][1] - GnormalgraPhi[i+(j-1)*sizeX][1] )/2;
		}
	}

	// ================== 計算每個 Pixel 在下個時間點的 Phi值 , 並加入 Adaptive nu ====================
	for (i=0; i<n; i++)
	{
		d = Delta(Phi[i], 1.5);
		g = Edge[i];
		II = GrayImage[i];
		SorE = log10(Pb[II]/Pa[II]);

		if(SorE>=0)
			nu = nu_s;
		else
			nu = nu_e;

		termA = mu*(DivPhi[i] - DivNormalGraPhi[i]);
		termB = lamda*d*DivGnormalgraPhi[i];
		termC = nu*SorE*d;   // with Intensity prior

		NewPhi[i] = Phi[i]+(termA + termB + termC)*tau;
	}
	memcpy(Phi, NewPhi, n*sizeof(double));

	for (i=0; i<n; i++){
		delete[] NormalGraPhi[i];
		delete[] GnormalgraPhi[i];
	}

	delete[] NormalGraPhi;
	delete[] GnormalgraPhi;
	delete[] DivPhi;
	delete[] DivNormalGraPhi;
	delete[] DivGnormalgraPhi;
	delete[] NewPhi;
}

void LevelSetMethod_Iprior_Rcompetition(double mu, double lamda, double nu_s, double nu_e, double alpha, double tau, double* Phi1, double* Phi2, double* Edge, int sizeX, int sizeY, double* Pa, double* Pb, int GrayRange, unsigned short* GrayImage)
{
	CString str;
	double termA, termB, termC, termD;  // termA:Internal energy, termB+termC:external energy, termD : Region competition
	double dx, dy, ddx, ddy;
	double** NormalGraPhi;
	double** GnormalgraPhi;
	double* DivPhi;
	double* DivNormalGraPhi;
	double* DivGnormalgraPhi;
	double* NewPhi;
	double magnitude;
	double g, g_dx, g_dy, Nx, Ny, d, nu;
	int i,j;
	double SorE;
	int II;

	NormalGraPhi = new double*[sizeX*sizeY];
	GnormalgraPhi = new double*[sizeX*sizeY];
	int n = sizeX*sizeY;
	for (i=0; i<n; i++){
		NormalGraPhi[i] = new double[2];
		GnormalgraPhi[i] = new double[2];
	}

	DivPhi = new double[sizeX*sizeY];
	DivNormalGraPhi = new double[sizeX*sizeY];
	DivGnormalgraPhi = new double[sizeX*sizeY];
	NewPhi = new double[sizeX*sizeY];

	// 初始化 = 0
	for (i=0; i<n; i++){
		NormalGraPhi[i][0] = NormalGraPhi[i][1] = 0;
		GnormalgraPhi[i][0] = GnormalgraPhi[i][1] = 0;
		DivGnormalgraPhi[i] = 0;
		DivNormalGraPhi[i] = 0;
		DivPhi[i] = 0;
	}

	for (i=1; i<sizeX-1; i++) // 
	{
		for (j=1; j<sizeY-1; j++)
		{
			//=================== 計算 Phi 的 normalized gradient =======================
			dx = ( Phi1[(i+1)+j*sizeX] - Phi1[(i-1)+j*sizeX] )/2;  // Phi 的 x 方向梯度, 中央差分法
			dy = ( Phi1[i+(j+1)*sizeX] - Phi1[i+(j-1)*sizeX] )/2;  // Phi 的 y 方向梯度, 中央差分法
			magnitude = sqrt(dx*dx + dy*dy);  // 計算 Phi(x,y) 的 梯度絕對值

			if(magnitude>0)  // Normalization , 計算出 Phi 的梯度後, 將其單位化
			{
				NormalGraPhi[i+j*sizeX][0] = dx/magnitude;  
				NormalGraPhi[i+j*sizeX][1] = dy/magnitude;

				GnormalgraPhi[i+j*sizeX][0] = NormalGraPhi[i+j*sizeX][0]*Edge[i+j*sizeX];
				GnormalgraPhi[i+j*sizeX][1] = NormalGraPhi[i+j*sizeX][1]*Edge[i+j*sizeX];
			}

			//=================== 計算 Phi 的 divergence =======================
			ddx = Phi1[(i+1)+j*sizeX] - 2*Phi1[i+j*sizeX] + Phi1[(i-1)+j*sizeX];  // 散度分量
			ddy = Phi1[i+(j+1)*sizeX] - 2*Phi1[i+j*sizeX] + Phi1[i+(j-1)*sizeX];  // 散度分量
			DivPhi[i+j*sizeX] = ddx+ddy;  // 散度分量相加
		}
	}

	//=================== 計算 Phi 的 divergence of normalized gradient (可能有bug)=======================
	for (i=1; i<sizeX-1; i++) // 
	{
		for (j=1; j<sizeY-1; j++)
		{
			DivNormalGraPhi[i+j*sizeX] = ( NormalGraPhi[(i+1)+j*sizeX][0] - NormalGraPhi[(i-1)+j*sizeX][0] )/2 + ( NormalGraPhi[i+(j+1)*sizeX][1] - NormalGraPhi[i+(j-1)*sizeX][1] )/2;
			DivGnormalgraPhi[i+j*sizeX] = ( GnormalgraPhi[(i+1)+j*sizeX][0] - GnormalgraPhi[(i-1)+j*sizeX][0] )/2 + ( GnormalgraPhi[i+(j+1)*sizeX][1] - GnormalgraPhi[i+(j-1)*sizeX][1] )/2;
		}
	}

	// ================== 計算每個 Pixel 在下個時間點的 Phi值 , 並加入 Adaptive nu ====================
	for (i=0; i<n; i++)
	{
		d = Delta(Phi1[i], 1.5);
		g = Edge[i];
		II = GrayImage[i];
		SorE = log10(Pb[II]/Pa[II]);

		if(SorE>=0)
			nu = nu_s;
		else
			nu = nu_e;

		termA = mu*(DivPhi[i] - DivNormalGraPhi[i]);
		termB = lamda*d*DivGnormalgraPhi[i];
		termC = nu*SorE*d;   // with Intensity prior
		termD = alpha*Heaviside(-1*Phi2[i], 1.5)*d;

		NewPhi[i] = Phi1[i]+(termA + termB + termC)*tau;
	}
	memcpy(Phi1, NewPhi, n*sizeof(double));

	for (i=0; i<n; i++){
		delete[] NormalGraPhi[i];
		delete[] GnormalgraPhi[i];
	}

	delete[] NormalGraPhi;
	delete[] GnormalgraPhi;
	delete[] DivPhi;
	delete[] DivNormalGraPhi;
	delete[] DivGnormalgraPhi;
	delete[] NewPhi;
}

void CoupledLevelSetMethod_Iprior(double mu, double lamda, double nu_s, double nu_e, double alpha, double tau, double* Phi1, double* Phi2, double* Edge, int sizeX, int sizeY, double* Pa, double* Pb, int GrayRange, unsigned short* GrayImage)
{
	double* CopiedPhi1;

	CopiedPhi1 = new double[sizeX*sizeY];

	memcpy( CopiedPhi1, Phi1, sizeX*sizeY*sizeof(double));

	LevelSetMethod_Iprior_Rcompetition(mu, lamda, nu_s, nu_e, alpha, tau, Phi1, Phi2, Edge, sizeX, sizeY, Pa, Pb, GrayRange, GrayImage);
	LevelSetMethod_Iprior_Rcompetition(mu, lamda, nu_s, nu_e, alpha, tau, Phi2, CopiedPhi1, Edge, sizeX, sizeY, Pa, Pb, GrayRange, GrayImage);

	delete[] CopiedPhi1;
}

void LevelSetMethod_IandSprior(double mu, double lamda, double nu_s, double nu_e, double beta, double tau, double* Phi, double* Edge, int sizeX, int sizeY, double* Pa, double* Pb, int GrayRange, unsigned short* GrayImage, double* ShapePrior)
{
	//=============== 2011/06/21, 已完成 Intensity prior, 加入 Shape prior =====================
	CString str;
	double termA, termB, termC;  // termA:Internal energy, termB+termC:external energy
	double dx, dy, ddx, ddy;
	double** NormalGraPhi;
	double** GnormalgraPhi;
	double* DivPhi;
	double* DivNormalGraPhi;
	double* DivGnormalgraPhi;
	double* NewPhi;
	double magnitude;
	double g, g_dx, g_dy, Nx, Ny, d, nu;
	int i,j;
	double SorE;
	int II;

	NormalGraPhi = new double*[sizeX*sizeY];
	GnormalgraPhi = new double*[sizeX*sizeY];
	int n = sizeX*sizeY;
	for (i=0; i<n; i++){
		NormalGraPhi[i] = new double[2];
		GnormalgraPhi[i] = new double[2];
	}

	DivPhi = new double[sizeX*sizeY];
	DivNormalGraPhi = new double[sizeX*sizeY];
	DivGnormalgraPhi = new double[sizeX*sizeY];
	NewPhi = new double[sizeX*sizeY];

	// 初始化 = 0
	for (i=0; i<n; i++){
		NormalGraPhi[i][0] = NormalGraPhi[i][1] = 0;
		GnormalgraPhi[i][0] = GnormalgraPhi[i][1] = 0;
		DivGnormalgraPhi[i] = 0;
		DivNormalGraPhi[i] = 0;
		DivPhi[i] = 0;
	}

	// 在 EdgeIndicator 中加入 Shape prior 
	double betadsquare;
	for (i=0; i<sizeX; i++)
	{
		for (j=0; j<sizeY; j++)
		{
			betadsquare = beta*ShapePrior[i+j*sizeX];
			Edge[i+j*sizeX] += betadsquare;
		}
	}

	//
	for (i=1; i<sizeX-1; i++) 
	{
		for (j=1; j<sizeY-1; j++)
		{
			//=================== 計算 Phi 的 normalized gradient =======================
			dx = ( Phi[(i+1)+j*sizeX] - Phi[(i-1)+j*sizeX] )/2;  // Phi 的 x 方向梯度, 中央差分法
			dy = ( Phi[i+(j+1)*sizeX] - Phi[i+(j-1)*sizeX] )/2;  // Phi 的 y 方向梯度, 中央差分法
			magnitude = sqrt(dx*dx + dy*dy);  // 計算 Phi(x,y) 的 梯度絕對值

			if(magnitude>0)  // Normalization , 計算出 Phi 的梯度後, 將其單位化
			{
				NormalGraPhi[i+j*sizeX][0] = dx/magnitude;  
				NormalGraPhi[i+j*sizeX][1] = dy/magnitude;

				GnormalgraPhi[i+j*sizeX][0] = NormalGraPhi[i+j*sizeX][0]*Edge[i+j*sizeX];
				GnormalgraPhi[i+j*sizeX][1] = NormalGraPhi[i+j*sizeX][1]*Edge[i+j*sizeX];
			}

			//=================== 計算 Phi 的 divergence =======================
			ddx = Phi[(i+1)+j*sizeX] - 2*Phi[i+j*sizeX] + Phi[(i-1)+j*sizeX];  // 散度分量
			ddy = Phi[i+(j+1)*sizeX] - 2*Phi[i+j*sizeX] + Phi[i+(j-1)*sizeX];  // 散度分量
			DivPhi[i+j*sizeX] = ddx+ddy;  // 散度分量相加
		}
	}

	//=================== 計算 Phi 的 divergence of normalized gradient (可能有bug)=======================
	for (i=1; i<sizeX-1; i++) // 
	{
		for (j=1; j<sizeY-1; j++)
		{
			DivNormalGraPhi[i+j*sizeX] = ( NormalGraPhi[(i+1)+j*sizeX][0] - NormalGraPhi[(i-1)+j*sizeX][0] )/2 + ( NormalGraPhi[i+(j+1)*sizeX][1] - NormalGraPhi[i+(j-1)*sizeX][1] )/2;
			DivGnormalgraPhi[i+j*sizeX] = ( GnormalgraPhi[(i+1)+j*sizeX][0] - GnormalgraPhi[(i-1)+j*sizeX][0] )/2 + ( GnormalgraPhi[i+(j+1)*sizeX][1] - GnormalgraPhi[i+(j-1)*sizeX][1] )/2;
		}
	}

	// ================== 計算每個 Pixel 在下個時間點的 Phi值 , 並加入 Adaptive nu ====================
	for (i=0; i<n; i++)
	{
		d = Delta(Phi[i], 1.5);
		g = Edge[i];
		II = GrayImage[i];
		SorE = log10(Pb[II]/Pa[II]);

		if(SorE>=0)
			nu = nu_s;
		else
			nu = nu_e;

		termA = mu*(DivPhi[i] - DivNormalGraPhi[i]);
		termB = lamda*d*DivGnormalgraPhi[i];
		termC = nu*SorE*d;   // with Intensity prior

		NewPhi[i] = Phi[i]+(termA + termB + termC)*tau;
	}
	memcpy(Phi, NewPhi, n*sizeof(double));

	for (i=0; i<n; i++){
		delete[] NormalGraPhi[i];
		delete[] GnormalgraPhi[i];
	}

	delete[] NormalGraPhi;
	delete[] GnormalgraPhi;
	delete[] DivPhi;
	delete[] DivNormalGraPhi;
	delete[] DivGnormalgraPhi;
	delete[] NewPhi;
}

void CoupledLevelSetMethod_Iprior(double mu, double lamda, double nu_s, double nu_e, double tau, double* Phi1, double* Phi2, double* Edge, int sizeX, int sizeY, double* Pa, double* Pb, int GrayRange, unsigned short* GrayImage)
{

}

void ImprovedLevelSetMethod_Singled(double mu, double lamda, double nu, double tau, double* Phi, double* Edge, double* EdgeDx, double*EdgeDy, double beta, double* ShapePrior, double* SPdx, double* SPdy, int sizeX, int sizeY)
{
	double termA, termB, termC;  // termA:Internal energy, termB+termC:external energy
	double dx, dy, ddx, ddy;
	double** NormalGraPhi;       // 單位化的 Phi 梯度場(dx, dy)
	double* DivPhi;              // Phi 的散度
	double* DivNormalGraPhi;     // 單位化 Phi 梯度場的散度
	double* NewPhi;              // 更新後的 Phi
	double magnitude;            
	double g, g_dx, g_dy, Nx, Ny, d, sp, sp2, spdx, spdy;
	int i,j;

	NormalGraPhi = new double*[sizeX*sizeY];
	int n = sizeX*sizeY;
	for (i=0; i<n; i++)
		NormalGraPhi[i] = new double[2];

	DivPhi = new double[sizeX*sizeY];
	DivNormalGraPhi = new double[sizeX*sizeY];
	NewPhi = new double[sizeX*sizeY];

	// 初始化 = 0, Phi的單位化梯度場 & Phi的散度
	for (i=0; i<n; i++){
		NormalGraPhi[i][0] = NormalGraPhi[i][1] = 0;
		DivPhi[i] = 0;
	}

	for (i=1; i<sizeX-1; i++) // 計算 Phi 的單位化梯度場 & Phi 的散度場
	{
		for (j=1; j<sizeY-1; j++)
		{
			//=================== 計算 Phi 的 normalized gradient =======================
			dx = ( Phi[(i+1)+j*sizeX] - Phi[(i-1)+j*sizeX] )/2;  // Phi 的 x 方向梯度, 中央差分法
			dy = ( Phi[i+(j+1)*sizeX] - Phi[i+(j-1)*sizeX] )/2;  // Phi 的 y 方向梯度, 中央差分法
			magnitude = sqrt(dx*dx + dy*dy);  // 計算 Phi(x,y) 的 梯度絕對值

			if(magnitude>0)  // Normalization , 計算出 Phi 的梯度後, 將其單位化
			{
				NormalGraPhi[i+j*sizeX][0] = dx/magnitude;  
				NormalGraPhi[i+j*sizeX][1] = dy/magnitude;
			}

			//=================== 計算 Phi 的 divergence =======================
			ddx = Phi[(i+1)+j*sizeX] - 2*Phi[i+j*sizeX] + Phi[(i-1)+j*sizeX];  // 散度分量
			ddy = Phi[i+(j+1)*sizeX] - 2*Phi[i+j*sizeX] + Phi[i+(j-1)*sizeX];  // 散度分量
			DivPhi[i+j*sizeX] = ddx+ddy;  // 散度分量相加
		}
	}

	//=================== 計算 Phi 的 divergence of normalized gradient (可能有bug)=======================
	for (i=1; i<sizeX-1; i++) // 
	{
		for (j=1; j<sizeY-1; j++)
		{
			DivNormalGraPhi[i+j*sizeX] = ( NormalGraPhi[(i+1)+j*sizeX][0] - NormalGraPhi[(i-1)+j*sizeX][0] )/2 + ( NormalGraPhi[i+(j+1)*sizeX][1] - NormalGraPhi[i+(j-1)*sizeX][1] )/2;
		}
	}

	for (i=0; i<n; i++)
	{
		d = Delta(Phi[i], 1.5);
		g = Edge[i];
		g_dx = EdgeDx[i];
		g_dy = EdgeDy[i];
		Nx = NormalGraPhi[i][0];
		Ny = NormalGraPhi[i][1];
		sp = ShapePrior[i];
		sp2 = ShapePrior[i]*ShapePrior[i];
		spdx = SPdx[i];
		spdy = SPdx[i];

		termA = mu*(DivPhi[i] - DivNormalGraPhi[i]);
		termB = lamda*d*((g+beta*sp2)*DivNormalGraPhi[i] + (g_dx+2*beta*sp*spdx)*Nx + (g_dy+2*beta*sp*spdy)*Ny);
		termC = nu*g*d;

		NewPhi[i] = Phi[i]+(termA + termB + termC)*tau;
	}
	memcpy(Phi, NewPhi, n*sizeof(double));

	for (i=0; i<n; i++)
		delete[] NormalGraPhi[i];

	delete[] NormalGraPhi;
	delete[] DivPhi;
	delete[] DivNormalGraPhi;
	delete[] NewPhi;
}

void ShapePrior_PartialX(double* ShapePrior, double* SPdx, int sizeX, int sizeY)
{
	int n = sizeX*sizeY;
	for (int i=0; i<n; i++) // 預設值
		SPdx[i] = 0;

	for (int i=1; i<sizeX-1; i++)
	{
		for (int j=1; j<sizeY-1; j++)
		{
			SPdx[i + j*sizeX] = (ShapePrior[(i+1) + j*sizeX] - ShapePrior[(i-1) + j*sizeX])/2.0;
		}
	}
}

void ShapePrior_PartialY(double* ShapePrior, double* SPdy, int sizeX, int sizeY)
{
	int n = sizeX*sizeY;
	for (int i=0; i<n; i++) // 預設值
		SPdy[i] = 0;

	for (int i=1; i<sizeX-1; i++)
	{
		for (int j=1; j<sizeY-1; j++)
		{
			SPdy[i + j*sizeX] = (ShapePrior[i + (j+1)*sizeX] - ShapePrior[i + (j-1)*sizeX])/2.0;
		}
	}
}

void ImprovedLevelSetMethod_Coupled()
{

}

void LevelSetMethod_Coupled(double mu, double lamda, double nu, double tau, double alpha, double* Phi_1, double* Phi_2, double* Edge, double* EdgeDx, double*EdgeDy, int sizeX, int sizeY)
{
	double termA, termB, termC, termD;  // termA:Internal energy, termB+termC:external energy
	double dx, dy, ddx, ddy;
	double** NormalGraPhi_1;
	double** NormalGraPhi_2;
	double* DivPhi_1;
	double* DivPhi_2;
	double* DivNormalGraPhi_1;
	double* DivNormalGraPhi_2;

	double** GnormalgraPhi_1;
	double** GnormalgraPhi_2;
	double* DivGnormalgraPhi_1;
	double* DivGnormalgraPhi_2;

	double* NewPhi_1;
	double* NewPhi_2;
	double magnitude;
	double g, g_dx, g_dy, Nx, Ny, d, h;
	int i,j;

	NormalGraPhi_1 = new double*[sizeX*sizeY];
	NormalGraPhi_2 = new double*[sizeX*sizeY];
	GnormalgraPhi_1 = new double*[sizeX*sizeY];
	GnormalgraPhi_2 = new double*[sizeX*sizeY];

	int n = sizeX*sizeY;
	for (i=0; i<n; i++){
		NormalGraPhi_1[i] = new double[2];
		NormalGraPhi_2[i] = new double[2];

		GnormalgraPhi_1[i] = new double[2];
		GnormalgraPhi_2[i] = new double[2];
	}

	DivPhi_1 = new double[sizeX*sizeY];
	DivPhi_2 = new double[sizeX*sizeY];
	DivNormalGraPhi_1 = new double[sizeX*sizeY];
	DivNormalGraPhi_2 = new double[sizeX*sizeY];
	DivGnormalgraPhi_1 = new double[sizeX*sizeY];
	DivGnormalgraPhi_2 = new double[sizeX*sizeY];
	NewPhi_1 = new double[sizeX*sizeY];
	NewPhi_2 = new double[sizeX*sizeY];

	// 初始化 = 0
	for (i=0; i<n; i++){
		NormalGraPhi_1[i][0] = 0;
		NormalGraPhi_1[i][1] = 0;
		NormalGraPhi_2[i][0] = 0;
		NormalGraPhi_2[i][1] = 0;

		GnormalgraPhi_1[i][0] = 0;
		GnormalgraPhi_1[i][1] = 0;
		GnormalgraPhi_2[i][0] = 0;
		GnormalgraPhi_2[i][1] = 0;

		DivPhi_1[i] = 0;
		DivNormalGraPhi_1[i] = 0;
		DivGnormalgraPhi_1[i] = 0;
	}
	// 用 memcpy() 節省時間花費
	memcpy(DivPhi_2, DivPhi_1, n*sizeof(double));
	memcpy(DivNormalGraPhi_2, DivNormalGraPhi_1, n*sizeof(double));
	memcpy(DivGnormalgraPhi_2, DivGnormalgraPhi_1, n*sizeof(double));

	for (i=1; i<sizeX-1; i++) // 
	{
		for (j=1; j<sizeY-1; j++)
		{
			//=================== 計算 Phi-1 的 normalized gradient =======================
			dx = ( Phi_1[(i+1)+j*sizeX] - Phi_1[(i-1)+j*sizeX] )/2;  // Phi 的 x 方向梯度, 中央差分法
			dy = ( Phi_1[i+(j+1)*sizeX] - Phi_1[i+(j-1)*sizeX] )/2;  // Phi 的 y 方向梯度, 中央差分法
			magnitude = sqrt(dx*dx + dy*dy);  // 計算 Phi(x,y) 的 梯度絕對值

			if(magnitude>0)  // Normalization , 計算出 Phi 的梯度後, 將其單位化
			{
				NormalGraPhi_1[i+j*sizeX][0] = dx/magnitude;  
				NormalGraPhi_1[i+j*sizeX][1] = dy/magnitude;

				////=== 另一種公式 (出乎意料的是...效果比較好)===
				GnormalgraPhi_1[i+j*sizeX][0] = NormalGraPhi_1[i+j*sizeX][0]*Edge[i+j*sizeX];
				GnormalgraPhi_1[i+j*sizeX][1] = NormalGraPhi_1[i+j*sizeX][1]*Edge[i+j*sizeX];
			}
			else
			{
				NormalGraPhi_1[i+j*sizeX][0] = dx;  // 0
				NormalGraPhi_1[i+j*sizeX][1] = dy;  // 0

				////=== 另一種公式 (出乎意料的是...效果比較好)===
				GnormalgraPhi_1[i+j*sizeX][0] = NormalGraPhi_1[i+j*sizeX][0]*Edge[i+j*sizeX];
				GnormalgraPhi_1[i+j*sizeX][1] = NormalGraPhi_1[i+j*sizeX][1]*Edge[i+j*sizeX];
			}


			//=================== 計算 Phi-2 的 divergence =======================
			ddx = Phi_2[(i+1)+j*sizeX] - 2*Phi_2[i+j*sizeX] + Phi_2[(i-1)+j*sizeX];  // 散度分量
			ddy = Phi_2[i+(j+1)*sizeX] - 2*Phi_2[i+j*sizeX] + Phi_2[i+(j-1)*sizeX];  // 散度分量
			DivPhi_2[i+j*sizeX] = ddx+ddy;  // 散度分量相加


			//=================== 計算 Phi-2 的 normalized gradient =======================
			dx = ( Phi_2[(i+1)+j*sizeX] - Phi_2[(i-1)+j*sizeX] )/2;  // Phi 的 x 方向梯度, 中央差分法
			dy = ( Phi_2[i+(j+1)*sizeX] - Phi_2[i+(j-1)*sizeX] )/2;  // Phi 的 y 方向梯度, 中央差分法
			magnitude = sqrt(dx*dx + dy*dy);  // 計算 Phi(x,y) 的 梯度絕對值

			if(magnitude>0)  // Normalization , 計算出 Phi 的梯度後, 將其單位化
			{
				NormalGraPhi_2[i+j*sizeX][0] = dx/magnitude;  
				NormalGraPhi_2[i+j*sizeX][1] = dy/magnitude;

				////=== 另一種公式 (出乎意料的是...效果比較好)===
				GnormalgraPhi_2[i+j*sizeX][0] = NormalGraPhi_2[i+j*sizeX][0]*Edge[i+j*sizeX];
				GnormalgraPhi_2[i+j*sizeX][1] = NormalGraPhi_2[i+j*sizeX][1]*Edge[i+j*sizeX];
			}
			else
			{
				NormalGraPhi_2[i+j*sizeX][0] = dx;  // 0
				NormalGraPhi_2[i+j*sizeX][1] = dy;  // 0

				////=== 另一種公式 (出乎意料的是...效果比較好)===
				GnormalgraPhi_2[i+j*sizeX][0] = NormalGraPhi_2[i+j*sizeX][0]*Edge[i+j*sizeX];
				GnormalgraPhi_2[i+j*sizeX][1] = NormalGraPhi_2[i+j*sizeX][1]*Edge[i+j*sizeX];
			}

			//=================== 計算 Phi-1 的 divergence =======================
			ddx = Phi_2[(i+1)+j*sizeX] - 2*Phi_2[i+j*sizeX] + Phi_2[(i-1)+j*sizeX];  // 散度分量
			ddy = Phi_2[i+(j+1)*sizeX] - 2*Phi_2[i+j*sizeX] + Phi_2[i+(j-1)*sizeX];  // 散度分量
			DivPhi_2[i+j*sizeX] = ddx+ddy;  // 散度分量相加
		}
	}

	//=================== 計算 Phi-1 的 divergence of normalized gradient (可能有bug)=======================
	for (i=2; i<sizeX-2; i++) // 
	{
		for (j=2; j<sizeY-2; j++)
		{
			DivNormalGraPhi_1[i+j*sizeX] = ( NormalGraPhi_1[(i+1)+j*sizeX][0] - NormalGraPhi_1[(i-1)+j*sizeX][0] )/2 + ( NormalGraPhi_1[i+(j+1)*sizeX][1] - NormalGraPhi_1[i+(j-1)*sizeX][1] )/2;
			DivGnormalgraPhi_1[i+j*sizeX] = ( GnormalgraPhi_1[(i+1)+j*sizeX][0] - GnormalgraPhi_1[(i-1)+j*sizeX][0] )/2 + ( GnormalgraPhi_1[i+(j+1)*sizeX][1] - GnormalgraPhi_1[i+(j-1)*sizeX][1] )/2;
		}
	}

	//=================== 計算 Phi-2 的 divergence of normalized gradient (可能有bug)=======================
	for (i=2; i<sizeX-2; i++) // 
	{
		for (j=2; j<sizeY-2; j++)
		{
			DivNormalGraPhi_2[i+j*sizeX] = ( NormalGraPhi_2[(i+1)+j*sizeX][0] - NormalGraPhi_2[(i-1)+j*sizeX][0] )/2 + ( NormalGraPhi_2[i+(j+1)*sizeX][1] - NormalGraPhi_2[i+(j-1)*sizeX][1] )/2;
			DivGnormalgraPhi_2[i+j*sizeX] = ( GnormalgraPhi_2[(i+1)+j*sizeX][0] - GnormalgraPhi_2[(i-1)+j*sizeX][0] )/2 + ( GnormalgraPhi_2[i+(j+1)*sizeX][1] - GnormalgraPhi_2[i+(j-1)*sizeX][1] )/2;
		}
	}


	// 更新 Phi-1
	for (i=0; i<n; i++)
	{
		d = Delta(Phi_1[i], 1.5);
		h = Heaviside(-1*Phi_2[i], 1.5);
		g = Edge[i];

		termA = mu*(DivPhi_1[i] - DivNormalGraPhi_1[i]);
		termB = lamda*d*(DivGnormalgraPhi_1[i]);  // 另一種coding法的公式
		termC = nu*g*d;
		termD = alpha*h*d;

		NewPhi_1[i] = Phi_1[i]+(termA + termB + termC + termD)*tau;
	}

	// 更新 Phi-2
	for (i=0; i<n; i++)
	{
		d = Delta(Phi_2[i], 1.5);
		h = Heaviside(-1*Phi_1[i], 1.5);
		g = Edge[i];

		termA = mu*(DivPhi_2[i] - DivNormalGraPhi_2[i]);
		termB = lamda*d*(DivGnormalgraPhi_2[i]);  // 另一種coding法的公式
		termC = nu*g*d;
		termD = alpha*h*d;

		NewPhi_2[i] = Phi_2[i]+(termA + termB + termC + termD)*tau;
	}

	memcpy(Phi_1, NewPhi_1, n*sizeof(double));
	memcpy(Phi_2, NewPhi_2, n*sizeof(double));

	for (i=0; i<n; i++){
		delete[] NormalGraPhi_1[i];
		delete[] NormalGraPhi_2[i];
		delete[] GnormalgraPhi_1[i];
		delete[] GnormalgraPhi_2[i];
	}

	delete[] NormalGraPhi_1;
	delete[] NormalGraPhi_2;
	delete[] GnormalgraPhi_1;
	delete[] GnormalgraPhi_2;
	delete[] DivPhi_1;
	delete[] DivPhi_2;
	delete[] DivNormalGraPhi_1;
	delete[] DivNormalGraPhi_2;
	delete[] DivGnormalgraPhi_1;
	delete[] DivGnormalgraPhi_2;
	delete[] NewPhi_1;
	delete[] NewPhi_2;
}

void MovingFronts_Curvature(double* Phi, int sizeX, int sizeY, double Mu, double Tau)
{
	//double termA, termB, termC;  // termA:Internal energy, termB+termC:external energy
	double dx, dy, ddx, ddy;
	double** NormalGraPhi;       // 單位化的 Phi 梯度場(dx, dy)
	double* DivNormalGraPhi;     // 單位化 Phi 梯度場的散度
	double* NewPhi;              // 更新後的 Phi
	double magnitude;            
	int i,j;

	NormalGraPhi = new double*[sizeX*sizeY];
	int n = sizeX*sizeY;
	for (i=0; i<n; i++)
		NormalGraPhi[i] = new double[2];

	DivNormalGraPhi = new double[sizeX*sizeY];
	NewPhi = new double[sizeX*sizeY];

	// 初始化 = 0, Phi的單位化梯度場 & Phi的散度
	for (i=0; i<n; i++){
		NormalGraPhi[i][0] = 0;
		NormalGraPhi[i][1] = 0;
		DivNormalGraPhi[i] = 0;
	}

	for (i=1; i<sizeX-1; i++) // 計算 Phi 的單位化梯度場 & Phi 的散度場
	{
		for (j=1; j<sizeY-1; j++)
		{
			//=================== 計算 Phi 的 normalized gradient =======================
			dx = ( Phi[(i+1)+j*sizeX] - Phi[(i-1)+j*sizeX] )/2;  // Phi 的 x 方向梯度, 中央差分法
			dy = ( Phi[i+(j+1)*sizeX] - Phi[i+(j-1)*sizeX] )/2;  // Phi 的 y 方向梯度, 中央差分法
			magnitude = sqrt(dx*dx + dy*dy);  // 計算 Phi(x,y) 的 梯度絕對值

			if(magnitude>0)  // Normalization , 計算出 Phi 的梯度後, 將其單位化
			{
				NormalGraPhi[i+j*sizeX][0] = dx/magnitude;  
				NormalGraPhi[i+j*sizeX][1] = dy/magnitude;
			}
			else // 驚天一著! 結果沒有用...
			{
				NormalGraPhi[i+j*sizeX][0] = 0;  
				NormalGraPhi[i+j*sizeX][1] = 0;
			}
		}
	}

	//=================== 計算 Phi 的 divergence of normalized gradient (可能有bug)=======================
	for (i=2; i<sizeX-2; i++) // 
	{
		for (j=2; j<sizeY-2; j++)
		{
			DivNormalGraPhi[i+j*sizeX] = ( NormalGraPhi[(i+1)+j*sizeX][0] - NormalGraPhi[(i-1)+j*sizeX][0] )/2 + ( NormalGraPhi[i+(j+1)*sizeX][1] - NormalGraPhi[i+(j-1)*sizeX][1] )/2;
		}
	}

	for (i=0; i<n; i++)
	{
		Phi[i] = Phi[i] + Mu*DivNormalGraPhi[i]*Tau;
	}

	for (i=0; i<n; i++)
		delete[] NormalGraPhi[i];

	delete[] NormalGraPhi;
	delete[] DivNormalGraPhi;
	delete[] NewPhi;
}

void MovingFronts_Curvature2(double* Phi, double* EdgeMap, int sizeX, int sizeY, double Mu, double Tau)
{
	double dx, dy, ddx, ddy;
	double** NormalGraPhi;       // 單位化的 Phi 梯度場(dx, dy)
	double* DivNormalGraPhi;     // 單位化 Phi 梯度場的散度
	double* GraPhi;
	double* NewPhi;              // 更新後的 Phi
	double magnitude;            
	int i,j;

	NormalGraPhi = new double*[sizeX*sizeY];
	int n = sizeX*sizeY;
	for (i=0; i<n; i++){
		NormalGraPhi[i] = new double[2];
	}

	DivNormalGraPhi = new double[sizeX*sizeY];
	NewPhi = new double[sizeX*sizeY];
	GraPhi = new double[sizeX*sizeY];

	// 初始化 = 0, Phi的單位化梯度場 & Phi的散度
	for (i=0; i<n; i++){
		NormalGraPhi[i][0] = 0;
		NormalGraPhi[i][1] = 0;
		DivNormalGraPhi[i] = 0;
		GraPhi[i] = 0;
	}

	for (i=1; i<sizeX-1; i++) // 計算 Phi 的單位化梯度場 & Phi 的散度場
	{
		for (j=1; j<sizeY-1; j++)
		{
			//=================== 計算 Phi 的 normalized gradient =======================
			dx = ( Phi[(i+1)+j*sizeX] - Phi[(i-1)+j*sizeX] )/2;  // Phi 的 x 方向梯度, 中央差分法
			dy = ( Phi[i+(j+1)*sizeX] - Phi[i+(j-1)*sizeX] )/2;  // Phi 的 y 方向梯度, 中央差分法
			magnitude = sqrt(dx*dx + dy*dy);  // 計算 Phi(x,y) 的 梯度絕對值
			GraPhi[i+j*sizeX] = magnitude;  // 紀錄 Phi 的梯度絕對值

			if(magnitude>0)  // Normalization , 計算出 Phi 的梯度後, 將其單位化
			{
				NormalGraPhi[i+j*sizeX][0] = dx/magnitude;  
				NormalGraPhi[i+j*sizeX][1] = dy/magnitude;

				NormalGraPhi[i+j*sizeX][0] = NormalGraPhi[i+j*sizeX][0]*EdgeMap[i+j*sizeX];  
				NormalGraPhi[i+j*sizeX][1] = NormalGraPhi[i+j*sizeX][1]*EdgeMap[i+j*sizeX];
			}
			else // 驚天一著! 結果沒有用...
			{
				NormalGraPhi[i+j*sizeX][0] = dx;  
				NormalGraPhi[i+j*sizeX][1] = dy;

				NormalGraPhi[i+j*sizeX][0] = NormalGraPhi[i+j*sizeX][0]*EdgeMap[i+j*sizeX];  
				NormalGraPhi[i+j*sizeX][1] = NormalGraPhi[i+j*sizeX][1]*EdgeMap[i+j*sizeX];
			}
		}
	}

	//=================== 計算 Phi 的 divergence of normalized gradient (可能有bug)=======================
	for (i=2; i<sizeX-2; i++) // 
	{
		for (j=2; j<sizeY-2; j++)
		{
			DivNormalGraPhi[i+j*sizeX] = ( NormalGraPhi[(i+1)+j*sizeX][0] - NormalGraPhi[(i-1)+j*sizeX][0] )/2 + ( NormalGraPhi[i+(j+1)*sizeX][1] - NormalGraPhi[i+(j-1)*sizeX][1] )/2;
		}
	}

	for (i=0; i<n; i++)
	{
		Phi[i] = Phi[i] + Mu*DivNormalGraPhi[i]*Tau;
		//Phi[i] = Phi[i] + Mu*EdgeMap[i]*DivNormalGraPhi[i]*Tau;
	}

	for (i=0; i<n; i++)
		delete[] NormalGraPhi[i];

	delete[] NormalGraPhi;
	delete[] DivNormalGraPhi;
	delete[] NewPhi;
	delete[] GraPhi;
}

void MovingFronts_Curvature2_2(double* Phi, double* EdgeMap, double* EdgeDx, double* EdgeDy, int sizeX, int sizeY, double Mu, double Tau)
{
	double dx, dy, ddx, ddy;
	double** NormalGraPhi;       // 單位化的 Phi 梯度場(dx, dy)
	double* DivNormalGraPhi;     // 單位化 Phi 梯度場的散度
	double* GraPhi;
	double* NewPhi;              // 更新後的 Phi
	double magnitude;            
	double termA, termB;
	int i,j;

	NormalGraPhi = new double*[sizeX*sizeY];
	int n = sizeX*sizeY;
	for (i=0; i<n; i++){
		NormalGraPhi[i] = new double[2];
	}

	DivNormalGraPhi = new double[sizeX*sizeY];
	NewPhi = new double[sizeX*sizeY];
	GraPhi = new double[sizeX*sizeY];

	// 初始化 = 0, Phi的單位化梯度場 & Phi的散度
	for (i=0; i<n; i++){
		NormalGraPhi[i][0] = 0;
		NormalGraPhi[i][1] = 0;
		DivNormalGraPhi[i] = 0;
		GraPhi[i] = 0;
	}

	for (i=1; i<sizeX-1; i++) // 計算 Phi 的單位化梯度場 & Phi 的散度場
	{
		for (j=1; j<sizeY-1; j++)
		{
			//=================== 計算 Phi 的 normalized gradient =======================
			dx = ( Phi[(i+1)+j*sizeX] - Phi[(i-1)+j*sizeX] )/2;  // Phi 的 x 方向梯度, 中央差分法
			dy = ( Phi[i+(j+1)*sizeX] - Phi[i+(j-1)*sizeX] )/2;  // Phi 的 y 方向梯度, 中央差分法
			magnitude = sqrt(dx*dx + dy*dy);  // 計算 Phi(x,y) 的 梯度絕對值
			GraPhi[i+j*sizeX] = magnitude;  // 紀錄 Phi 的梯度絕對值

			if(magnitude>0)  // Normalization , 計算出 Phi 的梯度後, 將其單位化
			{
				NormalGraPhi[i+j*sizeX][0] = dx/magnitude;  
				NormalGraPhi[i+j*sizeX][1] = dy/magnitude;
			}
			else // 驚天一著! 結果沒有用...
			{
				NormalGraPhi[i+j*sizeX][0] = dx;  
				NormalGraPhi[i+j*sizeX][1] = dy;
			}
		}
	}

	//=================== 計算 Phi 的 divergence of normalized gradient (可能有bug)=======================
	for (i=2; i<sizeX-2; i++) // 
	{
		for (j=2; j<sizeY-2; j++)
		{
			DivNormalGraPhi[i+j*sizeX] = ( NormalGraPhi[(i+1)+j*sizeX][0] - NormalGraPhi[(i-1)+j*sizeX][0] )/2 + ( NormalGraPhi[i+(j+1)*sizeX][1] - NormalGraPhi[i+(j-1)*sizeX][1] )/2;
		}
	}

	double g, g_dx, g_dy, Nx, Ny;

	for (i=0; i<n; i++)
	{
		g = EdgeMap[i];
		g_dx = EdgeDx[i];
		g_dy = EdgeDy[i];
		Nx = NormalGraPhi[i][0];
		Ny = NormalGraPhi[i][1];

		termA = g*DivNormalGraPhi[i];
		termB = g_dx*Nx + g_dy*Ny;

		//Phi[i] = Phi[i] + GraPhi[i]*(termA+termB)*Tau;
		Phi[i] = Phi[i] + (termA+termB)*Tau;
	}

	for (i=0; i<n; i++)
		delete[] NormalGraPhi[i];

	delete[] NormalGraPhi;
	delete[] DivNormalGraPhi;
	delete[] NewPhi;
	delete[] GraPhi;
}

void MovingFronts_Curvature2_3(double* Phi, double* EdgeMap, int sizeX, int sizeY, double Nu, double Tau)
{
	double dx, dy, ddx, ddy;
	double** NormalGraPhi;       // 單位化的 Phi 梯度場(dx, dy)
	double* DivNormalGraPhi;     // 單位化 Phi 梯度場的散度
	double* GraPhiMag;              // Phi 的梯度絕對值
	double* NewPhi;              // 更新後的 Phi
	double magnitude;            
	int i,j;

	NormalGraPhi = new double*[sizeX*sizeY];
	int n = sizeX*sizeY;
	for (i=0; i<n; i++){
		NormalGraPhi[i] = new double[2];
	}

	DivNormalGraPhi = new double[sizeX*sizeY];
	NewPhi = new double[sizeX*sizeY];
	GraPhiMag = new double[sizeX*sizeY];

	// 初始化 = 0, Phi的單位化梯度場 & Phi的散度
	for (i=0; i<n; i++){
		NormalGraPhi[i][0] = 0;
		NormalGraPhi[i][1] = 0;
		DivNormalGraPhi[i] = 0;
		GraPhiMag[i] = 0;
	}

	for (i=1; i<sizeX-1; i++) // 計算 Phi 的單位化梯度場 & Phi 的散度場
	{
		for (j=1; j<sizeY-1; j++)
		{
			//=================== 計算 Phi 的 normalized gradient =======================
			dx = ( Phi[(i+1)+j*sizeX] - Phi[(i-1)+j*sizeX] )/2;  // Phi 的 x 方向梯度, 中央差分法
			dy = ( Phi[i+(j+1)*sizeX] - Phi[i+(j-1)*sizeX] )/2;  // Phi 的 y 方向梯度, 中央差分法
			magnitude = sqrt(dx*dx + dy*dy);  // 計算 Phi(x,y) 的 梯度絕對值
			GraPhiMag[i+j*sizeX] = magnitude;  // 紀錄 Phi 的梯度絕對值

			if(magnitude>0)  // Normalization , 計算出 Phi 的梯度後, 將其單位化
			{
				NormalGraPhi[i+j*sizeX][0] = dx/magnitude;  
				NormalGraPhi[i+j*sizeX][1] = dy/magnitude;

				NormalGraPhi[i+j*sizeX][0] = NormalGraPhi[i+j*sizeX][0]*EdgeMap[i+j*sizeX];  
				NormalGraPhi[i+j*sizeX][1] = NormalGraPhi[i+j*sizeX][1]*EdgeMap[i+j*sizeX];
			}
			else // 驚天一著! 結果沒有用...
			{
				NormalGraPhi[i+j*sizeX][0] = dx;  
				NormalGraPhi[i+j*sizeX][1] = dy;
			}
		}
	}

	//=================== 計算 Phi 的 divergence of normalized gradient (可能有bug)=======================
	for (i=2; i<sizeX-2; i++) // 
	{
		for (j=2; j<sizeY-2; j++)
		{
			DivNormalGraPhi[i+j*sizeX] = ( NormalGraPhi[(i+1)+j*sizeX][0] - NormalGraPhi[(i-1)+j*sizeX][0] )/2 + ( NormalGraPhi[i+(j+1)*sizeX][1] - NormalGraPhi[i+(j-1)*sizeX][1] )/2;
		}
	}

	for (i=0; i<n; i++)
	{
		Phi[i] = Phi[i] + /*GraPhiMag[i]**/(DivNormalGraPhi[i] + Nu*EdgeMap[i])*Tau;  // 乘上梯度絕對值就是很怪...
	}

	for (i=0; i<n; i++)
		delete[] NormalGraPhi[i];

	delete[] NormalGraPhi;
	delete[] DivNormalGraPhi;
	delete[] NewPhi;
	delete[] GraPhiMag;
}

void MovingFronts_Curvature3(double* Phi, double* EdgeMap, int sizeX, int sizeY, double Mu, double Nu, double Tau)
{
	double dx, dy, ddx, ddy;
	double** NormalGraPhi;       // 單位化的 Phi 梯度場(dx, dy)
	double* DivNormalGraPhi;     // 單位化 Phi 梯度場的散度
	double* GraPhi;
	double* NewPhi;              // 更新後的 Phi
	double magnitude;            
	int i,j;

	NormalGraPhi = new double*[sizeX*sizeY];
	int n = sizeX*sizeY;
	for (i=0; i<n; i++){
		NormalGraPhi[i] = new double[2];
	}

	DivNormalGraPhi = new double[sizeX*sizeY];
	NewPhi = new double[sizeX*sizeY];
	GraPhi = new double[sizeX*sizeY];

	// 初始化 = 0, Phi的單位化梯度場 & Phi的散度
	for (i=0; i<n; i++){
		NormalGraPhi[i][0] = 0;
		NormalGraPhi[i][1] = 0;
		DivNormalGraPhi[i] = 0;
		GraPhi[i] = 0;
	}

	for (i=1; i<sizeX-1; i++) // 計算 Phi 的單位化梯度場 & Phi 的散度場
	{
		for (j=1; j<sizeY-1; j++)
		{
			//=================== 計算 Phi 的 normalized gradient =======================
			dx = ( Phi[(i+1)+j*sizeX] - Phi[(i-1)+j*sizeX] )/2;  // Phi 的 x 方向梯度, 中央差分法
			dy = ( Phi[i+(j+1)*sizeX] - Phi[i+(j-1)*sizeX] )/2;  // Phi 的 y 方向梯度, 中央差分法
			magnitude = sqrt(dx*dx + dy*dy);  // 計算 Phi(x,y) 的 梯度絕對值
			GraPhi[i+j*sizeX] = magnitude;  // 紀錄 Phi 的梯度絕對值

			if(magnitude>0)  // Normalization , 計算出 Phi 的梯度後, 將其單位化
			{
				NormalGraPhi[i+j*sizeX][0] = dx/magnitude;  
				NormalGraPhi[i+j*sizeX][1] = dy/magnitude;

				NormalGraPhi[i+j*sizeX][0] = NormalGraPhi[i+j*sizeX][0]*EdgeMap[i+j*sizeX];  
				NormalGraPhi[i+j*sizeX][1] = NormalGraPhi[i+j*sizeX][1]*EdgeMap[i+j*sizeX];
			}
			else // 驚天一著! 結果沒有用...
			{
				NormalGraPhi[i+j*sizeX][0] = 0;  
				NormalGraPhi[i+j*sizeX][1] = 0;
			}
		}
	}

	//=================== 計算 Phi 的 divergence of normalized gradient (可能有bug)=======================
	for (i=2; i<sizeX-2; i++) // 
	{
		for (j=2; j<sizeY-2; j++)
		{
			DivNormalGraPhi[i+j*sizeX] = ( NormalGraPhi[(i+1)+j*sizeX][0] - NormalGraPhi[(i-1)+j*sizeX][0] )/2 + ( NormalGraPhi[i+(j+1)*sizeX][1] - NormalGraPhi[i+(j-1)*sizeX][1] )/2;
		}
	}

	for (i=0; i<n; i++)
	{
		Phi[i] = Phi[i] + ( Mu*DivNormalGraPhi[i] + Nu*EdgeMap[i] )*Tau;
	}

	for (i=0; i<n; i++)
		delete[] NormalGraPhi[i];

	delete[] NormalGraPhi;
	delete[] DivNormalGraPhi;
	delete[] NewPhi;
	delete[] GraPhi;
}
