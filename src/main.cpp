/*
Projekt stworzony na zajęcia z Programowania Obiektowo Orientowanego,
przez Mateusza Lewandowskiego (122599) i Krzysztofa Jurkiewicza (122546).
Gra jest grywalna dla różnych rozdzielczości,lecz projektowana była domyślnie pod rozdzielczość 1280x720, 
i wtedy działa najlepiej

Sztuczna inteligencja ustawia swoje statki na jednym, lub dwóch kratkach gdyż takie rozłożenie
zmusza gracza do większej losowości jego ruchów (osłabia przewagę człowieka, jaką jest intelekt).
Gracz dostaje fory w postaci 2-sekundowego udostępnienia mapy przeciwnika. 
Wprowadza to element pamięciowy do gry i nieznacznie zwiększa szanse gracza(człowieka) na wygraną.

Statki rysowane są "kratka pp kratce" dzięki czemu mogą przyjmować różne kształty.
maxymalna ilość statków i wykorzystanych kratek ograniczona jest ich kosztem oraz ilością punktów 
jakie możemy na nie wydać

*/
#include "driver.h"
int szer_okna = 1280;
int wys_okna = 720;
void zamknij_program();
void fgra_1_vs_1();
void fgra_1_vs_ai();
void fwczytaj();
#define ROZMIAR_PLANSZY_DEFINE 10

ALLEGRO_DISPLAY *ekran;
int main(int argc, char **argv)
{
	if (argc == 3) {
		int w = std::atoi(argv[1]);
		int h = std::atoi(argv[2]);
		if (w > 0 && h > 0) {
			szer_okna = w;
			wys_okna = h;
		}
	}

	if (!al_init()) {
		fprintf(stderr, "failed to initialize allegro!\n");
		return -1;
	}
	if (!al_filename_exists("assets/tlo_menu1.png")) {
		ALLEGRO_PATH *exe_dir = al_get_standard_path(ALLEGRO_EXENAME_PATH);
		al_set_path_filename(exe_dir, NULL);
		al_change_directory(al_path_cstr(exe_dir, ALLEGRO_NATIVE_PATH_SEP));
		al_destroy_path(exe_dir);
	}
	al_set_app_name("Gra w statki");
	al_init_image_addon();
	al_init_primitives_addon();
	al_init_font_addon();
	al_init_ttf_addon();
	al_install_keyboard();
	al_install_mouse();

	silnik(szer_okna, wys_okna);

	return 0;
}

void zamknij_program()
{
	exit(0);
}

void fgra_1_vs_1() {
	gra moja_gra(ROZMIAR_PLANSZY_DEFINE, 0);
	moja_gra.rozpocznij_gre_1vs1();
}
void fgra_1_vs_ai() {
	gra moja_gra(ROZMIAR_PLANSZY_DEFINE, 1);
	moja_gra.rozpocznij_gre_1vsAI();
}
void fwczytaj() {
	int rozmiar;
	bool ai;
	std::ifstream odczyt;
	std::ifstream* ptr;
	std::ifstream test("plik_zapisu.txt");
	if (test.good()) {
		test.close();
		odczyt.open("plik_zapisu.txt", std::ios_base::in);
		odczyt >> rozmiar;
		odczyt >> ai;
		ptr = &odczyt;
		gra moja_gra(rozmiar, ai);
		moja_gra.odczyt = 1;
		moja_gra.wczytaj_gre(ptr);
		if (ai)moja_gra.rozpocznij_gre_1vsAI();
		else moja_gra.rozpocznij_gre_1vs1();
	}
	test.close();
}