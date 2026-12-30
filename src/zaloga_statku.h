#pragma once
#include "kratka.h"
#include <vector>
class zaloga_statku {
	//załoga opiekuje się statkiem
	// grupuje kratki w statek i informuje nas kiedy statek ginie;
	// niema sensu pamiętać jak dokładnie wygląda statek - od tego jest plansza!
	int hp;
	std::vector <kratka*> zaloga;
	void zatop();				// zmień wygląd całego statku na w pełni zatopiony
public:
	zaloga_statku(void);
	~zaloga_statku();
	void operator+=(kratka*);
	bool operator==(kratka);
	bool operator==(kratka*);
	void operator-=(kratka*);
	bool sprawdz_zniszczenia(); // true - niema zniszczeń. false - oberwaliśmy
	bool operator!();			// inny sposób sprawdzania zniszczeń
	int zwroc_hp() { return hp; };//hp zalogi
	int ile();					//rozmiar załogi
	kratka* zwroc_kratke(int);	//oddaje i-tą kratkę z kontenera
	bool zywy();				// sprawdzamy czy jakikakolwiek czesc statku jeszcze plywa; // 1 zywy 0 trup
};