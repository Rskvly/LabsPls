#include<iostream>
using namespace std;
//lab 2_1
int check(int num, int div = 1, int count_div = 0) {
	if (div > num) {
		if (count_div == 2) {
			return true;
		}
		else {
			return false;
		}
	}
	else {
		if (num % div == 0) {
			count_div++;
		}
		return check(num, ++div, count_div);
	}
}

int main() {
	int n;
	cin >> n;
	(check(n) == 1) ? cout << "prime" : cout << "nonprime";
}
