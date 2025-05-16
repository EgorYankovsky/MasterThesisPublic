#include "Krank_Nicholson.h"

void Krank_NicholsonScheme::basis_1(GlobalMatrix& A, GlobalMatrix& M, GlobalVector& v)
{
    double t = time[layer];
    double t1 = time[layer - 1];

    double deltaT = t - t1;

    A = ((1 / deltaT) * M + (0.5 * A));

    v = 
    
    double[] temp = new double[B.Length];

    

    // Правая часть
    LocalToGlobal(globalMatrix, t, 3); // b^{j}
    LocalToGlobal(globalMatrix, t1, 3); // b^{j-1}

    for (int i = 0; i < B.Length; i++)
        B[i] /= 2.0;

    temp = MMatrix.MatrixByVectorMultiplication(q[layer - 1]);
    for (int i = 0; i < B.Length; i++)
        B[i] += 1.0 / (deltaT)*temp[i];

    temp = GMatrix.MatrixByVectorMultiplication(q[layer - 1]);
    for (int i = 0; i < B.Length; i++)
        B[i] -= 1.0 / 2.0 * temp[i];
}

void Krank_NicholsonScheme::basis_2(GlobalMatrix& A, GlobalMatrix& M, GlobalVector& v)
{
    double t = time[layer];
    double t1 = time[layer - 1];
    double t2 = time[layer - 2];

    double deltaT = t - t1;

    double[] temp = new double[B.Length];

    globalMatrix.CopyMatrix(MMatrix);
    globalMatrix.MultiplicationByCoefficient(1 / (deltaT * deltaT) + 1 / (2 * deltaT)); // Левая часть
    GMatrix.MultiplicationByCoefficient(1.0 / 2.0);
    globalMatrix.Sum_Matrix(GMatrix); // Левая часть
    GMatrix.MultiplicationByCoefficient(2.0);

    // Правая часть
    LocalToGlobal(globalMatrix, t, 3);
    LocalToGlobal(globalMatrix, t2, 3);

    for (int i = 0; i < B.Length; i++)
        B[i] /= 2.0;

    temp = MMatrix.MatrixByVectorMultiplication(q[layer - 2]);
    for (int i = 0; i < B.Length; i++)
        B[i] += (1 / (2 * deltaT) - 1 / (deltaT * deltaT)) * temp[i];

    temp = GMatrix.MatrixByVectorMultiplication(q[layer - 2]);
    for (int i = 0; i < B.Length; i++)
        B[i] -= 1.0 / 2.0 * temp[i];

    temp = MMatrix.MatrixByVectorMultiplication(q[layer - 1]);
    for (int i = 0; i < B.Length; i++)
        B[i] += 2.0 / (deltaT * deltaT) * temp[i];
}

void Krank_NicholsonScheme::apply(GlobalMatrix& A, GlobalMatrix& M, GlobalVector& v) {
	switch (_time_basis)
	{
		case 2:	basis_2(A, M, v); break;
		case 3:	basis_3(A, M, v); break;
		default: break;
	}
}