#include<iostream>
#include<fstream>
#include<thread>
#include<chrono>
using namespace std;

void get_array(char **a, int size, fstream &file){
    string temp;
    for(int i = 0; i < size; i++){
        getline(file,temp);
        for(int j = 0; j < size; j++){
            a[i][j] = temp[j];
        }
    }
    file.close();
}

void print_array(auto **a, int size){
    cout<<"Print array:"<<endl;
    int temp = size * size;
    for(int i = 0; i < size; i++){
        for(int j = 0; j < size; j++){
            if(a[i][j] == temp){
                cout<<"* ";
            }
            else{
                cout<<a[i][j]<<" ";
            }
            
        }
        cout<<endl;
    }
}


/*
2   3   4
1   x   5   position reference
0   7   6
*/

void checker(char **a, int size, int x, int y, int **int_board, int move){
    move++;
    int temp = size * size;
// #pragma omp parallel for 
    for(int position = 0; position<8; position++){
    switch (position)
    {
    case 0:
        if((0 <= x - 1) 
        && (size > y + 1) 
        && (a[y+1][x-1] == '.' || a[y+1][x-1] == 'E')
        ){
            if(move < int_board[y+1][x-1]){
                int_board[y+1][x-1] = move;
                checker(a, size, x-1, y+1, int_board, move);
            }
        }
        break;
    case 1:
        if((0 <= x-1) 
        && (a[y][x-1] == '.' || a[y][x-1] == 'E')
        ){
            if(move < int_board[y][x-1]){
                int_board[y][x-1] = move;

                checker(a, size, x-1, y, int_board, move);
            }
        }
        break;
    case 2:
        if((0 <= x-1) 
        && (0 <= y - 1) 
        && (a[y -1][x-1] == '.' || a[y-1][x-1] == 'E')
        ){
            if(move < int_board[y - 1][x-1]){
                int_board[y- 1][x-1] = move;
                checker(a, size, x-1, y-1, int_board, move);
            }
        }
        break;
    case 3:
        if((0 <= y - 1) 
        && (a[y-1][x] == '.' || a[y-1][x] == 'E')
        ){
            if(move < int_board[y-1][x]){
                int_board[y-1][x] = move;

                checker(a, size, x, y-1, int_board, move);
            }
        }
        break;
    case 4:
        if((size > x + 1) 
        && (0 <= y - 1) 
        && (a[y-1][x+1] == '.' || a[y-1][x+1] == 'E')
        ){
            if(move < int_board[y-1][x+1]){
                int_board[y-1][x+1] = move;

                checker(a, size, x+1, y-1, int_board, move);
            }
        }
        break;
    case 5:
        if((size  > x+ 1) 
        && (a[y][x+1] == '.' || a[y][x+1] == 'E')
        ){
            if(move < int_board[y][x+1]){
                int_board[y][x+1] = move;

                checker(a, size, x+1, y, int_board, move);
            }
        }
        break;
    case 6:
        if((size > x + 1) 
        && (size > y + 1) 
        && (a[y+ 1][x+1] == '.' || a[y+1][x+1] == 'E')
        ){
            if(move < int_board[y+1][x+1]){
                int_board[y+1][x+1] = move;
 
                checker(a, size, x+1, y+1, int_board, move);
            }
        }
        break;
    case 7:
        if((size > y + 1) 
        && (a[y+1][x] == '.' || a[y+1][x] == 'E')
        ){
            if(move < int_board[y+1][x]){
                int_board[y+1][x] = move;

                checker(a, size, x, y+1, int_board, move);
            }
        }
        break;
    default:
        break;
    }
    }
}

int solve(char **a, int size){
    int start[2] = {0, 0};
    int end[2] = {0,0};

    int **int_board;
    for(int i = 0; i < size; i++){
        int_board[i] = new int[size];
    }

    for(int i = 0; i < size; i++){
        for(int j = 0; j < size; j++){
            if(a[i][j] == 'S'){
                start[0] = j;
                start[1] = i;
            }
            if(a[i][j] == 'E'){
                end[0] = j;
                end[1] = i;
            }
        }
    }
    int temp = size * size;
    for(int i = 0; i < size; i++){
        for(int j = 0; j < size; j++){
            int_board[i][j] = temp;
        }
    }
    int_board[start[1]][start[0]] = 0;
    print_array(int_board, size);
    cout<<"Solve"<<endl;
    checker(a, size, start[0], start[1], int_board, 0);
    print_array(int_board, size);
    return int_board[end[1]][end[0]];
}

int main(){
    int size;
    fstream file("field.txt");
    string temp;
    getline(file,temp);
    size = stoi(temp);

    char **board;
    board = new char*[size];
    for(int i = 0; i < size; i++){
        board[i] = new char[size];
    }


 //   auto start_time 
 //   = chrono::high_resolution_clock::now();  
    get_array(board, size, file);
    print_array(board, size);
    cout<<endl<<solve(board, size);
 //   auto end_time 
 //   = chrono::high_resolution_clock::now(); 

 //   chrono::duration<double> serial_duration 
 //   = end_time - start_time; 

 //   cout<<"Time for 1 thread - " <<serial_duration.count();
    return 0;
}