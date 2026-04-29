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

void xuatMang(auto arr[], int n) {
    for (int i = 0; i < n; i++) {
        cout << (int)arr[i] << ' ';
    }
    cout << endl;
}

class PreciseFloat {
private:
    char Sign;
    char Exp;
    char *Frac;
    char __Compare(const PreciseFloat &Other) const {
        if (Exp > Other.Exp) return 1;
        if (Exp < Other.Exp) return -1;
        for (int id = 0; id < MAX_BASE; id ++){
            if (Frac[id] > Other.Frac[id]) return 1;
            if (Frac[id] < Other.Frac[id]) return -1;
        }
        return 0;
    }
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
    char* __sumFrac(char* frac1, char* frac2, int left, int right) const{
        char* newFrac = new char[right - left + 1];
        char carry = 0;
        char tmp;
        for (int digit = right; digit > left; digit--){
            tmp = frac1[digit] + frac2[digit] + carry;
            newFrac[digit] = tmp % 10;
            carry = tmp / 10;
        }
        newFrac[0] = frac1[0] + frac2[0] + carry;
        return newFrac;
    }

    char* __subFrac(char* higherFrac, char* lowerFrac, int left, int right) const{
        char* newFrac = new char[right - left + 1];
        char carry = 0;
        char tmp;
        for (int digit = right; digit > left; digit--){
            tmp = 10 + higherFrac[digit] - lowerFrac[digit] - carry;
            newFrac[digit] = tmp % 10;
            carry = 1 - tmp / 10;
        }
        newFrac[0] = higherFrac[0] - lowerFrac[0] - carry;
        return newFrac;
    }

    char* __sumTwoHalf(char* frac, int left, int right) const{
        int half = (right - left + 1) / 2;
        char* sum = new char[half];
        memset(sum, 0, half);
        char tmp;
        char carry = 0;
        for (int digit = half - 1; digit > 0; digit--){
            tmp = frac[left + digit] + frac[right - half + digit + 1] + carry;
            sum[digit] = tmp % 10;
            carry = tmp / 10;
        }
        sum[0] = frac[left] + frac[left + half] + carry;
        return sum;
    }

    void __sumDiffSize(char* largeFrac, char* smallFrac, int bigSize, int smallSize, int exp) const{
        char tmp;
        char carry = 0;
        int digit;
        for (digit = 1; digit <= smallSize; digit ++){
            tmp = largeFrac[bigSize - digit - exp] + smallFrac[smallSize - digit] + carry;
            largeFrac[bigSize - digit - exp] = tmp % 10;
            carry = tmp / 10;
        }
        digit = bigSize - smallSize - exp - 1;
        while(digit > 0 && !carry){
            tmp = largeFrac[digit] + carry;
            largeFrac[digit] = tmp % 10;
            carry = tmp / 10;
            digit--;
        }
        largeFrac[0] += carry;
    }


    char* __sumProduct(char* src1, char* src2, int left, int right) const{
        int size = right - left + 1;
        char* frac1 = __sumTwoHalf(src1, left, right);
        char* frac2 = __sumTwoHalf(src2, left, right);
        // xuatMang(frac1, size/2);
        // xuatMang(frac2, size/2);
        char* newFrac = new char[size];
        memset(newFrac, 0, size);
        char* multiFrac, * sumFrac;
        char carry1, carry2;
        carry1 = frac1[0] / 10; carry2 = frac2[0] / 10;
        if (carry1){
            __sumDiffSize(newFrac, frac1, size, size / 2, size / 2);
        }
        xuatMang(newFrac, size);
        if (carry2){
            __sumDiffSize(newFrac, frac2, size, size / 2, size / 2);
        }
        // xuatMang(newFrac, size);
        if (carry1 && carry2) newFrac[0] += 10;
        multiFrac = __multiFrac(frac1, frac2, 0, size / 2 - 1);
        delete[] frac1, frac2;
        sumFrac = __sumFrac(newFrac, multiFrac, 0, size - 1);
        delete[]  newFrac, multiFrac;
        return sumFrac;
    }

    char* __multiFrac(char* src1, char* src2, int left, int right) const{
        if (right - left == 1){
            char* res = new char[4];
            memset(res, 0, 4);
            int tmp = (100 * (src1[left] * src2[left]) + 10 * (src1[left] * src2[right] + src1[right] * src2[left]) + src1[right] * src2[right]);
            char digit = 3;
            while (tmp !=0){
                res[digit] = tmp % 10;
                tmp /= 10;
                digit --;
            }
            return res;
        }
        int mid = (left + right) / 2;
        char* highProduct = __multiFrac(src1, src2, left, mid);
        char* lowProduct = __multiFrac(src1, src2, mid + 1, right);
        char* sumProduct = __sumProduct(src1, src2, left, right);
        int size = right - left + 1;
        // cout << "___________________________\n";
        // xuatMang(highProduct, size);
        // xuatMang(lowProduct, size);
        // xuatMang(sumProduct, size);
        char* res = new char[size * 2];
        memset(res, 0, size * 2);
        sumProduct = __subFrac(sumProduct, highProduct, 0, size - 1);
        sumProduct = __subFrac(sumProduct, lowProduct, 0, size - 1);
        __sumDiffSize(res, sumProduct, size * 2, size, size / 2);
        __sumDiffSize(res, highProduct, size * 2, size, size);
        __sumDiffSize(res, lowProduct, size * 2, size, 0);

        delete[] highProduct, lowProduct, sumProduct;
        
        // xuatMang(res, size * 2);

        return res;
    }

    PreciseFloat __multiply(const PreciseFloat &other) const{
        PreciseFloat NewFloat;
        NewFloat.Exp = this->Exp + other.Exp + 1;
        NewFloat.Sign = this->Sign * other.Sign;
        char* fracDoubleSize = __multiFrac(this->Frac, other.Frac, 0, MAX_BASE - 1);
        int firstDigit_id = 0;
        if (fracDoubleSize[0] == 0){
            firstDigit_id ++;
            NewFloat.Exp --;
        }
        char carry = 0;
        if (firstDigit_id < MAX_BASE) carry = (fracDoubleSize[firstDigit_id + MAX_BASE] <= 5 ? 0 : 1);
        for (char digit = firstDigit_id + MAX_BASE - 1; digit >= firstDigit_id; digit --){
            NewFloat.Frac[digit - firstDigit_id] = fracDoubleSize[digit];
        }
        delete[] fracDoubleSize;
        return NewFloat;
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
        if (this == &Other) return *this;
        this->Exp = Other.Exp;
        this->Frac = Other.Frac;
        this->Sign = Other.Sign;

        Other.Frac = nullptr;

        return *this;
    }
    PreciseFloat(const char* numStr){
        Frac = new char[MAX_BASE];
        memset(Frac, 0, MAX_BASE);
        int digit = 0;
        if (numStr[digit] == '-'){
            Sign = -1;
            digit ++;
        }
        else Sign = 1;
        int fracId = 0;
        int dotId = -1;
        int zeroBoundary = digit;
        char carry;
        while (numStr[zeroBoundary] == '0' || numStr[zeroBoundary] == '.')
        {
            if (numStr[zeroBoundary] == '.') dotId = zeroBoundary;
            zeroBoundary ++;
        }
        digit = zeroBoundary;
        while (numStr[digit] != '\0' && fracId < MAX_BASE){
            if (numStr[digit] == '.'){
                dotId = digit;
            }
            else{
                Frac[fracId] = numStr[digit] - '0';
                fracId ++;
            }
            digit++;
        }
        //integer
        if (dotId == -1){
            Exp = digit - zeroBoundary - 1;
        }
        //float
        else{
            Exp = dotId - zeroBoundary - (dotId <= zeroBoundary ? 0 : 1); // .xxx/0.xxx (.2/0.003234) and xxx.xxx (123.456)
        }
        //ASCII of '\0' is 0. Therefore we can consider it as 5 first digits
        if (fracId < MAX_BASE || numStr[digit] < '5'){
            return;
        }
        else carry = 1;
        char tmp;
        for (digit = MAX_BASE - 1; digit > 0; digit --){
            tmp = Frac[digit] + carry;
            Frac[digit - 1] += tmp % 10;
            carry = tmp / 10;
        }
        if (Frac[0] > 9){
            Frac[0] %= 10;
            Exp ++;
        }
    }
    
    PreciseFloat operator*(const PreciseFloat& other) const{
        PreciseFloat result = __multiply(other);
        return result;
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
