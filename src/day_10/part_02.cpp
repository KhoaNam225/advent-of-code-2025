#include <Eigen/Dense>
#include <iostream>

int main() {
    Eigen::MatrixXd A(2, 2);
    A << 2, 1, 1, 3;

    Eigen::VectorXd b(2);
    b << 3, 5;

    Eigen::VectorXd x = A.colPivHouseholderQr().solve(b);  // solves A * x = b
    std::cout << x << '\n';                                // 0.8 1.4
}
