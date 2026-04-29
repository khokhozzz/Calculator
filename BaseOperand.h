#include <iostream>
#include "NumType.h"
#pragma once

// // #define ll long long int
// #define dd double
// // #define MAX_BASE 64
// #define MAX_CAL_LEN 1001

using namespace std;

class BsOp {
private:
    int __Mod(int a, int b) {
        return ((a % b) + b) % b;
    }
    int __Comp(const PreciseFloat &Num1, const PreciseFloat &Num2){
        if (Num1.Exp > Num2.Exp) return 1;
        if (Num1.Exp < Num2.Exp) return -1;
        for (int id = 0; id < MAX_BASE; id ++ ){
            if (Num1.Frac[id] > Num2.Frac[id]) return 1;
            if (Num1.Frac[id] < Num2.Frac[id]) return -1;
        }
        return 0;
    }
    void __Round(PreciseFloat Num, int Carry){
        if (!Num.LSD){
            Num.__ShR(1);
            Num.MSD = Carry;
            return;
        }

        int FuncCarry = 0;
        if (Num.Frac[MAX_BASE - 1] >= 5){
            FuncCarry = 1;
        }
        int id = MAX_BASE - 2;
        int Tmp;
        while(FuncCarry && id >= 0){
            Tmp = FuncCarry + Num.Frac[id];
            Num.Frac[id] += Tmp / 10;
            FuncCarry = Tmp % 10;
            id ++;
        }
        if (FuncCarry){

        }
        Num.__ShR(1);
        Num.MSD = Carry + FuncCarry;
    }

public:
    PreciseFloat Add(const PreciseFloat &Num1, const PreciseFloat &Num2){
        if (__Comp(Num1, Num2) == -1){
            return Add(Num2, Num1);
        }
        PreciseFloat Res;
        int Diff = Num1.Exp - Num2.Exp;
        int Carry = 0;
        if (Num2.Frac[MAX_BASE - Diff - 1] >= 5){
            Carry = 1;
        }
        int Temp;
        int id;
        for (id = MAX_BASE - 1; id >= Diff; id --){
            Temp = Num1.Frac[id] * Num1.Sign + (Num2.Frac[id - Diff] + Carry) * Num2.Sign;
            Res.Frac[id] = __Mod(Temp, 10);
            Carry = Temp / 10;
        }
        for (id; id >= 0; id --){
            Temp = Num1.Frac[id] * Num1.Sign + Carry * Num2.Sign;
            Res.Frac[id] = __Mod(Temp, 10);
            Carry = Temp / 10;
        }
        if (Carry != 0){
            __Round(Res, abs(Carry));
        }
        else if (!Res.MSD){
            Res.__ShL();
        }
        Res.Sign = Num1.Sign;
        Res.Exp += Num1.Exp;
        return Res;
    }
};