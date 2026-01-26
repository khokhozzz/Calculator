#include <iostream>
#include <string.h>
#pragma once

#define ll long long int
#define dd double
#define MSD Frac[0] //MSD = most significant digit
#define LSD Frac[MAX_BASE - 1] //LSD = least significant digit
#define MAX_BASE 64
#define MAX_CAL_LEN 1001

using namespace std;

class PreciseFloat {
private:
    char Sign;
    char Exp;
    char *Frac;
    void __ShL(){
        int ptr = 0;
        while (Frac[ptr] == 0)
        {
            ptr ++;
        }
        Exp -= ptr;
        for (int id = ptr; id < MAX_BASE; id++){
            Frac[id - ptr] = Frac[id];
        }
    }
    void __ShR(int Disp){
        // Having problem with rounding number when Shifting
        for (int id = MAX_BASE - Disp - 1; id < 0; id++){
            Frac[id + Disp] = Frac[id];
            Frac[id] = 0;
        }
        Exp += Disp;
    }
    void __PrtSign(){
        if (Sign == -1) cout << '-';
    }
    void __PrtInt(int Track0){
        __PrtSign();
        for (int id = 0; id <= Track0; id++){
            cout << (int) Frac[id];
        }
        cout << "*10^" << Exp - Track0;
    }

    void __PrtFloat(int Track0){
        __PrtSign();
        int IntPart = (Exp > 0 ? Exp : 0);
        int id;
        for (id = 0; id <= IntPart; id ++){
            cout << (int) Frac[id];
        }
        if (Track0 != 0){
            cout << '.';
        }
        for (id; id <= Track0; id ++){
            cout << (int) Frac[id];
        }
        if (Exp < 0){
            cout << "*10^" << (int) Exp;
        }
        else {
            cout << "*10^" << 0;
        }
    }

    friend class BsOp;

public:
    PreciseFloat(){
        Sign = 1;
        Exp = 0;
        Frac = new char[MAX_BASE];
        memset(Frac, 0, MAX_BASE);
    }
    ~PreciseFloat(){
        delete[] Frac;
    }
    //Copy Constructor: Copy toàn bộ dữ liệu của object (Deep Copy)
    PreciseFloat(const PreciseFloat &Other){
        this->Exp = Other.Exp;
        this->Sign = Other.Sign;
        this->Frac = new char[MAX_BASE];
        memcpy(this->Frac, Other.Frac, MAX_BASE);
    }
    //Move constructor
    PreciseFloat (PreciseFloat&& Other) noexcept {
        this->Exp = Other.Exp;
        this->Frac = Other.Frac;
        this->Sign = Other.Sign;

        Other.Frac = nullptr;
    }

    //Assignment Operator: Chạy khi dùng dấu =, như là A = B
    //Copy Assignment
    PreciseFloat& operator=(const PreciseFloat &Other){
        this->Exp = Other.Exp;
        this->Sign = Other.Sign;
        memcpy(this->Frac, Other.Frac, MAX_BASE);
        return *this;
    }
    //Move Assignment
    PreciseFloat& operator=(PreciseFloat &&Other){
        this->Exp = Other.Exp;
        this->Frac = Other.Frac;
        this->Sign = Other.Sign;

        Other.Frac = nullptr;
    }

    void StrToNum(string Inp, int st, int ed, int dot){
        int track_id = st;
        if (Inp[st] == '-'){
            st ++;
            Sign = -1;
        }
        while (Inp[st] == '0'){
            st ++;
        }
        int id;
        for (id = st; id < dot; id ++){
            Frac[id - st] = Inp[id] - 48;
        }
        int CntNumInFrac = id - st;
        Exp = CntNumInFrac - 1;
        id ++;
        if (!CntNumInFrac){
            while (Inp[id] == '0'){
                id ++;
                Exp --;
            }
        }
        for (id; id <= ed; id++){
            Frac[CntNumInFrac] = Inp[id] - 48;
            CntNumInFrac ++;
        }
    }
    void PrintNum(){
        int Track0 = MAX_BASE - 1;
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
