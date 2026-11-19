#include "stdafx.h"
#include "Snake.h"

/*****************************************
建立初始數據結構
realNumber:實際分配的離散點個數
x1: 初始矩形輪廓的左上頂點水平方向坐標
// (original comment unreadable after encoding conversion)
// (original comment unreadable after encoding conversion)
// (original comment unreadable after encoding conversion)
// (original comment unreadable after encoding conversion)
// (original comment unreadable after encoding conversion)
// (original comment unreadable after encoding conversion)
******************************************/
void SnakeInital(SnakeLink snake[], int &realNumber, int number,
				 int imgWidth, int imgHeight, unsigned char *imagedata, int radius)
{


	double step=2*Pi/number;      // num = 輪廓點間隔數
	realNumber=number;

	for( int i=0; i<number; i++ ) //確定初始值
	{
		snake[i].x=0;
		snake[i].y=0;
		snake[i].bIndex=1.0;
		snake[i].curv=0;  
	}

	// 位於影像中央
	int xCenter=int(imgWidth/2);
	int yCenter=int(imgHeight/2);

	// 初始化主動輪廓離散點, 位於影像中央, 半徑radius的圓
	for(int k=0;k<number;k++)

	{

		snake[k].x=int(xCenter+radius*cos(k*step));
		snake[k].y=int(yCenter-radius*sin(k*step));


	}

	// 輪廓的起點與終點相同
	snake[number].x=snake[0].x;   // (original comment unreadable after encoding conversion)
	snake[number].y=snake[0].y;  
}

/***********************************
計算平均距離
// (original comment unreadable after encoding conversion)
// (original comment unreadable after encoding conversion)
************************************/
double SnakeAvgeDistance(SnakeLink snake[], int realNumber)  // 計算輪廓離散點間的平均距離,決定內部能量的第一項
{

	double dist=0;

	for( int i=1; i<realNumber+1; i++ )
	{
		double temp=0;
		temp=( snake[i].x-snake[i-1].x )*( snake[i].x-snake[i-1].x );
		temp+=( snake[i].y-snake[i-1].y )*( snake[i].y-snake[i-1].y );
		dist+=sqrt(temp);
	}
	dist/=realNumber;

	return dist;
}

/******************************************************
計算曲率
// (original comment unreadable after encoding conversion)
// (original comment unreadable after encoding conversion)
*******************************************************/
void SnakeCurvature( SnakeLink snake[], int realNumber) // 計算各個輪廓離散點的曲率,決定內部能量的第二項
{
	double tempx0=0, tempx1=0, tempy0=0, tempy1=0;
	double tempa=0, tempb=0, tempc=0, tempd=0 ;

	for( int i=1; i<realNumber+1; i++ )
	{
		tempx0=snake[i+1].x-snake[i].x;
		tempx1=snake[i].x-snake[i-1].x;
		tempy0=snake[i+1].y-snake[i].y;
		tempy1=snake[i].y-snake[i-1].y;
		tempa=tempx1/sqrt( tempx1*tempx1+tempy1*tempy1 );
		tempb=tempx0/sqrt( tempx0*tempx0+tempy0*tempy0 );
		tempc=tempy1/sqrt( tempx1*tempx1+tempy1*tempy1 );
		tempd=tempy0/sqrt( tempx0*tempx0+tempy0*tempy0 ); 
		snake[i].curv=(tempa-tempb)*(tempa-tempb)+(tempc-tempd)*(tempc-tempd);
	}

	snake[0].curv=snake[realNumber].curv  ;
	snake[realNumber+1].curv=snake[1].curv ;

}


/***************************************************************************
// (original comment unreadable after encoding conversion)
// (original comment unreadable after encoding conversion)
// (original comment unreadable after encoding conversion)
// (original comment unreadable after encoding conversion)
// (original comment unreadable after encoding conversion)
******************************************************************************/
void SnakeEnergyOne(double engeryOne[], SnakeLink snake[],int realNumber,int index ) // 
{
	//計算輪廓離散點的平均距離
	double avgDist=0 ;
	double tmp1=0 ;
	for( int i=1; i<realNumber+1; i++ )
	{
		tmp1=( snake[i].x-snake[i-1].x )*( snake[i].x-snake[i-1].x )  ;
		tmp1+=( snake[i].y-snake[i-1].y )*( snake[i].y-snake[i-1].y ) ;
		avgDist+=sqrt(tmp1) ;  
	}	
	avgDist/=realNumber ;

	// 遮罩運算, 計算此點遮罩內的9個座標與前個輪廓點的距離(為什麼要用遮罩運算?)
	// (original comment unreadable after encoding conversion)
	const int LEN=9;  // 3*3的搜索窗口大小
	double distOne[LEN];
	int k=0;
	for( int m=-1; m<=1; m++ )
	{
		for( int n=-1; n<=1; n++ )
		{
			double temp=0;
			int tmpx1=snake[index].x+m;  // index為輪廓點下標, tmp1為遮罩內的9個座標點
			int tmpy1=snake[index].y+n; 			

			temp=(tmpx1-snake[index-1].x) * (tmpx1-snake[index-1].x); 
			temp+=(tmpy1-snake[index-1].y) * (tmpy1-snake[index-1].y);           
			distOne[k++]=fabs( avgDist-sqrt(temp) );			
		}
	}

	// 找出此輪廓點遮罩內距離前輪廓點最遠的座標(3X3內)
	// 求最大、小值
	double maxValue=distOne[0];	
	double minValue=distOne[0];
	for(int i=1; i<LEN; i++ )
	{   
		if( maxValue<distOne[i] )
		{	maxValue=distOne[i]; }

		if( minValue>distOne[i] )
		{	minValue=distOne[i]; } 
	}

	for(int i=0; i<LEN; i++ ) // (original comment unreadable after encoding conversion)
	{ engeryOne[i]=(distOne[i]-minValue)/(maxValue-minValue); }
}


/***************************************************************************
// (original comment unreadable after encoding conversion)
// (original comment unreadable after encoding conversion)
// (original comment unreadable after encoding conversion)
// (original comment unreadable after encoding conversion)
******************************************************************************/

void SnakeEnergyTwo(double engeryTwo[], SnakeLink snake[], int index)
{
	const int LEN=9;  // 3*3的搜索窗口大小
	double curv[LEN];
	int k=0;

	// 遮罩運算, 計算此輪廓點3X3遮罩內, 每個座標點與前,後輪廓點間的曲率
	for( int m=-1; m<=1; m++ )
	{
		for( int n=-1; n<=1; n++ )
		{
			int tmpx=snake[index].x+m;
			int tmpy=snake[index].y+n; 			
			int	tempx0=tmpx-snake[index-1].x;
			int	tempy0=tmpy-snake[index-1].y;
			int	tempx1=snake[index+1].x-tmpx;
			int	tempy1=snake[index+1].y-tmpy;
			double tempCurv= tempx0*tempx1 + tempy0*tempy1;  
			tempCurv/=sqrt( float(tempx1*tempx1+tempy1*tempy1) );
			tempCurv/=sqrt( float(tempx0*tempx0+tempy0*tempy0) );
			curv[k++]=1-tempCurv;
		}
	}

	//求最大、小值
	double maxValue=curv[0];	
	double minValue=curv[0];
	for(int i=1; i<LEN; i++ )
	{   
		if( maxValue<curv[i] )
		{	maxValue=curv[i]; }

		if( minValue>curv[i] )
		{	minValue=curv[i]; } 
	}

	for(int i=0; i<LEN; i++ ) // (original comment unreadable after encoding conversion)
	{
		engeryTwo[i]=(curv[i]-minValue)/(maxValue-minValue);
	}

}


/***************************************************************************
梯度能量3
// (original comment unreadable after encoding conversion)
// (original comment unreadable after encoding conversion)
// (original comment unreadable after encoding conversion)
// (original comment unreadable after encoding conversion)
// (original comment unreadable after encoding conversion)
// (original comment unreadable after encoding conversion)
******************************************************************************/
void SnakeEnergyThree(double energyThree[], SnakeLink snake[], int index,
					  unsigned char *imgData, int imgWidth, int imgHeight)
{

	const int LEN=9;  // 3*3的搜索窗口大小
	double grad[LEN];
	int k=0;

	// 3x3遮罩運算, 計算此輪廓點的遮罩內, 每個座標的影像梯度值
	for( int m=-1; m<=1; m++ ) // (original comment unreadable after encoding conversion)
	{
		for( int n=-1; n<=1; n++ )
		{

			int tmpx1=snake[index].x+m;
			int tmpy1=snake[index].y+n; 						
			//中心差分
			double gradx1=( imgData[ tmpy1*imgWidth+tmpx1+1 ]-imgData[ tmpy1*imgWidth+tmpx1-1] )/2;
			double grady1=( imgData[ (tmpy1+1)*imgWidth+tmpx1 ]-imgData[(tmpy1-1)*imgWidth+tmpx1] )/2;			
			//grad[k++]=sqrt(gradx1*gradx1+grady1*grady1);
			grad[k++]=(gradx1*gradx1+grady1*grady1);
		}
	}

	// 找出此輪廓點遮罩內的梯度極值, max & min
	double max1=grad[0];
	double min1=grad[0];
	for( int i=1; i<LEN; i++ )
	{
		if(max1<grad[i])
		{ max1=grad[i]; }

		if(min1>grad[i])
		{ min1=grad[i]; }
	}

	if ( (max1-min1)<5 )  // 不明的運算
	{ min1=max1-5;}

	for(int i=0; i<LEN; i++ ) // (original comment unreadable after encoding conversion)
	{
		energyThree[i]=(min1-grad[i])/(max1-min1);
	}
}


/***************************************************************************
梯度能量4
// (original comment unreadable after encoding conversion)
// (original comment unreadable after encoding conversion)
// (original comment unreadable after encoding conversion)
// (original comment unreadable after encoding conversion)
******************************************************************************/
void SnakeEnergyFour(double engeryFour[], SnakeLink snake[], int index, int realnumber)
{
	const int LEN=9;  // 3*3的搜索窗口大小
	double bal[LEN];
	int k=0;
	int centx,centy;
	//*centx=0;
	//*centy=0;

	// 計算輪廓點平均座標
	int tempx=0, tempy=0;
	for( int i=0; i<realnumber; i++ )
	{
		tempx+=snake[i].x;
		tempy+=snake[i].y;


	}
	centx=(int)(tempx/realnumber);
	centy=(int)(tempy/realnumber);


	// 3x3遮罩運算, 計算當前輪廓點遮罩內, 每個座標到平均輪廓座標的距離
	for( int m=-1; m<=1; m++ )
	{
		for( int n=-1; n<=1; n++ )
		{

			int tmpxx=snake[index].x+m;
			int tmpyy=snake[index].y+n; 
			bal[k++]=sqrt( float((tmpxx-centx)*(tmpxx-centx)+(tmpyy-centy)*(tmpyy-centy)) );
		}
	}

	//求最大、小值
	double maxValue=bal[0];	
	double minValue=bal[0];
	for(int i=1; i<LEN; i++ )
	{   
		if( maxValue<bal[i] )
		{	maxValue=bal[i]; }

		if( minValue>bal[i] )
		{	minValue=bal[i]; } 
	}

	for(int i=0; i<LEN; i++ ) // (original comment unreadable after encoding conversion)
	{
		engeryFour[i]=(bal[i]-minValue)/(maxValue-minValue);
	}

}


/******************************************************
// (original comment unreadable after encoding conversion)
// (original comment unreadable after encoding conversion)
// (original comment unreadable after encoding conversion)
// (original comment unreadable after encoding conversion)
*******************************************************/
void SnakeDistAdjust(SnakeLink snake[], int &realNumber, int SetNumber )
{
	double avgDist=0 ;
	double tmp1=0 ;
	double *distence=new double[realNumber+1]; // (original comment unreadable after encoding conversion)
	assert(distence!=NULL);
	distence[0]=0;   // why?
	for( int  i=1; i<realNumber+1; i++ )
	{
		tmp1=( snake[i].x-snake[i-1].x )*( snake[i].x-snake[i-1].x )  ;
		tmp1+=( snake[i].y-snake[i-1].y )*( snake[i].y-snake[i-1].y ) ;
		distence[i]=sqrt(tmp1) ;
		avgDist+=distence[i] ;  
	}
	avgDist/=realNumber ;  // 輪廓點間的平均距離


	double *curv=new double[realNumber+1]; // (original comment unreadable after encoding conversion)
	assert(curv!=NULL);
	curv[0]=0;      // why?
	for(int i=1; i<realNumber+1; i++ )
	{		
		int	tempx0=snake[i].x-snake[i-1].x;
		int	tempy0=snake[i].y-snake[i-1].y;
		int	tempx1=snake[i+1].x-snake[i].x;
		int	tempy1=snake[i+1].y-snake[i].y;

		double tempCurv= tempx0*tempx1 + tempy0*tempy1;  
		tempCurv/=sqrt( float(tempx1*tempx1+tempy1*tempy1) );
		tempCurv/=sqrt( float(tempx0*tempx0+tempy0*tempy0) );
		curv[i]=tempCurv;	
	}

	int number=realNumber;
	for(int i=number; i>=1; i-- ) // (original comment unreadable after encoding conversion)
	{

		if( curv[i]<-0.80  && realNumber>0 )  // 這樣沒有去掉吧...只是重疊而已
		{
			for( int j=i; j<=realNumber; j++ )
			{
				snake[j].x= snake[j+1].x;
				snake[j].y= snake[j+1].y;
			}

			realNumber--;
		}		
	}
	snake[0].x = snake[realNumber].x; // (original comment unreadable after encoding conversion)
	snake[0].y = snake[realNumber].y;
	snake[realNumber+1].x = snake[1].x; // (original comment unreadable after encoding conversion)
	snake[realNumber+1].y = snake[1].y;		

	int index=0;
	number=realNumber;		
	for(int  i=1; i<number+1; i++ )
	{   
		index++;
		if( distence[i]>avgDist*3 && realNumber<SetNumber-1 )
		{
			for(int j=realNumber+2;j>=index+2;   j-- )
			{
				snake[j].x= snake[j-1].x;
				snake[j].y= snake[j-1].y;
			}

			snake[i+1].x= ( snake[i+1].x + snake[i].x )>>1 ;
			snake[i+1].y= ( snake[i+1].y + snake[i].y )>>1 ;              
			snake[0].x = snake[realNumber+1].x; // (original comment unreadable after encoding conversion)
			snake[0].y = snake[realNumber+1].y;
			snake[realNumber+2].x = snake[1].x; // (original comment unreadable after encoding conversion)
			snake[realNumber+2].y = snake[1].y;
			index++;
			realNumber++;

		}
	}
	// (original comment unreadable after encoding conversion)

	delete []distence; distence=NULL;
	delete []curv; curv=0;
}

/***************************************************************
// (original comment unreadable after encoding conversion)
// (original comment unreadable after encoding conversion)
// (original comment unreadable after encoding conversion)
// (original comment unreadable after encoding conversion)
// (original comment unreadable after encoding conversion)
// (original comment unreadable after encoding conversion)
// (original comment unreadable after encoding conversion)
// (original comment unreadable after encoding conversion)
// (original comment unreadable after encoding conversion)
// (original comment unreadable after encoding conversion)
****************************************************************/
void SnakeMotionAlgorithm(SnakeLink snake[], int &realNumber, 
						  int SetNumber, unsigned char *imgData,
						  int imgWidth, int imgHeight, int countNum,float lamda )
{
	double aInd=2.5; // (original comment unreadable after encoding conversion)
	double bbInd=4.0;
	double cInd=2.9; 
	double dInd; // =1.6

	if(lamda==1)
		dInd=4.8;
	else dInd=2.5;


	for( int k=0;  k<countNum; k++ )// (original comment unreadable after encoding conversion)
	{ 

		for( int i=1; i<realNumber+1; i++ ) // (original comment unreadable after encoding conversion)
		{  
			double  minEngery=1000000000.0;  // (original comment unreadable after encoding conversion)
			double energyOne[9];             // (original comment unreadable after encoding conversion)
			double energyTwo[9];             // (original comment unreadable after encoding conversion)
			double energyThree[9];
			double energyFour[9]; //外部能量

			SnakeEnergyOne(energyOne,  snake, realNumber,  i); // (original comment unreadable after encoding conversion)
			SnakeEnergyTwo(energyTwo, snake, i);// (original comment unreadable after encoding conversion)
			SnakeEnergyThree(energyThree, snake,  i, imgData, imgWidth, imgHeight);

			// (original comment unreadable after encoding conversion)
			SnakeEnergyFour(energyFour,  snake, i,realNumber);

			int kk=0;
			int pointx=snake[i].x;
			int pointy=snake[i].y;


			for( int m=-1; m<=1; m++ ) // (original comment unreadable after encoding conversion)
			{
				for( int n=-1; n<=1; n++ )
				{
					int tmpx1=pointx+m;
					int tmpy1=pointy+n; 														
					tmpx1=max(tmpx1,10);        // (original comment unreadable after encoding conversion)
					tmpx1=min(imgWidth-10,tmpx1);
					tmpy1=max(tmpy1,10);
					tmpy1=min(imgHeight-10,tmpy1);

					double temp=aInd*energyOne[kk] + bbInd*energyTwo[kk] 
					+ cInd*energyThree[kk]+lamda*dInd*energyFour[kk];//+snake[i].bIndex*energyFour[kk];
					kk++;

					if( temp<minEngery ) // (original comment unreadable after encoding conversion)
					{
						minEngery=temp;
						snake[i].x=tmpx1;
						snake[i].y=tmpy1;
					}    
				}
			}

		} //for( int i=1; i<realNumber+1; i++ ) 

		snake[0].x = snake[realNumber].x; // (original comment unreadable after encoding conversion)
		snake[0].y = snake[realNumber].y;
		snake[realNumber+1].x = snake[1].x;
		snake[realNumber+1].y = snake[1].y;			

		// (original comment unreadable after encoding conversion)
		SnakeDistAdjust(snake, realNumber,SetNumber );

	} //for( int k=0;  k<countNum; k++ )

}
