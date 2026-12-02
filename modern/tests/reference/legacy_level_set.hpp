// Copied from src/OpenGL/LevelSetSegmentation.cpp for regression comparison.
// The historical source is not modified. These declarations are test-only.

#pragma once

// Practical overload (the extra int only selected it in the 2011 header).
void LevelSetMethod_CenDiffer(double mu, double lamda, double nu, double tau, double* Phi,
                              double* Edge, int sizeX, int sizeY, int nothing);

// Original body reads SPdx into the y derivative. SPdy is unused.
void ImprovedLevelSetMethod_Singled(double mu, double lamda, double nu, double tau, double* Phi,
                                    double* Edge, double* EdgeDx, double* EdgeDy, double beta,
                                    double* ShapePrior, double* SPdx, double* SPdy, int sizeX,
                                    int sizeY);
