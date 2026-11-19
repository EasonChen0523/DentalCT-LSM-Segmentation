#define min(a, b)  (((a) < (b)) ? (a) : (b))
#define max(a, b)  (((a) > (b)) ? (a) : (b)) 
#define Pi 3.1415927

#include <assert.h>

# include <stdio.h>
# include <stdlib.h>
# include <string.h>
# include <math.h>
#include<iostream>

// (original comment unreadable after encoding conversion)
struct SnakeLink
{
	int x;               // (original comment unreadable after encoding conversion)
	int y;               // (original comment unreadable after encoding conversion)
	double curv;         // 曲率
	double bIndex;       // (original comment unreadable after encoding conversion)
};

void SnakeInital(SnakeLink snake[], int &realNumber, int number,
				 int imgWidth, int imgHeight, unsigned char *imagedata, int radius);    // 建立初始數據結構

double SnakeAvgeDistance(SnakeLink snake[], int realNumber);                            // 計算平均距離
void SnakeCurvature( SnakeLink snake[], int realNumber);                                // 計算曲率
void SnakeEnergyOne(double engeryOne[], SnakeLink snake[],int realNumber,int index );   // 內部能量1
void SnakeEnergyTwo(double engeryTwo[], SnakeLink snake[], int index);                  // (original comment unreadable after encoding conversion)
void SnakeEnergyThree(double energyThree[], SnakeLink snake[], int index,
					  unsigned char *imgData, int imgWidth, int imgHeight);             // 梯度能量3
void SnakeEnergyFour(double engeryFour[], SnakeLink snake[], int index, int realnumber);// 梯度能量4
void SnakeDistAdjust(SnakeLink snake[], int &realNumber, int SetNumber );               // (original comment unreadable after encoding conversion)
void SnakeMotionAlgorithm(SnakeLink snake[], int &realNumber, 
						  int SetNumber, unsigned char *imgData,
						  int imgWidth, int imgHeight, int countNum,float lamda );      // (original comment unreadable after encoding conversion)
