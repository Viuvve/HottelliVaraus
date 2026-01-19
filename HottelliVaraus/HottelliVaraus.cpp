//Ville Talja

#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
#include <cstdlib>
#include <ctime>
#include <sstream>
#include <limits>
#include <iomanip>

using namespace std;


//Vakiot

const int MAX_HUONELKM = 300;
const int MIN_HUONELKM = 40;
const int YH_HINTA = 100;
const int KH_HINTA = 150;


//varauksen rakenne

struct varaus {
	string nimi = "";
	int huoneNro = 0;
	int yot = 0;
	double hinta = 0.0;
	int varausnro = 0;
	bool vapaa = true;
};

//aliohjelmien prototyypit
void luoVaraus(vector<varaus>& huoneet);
bool HuoneenSaatavuus(const vector<varaus>& huoneet, int huoneNro);
void haeVaraus(const vector<varaus>& huoneet);
int tarkistaValinta(int min, int max);
string tarkistaNimi(string kehite);


int main() {

	srand((unsigned int)time(0));

	//arvotaan huoneiden määrä
	int huoneetyht = (MIN_HUONELKM / 2 + (rand() % (MAX_HUONELKM / 2 - MIN_HUONELKM / 2 + 1))) * 2;
	int yhlkm = huoneetyht / 2;
	int khlkm = huoneetyht / 2;
	int syote;


	vector<varaus> huoneet(huoneetyht);

	//määritellään huonetyyppien hinnat
	for (int x = 0; x < huoneetyht; x++) {
		huoneet[x].huoneNro = x + 1;

		if (x < yhlkm)
			huoneet[x].hinta = YH_HINTA;
		else
			huoneet[x].hinta = KH_HINTA;
	}

	//dynaaminen hotellin vapaat huoneet laskuri
	do {
		int vapaatYht = 0;
		int vapaatYH = 0;
		int vapaatKH = 0;

		for (int x = 0; x < (int)huoneet.size(); x++) {
			if (huoneet[x].vapaa) {
				vapaatYht++;
				if (huoneet[x].hinta == YH_HINTA) vapaatYH++;
				else vapaatKH++;
			}
		}

		//menu
		cout << "--------------------------------" << endl;
		cout << "Hotellin varausjarjestelma" << endl;
		cout << vapaatYht << " Vapaata huonetta, joista " << vapaatYH << " kpl 1 hengen huoneita ja " << vapaatKH << " kpl 2 hengen huoneita." << endl;
		cout << "--------------------------------\n" << endl;
		cout << "1. Luo uusi varaus" << endl;
		cout << "2. Hae varaus" << endl;
		cout << "3. Lopeta ohjelma" << endl;
		cout << "Syota kokonaisluku 1-3: ";

		// haetaan ali ohjelma joka suorittaa syötteen tarkastuksen
		syote = tarkistaValinta(1, 3);

		if (syote == 1) {
			luoVaraus(huoneet);
		}
		else if (syote == 2) {
			haeVaraus(huoneet);
		}
		else if (syote == 3) {
			cout << "--------------------------------" << endl;
			cout << "\nOhjelma sulkeutuu. Kiitos kaytosta!\n";
			cout << "\n--------------------------------" << endl;
			break;
		}
		else {
			cout << "Virheellinen valinta, yrita uudelleen.\n";
		}

	} while (syote != 3);

	return 0;
}


// tällä aliohjelmalla tarkistetaan että käyttäjän syöte on tietyltä väliltä
int tarkistaValinta(int min, int max) {
	int luku;
	while (true) {
		if (cin >> luku && luku >= min && luku <= max) {
			cin.ignore(numeric_limits<streamsize>::max(), '\n');
			return luku;
		}
		cout << "Virheellinen syote. Syotteen tulee olla kokonaisluku valilta " << min << "-" << max << ".\nYrita uudelleen: ";
		cin.clear();
		cin.ignore(numeric_limits<streamsize>::max(), '\n');

	}
}

//Tällä aliohjelmalla tarkistetaan että kun käyttäjä syöttä nimen että siinä ei ole numeroita ja että se on etu- sukunimi formaatissa. tähän käytin tekoälyä tukena
string tarkistaNimi(string kehite) {
	string nimi;
	while (true) {
		cout << kehite;
		getline(cin, nimi);

		bool sisaltaaNumeroita = any_of(nimi.begin(), nimi.end(), ::isdigit);


		size_t vali = nimi.find(' ');

		if (!nimi.empty() && vali != string::npos && vali > 0 && vali < nimi.length() - 1) {
			return nimi;
		}
		if(sisaltaaNumeroita)
		cout << "Virhe. Nimessa ei voi olla nuneroita\n";
		else
			cout << "Virheellinen syote. Varmista etta nimi on etunimi sukunimi formaatissa (Esim. Matti Meikalainen)\n";
	}
}

// tällä aliohjelmalla luodaan varaukset
void luoVaraus(vector<varaus>& huoneet) {
	string varaajanNimi;
	int tiettyHSyote;
	int montakoYota;
	int varattuIdx = -1;


	cout << "\n--------------------------------\n";
	cout << "\nUusi varaus\n";

	//kysytää käyttäjältä nimi jolle halutaan varaus tehdä ja kutsutaan aliohjelma tarkistamaan syöte
	varaajanNimi = tarkistaNimi("Syota nimi jolle haluat varauksen (muodossa: Etunimi Sukunimi): ");

	cout << "Varataan huonetta nimelle: " << varaajanNimi << endl;

	//kysytään käyttäjältä moneksiko yöksi hän haluaa huoneen varata ja kutsutaan aliohjelma tarkistamaan syöte
	cout << "\n--------------------------------\n" << endl;
	cout << "Kuinka moneksi yoksi haluat varata huoneen? ( 1 - 100 )  ";
	cout << "Valinta: ";
		
	montakoYota = tarkistaValinta(1, 100);
	cout << "Varataan huonetta " << montakoYota << " yoksi" << endl;

	//kysytään käyttäjältä haluaako hän jonkin tietyn huoneen ja kutsutaan aliohjelma tarkistamaan syöte
	cout << "\n--------------------------------\n" << endl;
	cout << "Haluatko varata jonkun tietyn huoneen? " << endl;
	cout << "1. Kylla " << endl;
	cout << "2. En " << endl;
	cout << "Syota kokonaisluku 1-2: ";

	tiettyHSyote = tarkistaValinta(1, 2);


	switch (tiettyHSyote) {

	case 1: {

		// ilmoitetaan käyttäjälle huoneidden tyypeistä, kysytään käyttäjää syöttämään haluttu huone ja kutsutaan aliohjelma tarkistamaan syöte
		int huoneNro;
		cout << "\n--------------------------------\n" << endl;
		cout << "Yhden hengen huoneet 1 - " << huoneet.size() / 2 << endl;
		cout << "Kahden hengen huoneet " << huoneet.size() / 2 + 1 << " - " << huoneet.size() << endl;
		cout << "Syota haluamasi huonenumero: ";

		huoneNro = tarkistaValinta(1, huoneet.size());

		// kutsutaan aliohjelmaa tarkistamaan onko huone vapaa
		if (HuoneenSaatavuus(huoneet, huoneNro)) {
			varattuIdx = huoneNro - 1;
		}
		else {
			cout << "\n--------------------------------\n" << endl;
			cout << "Huone on jo varattu tai sita ei ole olemassa.\n" << endl;
		}
		break;
	}

	case 2: {
		int huoneTyyppi;

		//kysytään käyttäjältä minkä tyypisen huoneen hän haluaa ja kutsutaan aliohjelma tarkistamaan syöte
		cout << "\n--------------------------------\n" << endl;
		cout << "Haluatko yhden vai kahden hengen huoneen?" << endl;
		cout << "1. Yhden hengen huone " << endl;
		cout << "2. Kahden hengen huone " << endl;
		cout << "Syota kokonaisluku 1-2: ";

		huoneTyyppi = tarkistaValinta(1, 2);

		cout << "Valitaan huone automaattisesti..." << endl;
		// koodi etsii halutun tyyppisen vapaan huoneen
		if (huoneTyyppi == 1) {
			for (int x = 0; x < (int)huoneet.size() / 2; x++) {
				if (huoneet[x].vapaa) {
					varattuIdx = x;
					break;
				}
			}
		}
		else {
			for (int x = (int)huoneet.size() / 2; x < (int)huoneet.size(); x++) {
				if (huoneet[x].vapaa) {
					varattuIdx = x;
					break;
				}
			}
		}


		if (varattuIdx == -1) {
			cout << "Valitettavasti hotelli on taysi." << endl;
		}
		break;
		cout << "Huoneenne on nro " << varattuIdx << endl;
	}
	}

	// luodaan varaus structiinilmoitetaan
	if (varattuIdx != -1) {
		huoneet[varattuIdx].nimi = varaajanNimi;
		huoneet[varattuIdx].vapaa = false;
		huoneet[varattuIdx].varausnro = rand() % 90000 + 10000;
		huoneet[varattuIdx].yot = montakoYota;

		//lasketaan alennus prosentti
		int ale = (rand() % 3) * 10;
		double loppusumma = (huoneet[varattuIdx].hinta * montakoYota) * (1.0 - ale / 100.0);
	cout << fixed << setprecision(2);

	//käyttäjälle varauksen tiedot ja loppu summa
		cout << "\n================================" << endl;
		cout << "       VARAUS VAHVISTETTU" << endl;
		cout << "================================" << endl;
		cout << "Asiakas:      " << huoneet[varattuIdx].nimi << endl;
		cout << "Huone nro:    " << huoneet[varattuIdx].huoneNro << endl;
		cout << "Yoita:        " << huoneet[varattuIdx].yot << " kpl" << endl;
		cout << "Varausnumero: " << huoneet[varattuIdx].varausnro << endl;
		cout << "Alennus:      " << ale << " %" << endl;
		cout << "--------------------------------" << endl;
		cout << "YHTEENSA:     " << loppusumma << " euroa" << endl;
		cout << "================================\n" << endl;
	}

}
//tarkistetaan huoneen saatavuus
bool HuoneenSaatavuus(const vector<varaus>& huoneet, int huoneNro) {

	int x = huoneNro - 1;

	if (x >= 0 && x < (int)huoneet.size()) {
		return huoneet[x].vapaa;
	}

	return false;
}

void haeVaraus(const vector<varaus>& huoneet) {
	int hakuTapa;
	bool loytyi = false;

	// kysytään käyttäjältä millä tapaa hän haluaa hakea varauksia ja kutsutaan aliohjelma tarkistamaan syöte
	cout << "\n--------------------------------\n" << endl;
	cout << "1. Hae nimella" << endl;
	cout << "2. Hae varausnumerolla" << endl;
	cout << "Valinta: ";

	hakuTapa = tarkistaValinta(1, 2);

	cout << "\n--------------------------------\n" << endl;


	if (hakuTapa == 1) {//kysytään käyttäjältä nimeä jolla varaus on ja kutsutaan aliohjelma tarkistamaan syöte
		string hakuNimi = tarkistaNimi("Syota varaajan nimi: ");
		cout << "\n--------------------------------\n" << endl;

		// muutetaan haetusta nimestä kaikki kirjaaimet pieneksi jotta sitä on myöhemmin helpompi verrata
		string hakuPieni = hakuNimi;
		transform(hakuPieni.begin(), hakuPieni.end(), hakuPieni.begin(), ::tolower);

		//haetaan varauksen tiedot ja tulostetaan ne käyttäjälle
		for (int x = 0; x < (int)huoneet.size(); x++) {

			// muutetaan tallennetusta nimestä kaikki kirjaaimet pieneksi
			string tallennettuPieni = huoneet[x].nimi;
			transform(tallennettuPieni.begin(), tallennettuPieni.end(), tallennettuPieni.begin(), ::tolower);

			//verrataan nimiä toisiinsa
			if (!huoneet[x].vapaa && tallennettuPieni == hakuPieni) {
				cout << "\n================================" << endl;
				cout << "          VARAUS LOYTYI" << endl;
				cout << "================================" << endl;
				cout << "Asiakas:      " << huoneet[x].nimi << endl;
				cout << "Huone nro:    " << huoneet[x].huoneNro << endl;
				cout << "Yoita:        " << huoneet[x].yot << " kpl" << endl;
				cout << "Varausnumero: " << huoneet[x].varausnro << endl;
				cout << "================================\n\n" << endl;
				loytyi = true;
			}
		}
	}
	else {
		int hakuNro;
		//kysytään käyttäjältä varausnumeroa jolla varaus on ja kutsutaan aliohjelma tarkistamaan syöte
		cout << "Syota varausnumero: ";
		cout << "\n--------------------------------\n" << endl;

		hakuNro = tarkistaValinta(10000, 99999);

		//haetaan varauksen tiedot ja tulostetaan ne käyttäjälle
		for (int x = 0; x < (int)huoneet.size(); x++) {
			if (!huoneet[x].vapaa && huoneet[x].varausnro == hakuNro) {
				cout << "\n================================" << endl;
				cout << "         VARAUS LOYTYI" << endl;
				cout << "================================" << endl;
				cout << "Asiakas:      " << huoneet[x].nimi << endl;
				cout << "Huone nro:    " << huoneet[x].huoneNro << endl;
				cout << "Yoita:        " << huoneet[x].yot << " kpl" << endl;
				cout << "Varausnumero: " << huoneet[x].varausnro << endl;
				cout << "================================\n\n" << endl;
				loytyi = true;
				break;
			}
		}
	}

	if (!loytyi) cout << "Varausta ei loytynyt.\n" << endl;
} 



/*
HARJOITUSTYÖN YHTEENVETO:

Pääohjelma: 
Ohjelma alkaa järjestelmän alustuksella, jossa määritetään vakiot ja arvotaan hotellin huonemäärä ja huoneille hinnat
Huoneden varaustietojen tallentamisessa käytin struckt pohjaista vectoria.
Sitten ohjelma näyttää käyttäjälle menun josta voi luoda varauksen, hakea varauksen tai sulkea ohjelman.

Aliohjelmat:
Aliohjelmat hoitavat Valinnan tarkastuksen, Nimen tarkastuksen, varauksen luonnin, huoneen saatavuuden tarkistamisen sekä varausten hakemisen

Ohjelman suunnittelussa on hyödynnetty tekoälyä apuna monimutkaisempien algoritmien ja virheen tarkistusten hahmottamisessa.
Ohjelman rakenne, logiikka, vakiot ja testaaminen on kuitenkin suoritettu ja testattu itse.

Tavoitteena arvosanana on ollut arvosana 4-5.
*/