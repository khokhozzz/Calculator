#include <iostream>

#define ll long long int
#define dd double
#define MAX_BASE 64
#define MAX_CAL_LEN 1001

using namespace std;

class PreciseFloat {
private:
    char Sign;
    char Exp;
    char Frac[MAX_BASE];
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
    void __ShR(char Num){
        for (int id = MAX_BASE - 2; id < 0; id++){
            Frac[id + 1] = Frac[id];
        }
        Frac[0] = Num;
    }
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