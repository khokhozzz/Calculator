#include <iostream>
#include "NumType.h"

// // #define ll long long int
// #define dd double
// // #define MAX_BASE 64
// #define MAX_CAL_LEN 1001

using namespace std;

class BsOp {
private:
    int Mod(int a, int b) {
        return ((a % b) + b) % b;
    }

public:
    PreciseFloat Add(const PreciseFloat &Num1, const PreciseFloat &Num2){
        if (Num1.Exp < Num2.Exp){
            return Add(Num2, Num1);
        }
        PreciseFloat Res;
        int Diff = Num1.Exp - Num2.Exp;
        int Carry = 0;
        if (Num2.Frac[MAX_BASE - Diff - 1] >= 5){
            Carry = 1;
        }
        int Temp;
        for (int id = MAX_BASE - 1; id >= Diff; id --){
            Temp = Num1.Frac[id] * Num1.Sign + (Num2.Frac[id - Diff] + Carry) * Num1.Sign;
            Res.Frac[id] = Mod(Temp, 10);
            Carry = Temp / 10;
        }
        return Res;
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