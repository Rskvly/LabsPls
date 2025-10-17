#include <iostream>
#define N_Max 1000
// 4 lab (bigInt)

/*class Test {
public:
    Test(const std::string& s) {
        std::cout << "String Ctor" << std::endl;
    }

};

int main() {
    Test t(0);
}*/

class BigInt {
    std::string m_value;
    unsigned short m_size = 0;

    public:
        std::string tostring() const {
            std::string result;
            for (int i = m_size - 1; i >= 0; i--) {
                result += static_cast<char>(m_value[i] + '0');
            }
            return result;
        }

        BigInt(const std::string& value) {
            std::cout << "Ctor" << std::endl;
            size_t len = value.length();
            for(int i = 0; i < N_Max; i++)
                m_value += '\0';
            for(int i = 0; i < len; i++)
                m_value[i] = value[len - i - 1] - '0';
            m_size = len;
        }

        BigInt& operator*=(const BigInt& other){
            BigInt result("0");
            for(BigInt i("0"); i < other; i++){
                result += *this;
            }
            *this = result;
            return *this;
        }

        BigInt(const BigInt& other) {
            std::cout << "Copy Ctor" << std::endl;
        }
        
        BigInt& operator+=(const BigInt& other){
            if(m_size < other.m_size)
                m_size=other.m_size;
            for(int i = 0; i < m_size; i++){
                m_value[i] += other.m_value[i];
                if(m_value[i] > 9) {
                    m_value[i] -= 10;
                    m_value[i+1]++;
                    if(i+1 == m_size)
                        m_size++;
                }
            }

            return *this;
        }

        BigInt operator+(const BigInt& other){
            BigInt result(*this);
            result += other;
            return result;
        }

        bool operator<(const BigInt& other) {
            if(m_size < other.m_size)
                return true;
            else if(m_size > other.m_size)
                return false;
            else {
                for(int i=m_size-1;i>=0;i--) {
                    if(m_value[i] < other.m_value[i])
                        return true;
                    else if(m_value[i] > other.m_value[i])
                        return false;
                }
                return false;
            }
        }

        bool operator>=(const BigInt& other){
            return !(*this < other);
        }

        bool operator==(const BigInt& other){
            if(m_size == other.m_size){
                for(int i=0;i <= m_size;i++) {
                    if(m_value[i] == other.m_value[i])
                        return true;
                }
            }
            return false;
        }

        bool operator!=(const BigInt& other){
            return !(*this == other);
        }

        BigInt operator++(int){
            BigInt result(*this);
            *this += BigInt("1");
            return result;
        }

        BigInt& operator++(){
            *this += BigInt("1");
            return *this;

        }

        BigInt operator*(BigInt other){
            BigInt result(*this);
            result *= other;
            return result;
        }

       // friend std::ostream& operator<<(std::ostream& out, const BigInt& other);
        //почему использовать друзей это плохо
};

std::istream& operator>>(std::istream& in, BigInt& x){  
    std::string s;
    in >> s;
    x = BigInt(s);
    return in;
}

std::ostream& operator<<(std::ostream& out, const BigInt& other) {
    out << other.tostring();
    return out;
}



int main()
{
    BigInt x("123123123123123123");
    //std::cin >> x;
    BigInt y("2");
    //BigInt z = x * y;

    x*=y;
    std::cout << x << std::endl;

    return 0;
}