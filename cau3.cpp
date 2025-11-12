#include <iostream>
#include <iomanip>
using namespace std;

// Lớp Vector (từ câu 2)
class Vector {
private:
    int dim;
    double *vec;

public:
    Vector() : dim(0), vec(nullptr) {}
    
    Vector(int d) : dim(d) {
        vec = new double[dim]();
    }
    
    Vector(const Vector& other) : dim(other.dim) {
        vec = new double[dim];
        for (int i = 0; i < dim; i++) {
            vec[i] = other.vec[i];
        }
    }
    
    Vector& operator=(const Vector& other) {
        if (this == &other) return *this;
        
        delete[] vec;
        
        dim = other.dim;
        vec = new double[dim];
        for (int i = 0; i < dim; i++) {
            vec[i] = other.vec[i];
        }
        return *this;
    }
    
    void inputVector() {
        cout << "Nhap so phan tu cua vector: ";
        cin >> dim;
        
        vec = new double[dim];
        cout << "Nhap cac phan tu cua vector:\n";
        for (int i = 0; i < dim; i++) {
            cout << "vec[" << i << "] = ";
            cin >> vec[i];
        }
    }
    
    void outputVector() {
        cout << "(";
        for (int i = 0; i < dim; i++) {
            cout << vec[i];
            if (i < dim - 1) cout << ", ";
        }
        cout << ")" << endl;
    }
    
    Vector operator+(const Vector& other) {
        if (dim != other.dim) {
            cout << "Loi: Hai vector khong cung so chieu!\n";
            return Vector(0);
        }
        
        Vector result(dim);
        for (int i = 0; i < dim; i++) {
            result.vec[i] = vec[i] + other.vec[i];
        }
        return result;
    }
    
    Vector operator-(const Vector& other) {
        if (dim != other.dim) {
            cout << "Loi: Hai vector khong cung so chieu!\n";
            return Vector(0);
        }
        
        Vector result(dim);
        for (int i = 0; i < dim; i++) {
            result.vec[i] = vec[i] - other.vec[i];
        }
        return result;
    }
    
    Vector operator*(double scalar) {
        Vector result(dim);
        for (int i = 0; i < dim; i++) {
            result.vec[i] = vec[i] * scalar;
        }
        return result;
    }
    
    ~Vector() {
        delete[] vec;
    }
    
    int getDim() const { return dim; }
    double getElement(int i) const { return vec[i]; }
    void setElement(int i, double value) { vec[i] = value; }
};

// Lớp Matrix (từ câu 1)
class Matrix {
private:
    int row;
    int col;
    int **data;

public:
    Matrix() : row(0), col(0), data(nullptr) {}
    
    Matrix(int r, int c) : row(r), col(c) {
        data = new int*[row];
        for (int i = 0; i < row; i++) {
            data[i] = new int[col]();
        }
    }
    
    Matrix(const Matrix& other) : row(other.row), col(other.col) {
        data = new int*[row];
        for (int i = 0; i < row; i++) {
            data[i] = new int[col];
            for (int j = 0; j < col; j++) {
                data[i][j] = other.data[i][j];
            }
        }
    }
    
    Matrix& operator=(const Matrix& other) {
        if (this == &other) return *this;
        
        for (int i = 0; i < row; i++) {
            delete[] data[i];
        }
        delete[] data;
        
        row = other.row;
        col = other.col;
        data = new int*[row];
        for (int i = 0; i < row; i++) {
            data[i] = new int[col];
            for (int j = 0; j < col; j++) {
                data[i][j] = other.data[i][j];
            }
        }
        return *this;
    }
    
    void inputMatrix() {
        cout << "Nhap so hang: ";
        cin >> row;
        cout << "Nhap so cot: ";
        cin >> col;
        
        data = new int*[row];
        for (int i = 0; i < row; i++) {
            data[i] = new int[col];
        }
        
        cout << "Nhap cac phan tu cua ma tran:\n";
        for (int i = 0; i < row; i++) {
            for (int j = 0; j < col; j++) {
                cout << "data[" << i << "][" << j << "] = ";
                cin >> data[i][j];
            }
        }
    }
    
    void outputMatrix() {
        cout << "Ma tran " << row << "x" << col << ":\n";
        for (int i = 0; i < row; i++) {
            for (int j = 0; j < col; j++) {
                cout << setw(5) << data[i][j];
            }
            cout << endl;
        }
    }

    Matrix operator+(const Matrix& other) {
        if (row != other.row || col != other.col) {
            cout << "Loi: Khong the cong hai ma tran khac kich thuoc!\n";
            return Matrix(0, 0);
        }
        
        Matrix result(row, col);
        for (int i = 0; i < row; i++) {
            for (int j = 0; j < col; j++) {
                result.data[i][j] = data[i][j] + other.data[i][j];
            }
        }
        return result;
    }
    
    Matrix operator-(const Matrix& other) {
        if (row != other.row || col != other.col) {
            cout << "Loi: Khong the tru hai ma tran khac kich thuoc!\n";
            return Matrix(0, 0);
        }
        
        Matrix result(row, col);
        for (int i = 0; i < row; i++) {
            for (int j = 0; j < col; j++) {
                result.data[i][j] = data[i][j] - other.data[i][j];
            }
        }
        return result;
    }
    
    Matrix operator*(const Matrix& other) {
        if (col != other.row) {
            cout << "Loi: So cot ma tran 1 phai bang so hang ma tran 2!\n";
            return Matrix(0, 0);
        }
        
        Matrix result(row, other.col);
        for (int i = 0; i < row; i++) {
            for (int j = 0; j < other.col; j++) {
                result.data[i][j] = 0;
                for (int k = 0; k < col; k++) {
                    result.data[i][j] += data[i][k] * other.data[k][j];
                }
            }
        }
        return result;
    }
    
    ~Matrix() {
        for (int i = 0; i < row; i++) {
            delete[] data[i];
        }
        delete[] data;
    }
    
    int getRows() const { return row; }
    int getCols() const { return col; }
    int getElement(int i, int j) const { return data[i][j]; }
    
    // Hàm bạn để nhân vector với ma trận
    friend Vector multiply(const Vector& v, const Matrix& m);
};

// Hàm thực hiện phép nhân vector với ma trận
Vector multiply(const Vector& v, const Matrix& m) {
    if (v.getDim() != m.getRows()) {
        cout << "Loi: So chieu vector phai bang so hang ma tran!\n";
        return Vector(0);
    }
    
    Vector result(m.getCols());
    
    for (int j = 0; j < m.getCols(); j++) {
        double sum = 0;
        for (int i = 0; i < m.getRows(); i++) {
            sum += v.getElement(i) * m.getElement(i, j);
        }
        result.setElement(j, sum);
    }
    
    return result;
}


int main() {
    Vector v;
    Matrix m;
    
    cout << "NHAP VECTOR\n";
    v.inputVector();
    
    cout << "\nNHAP MA TRAN\n";
    m.inputMatrix();
    
    cout << "\nTHONG TIN DA NHAP\n";
    cout << "Vector: ";
    v.outputVector();
    cout << "\nMa tran:\n";
    m.outputMatrix();
    
    cout << "\nKET QUA NHAN VECTOR VOI MA TRAN\n";
    Vector ketQua = multiply(v, m);
    
    if (ketQua.getDim() > 0) {
        cout << "Vector * Ma tran = ";
        ketQua.outputVector();
    } else {
        cout << "Khong the thuc hien phep nhan!\n";
    }
    
    return 0;
}