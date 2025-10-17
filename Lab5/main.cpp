#include <iostream>
#include <vector>
// lab 5 (MyVector)
class MyVector {
    int* m_arr;
    size_t m_size;
    size_t m_cap;

public:
    MyVector() {
        m_size = 0;
        m_cap = 0; 
        m_arr = nullptr;
    }

    MyVector(size_t size){
        m_size = size;
        m_cap = m_size;
        m_arr = new int[m_size];
        //??
        std::fill(m_arr, m_arr + m_size, 0);
    }

    MyVector(const MyVector& other) : MyVector(other.m_size) {
        m_cap = other.m_cap;
        std::copy(m_arr, m_arr + m_size, other.m_arr);
        //for(int i = 0; i < m_size; i++)
            //m_arr[i] = other.m_arr[i];
    }

    MyVector operator=(const MyVector& other) {
        if(&other != this) {
            delete[] m_arr;
            m_size = other.m_size;
            m_cap = other.m_cap;
            m_arr = new int[m_size];
            std::copy(m_arr, m_arr + m_size, other.m_arr);
        }
        return *this;       
    }

    void Print() {
        for(int i=0;i<=m_size-1;i++)
                std::cout << m_arr[i] << " ";
            std::cout << std::endl;
    }

    void push_back(int value) {
        if(m_size + 1 <= m_cap) {
            m_arr[m_size] = value;
            m_size++;
        } else {
            m_size++;
            m_cap = m_cap * 2 + 1;
            int* tmp = new int[m_cap];
            for(int i = 0; i < m_size-1; i++)
                tmp[i] = m_arr[i];
            tmp[m_size-1] = value;
            delete[] m_arr;
            m_arr = tmp;
        }
    }

    size_t size() {
        return m_size;
    }

    size_t capacity() {
        return m_cap;
    }

    void reserve(size_t cap){
        if(m_cap >= cap)
            return;
        m_cap = cap;
        int* tmp = new int[m_cap];
        //??
        std::copy(m_arr, m_arr + m_size, tmp);
        delete[] m_arr;
        m_arr = tmp;
    }

    void shrink_to_fit() {
        m_cap = m_size;
        int* tmp = new int[m_cap];
        std::copy(m_arr, m_arr + m_size, tmp);
        delete m_arr;
        m_arr = tmp;
    }

    int& back() {
        return m_arr[m_size-1];
    }

    int& front() {
        return m_arr[0];
    }

    int& operator[](size_t index) {
        return m_arr[index];
    }

    void resize(size_t n) {
        m_size = m_size + n;
        int* tmp = new int[m_size];
    }

    bool empty() {
        return m_size==0;
    }

    void insert(size_t n, int value) {
        if(m_size + 1 >= m_cap) {
            for(int i = m_size; i > n; i--) {
                m_arr[i] = m_arr[i-1];
            }
            m_arr[n] = value;
            m_size++;
        } else {
            m_size++;
            m_cap = m_cap * 2 + 1;
            int* tmp = new int[m_cap];
            for(int i = m_size; i > n; i--) {
                tmp[i] = m_arr[i-1];
            }
            tmp[n] = value;
            for(int i = 0; i < n; i++) {
                tmp[i] = m_arr[i];
            }
            delete[] m_arr;
            m_arr = tmp;
        }
    }

    void erase(size_t index) {
        for(int i = index; i<m_size; i++) {
            m_arr[i] = m_arr[i+1];
        }
        m_size--;
    }

    ~MyVector() {
        if(m_arr != nullptr)
            delete[] m_arr;
    }
};

int main() {
    MyVector a;
    //a.push_back(8);
    //a.resize(10);
    //std::cout << a.insert(6, 18) << std::endl;
    //a.reserve(1000);
    for(int i = 0; i < 10; i++){
        a.push_back(i);
        //std::cout << a[i] << " ";
        //std::cout << a.size() << " " << a.capacity() << std::endl;
    }
    /*a.Print();
    a.erase(3);
    a.Print();*/
    std::cout << std::endl;
    a.Print();
    a.insert(3, 18);
    a.Print();
    //a.shrink_to_fit();
    //std::cout << a.size() << " " << a.capacity() << std::endl;
    // std::cout << a[5] << std::endl;
    // a[5] = 40;
    // std::cout << a[5] << std::endl;
    //a.push_back(1);
    //a.Print();

    return 0;
}