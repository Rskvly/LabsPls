#include <iostream>
// lab 6 (Matrix)
template<typename T, int N, int M>
class Matrix {
    T m_mat[N][M];

public:
    Matrix(){
        for(int i = 0; i < N; i++){
            for(int j = 0; j < M; j++)
                m_mat[i][j] = 0;
        }
    }

    void Print() {
        for(int i = 0; i<N; i++){
            for(int j = 0; j<M; j++)
                std::cout << m_mat[i][j] << " ";
            std::cout << std::endl;
        }
    }

    void Input() {
        for(int i = 0; i<N; i++)
            for(int j = 0; j<M; j++)
                std::cin >> m_mat[i][j];
    }

    T& operator()(size_t i, size_t j){
        return m_mat[i][j];
    }

    Matrix<T,N,M>& operator++(){
        for(int i = 0; i<N; i++)
            for(int j = 0; j<M; j++)
                m_mat[i][j] += 1;
                
        return *this;
    }

    Matrix<T,N,M>& operator+=(const Matrix other){
        for(int i = 0; i<N; i++)
            for(int j = 0; j<M; j++)
                m_mat[i][j] += other.m_mat[i][j];

        return *this;
    }

    Matrix<T,N,M>& operator+(const Matrix other){
        Matrix<T,N,M> result(*this);
        result += other;
        return result;
    }

    template<int K>
    Matrix<T,N,K>& Multiply(Matrix<T,M,K> A, Matrix<T,M,K> B){
        for(int i = 0; i<N; i++){
            for(int j = 0; j<M; j++){
                m_mat[i][j]=0;
                for(int k = 0; k<K; k++){
                    m_mat[i][j]+=A(i,k)*B(k,j);
                }
            }
        }
        return *this;
            
    }

    T& det(){
        for(int i = 0; i<N; i++){
            for(int j = 0; j<M; j++){
                T result = m_mat[0][0]*m_mat[1][1]*m_mat[2][2]+m_mat[0][1]*m_mat[1][2]*m_mat[2][0]+
                        m_mat[0][2]*m_mat[1][0]*m_mat[2][1]-m_mat[0][2]*m_mat[1][1]*m_mat[2][0]-
                        m_mat[0][1]*m_mat[1][0]*m_mat[2][2]-m_mat[0][0]*m_mat[1][2]*m_mat[2][1];
                return result;
            } 
        }
        
    }



};



int main(){
    Matrix<int,3,3> A;
    Matrix<int,2,2> B;
    Matrix<int,2,2> C;

    A.Input();
    //A.Print();
    //B.Input();
    A.det();
    //B.Print();
    //C.Multiply(A, B);
    //A.Print();
    std::cout << A.det() << std::endl;
    //B.Print();
  
    return 0;
}