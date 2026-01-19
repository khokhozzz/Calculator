#include <iostream>
<<<<<<< Updated upstream:NumType.cpp
=======
#include <string.h>
#pragma once
>>>>>>> Stashed changes:NumType.h

#define ll long long int
#define dd double
#define MSD Frac[0] //MSD = most significant digit
#define MAX_BASE 64
#define MAX_CAL_LEN 1001

using namespace std;

class PreciseFloat {
private:
    char Exp;
    char *Frac;
    void __ShL(){
        int ptr = 0;
        while (Frac[ptr] == 0)
        {
            ptr ++;
        }
        Exp -= ptr;
        for (int id = ptr; id <= MAX_BASE; id++){
            Frac[id - ptr] = Frac[id];
        }
    }
    void __ShR(char Num){
        for (int id = MAX_BASE - 2; id < 0; id++){
            Frac[id + 1] = Frac[id];
        }
        Frac[0] = Num;
    }
<<<<<<< Updated upstream:NumType.cpp
    friend class Calculator;

public:
    // PreciseFloat Sum(PreciseFloat Num1, PreciseFloat Num2){
    //     int ExpDif = Num1.Exp - Num2.Exp;
    //     PreciseFloat Res;
    //     if (ExpDif < 0){
    //         PreciseFloat Tmp;
    //         Tmp = Num1;
    //         Num1 = Num2;
    //         Num2 = Tmp;
    //         ExpDif = -ExpDif;
    //     }
    //     int Remainder;

    // }
};

int main(){

}
=======
    void __PrtInt(int Track0){
        for (int id = 0; id <= Track0; id++){
            cout << Frac[id];
        }
        cout << "*10^" << Exp - Track0;
    }

    void __PrtFloat(int Track0){
        for (int id = 0; id <= Exp; id ++){
            cout << Frac[id];
        }
        cout << '.';
        for (int id = Exp + 1; id <= Track0; id ++){
            cout << Frac[id];
        }
        cout << "*10^" << Exp - Track0;
    }

    friend class BsOp;

public:
    PreciseFloat(){
        Frac = new char [MAX_BASE + 1];
    }
    ~PreciseFloat(){
        delete[] Frac;
    }
    void StrToNum(string Inp, int st, int ed, int dot){
        // if dot = end => no dot
        while (Inp[st] == '0')
        {
            st += 1;
        }
        if (st == dot){
            dot = ed + 1;
        }
        //For the case: 0.0000001
        while (Inp[st] == '0'){
            Exp --;
            st += 1;
        }
        
        int Sign = 1;
        if (Inp[st] == '-'){
            Sign = -1;
            st += 1;
        }
        Frac[st] = Sign * (Inp[st] - 48); 
        for (int id = st; id < dot; id ++){
            Frac[id] = Inp[st] - 48;
        }
        for (int id = dot + 1; id <= ed; id ++){
            Frac[id] = Inp[st] - 48;
        }
        
    }
    void PrintNum(){
        int Track0 = MAX_BASE;
        while (Frac[Track0])
        {
            Track0 --;
        }
        if (Exp >=0 && Track0 <= Exp){
            __PrtInt(Track0);
        }
        else{
            __PrtFloat(Track0);
        }
    }
};
>>>>>>> Stashed changes:NumType.h
