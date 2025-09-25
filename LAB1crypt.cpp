#include <iostream>
#include <string>
#include <algorithm>
#include <cmath>
#include <vector>

using namespace std;

//Возведение числа в степень по модулю
long long vcvspm(long long a, long long x, long long c) {
    string binary = "";
    long long temp_x = x;

    while (temp_x > 0) {
        binary += to_string(temp_x % 2);
        temp_x /= 2;
    }
    reverse(binary.begin(), binary.end());

    long long r = 1;
    int length = binary.length();

    for (int i = 0; i < length; i++) {
        // Безопасное умножение по модулю
        r = (r * r) % c;
        
        if (binary[i] == '1') {
            r = (r * a) % c;
        }
    }
    
    return r;
}

//Обобщенный алгоритм Евклида
int OAE(int a, int b){

    if (b > a) {
        int t = a;
        a = b;
        b = t;
    }

    int U[] = { a, 1, 0 };
    int V[] = { b, 0, 1 };
    int  q;
    while (V[0] != 0) {
        q = U[0] / V[0];
        int T[] = {U[0] % V[0], U[1] - q * V[1], U[2] - q * V[2]};
        memcpy(U, V, sizeof(U));
        memcpy(V, T, sizeof(V));
    }

    return U[0];
}

//Решето Эратосфена
pair<vector<int>,vector<bool>> sieve(int n) {

    vector<bool> prime(n + 1, true);
    prime[0] = prime[1] = false;
    for (int p = 2; p * p <= n; p++) {
        if (prime[p] == true) {

            for (int i = p * p; i <= n; i += p)
                prime[i] = false;
        }
    }

    vector<int> res;
    for (int p = 2; p <= n; p++) {

        if (prime[p]) {
            res.push_back(p);
        }
    }
    return pair<vector<int>,vector<bool>>(res,prime);
}

//Нахождение чисел Софи Жермен
vector<long long> CSZH(int n) {
    vector<bool> prime = sieve(n).second;
    vector<long long> res;

    
    for (int p = 2; p <= n/2; ++p) {

        if (prime[p] && prime[2 * p + 1])
            res.push_back(p);
    }

    return res;
}

 void SDH(int Xa, int Xb, int n){
    vector <long long> res = CSZH(n * 2);
  
    long long i1 = rand() % size(res);
    long long i2 = rand() % size(res);
    long long g = res[i1];
    long long P = res[i2];

    while (!(1 < g  && g < P - 1) || vcvspm(g, (P - 1) / 2, P) == 1) {
        i1 = rand() % size(res);
        i2 = rand() % size(res);
        g = res[i1];
        P = res[i2];
    }
    long long Ya = vcvspm(g, Xa, P);
    long long Yb = vcvspm(g, Xb, P);
    long long Zab = vcvspm(Yb, Xa, P);
    long long Zba = vcvspm(Ya, Xb, P);
    cout << "Подходящее простое число: " << g << endl;
    cout << "Простое безопасное число: " << P << endl;
    cout << "Закрытый ключ первого пользователся: " << Xa << endl;
    cout << "Закрытый ключ второго пользователся: " << Xb << endl;
    cout << "Открытый ключ первого пользователся: " << Ya << endl;
    cout << "Открытый ключ первого пользователся: " << Yb << endl;
    cout << "Закрытый общий ключ первого пользователся: " << Zab << endl;
    cout << "Закрытый общий ключ второго пользователся: " << Zba << endl;
    
}



int main() {

    setlocale(LC_ALL, "rus");
    while (true) {

        system("cls");
        cout << ".....МЕНЮ ВЫБОРА....." << endl;
        cout << "1. Возведения числа в степень по модулю" << endl;
        cout << "2. Обобщенный алгоритм Евклида" << endl;
        cout << "3. Решето Эратосфена" << endl;
        cout << "4. Нахождение чисел Софи Жермен" << endl;
        cout << "5. Схема Диффи - Хеллмана" << endl;
        cout << "6. Выход" << "\n\nВведите:";

        int choise;
        cin >> choise;

        if (choise == 1) {
            int a, x, c;
            cout << "Введите число возводимое в степень: ";
            cin >> a;
            cout << "Введите степень числа, которое будем возводить в степень: ";
            cin >> x;
            cout << "Введите число по модулю которого мы будем вычислять: ";
            cin >> c;
            cout << "Результат: " << vcvspm(a,x,c) << endl;
            system("pause");
       
        }
        
        else if (choise == 2) {
            int a, b;
            cout << "Введите первое число" << endl;
            cin >> a;
            cout << "Введите второе число" << endl;
            cin >> b;
            cout << OAE(a,b) << endl;
            system("pause");
        }

        else if (choise == 3) {
            cout << "Введите предел решето Эратосфена" << endl;
            int n;
            cin >> n;
            vector<int> res = sieve(n).first;

            cout << size(res) << endl;

            system("pause");
        }  

        else if (choise == 4) {
            cout << "Введите предел чисел Софи Жермен" << endl;
            int n;
            cin >> n;
            vector<long long> res = CSZH(n*2);

            system("pause");
        }

        else if (choise == 5) {
            int Xa, Xb,n;
            cout << "Введите закрытый ключ первого пользователя" << endl;
            cin >> Xa;
            cout << "Введите закрытый ключ второго пользователя" << endl;
            cin >> Xb;
            cout << "Введите предел чисел Софи Жермен" << endl;
            cin >> n;
            SDH(Xa, Xb, n);
            system("pause");

        }

        else if (choise == 6) {
            break;
        }

    }


    return 0;
}