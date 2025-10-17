#include<iostream>
#include<cmath>
using namespace std;
// 3 lab
class Tetra{
    private:
    float line,volume,s = 0;
    public:
    float s_f(){
         s = static_cast<float>( line *  line * sqrt(3));
        return  s;
    }
    float volume_f(){
         volume = static_cast<float>((sqrt(2) * pow( line, 3)) / 12);
        return  volume;
    }
    void get_line() {
        float a;
        cout << "Введите размер линии: ";
        cin >> a;
        while (a <= 0) {
            cout << "Ошибка! Введите размер линии: ";
            cin >> a;
        }
         line = a;
    }
};

int main(){
    setlocale(LC_ALL, "Russian");
    Tetra a;
    a.get_line();
    cout<<"Surface: "<<a.s_f()<<endl<<"Volume: " << a.volume_f();
    return 0;
}

//C-style cast сделать безопаснее + 
//Проверить площадь поверхности +
//Добавить принцип инкапсуляции +