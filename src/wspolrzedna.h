#pragma once
// klasa będąca składnikiem wielu innych, pojawiająca się na każdym kroku w tym projekcie.
class wspolrzedna {
	public:
		int x;
		int y;
		wspolrzedna(int = 0, int = 0); //konstruktor
		// OPERATORY działań na współrzędnych
		wspolrzedna operator+(const wspolrzedna &druga) const;
		wspolrzedna operator-(const wspolrzedna &druga) const;
		void operator+=(const wspolrzedna& druga);
		void operator-=(const wspolrzedna& druga);
		bool operator==(const wspolrzedna& temp) const;
		wspolrzedna& operator=(const wspolrzedna&);
		wspolrzedna (const wspolrzedna&);
};

/* EXAMPLE
wspolrzedna A,C,D,E;
wspolrzedna B(3, 5);
A = B;    
B += A;
C = D + B;
E = C - D + A;
*/