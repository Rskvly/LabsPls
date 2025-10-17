#include<iostream>

using namespace std;

int getmedian(int &n, int &left, int &right){
    if(n[left] > n[right] > n[(left)]){
        return n[left];
    }
    if(n[right] > n[left] > n[mid]){
        return n[right];
    }
    else{
        return n[mid];
    }
}
void sort3(int* n, int left, int right) {
    std::cout<<"1"<<endl;
    if (left >= right) return;
    
        int lt = left;         
        int gt = right;        
        int pivot = getmedian(n, lt, gt)
        int i = left + 1;
    
        while (i <= gt) {
            if (n[i] < pivot) {
                std::swap(n[lt], n[i]);
                lt++;
                i++;
            } else if (n[i] > pivot) {
                std::swap(n[i], n[gt]);
                gt--;
            } else {
                i++;
            }
        }
    
        // Теперь:
        // n[left .. lt-1] < pivot
        // n[lt .. gt] == pivot
        // n[gt+1 .. right] > pivot
    
        sort3(n, left, lt - 1);
        sort3(n, gt + 1, right);
}

int main() {
	int n; 
	cin >> n; 
	int* arr = new int[n];
	for (int i = 0; i < n; i++) {
		cin >> arr[i];
	}

	sort3(arr, 0, n-1);

	for (int i = 0; i < n; i++) {
		cout << arr[i];
	}

	delete [] arr; 
}