#include <iostream>
#include <iomanip>
using namespace std;
//cau 1 A)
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
        cin >> row;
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
};

//cau1 B)

int main() {
    Matrix a, b;
    
    cout << "Nhap ma tran a:\n";
    a.inputMatrix();
    
    cout << "Nhap ma tran b:\n";
    b.inputMatrix();
    
    cout << "\nMa tran a:\n";
    a.outputMatrix();
    
    cout << "\nMa tran b:\n";
    b.outputMatrix();
    cout << endl;
    
    if (a.getRows() == b.getRows() && a.getCols() == b.getCols()) {
        cout << "a + b:\n";
        Matrix tong = a + b;
        tong.outputMatrix();
        
        cout << "\na - b:\n";
        Matrix hieu = a - b;
        hieu.outputMatrix();
    } else {
        cout << "Hai ma tran khong cung cap\n";
    }
    
    if (a.getCols() == b.getRows()) {
        cout << "\na * b:\n";
        Matrix tich = a * b;
        tich.outputMatrix();
    } else {
        cout << "Hai ma tran khong nhan duoc\n";
    }
    
    return 0;
}