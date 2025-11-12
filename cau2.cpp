#include <iostream>
#include <iomanip>
using namespace std;

// Câu 2a: Lớp Vector
class Vector {
private:
    int dim;       // Số phần tử
    double *vec;   // Con trỏ trỏ đến vùng nhớ chứa dữ liệu

public:
    // Hàm thiết lập mặc định
    Vector() : dim(0), vec(nullptr) {}
    
    // Hàm thiết lập với số chiều
    Vector(int d) : dim(d) {
        vec = new double[dim]();
    }
    
    // Hàm sao chép
    Vector(const Vector& other) : dim(other.dim) {
        vec = new double[dim];
        for (int i = 0; i < dim; i++) {
            vec[i] = other.vec[i];
        }
    }
    
    // Toán tử gán
    Vector& operator=(const Vector& other) {
        if (this == &other) return *this;
        
        delete[] vec; // Giải phóng bộ nhớ cũ
        
        dim = other.dim;
        vec = new double[dim];
        for (int i = 0; i < dim; i++) {
            vec[i] = other.vec[i];
        }
        return *this;
    }
    
    // Hàm nhập vector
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
    
    // Hàm xuất vector
    void outputVector() {
        cout << "(";
        for (int i = 0; i < dim; i++) {
            cout << vec[i];
            if (i < dim - 1) cout << ", ";
        }
        cout << ")" << endl;
    }
    
    // Hàm cộng hai vector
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
    
    // Hàm trừ hai vector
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
    
    // Hàm nhân vector với số thực
    Vector operator*(double scalar) {
        Vector result(dim);
        for (int i = 0; i < dim; i++) {
            result.vec[i] = vec[i] * scalar;
        }
        return result;
    }
    
    // Hàm hủy
    ~Vector() {
        delete[] vec;
    }
    
    // Getter cho số chiều
    int getDim() const { return dim; }
};

// Câu 2b: Chương trình chính
int main() {
    Vector a, b;
    
    cout << "NHAP VECTOR A\n";
    a.inputVector();
    
    cout << "\nNHAP VECTOR B\n";
    b.inputVector();
    
    cout << "\n\n";
    
    // In vector a và b
    cout << "Vector a: ";
    a.outputVector();
    
    cout << "Vector b: ";
    b.outputVector();
    
    // Kiểm tra và tính a + b, a - b
    if (a.getDim() == b.getDim()) {
        cout << "\nPHEP CONG A + B\n";
        Vector tong = a + b;
        cout << "a + b = ";
        tong.outputVector();
        
        cout << "\nPHEP TRU A - B\n";
        Vector hieu = a - b;
        cout << "a - b = ";
        hieu.outputVector();
        
        // Thêm ví dụ nhân vector với số thực
        cout << "\nPHEP NHAN VECTOR VOI SO THUC\n";
        double scalar;
        cout << "Nhap so thuc de nhan voi vector a: ";
        cin >> scalar;
        
        Vector nhan = a * scalar;
        cout << "a * " << scalar << " = ";
        nhan.outputVector();
        
    } else {
        cout << "\nHai vector khong cung so phan tu - khong the thuc hien phep cong va tru!\n";
    }
    
    return 0;
}