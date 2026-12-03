// Copied from src/OpenGL/LevelSetSegmentation.cpp for regression comparison.
// The historical source is not modified. MFC and Windows headers are omitted.
// The numerical bodies below are the original text, except the line in
// ImprovedLevelSetMethod_Singled that clears DivNormalGraPhi. The 2011
// function left that buffer uninitialized, so the next step's interior reads
// whatever was on the border. This file is test-only.

#include <math.h>
#include <string.h>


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
		// Shim. The 2011 loop does not clear DivNormalGraPhi.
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
