#include<iostream>
using namespace std;

int main()
{
    int array[4][5] = {0};
    int x = 1;

    // first row fill
    for(int j = 0; j < 5; j++)
    {
        array[0][j] = x++;
    }

    // last column fill
    for(int i = 1; i < 4; i++)
    {
        array[i][4] = x++;
    }

    for(int n = 3 ; n >= 0 ; n--){
        array[3][n] = x++;
    }

    for(int i = 2 ; i> 0 ; i--){
        array[i][0] = x++;
    }

    for(int n = 1  ; n <4 ; n++){
        array[1][n] = x++;
    }
    for(int n = 3  ; n > 0 ; n--){
        array[2][n] = x++;
    }

    // print full array
    for(int i = 0; i < 4; i++)
    {
        for(int j = 0; j < 5; j++)
        {
            if(array[i][j] == 0)
                cout << "    ";
            else
                cout << array[i][j] << "   ";
        }
        cout << endl;
    }
}