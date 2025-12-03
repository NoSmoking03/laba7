#include <iostream>
#include <vector>
#include <iomanip>
#include <stdexcept>

using namespace std;

// Template class Matrix
template<typename T>
class Matrix {
private:
    vector<vector<T>> data;
    size_t rows;
    size_t cols;

public:
    // Default constructor
    Matrix() : rows(0), cols(0) {}

    // Constructor with specified dimensions
    Matrix(size_t r, size_t c) : rows(r), cols(c) {
        if (r == 0 || c == 0) {
            throw invalid_argument("Matrix dimensions must be greater than 0");
        }
        data.resize(r, vector<T>(c, T()));
    }

    // Constructor from vector
    Matrix(const vector<vector<T>>& vec) {
        if (vec.empty() || vec[0].empty()) {
            throw invalid_argument("Vector cannot be empty");
        }

        rows = vec.size();
        cols = vec[0].size();
        data = vec;

        // Check that all rows have the same length
        for (size_t i = 1; i < rows; i++) {
            if (vec[i].size() != cols) {
                throw invalid_argument("All rows must have the same length");
            }
        }
    }

    // Get dimensions
    size_t getRows() const { return rows; }
    size_t getCols() const { return cols; }

    // Element access operator (non-const)
    vector<T>& operator[](size_t index) {
        if (index >= rows) {
            throw out_of_range("Row index out of range");
        }
        return data[index];
    }

    // Element access operator (const)
    const vector<T>& operator[](size_t index) const {
        if (index >= rows) {
            throw out_of_range("Row index out of range");
        }
        return data[index];
    }

    // Matrix addition operator
    Matrix<T> operator+(const Matrix<T>& other) const {
        if (rows != other.rows || cols != other.cols) {
            throw invalid_argument("Matrix dimensions must match for addition");
        }

        Matrix<T> result(rows, cols);
        for (size_t i = 0; i < rows; i++) {
            for (size_t j = 0; j < cols; j++) {
                result[i][j] = data[i][j] + other.data[i][j];
            }
        }
        return result;
    }

    // Matrix multiplication operator
    Matrix<T> operator*(const Matrix<T>& other) const {
        if (cols != other.rows) {
            throw invalid_argument("Number of columns in first matrix must equal number of rows in second matrix");
        }

        Matrix<T> result(rows, other.cols);
        for (size_t i = 0; i < rows; i++) {
            for (size_t j = 0; j < other.cols; j++) {
                T sum = T();
                for (size_t k = 0; k < cols; k++) {
                    sum += data[i][k] * other.data[k][j];
                }
                result[i][j] = sum;
            }
        }
        return result;
    }

    // Matrix-vector multiplication
    vector<T> operator*(const vector<T>& vec) const {
        if (cols != vec.size()) {
            throw invalid_argument("Number of matrix columns must equal vector size");
        }

        vector<T> result(rows, T());
        for (size_t i = 0; i < rows; i++) {
            T sum = T();
            for (size_t j = 0; j < cols; j++) {
                sum += data[i][j] * vec[j];
            }
            result[i] = sum;
        }
        return result;
    }

    // Input operator
    friend istream& operator>>(istream& is, Matrix<T>& matrix) {
        size_t r, c;
        cout << "Enter number of rows: ";
        is >> r;
        cout << "Enter number of columns: ";
        is >> c;

        if (r == 0 || c == 0) {
            throw invalid_argument("Matrix dimensions must be greater than 0");
        }

        matrix = Matrix<T>(r, c);
        cout << "Enter matrix elements (" << r << "x" << c << "):" << endl;
        for (size_t i = 0; i < r; i++) {
            cout << "Row " << (i + 1) << ": ";
            for (size_t j = 0; j < c; j++) {
                is >> matrix[i][j];
            }
        }
        return is;
    }

    // Output operator
    friend ostream& operator<<(ostream& os, const Matrix<T>& matrix) {
        for (size_t i = 0; i < matrix.rows; i++) {
            for (size_t j = 0; j < matrix.cols; j++) {
                os << setw(8) << matrix.data[i][j];
            }
            os << endl;
        }
        return os;
    }
};

// Template function to perform matrix operations for any type
template<typename T>
void performMatrixOperations() {
    int r1, c1, r2, c2;

    // Input first matrix
    cout << "\nFirst Matrix:" << endl;
    cout << "Enter number of rows: ";
    cin >> r1;
    cout << "Enter number of columns: ";
    cin >> c1;

    Matrix<T> A(r1, c1);
    cout << "Enter matrix elements (" << r1 << "x" << c1 << "):" << endl;
    for (int i = 0; i < r1; i++) {
        cout << "Row " << (i + 1) << ": ";
        for (int j = 0; j < c1; j++) {
            cin >> A[i][j];
        }
    }

    // Input second matrix
    cout << "\nSecond Matrix:" << endl;
    cout << "Enter number of rows: ";
    cin >> r2;
    cout << "Enter number of columns: ";
    cin >> c2;

    Matrix<T> B(r2, c2);
    cout << "Enter matrix elements (" << r2 << "x" << c2 << "):" << endl;
    for (int i = 0; i < r2; i++) {
        cout << "Row " << (i + 1) << ": ";
        for (int j = 0; j < c2; j++) {
            cin >> B[i][j];
        }
    }

    if constexpr (is_same<T, float>::value || is_same<T, double>::value) {
        cout << fixed << setprecision(2);
    }

    cout << "\nMatrix A:\n" << A << endl;
    cout << "Matrix B:\n" << B << endl;

    // Try addition
    if (r1 == r2 && c1 == c2) {
        try {
            Matrix<T> C = A + B;
            cout << "A + B:\n" << C << endl;
        }
        catch (const exception& e) {
            cout << "Addition error: " << e.what() << endl;
        }
    }
    else {
        cout << "Cannot add matrices - different dimensions" << endl;
    }

    // Try multiplication
    if (c1 == r2) {
        try {
            Matrix<T> D = A * B;
            cout << "A * B:\n" << D << endl;
        }
        catch (const exception& e) {
            cout << "Multiplication error: " << e.what() << endl;
        }
    }
    else {
        cout << "Cannot multiply matrices - incompatible dimensions" << endl;
    }

    // Matrix-vector multiplication
    if (c1 > 0) {
        cout << "\nMatrix-Vector multiplication for Matrix A:" << endl;
        cout << "Vector must have " << c1 << " elements" << endl;
        vector<T> vec(c1);
        cout << "Enter " << c1 << " vector elements (space separated): ";
        for (int i = 0; i < c1; i++) {
            cin >> vec[i];
        }

        try {
            vector<T> result = A * vec;
            cout << "A * vector = [";
            for (size_t i = 0; i < result.size(); i++) {
                cout << result[i];
                if (i < result.size() - 1) cout << ", ";
            }
            cout << "]" << endl;
        }
        catch (const exception& e) {
            cout << "Matrix-vector multiplication error: " << e.what() << endl;
        }
    }
}

// Template function for custom matrix input
template<typename T>
void customMatrixInput() {
    Matrix<T> M;
    cout << "Enter matrix:" << endl;
    cin >> M;

    if constexpr (is_same<T, float>::value || is_same<T, double>::value) {
        cout << fixed << setprecision(2);
    }

    cout << "\nYour matrix:\n" << M << endl;
}

// Main function with interactive input
int main() {
    setlocale(LC_ALL, "Ukrainian");

    int choice;

    do {
        cout << "\n=== Matrix Template Class Demo ===" << endl;
        cout << "1. Demo with int type" << endl;
        cout << "2. Demo with float type" << endl;
        cout << "3. Enter custom matrices" << endl;
        cout << "4. Exit" << endl;
        cout << "Enter your choice: ";
        cin >> choice;

        switch (choice) {
        case 1:
            cout << "\n--- Demo with int type ---" << endl;
            performMatrixOperations<int>();
            break;

        case 2:
            cout << "\n--- Demo with float type ---" << endl;
            performMatrixOperations<float>();
            break;

        case 3: {
            cout << "\n--- Custom matrix input ---" << endl;
            cout << "Choose data type:" << endl;
            cout << "1. int" << endl;
            cout << "2. float" << endl;
            cout << "Enter your choice: ";

            int typeChoice;
            cin >> typeChoice;

            if (typeChoice == 1) {
                customMatrixInput<int>();
            }
            else if (typeChoice == 2) {
                customMatrixInput<float>();
            }
            else {
                cout << "Invalid choice!" << endl;
            }
            break;
        }

        case 4:
            cout << "Exiting program..." << endl;
            break;

        default:
            cout << "Invalid choice! Please try again." << endl;
        }

    } while (choice != 4);

    return 0;
}