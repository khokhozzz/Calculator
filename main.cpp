#include <bits/stdc++.h>

#define ll long long int
#define dd double
#define MAX_BASE 51
#define MAX_CAL_LEN 1001

const char NumAlp[12] = "1234567890.";
const char UpperAlp[27] = "ABCDEFGHIJKLMNOPQRSTUVWXYZ";
const char LowerAlp[27] = "abcdefghijklmnopqrstuvwxyz";
char Func[MAX_CAL_LEN];

using namespace std;

bool IsNumAlp(string TxtExpr, int Id){
    for (int i = 0; i < 11; i++){
        if (TxtExpr[Id] == NumAlp[i]){
            return 1;
        }
    }
    return 0;
}

dd TxtToNum(string TxtExpr, int St, int Ed, int Dot){ //Dot will be equal to Ed + 1 if the num is integer
    dd Num = 0;
    dd Pow10 = 1;
    for (int id = Dot - 1; id >= St; id--){
        Num += (TxtExpr[id] - 48) * Pow10;
        Pow10 *= 10;
    }
    if (Dot == Ed + 1) return Num;
    
    Pow10 = 0.1;
    for (int id = Dot + 1; id <= Ed; id ++){
        Num += (TxtExpr[id] - 48) * Pow10;
        Pow10 /= 10;
    }
    return Num;
}

dd BsCalculator(vector <dd> Num, vector <char> Op){
    dd Res = 0;
    dd TempRes = Num[0];
    int Id = 1;
    while (Op[Id] != '\0'){
        if (Op[Id - 1] == '+'){
            Res += TempRes;
            TempRes = 1;
        }
        if (Op[Id - 1] == '/'){
            TempRes /= Num[Id];
            Id += 1;
            continue;
        }
        TempRes *= Num[Id];
        Id += 1;
    }
    Res += TempRes;
    return Res;
}

void OpController(int Id, string &TxtExpr, int &OpId, vector<char> &Op){
    OpId ++;
    if (TxtExpr[Id] == '+' || TxtExpr[Id] == '*' || TxtExpr[Id] == '/'){
        Op[OpId] = TxtExpr[Id];
    }
    else if (TxtExpr[Id] == '-' ){
        Op[OpId] = '+';
    }
    else{
        Op[OpId] = '*';
    }
}

pair <dd, int> TxtToBsExpr (string TxtExpr, int St){
    vector <dd> Num(MAX_BASE);
    vector <char> Op(MAX_BASE);
    char NumSign = 1;

    int NumSt, NumEd, NumDot = -1;
    int OpId = - 1;
    int Id = St;

    dd Res;
    
    pair <dd, int> TmpRes; // first is Res, second is index
    while (TxtExpr[Id] != ')' && TxtExpr[Id] != '\0'){
        NumSt = Id;
        if (TxtExpr[Id] == '-') NumSign *= -1;
        while (IsNumAlp(TxtExpr, Id))
        {
            if (TxtExpr[Id] == '.') NumDot = Id;
            Id += 1;
        }


        if (NumSt != Id){
            if (NumDot == -1) NumDot = Id;
            OpController(Id, TxtExpr, OpId, Op);
            Num[OpId] = TxtToNum(TxtExpr, NumSt, Id - 1, NumDot) * NumSign;
            NumDot = -1;
            NumSign = 1;
            Id --;

        }
        else if (TxtExpr[Id] == '('){
            TmpRes = TxtToBsExpr(TxtExpr, Id + 1);
            Id = TmpRes.second;
            OpController(Id, TxtExpr, OpId, Op);
            Num[OpId] = TmpRes.first * NumSign;
            NumSign = 1;
            Id --;
        }

        Id += 1;
    }
    Op[OpId + 1] = '\0';
    Res = BsCalculator(Num, Op);
    return {Res, Id + 1};
}

int main(){
    string Inp;
    getline(cin, Inp);
    Inp += ')';
    pair <dd, int> Expr = TxtToBsExpr(Inp, 0);
    cout << Expr.first << endl;
}