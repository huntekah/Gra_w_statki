#include "gra.h"
#define POKAZ_PLANSZE_KOMPUTERA 1
const int MAX_ILOSC_PUNKTOW = 10000;
const int CENA_STATKU = 367;
const int CENA_KRATKI = 401;
// da danej liczby punktow  liczymy odpowiednie równanie liniowe 

gra::~gra()
{
	al_destroy_bitmap(tlo_gry);
	al_destroy_bitmap(tlo_zmiana_tury);
	al_destroy_event_queue(kolejka_eventow);
	al_destroy_font(czcionka);
}

gra::gra(int _rozmiar_planszy, bool _AI):
	rozmiar_planszy(_rozmiar_planszy),
	AI(_AI), 
	odczyt(0),
	AGraczA(_rozmiar_planszy, wspolrzedna((al_get_display_width(ekran) * ((double)3/29)),
		(al_get_display_width(ekran) * ((double)3 / 29))),0),
	BGraczA(_rozmiar_planszy, wspolrzedna((al_get_display_width(ekran) * ((double)16 / 29)),
		(al_get_display_width(ekran) * ((double)3 / 29))),1),/*1*/
	BGraczB(_rozmiar_planszy, wspolrzedna((al_get_display_width(ekran) * ((double)3 / 29)),
		(al_get_display_width(ekran) * ((double)3 / 29))),0),
	AGraczB(_rozmiar_planszy, wspolrzedna((al_get_display_width(ekran) * ((double)16 / 29)),
		(al_get_display_width(ekran) * ((double)3 / 29))), 1),
	p_zapisu( (al_get_display_width(ekran) * ((double)20 / 29)),
		(al_get_display_width(ekran) * ((double)14 / 29)),static_cast<std::string>("assets/zapisz_img.png"))
{
	al_install_mouse();
	al_init_primitives_addon();
	al_init_image_addon();
	al_init_font_addon();
	al_init_ttf_addon();


	szer_okna = al_get_display_width(al_get_current_display());
	wys_okna = al_get_display_height(al_get_current_display());

	ROZMIAR_CZCIONKI = (70 * szer_okna) / 1280;
	czcionka = al_load_ttf_font("assets/times.ttf", ROZMIAR_CZCIONKI, 0);

	al_set_target_backbuffer(ekran);

	tlo_gry = al_load_bitmap("assets/tlo_gry.png");
	tlo_zmiana_tury = al_load_bitmap("assets/zmiana_tury.png");
	al_draw_scaled_bitmap(tlo_gry, 0, 0, al_get_bitmap_width(tlo_gry), al_get_bitmap_height(tlo_gry), 0, 0, szer_okna, wys_okna, 0);
	

	kolejka_eventow = al_create_event_queue();
	if (!kolejka_eventow) {
		fprintf(stderr, "failed to create event_queue!\n");
		al_destroy_display(ekran);
		exit(-1);
	}
	al_register_event_source(kolejka_eventow, al_get_display_event_source(ekran));
	al_register_event_source(kolejka_eventow, al_get_mouse_event_source());

	
	al_flip_display();
	tura = 0;
}

void gra::zmiana_tury(std::string nazwa)
{
	bool temp = 1;
	al_draw_scaled_bitmap(tlo_zmiana_tury, 0, 0, al_get_bitmap_width(tlo_zmiana_tury), al_get_bitmap_height(tlo_zmiana_tury), 0, 0, szer_okna, wys_okna, 0);
	al_draw_text(czcionka, al_map_rgb(200, 200, 200), szer_okna/2,wys_okna/2 , ALLEGRO_ALIGN_CENTRE, nazwa.data());
	al_flip_display();
	al_flush_event_queue(kolejka_eventow);
	while(temp){
		al_wait_for_event(kolejka_eventow, &event);
		if (event.type == ALLEGRO_EVENT_DISPLAY_CLOSE)exit(0);
		else if (event.type == ALLEGRO_EVENT_MOUSE_BUTTON_DOWN) {
			temp = 0;
		}
	}
	tura++;
}

void gra::rozpocznij_gre_1vs1()
{
	if (!odczyt) {
		edytuj(1);
		zmiana_tury("klinkij by ustawic statki gracza B");
		al_draw_scaled_bitmap(tlo_gry, 0, 0, al_get_bitmap_width(tlo_gry), al_get_bitmap_height(tlo_gry), 0, 0, szer_okna, wys_okna, 0);
		al_flip_display();
		edytuj(0);
		tura++;
	}
	bool koniec=0;
	while (!koniec) {
		al_draw_scaled_bitmap(tlo_gry, 0, 0, al_get_bitmap_width(tlo_gry), al_get_bitmap_height(tlo_gry), 0, 0, szer_okna, wys_okna, 0);
		if (tura % 2 == 0) {// ruch gracza A
			if (AGraczA.koncz_gre()) { koniec = 1; 
			zmiana_tury("wygral gracz B");
			}
			if (!koniec) {
				zmiana_tury("ruch gracz A");
				ruch_gracz_A();
			}
		}
		else {				// ruch gracza B
			if (BGraczB.koncz_gre()){ koniec = 1;
			zmiana_tury("wygral gracz A");
			}
			if (!koniec) {
				zmiana_tury("ruch gracz B");
				ruch_gracz_B();
			}
		}
	}
}

void gra::rozpocznij_gre_1vsAI()
{
	if (!odczyt) {
		edytuj(1);
		zmiana_tury("Komputer ustawia swoje statki");
		al_draw_scaled_bitmap(tlo_gry, 0, 0, al_get_bitmap_width(tlo_gry), al_get_bitmap_height(tlo_gry), 0, 0, szer_okna, wys_okna, 0);
		al_flip_display();
		generuj_ai(); // generuje planszę dla naszego komputera
	}

	bool koniec = 0;
	while (!koniec) {
		al_draw_scaled_bitmap(tlo_gry, 0, 0, al_get_bitmap_width(tlo_gry), al_get_bitmap_height(tlo_gry), 0, 0, szer_okna, wys_okna, 0);
		//ruch gracza
			if (AGraczA.koncz_gre()) {
				koniec = 1;
				zmiana_tury("wygral komputer");
				break;
			}
			if (!koniec) {
				ruch_gracz_A();
			}

			//ruch komputera
			if (BGraczB.koncz_gre()) {
				koniec = 1;
				zmiana_tury("wygral gracz A");
				break;
			}
			if (!koniec) {
				ruch_AI();
			}
	}
}

void gra::edytuj(bool tura_A)
{
	statystyka moja_statystyka(wspolrzedna(szer_okna / 2, wys_okna / 20), "Pozostalo punktow:", szer_okna/64);
	statystyka cena_nowego(wspolrzedna(szer_okna / 2, 2*wys_okna / 20), "Cena nowego statku", szer_okna/85);
	statystyka cena_dobudowy(wspolrzedna(szer_okna / 2, 3*wys_okna / 20), "Cena dobudowy:", szer_okna/85);
	int ilosc_punktow = MAX_ILOSC_PUNKTOW;
	int zmien_podswietlenie = 0;
	int index_i;
	int index_j;
	if (tura_A) {
		al_flush_event_queue(kolejka_eventow);
		al_get_mouse_state(&myszka);
		int hover_i = myszka.x, hover_j = myszka.y;
		AGraczA.ktore_to_pole(&hover_i, &hover_j);
		while (ilosc_punktow>0) {
			al_draw_scaled_bitmap(tlo_gry, 0, 0, al_get_bitmap_width(tlo_gry), al_get_bitmap_height(tlo_gry), 0, 0, szer_okna, wys_okna, 0);
			moja_statystyka.wyswietl(ilosc_punktow);
			cena_nowego.wyswietl(CENA_KRATKI + CENA_STATKU);
			cena_dobudowy.wyswietl(CENA_KRATKI);
			AGraczA.narysuj();
			BGraczA.narysuj();
			if ((hover_i + 1) && (hover_j + 1)) {
				AGraczA.podswietl(hover_i, hover_j);
				AGraczA.wyglad[hover_i][hover_j].zaladuj_obrazek();
			}
			al_flip_display();

			al_wait_for_event(kolejka_eventow, &event);
			do {
				if (event.type == ALLEGRO_EVENT_DISPLAY_CLOSE)exit(0);
				else if (event.type == ALLEGRO_EVENT_MOUSE_BUTTON_DOWN) {
					index_i = event.mouse.x;
					index_j = event.mouse.y;
					int result=AGraczA.dodaj_statek(&index_i, &index_j);
					if(result) AGraczB.dodaj_statek_bez_zakazow(index_i, index_j,result-1);
					if (result >= 1)ilosc_punktow-=CENA_KRATKI;
					if (result == 2)ilosc_punktow-=CENA_STATKU;
					if (ilosc_punktow <= 0) break;
				}
				else if (event.type == ALLEGRO_EVENT_MOUSE_AXES) {
					hover_i = event.mouse.x;
					hover_j = event.mouse.y;
					AGraczA.ktore_to_pole(&hover_i, &hover_j);
				}
			} while (al_get_next_event(kolejka_eventow, &event));
		}

		AGraczA.oczysc_z_zakazow();
		al_draw_scaled_bitmap(tlo_gry, 0, 0, al_get_bitmap_width(tlo_gry), al_get_bitmap_height(tlo_gry), 0, 0, szer_okna, wys_okna, 0);
		AGraczA.narysuj();
		AGraczB.narysuj_i_wczytaj();
		al_flip_display();
	}
	else {
		al_flush_event_queue(kolejka_eventow);
		al_get_mouse_state(&myszka);
		int hover_i = myszka.x, hover_j = myszka.y;
		BGraczB.ktore_to_pole(&hover_i, &hover_j);
		while (ilosc_punktow>0) {
			al_draw_scaled_bitmap(tlo_gry, 0, 0, al_get_bitmap_width(tlo_gry), al_get_bitmap_height(tlo_gry), 0, 0, szer_okna, wys_okna, 0);
			moja_statystyka.wyswietl(ilosc_punktow);
			cena_nowego.wyswietl(CENA_KRATKI+CENA_STATKU);
			cena_dobudowy.wyswietl(CENA_KRATKI);
			BGraczB.narysuj();
			AGraczB.narysuj();
			if ((hover_i + 1) && (hover_j + 1)) {
				BGraczB.podswietl(hover_i, hover_j);
				BGraczB.wyglad[hover_i][hover_j].zaladuj_obrazek();
			}
			al_flip_display();

			al_wait_for_event(kolejka_eventow, &event);
			do {
				if (event.type == ALLEGRO_EVENT_DISPLAY_CLOSE)exit(0);
				else if (event.type == ALLEGRO_EVENT_MOUSE_BUTTON_DOWN) {
					index_i = event.mouse.x;
					index_j = event.mouse.y;
					int result = BGraczB.dodaj_statek(&index_i, &index_j);
					if (result) BGraczA.dodaj_statek_bez_zakazow(index_i, index_j, result - 1);
					if (result >= 1)ilosc_punktow-=CENA_KRATKI;
					if (result == 2)ilosc_punktow-=CENA_STATKU;
					if (ilosc_punktow <= 0) break;
				}
				else if (event.type == ALLEGRO_EVENT_MOUSE_AXES) {
					hover_i = event.mouse.x;
					hover_j = event.mouse.y;
					BGraczB.ktore_to_pole(&hover_i, &hover_j);
				}
			} while (al_get_next_event(kolejka_eventow, &event));
		}

		BGraczB.oczysc_z_zakazow();
		al_draw_scaled_bitmap(tlo_gry, 0, 0, al_get_bitmap_width(tlo_gry), al_get_bitmap_height(tlo_gry), 0, 0, szer_okna, wys_okna, 0);
		BGraczB.narysuj();
		BGraczA.narysuj();
		al_flip_display();
	}
}

void gra::ruch_gracz_A()
{
	statystyka statystyka_zywych(wspolrzedna(szer_okna / 5, 2 * wys_okna / 20), "Jednostek wroga:", szer_okna / 64);
	statystyka statystyka_trupow(wspolrzedna(szer_okna / 5, 3 * wys_okna / 20), "Pokonales juz:", szer_okna / 64);
	al_draw_scaled_bitmap(tlo_gry, 0, 0, al_get_bitmap_width(tlo_gry), al_get_bitmap_height(tlo_gry), 0, 0, szer_okna, wys_okna, 0);
	AGraczA.narysuj();
	BGraczA.narysuj();
	p_zapisu.narysuj_sie(ekran);
	al_flip_display();

	bool strzal = 1;
	al_flush_event_queue(kolejka_eventow);
	al_get_mouse_state(&myszka);
	int mouse_x = myszka.x;
	int mouse_y = myszka.y;

	while (strzal) {
		al_draw_scaled_bitmap(tlo_gry, 0, 0, al_get_bitmap_width(tlo_gry), al_get_bitmap_height(tlo_gry), 0, 0, szer_okna, wys_okna, 0);
		statystyka_zywych.wyswietl(BGraczB.zlicz_zywych());
		statystyka_trupow.wyswietl(BGraczB.zlicz_trupy());
		AGraczA.narysuj();
		BGraczA.narysuj();
		p_zapisu.narysuj_sie(ekran);
		if (p_zapisu.czy_to_przycisk(mouse_x, mouse_y)) p_zapisu.podswietl(al_map_rgb(255, 255, 255));
		else p_zapisu.podswietl(al_map_rgb(0, 0, 0));

		int hi = mouse_x, hj = mouse_y;
		BGraczA.ktore_to_pole(&hi, &hj);
		if ((hi + 1) && (hj + 1)) {
			BGraczA.podswietl(hi, hj);
			BGraczA.wyglad[hi][hj].zaladuj_obrazek();
		} else {
			hi = mouse_x; hj = mouse_y;
			AGraczA.ktore_to_pole(&hi, &hj);
			if ((hi + 1) && (hj + 1)) {
				AGraczA.podswietl(hi, hj);
				AGraczA.wyglad[hi][hj].zaladuj_obrazek();
			}
		}
		al_flip_display();

		al_wait_for_event(kolejka_eventow, &event);
		do {
			if (event.type == ALLEGRO_EVENT_DISPLAY_CLOSE) exit(0);
			else if (event.type == ALLEGRO_EVENT_MOUSE_AXES) {
				mouse_x = event.mouse.x;
				mouse_y = event.mouse.y;
			}
			else if (event.type == ALLEGRO_EVENT_MOUSE_BUTTON_DOWN) {
				int index_i = event.mouse.x;
				int index_j = event.mouse.y;
				if (p_zapisu.czy_to_przycisk(index_i, index_j)) zapisz_gre();
				int result = BGraczA.strzal(&index_i, &index_j);
				BGraczB.strzal_indeks(index_i, index_j);
				if (result == -1) {
					strzal = 0;
					break;
				}
				else if (strzal == 1) {
					if (BGraczB.koncz_gre()) {
						strzal = 0;
						break;
					}
				}
			}
		} while (al_get_next_event(kolejka_eventow, &event));
	}
	al_draw_scaled_bitmap(tlo_gry, 0, 0, al_get_bitmap_width(tlo_gry), al_get_bitmap_height(tlo_gry), 0, 0, szer_okna, wys_okna, 0);
	statystyka_zywych.wyswietl(BGraczB.zlicz_zywych());
	statystyka_trupow.wyswietl(BGraczB.zlicz_trupy());
	AGraczA.narysuj();
	BGraczA.narysuj();
	p_zapisu.narysuj_sie(ekran);
	al_flip_display();
	al_rest(0.15);

}

void gra::ruch_gracz_B()
{
	statystyka statystyka_zywych(wspolrzedna(szer_okna / 5, 2 * wys_okna / 20), "Jednostek wroga:", szer_okna / 64);
	statystyka statystyka_trupow(wspolrzedna(szer_okna / 5, 3 * wys_okna / 20), "Pokonales juz:", szer_okna / 64);
	al_draw_scaled_bitmap(tlo_gry, 0, 0, al_get_bitmap_width(tlo_gry), al_get_bitmap_height(tlo_gry), 0, 0, szer_okna, wys_okna, 0);
	BGraczB.narysuj();
	AGraczB.narysuj();
	p_zapisu.narysuj_sie(ekran);
	al_flip_display();

	bool strzal = 1;
	al_flush_event_queue(kolejka_eventow);
	al_get_mouse_state(&myszka);
	int mouse_x = myszka.x;
	int mouse_y = myszka.y;

	while (strzal) {
		al_draw_scaled_bitmap(tlo_gry, 0, 0, al_get_bitmap_width(tlo_gry), al_get_bitmap_height(tlo_gry), 0, 0, szer_okna, wys_okna, 0);
		statystyka_zywych.wyswietl(AGraczA.zlicz_zywych());
		statystyka_trupow.wyswietl(AGraczA.zlicz_trupy());
		BGraczB.narysuj();
		AGraczB.narysuj();
		p_zapisu.narysuj_sie(ekran);
		if (p_zapisu.czy_to_przycisk(mouse_x, mouse_y)) p_zapisu.podswietl(al_map_rgb(255, 255, 255));
		else p_zapisu.podswietl(al_map_rgb(0, 0, 0));

		int hi = mouse_x, hj = mouse_y;
		AGraczB.ktore_to_pole(&hi, &hj);
		if ((hi + 1) && (hj + 1)) {
			AGraczB.podswietl(hi, hj);
			AGraczB.wyglad[hi][hj].zaladuj_obrazek();
		} else {
			hi = mouse_x; hj = mouse_y;
			BGraczB.ktore_to_pole(&hi, &hj);
			if ((hi + 1) && (hj + 1)) {
				BGraczB.podswietl(hi, hj);
				BGraczB.wyglad[hi][hj].zaladuj_obrazek();
			}
		}
		al_flip_display();

		al_wait_for_event(kolejka_eventow, &event);
		do {
			if (event.type == ALLEGRO_EVENT_DISPLAY_CLOSE) exit(0);
			else if (event.type == ALLEGRO_EVENT_MOUSE_AXES) {
				mouse_x = event.mouse.x;
				mouse_y = event.mouse.y;
			}
			else if (event.type == ALLEGRO_EVENT_MOUSE_BUTTON_DOWN) {
				int index_i = event.mouse.x;
				int index_j = event.mouse.y;
				if (p_zapisu.czy_to_przycisk(index_i, index_j)) zapisz_gre();
				int result = AGraczB.strzal(&index_i, &index_j);
				AGraczA.strzal_indeks(index_i, index_j);
				if (result == -1) {
					strzal = 0;
					break;
				}
				else if (strzal == 1) {
					if (AGraczA.koncz_gre()) {
						strzal = 0;
						break;
					}
				}
			}
		} while (al_get_next_event(kolejka_eventow, &event));
	}
	al_draw_scaled_bitmap(tlo_gry, 0, 0, al_get_bitmap_width(tlo_gry), al_get_bitmap_height(tlo_gry), 0, 0, szer_okna, wys_okna, 0);
	statystyka_zywych.wyswietl(AGraczA.zlicz_zywych());
	statystyka_trupow.wyswietl(AGraczA.zlicz_trupy());
	BGraczB.narysuj();
	AGraczB.narysuj();
	p_zapisu.narysuj_sie(ekran);
	al_flip_display();
	al_rest(0.15);
}

void gra::ruch_AI()
{
	statystyka statystyka_zywych(wspolrzedna(szer_okna / 5, 2 * wys_okna / 20), "Zostalo do zabicia:", szer_okna / 64);
	statystyka statystyka_trupow(wspolrzedna(szer_okna / 5, 3 * wys_okna / 20), "Pokonalem juz:", szer_okna / 64);
	inicjalizuj(rozmiar_planszy);
	int strzal = 1;
	wspolrzedna result;
	while (strzal) {
		wpisz_plansze_do_ai();
		result = strzel_ai();
		int wynik = AGraczA.strzal_indeks(result.x, result.y);
		AGraczB.strzal_indeks(result.x, result.y);
		if (AGraczA.koncz_gre()){
			wynik = -1;
		}
		if (wynik != 0) {
			al_draw_scaled_bitmap(tlo_gry, 0, 0, al_get_bitmap_width(tlo_gry), al_get_bitmap_height(tlo_gry), 0, 0, szer_okna, wys_okna, 0);
			statystyka_zywych.wyswietl(AGraczA.zlicz_zywych());
			statystyka_trupow.wyswietl(AGraczA.zlicz_trupy());
			AGraczA.narysuj();
			BGraczA.narysuj();
			p_zapisu.narysuj_sie(ekran);
			al_flip_display();
			al_rest(0.15);
		}
		if (wynik == 0 || wynik == 1) strzal = 1;
		else strzal = 0;
	}
}

void gra::wpisz_plansze_do_ai()
{	// jest sens przepisywać tylko planszę A widzianą przez gracza B (AI)
	int _stan;
	for (int i = 0; i < rozmiar_planszy; i++) {
		for (int j = 0; j < rozmiar_planszy; j++) {
			_stan = AGraczB.wyglad[i][j].jaki_stan();
			wpisz_do_planszy_ai(wspolrzedna(i, j), _stan);
		}
	}
}

void gra::generuj_ai()
{
	srand(time(NULL));
	int ilosc_punktow = MAX_ILOSC_PUNKTOW;
	while (ilosc_punktow > 0) {
		int temp_x = rand() % szer_okna;
		int temp_y = rand() % wys_okna;
		int result = BGraczB.dodaj_statek(&temp_x, &temp_y);
		if (result) {
			BGraczA.dodaj_statek_bez_zakazow(temp_x, temp_y, result - 1);
			if (result >= 1) ilosc_punktow -= CENA_KRATKI;
			if (result == 2) ilosc_punktow -= CENA_STATKU;
#if (POKAZ_PLANSZE_KOMPUTERA==1)
			al_draw_scaled_bitmap(tlo_gry, 0, 0, al_get_bitmap_width(tlo_gry), al_get_bitmap_height(tlo_gry), 0, 0, szer_okna, wys_okna, 0);
			BGraczB.narysuj();
			BGraczA.narysuj();
			al_flip_display();
#endif
		}
	}
#if (POKAZ_PLANSZE_KOMPUTERA==1)
	al_rest(2);
#endif
}

bool gra::zapisz_gre()
{
	std::ofstream zapis;
	zapis.open("plik_zapisu.txt",(std::ios::out|std::ios::trunc)); //otwieramy plik w trybie do zapisu i czyścimy jego poprzednią zawartość;
	zapis << rozmiar_planszy<<"\n";
	zapis << AI << "\n";
	zapis << tura<<"\n";
	zapis << "\n";
	for (int i = 0; i < rozmiar_planszy; i++) {
		for (int j = 0; j < rozmiar_planszy; j++) {
			zapis << AGraczA.stan_do_zapisu(i, j);
			zapis << "\t";
		}
		zapis << "\n";
	}
	zapis << "\n";
	for (int i = 0; i < rozmiar_planszy; i++) {
		for (int j = 0; j < rozmiar_planszy; j++) {
			zapis << AGraczB.stan_do_zapisu(i, j);
			zapis << " " << AGraczB.wyglad[i][j].odkryte;
			zapis << "\t";
		}
		zapis << "\n";
	}
	zapis << "\n";
	for (int i = 0; i < rozmiar_planszy; i++) {
		for (int j = 0; j < rozmiar_planszy; j++) {
			zapis << BGraczB.stan_do_zapisu(i, j);
			zapis << "\t";
		}
		zapis << "\n";
	}
	zapis << "\n";
	for (int i = 0; i < rozmiar_planszy; i++) {
		for (int j = 0; j < rozmiar_planszy; j++) {
			zapis << BGraczA.stan_do_zapisu(i, j);
			zapis << " " << BGraczA.wyglad[i][j].odkryte;
			zapis << "\t";
		}
		zapis << "\n";
	}
	zapis.close();
	return false;
}

bool gra::wczytaj_gre(std::ifstream* ptr)
{
	int dana;
	int zaloga;
	int stan;
	bool odkryte;
	//kolejnosć plansz AA, AB 0/1, BB, BA 0/1
	*ptr >> tura;
	tura--;
	for (int i = 0; i < rozmiar_planszy; i++)
		for (int j = 0; j < rozmiar_planszy; j++) {
			*ptr >> dana;
			zaloga = odszyfruj_zaloge(dana);
			stan = odszyfruj_stan(dana);
			AGraczA.wpisz_kratke(i, j, stan, zaloga); //wpisz kratce i,j stan 'stan' i przypisz ją do załogi 'zaloga';
		}
	for (int i = 0; i < rozmiar_planszy; i++)
		for (int j = 0; j < rozmiar_planszy; j++) {
			*ptr >> dana;
			zaloga = odszyfruj_zaloge(dana);
			stan = odszyfruj_stan(dana);
			AGraczB.wpisz_kratke(i, j, stan, zaloga); //wpisz kratce i,j stan 'stan' i przypisz ją do załogi 'zaloga';
			*ptr >> odkryte;
			if (odkryte)AGraczB.wyglad[i][j].odkryj();
		}
	for (int i = 0; i < rozmiar_planszy; i++)
		for (int j = 0; j < rozmiar_planszy; j++) {
			*ptr >> dana;
			zaloga = odszyfruj_zaloge(dana);
			stan = odszyfruj_stan(dana);
			BGraczB.wpisz_kratke(i, j, stan, zaloga); //wpisz kratce i,j stan 'stan' i przypisz ją do załogi 'zaloga';
		}
	for (int i = 0; i < rozmiar_planszy; i++)
		for (int j = 0; j < rozmiar_planszy; j++) {
			*ptr >> dana;
			zaloga = odszyfruj_zaloge(dana);
			stan = odszyfruj_stan(dana);
			BGraczA.wpisz_kratke(i, j, stan, zaloga); //wpisz kratce i,j stan 'stan' i przypisz ją do załogi 'zaloga';
			*ptr >> odkryte;
			if (odkryte)BGraczA.wyglad[i][j].odkryj();
		}
	(*ptr).close();
	return false;
}
