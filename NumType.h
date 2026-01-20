#include <iostream>
#include <string.h>
#pragma once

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
    void __PrtInt(int Track0){
        for (int id = 0; id <= Track0; id++){
            cout << (int) Frac[id];
        }
        cout << "*10^" << Exp - Track0;
    }

    void __PrtFloat(int Track0){
        int IntPart = (Exp > 0 ? Exp : 0);
        for (int id = 0; id <= Exp; id ++){
            cout << (int) Frac[id];
        }
        cout << '.';
        for (int id = IntPart + 1; id <= Track0; id ++){
            cout << (int) Frac[id];
        }
        cout << "*10^" << (int) Exp;
    }

    friend class BsOp;

public:
    PreciseFloat(){
        Exp = 0;
        Frac = new char[MAX_BASE + 1];
        memset(Frac, 0, MAX_BASE + 1);
    }
    ~PreciseFloat(){
        delete[] Frac;
    }
    void StrToNum(string Inp, int st, int ed, int dot){
        int Sign = 1;
        int main_id = st;
        if (Inp[main_id] == '-'){
            Sign = -1;
            main_id ++;
        }
        // if dot = end + 1 => no dot
        while (Inp[main_id] == '0')
        {
            main_id ++;
        }
        if (main_id == dot){
            main_id ++;
        }
        //For the case: 0.0000001
        while (Inp[main_id] == '0'){
            Exp --;
            main_id ++;
            // dot = st;
        }
        if (dot < main_id){
            main_id --;
            dot = main_id;
            // main_id --;
        }
        for (int id = main_id + 1; id < dot; id ++){
            Frac[id - main_id] = Inp[id] - 48;
            Exp ++;
        }
        // Frac[0] = Sign * (Inp[st] - 48);
        for (int id = dot + 1; id <= ed; id ++){
            Frac[id - main_id - 1] = Inp[id] - 48;
        }
        if (Frac[0] == 0){
            if (Sign == -1){
            st ++;
            }
            Frac[0] = Sign * (int)(Inp[st] - 48);
        }
    }
    void PrintNum(){
        int Track0 = MAX_BASE;
        while (Track0 > 0 && !Frac[Track0])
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