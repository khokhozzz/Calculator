#include <iostream>
#include "NumType.h"

// // #define ll long long int
// #define dd double
// // #define MAX_BASE 64
// #define MAX_CAL_LEN 1001

using namespace std;

class BsOp {
public:
    PreciseFloat Add(const PreciseFloat &Num1, const PreciseFloat &Num2){
        PreciseFloat Res;
        
    }
};


int main(){
    PreciseFloat Num1;
    string Inp;
    getline(cin, Inp);
    int dot = 0;
    int l = Inp.length() - 1;
    while (Inp[dot] != '.' && dot <= l)
    {
        dot += 1;
    }
    // cout << Inp[3] - 48 << endl;
    Num1.StrToNum(Inp, 0, l, dot);
    Num1.PrintNum();
}