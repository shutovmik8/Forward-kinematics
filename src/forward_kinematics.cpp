#include "forward_kinematics.hpp"
#include <cmath>
#include <array>

using Matrix4x4 = std::array<std::array<double, 4>, 4>;

Matrix4x4 IdentityMatrix() {
    Matrix4x4 I;
    for(int i = 0; i < 4; ++i) {
        for(int j = 0; j < 4; ++j) {
            I[i][j] = (i == j) ? 1.0 : 0.0;
        }
    }
    return I;
}

Matrix4x4 MultiplyMatrix(Matrix4x4 A, Matrix4x4 B) {
    Matrix4x4 ans;
    for(int i = 0; i < 4; ++i) {
        for(int j = 0; j < 4; ++j) {
            double sum = 0;
            for(int k = 0; k < 4; ++k) {
                sum += A[i][k] * B[k][j];
            }
            ans[i][j] = sum;
        }
    }
    return ans;
}

Matrix4x4 DHTransformMatrix(double a, double alpha, double d, double theta) {
    double cos_th = std::cos(theta);
    double sin_th = std::sin(theta);
    double cos_al = std::cos(alpha); 
    double sin_al = std::sin(alpha);
    Matrix4x4 T;
    T[0][0] = cos_th;        T[0][1] = -sin_th*cos_al;     T[0][2] =  sin_th*sin_al;    T[0][3] = a*cos_th;
    T[1][0] = sin_th;        T[1][1] =  cos_th*cos_al;     T[1][2] = -cos_th*sin_al;    T[1][3] = a*sin_th;
    T[2][0] = 0.0;       T[2][1] =      sin_al;     T[2][2] =      cos_al;    T[2][3] = d;
    T[3][0] = 0.0;       T[3][1] =    0.0;      T[3][2] =    0.0;     T[3][3] = 1.0;
    return T;
}

std::array<double, 3> CalculateForwardKinematics(const std::array<double, 6>& theta) {
    double a[6] = {0.0, -0.8, -0.590, 0.0, 0.0, 0.0};
    double d[6] = {0.213, 0.193, -0.16, 0.25, 0.28, 0.25};
    double alpha[6] = {M_PI / 2.0, 0.0, 0.0, M_PI / 2.0, -M_PI / 2.0, 0.0};
    Matrix4x4 ans = IdentityMatrix();
    for(int i = 0; i < 6; ++i) {
        double th = theta[i] * M_PI / 180.0;
        Matrix4x4 dh_matrix = DHTransformMatrix(a[i], alpha[i], d[i], th);
        ans = MultiplyMatrix(ans, dh_matrix);
    }
    return {ans[0][3], ans[1][3], ans[2][3]};
}
