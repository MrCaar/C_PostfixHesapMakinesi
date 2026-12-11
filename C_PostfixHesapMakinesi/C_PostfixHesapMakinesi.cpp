/* 2616002903 Nebi SEYYAR */
/*  PROGRAM HAKKINDA BILGILER
- Ondalikli sayilar icin, yerine.kullanilmasi gerekmektedir.
- Ekranda islemler kalabaliklastiktan sonra cls ile temizleyebilirsiniz.
- Programdan cikmak icin q veya Q tusuna basiniz.
*/

#include <stdio.h>
#include <stdlib.h>
#define UZUNLUK 100 // char dizisinin boyutunu buradan degistirebiliriz.
int hata = 0; // hata kontrolu icin global bir degisken olusturdum.

void islemGirdisi(char ifade[], int boyut) {
	printf("islem gir:");
	fgets(ifade, boyut, stdin);
	printf("--------------------------------------------------\n");

	for (int i = 0; ifade[i] != '\0'; i++) {
		if (ifade[i] == '\n') { // enter'dan kaynaklanan '\n' karakterini \0 ile degistiriyoruz cunku tokanizasyon islemlerinde daha temiz bir sonuc elde etmek istiyorum.
			ifade[i] = '\0';
			break;
		}
	}
}

// ayristirma fonksiyonu tokenizasyon islemi yapmaktadir. Fonksiyon, ifadenin her bir elemanini ayistirip elemanlar dizisini parca parca seklinda atmaktadir.
int ayristirma(char ifade[], char elemanlar[][20]) {
	int i = 0;
	int adet = 0;


	while (ifade[i] != '\0') {
		if (ifade[i] == ' ') {
			i++;
		}
		else if (ifade[i] >= '0' && ifade[i] <= '9') {
			int j = 0;
			// buradaki while'a almamizin sebebi birden fazla basamakli sayilari da birbirinden ayirmasin diye.
			while ((ifade[i] >= '0' && ifade[i] <= '9') || ifade[i] == '.') { // burada . nokta eklememin sebebi ondalikli sayilarida desteklemesi icin.
				elemanlar[adet][j] = ifade[i];
				i++;
				j++;
			}
			elemanlar[adet][j] = '\0';
			adet++;

		}
		else {
			elemanlar[adet][0] = ifade[i];
			elemanlar[adet][1] = '\0';
			adet++;
			i++;
		}
	}
	return adet;
}

// sayiMi ve ifadeMi seklinde olusturulan fonksiyonlar, ayristirilmis olan elemanlarin sayi mi yoksa operator mu oldugunu bize dondurecek.
int ifadeMi(char elemanlar[][20], int index) {
	char eleman = elemanlar[index][0];
	if (eleman == '+' || eleman == '-' || eleman == '*' || eleman == '/' || eleman == '^') {
		return 1;
	}
	return 0;
}

int sayiMi(char elemanlar[][20], int index) {
	char eleman = elemanlar[index][0]; // burada ilk indise bakmak yeterli cunku eger ilk basamak zaten sayiysa sonrasi da sayidir.
	if (eleman >= '0' && eleman <= '9') {
		return 1;
	}
	return 0;
}


// stack icin olusturulan struct ve gerekli fonksionlar, bu fonks sayesinde karsilastirma ekleme ve cikarma islemlerini yapabilecegiz.
struct stack {
	char veriler[UZUNLUK];
	int top;
};

void stackBelirle(struct stack* s) {
	s->top = -1;
}

int stackDurum(struct stack* s) {
	if (s->top == -1) {
		return 1;
	}
	return 0;
}

// bunu eklemek lazim cunku ekelme yaparken bi sorgu yapmamiz lazim.
int stackPeek(struct stack* s) {
	if (stackDurum(s)) {
		printf("stack bos eleman yok. \n");
		return -1;
	}
	int peekEleman = s->veriler[s->top];
	return peekEleman;
}

void stackEkleme(struct stack* s, char eleman) {
	if (s->top == UZUNLUK - 1) {
		printf("Stack doldu, daha ekleme yapamazsin.\n");
		return;
	}
	s->top++;
	s->veriler[s->top] = eleman;
}

char stackCikarma(struct stack* s) {
	if (stackDurum(s)) {
		printf("stackte cikartilacak eleman yok.\n");
		return '\0';
	}
	char cikanEleman = s->veriler[s->top];
	s->top--;
	return cikanEleman;
}


// queue icin gerekliler, queue genellikle sayilarin tutulmasi icin kullanilacak bolum.

struct queue {
	char veriler[UZUNLUK][20];
	int ilk;
	int son;
};

void queueBelirle(struct queue* q) {
	q->ilk = -1;
	q->son = -1;
}

int queueDurum(struct queue* q) {
	if (q->ilk == -1 && q->son == -1) {
		return 1;
	}
	return 0;
}

void queueEkleme(struct queue* q, char eleman[20]) {
	if (q->son == UZUNLUK - 1) {
		printf("Kuyruk zaten dolu\n");
		return;
	}
	if (q->ilk == -1) {
		q->ilk = 0;
	}
	q->son++;

	int i = 0;
	for (i = 0; eleman[i] != '\0';i++) {
		q->veriler[q->son][i] = eleman[i];
	}
	q->veriler[q->son][i] = '\0';
}

void queueCikarma(struct queue* q, char cikanEleman[]) {
	if (queueDurum(q)) {
		printf("kuyurk bos");
		return;
	}
	int i = 0;
	for (i; q->veriler[q->ilk][i] != '\0'; i++) {
		cikanEleman[i] = q->veriler[q->ilk][i];
	}
	cikanEleman[i] = '\0';

	q->ilk++;

	if (q->ilk > q->son) {
		q->ilk = -1;
		q->son = -1;
	}
}

// ifadelere deger atama islemleri bu fonksda.
// postfix dizme islemlerin sonucunda parantezler bulunmuyor, ondan dolayi ona deger vermedik.

int ifadeDegeri(char op) {
	int deger = 0;
	if (op == '+' || op == '-') {
		deger = 1;
	}
	else if (op == '*' || op == '/') {
		deger = 2;
	}
	else if (op == '^') {
		deger = 3;
	}
	return deger;
}

// stack ve queue eklemler yapilacak bolum.

void postfixDizme(char elemanlar[][20], int elemanSayisi, struct stack* s, struct queue* q) {

	int i = 0;

	if (elemanSayisi == 0) {
		hata = 1;
		return;
	}
	if (ifadeMi(elemanlar, 0) || ifadeMi(elemanlar, elemanSayisi - 1)) {
		printf("Hata: Ifade operator ile baslayamaz veya bitemez.\n");
		hata = 1;
		return;
	}

	for (int i = 0; i < elemanSayisi; i++) {

		if (ifadeMi(elemanlar, i)) {
			if (i + 1 < elemanSayisi && ifadeMi(elemanlar, i + 1)) {
				printf("Hata: Ardisik operator kullanimi.\n");
				hata = 1;
				return;
			}
			while (stackDurum(s) == 0 && ((elemanlar[i][0] != '^' && ifadeDegeri(stackPeek(s)) >= ifadeDegeri(elemanlar[i][0])) ||
				(elemanlar[i][0] == '^' && ifadeDegeri(stackPeek(s)) > ifadeDegeri(elemanlar[i][0])))) { // ussun ussu dogru alinmasi icin.
				char gecici[2];
				gecici[0] = stackCikarma(s);
				gecici[1] = '\0';
				queueEkleme(q, gecici);
			}
			stackEkleme(s, elemanlar[i][0]);
		}
		else if (sayiMi(elemanlar, i)) {
			queueEkleme(q, elemanlar[i]);
		}
		else if (elemanlar[i][0] == '(') {
			stackEkleme(s, elemanlar[i][0]);
		}
		else if (elemanlar[i][0] == ')') {
			while (stackDurum(s) == 0 && stackPeek(s) != '(') {
				char gecici[2];
				gecici[0] = stackCikarma(s);
				gecici[1] = '\0';
				queueEkleme(q, gecici);
			}
			if (stackDurum(s) == 0 && stackPeek(s) == '(') {
				stackCikarma(s);
			}
			else {
				printf("gecersiz ifade\n");
				hata = 1;
				return;
			}
		}
		else {
			printf("gecersiz ifade\n");
			hata = 1;
			return;
		}

		printf("> Ifade : %s -> Queue: ", elemanlar[i]);
		if (queueDurum(q) == 0) {
			for (int k = q->ilk; k <= q->son; k++) {
				printf("%s", q->veriler[k]);
				if (k < q->son) printf(", ");
			}
		}
		printf("\n");
	}
	while (stackDurum(s) == 0) {
		if (stackPeek(s) == '(') {
			printf("Hata: Kapanmamis parantez var.\n");
			hata = 1;
			return;
		}
		char gecici[2];
		gecici[0] = stackCikarma(s);
		gecici[1] = '\0';
		queueEkleme(q, gecici);

		printf("> Stack Bosalt -> Queue: ");
		if (queueDurum(q) == 0) {
			for (int k = q->ilk; k <= q->son; k++) {
				printf("%s", q->veriler[k]);
				if (k < q->son) printf(", ");
			}
		}
		printf("\n");
	}
}

// hesaplama icin stack olusturdum.
struct hesaplamaStack {
	double veriler[UZUNLUK];
	int top;
};

void hesaplamaStackBelirle(struct hesaplamaStack* hs) {
	hs->top = -1;
}

void hesaplamaStackEkleme(struct hesaplamaStack* hs, double eleman) {
	if (hs->top == UZUNLUK - 1) {
		printf("Hesaplama stacki doldu, daha ekleme yapamazsin.\n");
		return;
	}
	hs->top++;
	hs->veriler[hs->top] = eleman;
}

double hesaplamaStackCikarma(struct hesaplamaStack* hs) {
	if (hs->top == -1) {
		printf("Hesaplama stackinde cikartilacak eleman yok.\n");
		return 0;
	}
	double cikanEleman = hs->veriler[hs->top];
	hs->top--;
	return cikanEleman;
}

double ifadetoInt(char metin[]) {
	double sonuc = 0;
	double ondalik = 0.1;
	int noktaVar = 0;

	for (int i = 0; metin[i] != '\0'; i++) {
		if (metin[i] == '.') {
			noktaVar = 1;
		}
		else if (noktaVar == 0) {
			sonuc = sonuc * 10 + (metin[i] - '0');
		}
		else {
			sonuc = sonuc + (metin[i] - '0') * ondalik;
			ondalik = ondalik * 0.1;
		}
	}
	return sonuc;
}


double postfixHesapla(struct queue* q) {
	struct hesaplamaStack hs;
	hesaplamaStackBelirle(&hs);

	while (queueDurum(q) == 0) {
		char eleman[20];
		queueCikarma(q, eleman);
		if (eleman[0] >= '0' && eleman[0] <= '9') {
			double hesaplananSayi = ifadetoInt(eleman);
			hesaplamaStackEkleme(&hs, hesaplananSayi);
			printf("> Ifade : %s -> Stack: ", eleman);
			for (int k = 0; k <= hs.top; k++) {
				printf("%.2f", hs.veriler[k]); // 2f yazmasinin sebebi ondalikli sayilari 2 basamakli gostermek icin.
				if (k < hs.top) printf(", ");
			}
			printf("\n");
		}
		else {
			switch (eleman[0]) {
			case '+':
			{
				double sayi2 = hesaplamaStackCikarma(&hs);
				double sayi1 = hesaplamaStackCikarma(&hs);
				hesaplamaStackEkleme(&hs, sayi1 + sayi2);
				printf("> Ifade : + -> %.2f + %.2f = %.2f", sayi1, sayi2, sayi1 + sayi2);
			}
			break;
			case '-':
			{
				double sayi2 = hesaplamaStackCikarma(&hs);
				double sayi1 = hesaplamaStackCikarma(&hs);
				hesaplamaStackEkleme(&hs, sayi1 - sayi2);
				printf("> Ifade : - -> %.2f - %.2f = %.2f", sayi1, sayi2, sayi1 - sayi2);
			}
			break;
			case '*':
			{
				double sayi2 = hesaplamaStackCikarma(&hs);
				double sayi1 = hesaplamaStackCikarma(&hs);
				hesaplamaStackEkleme(&hs, sayi1 * sayi2);
				printf("> Ifade	: * -> %.2f * %.2f = %.2f", sayi1, sayi2, sayi1 * sayi2);
			}
			break;
			case '/':
			{
				double sayi2 = hesaplamaStackCikarma(&hs);
				double sayi1 = hesaplamaStackCikarma(&hs);
				if (sayi2 == 0) {
					printf("Hata: Sifira bolme hatasi.\n");
					return 0;
				}
				hesaplamaStackEkleme(&hs, sayi1 / sayi2);
				printf("> Ifade : / -> %.2f / %.2f = %.2f", sayi1, sayi2, sayi1 / sayi2);
			}
			break;
			case '^':
			{
				double sayi2 = hesaplamaStackCikarma(&hs);
				double sayi1 = hesaplamaStackCikarma(&hs);
				double sonuc = 1;
				for (int i = 0; i < sayi2; i++) {
					sonuc *= sayi1;
				}
				hesaplamaStackEkleme(&hs, sonuc);
				printf("> Ifade : ^ -> %.2f ^ %.2f = %.2f", sayi1, sayi2, sonuc);
			}
			break;
			default:
				printf("Gecersiz operator: %c\n", eleman[0]);
				return 0;
			}
			printf(" | Stack:");
			for (int k = 0; k <= hs.top; k++) {
				printf("%.2f", hs.veriler[k]);
				if (k < hs.top) printf(", ");
			}
			printf("\n");
		}
	}
	return hesaplamaStackCikarma(&hs);
}

int main()
{

	char ifade[UZUNLUK]; // ilk olarak islemleri alacak bir char dizisi tanimliyoruz.
	char elemanlar[100][20];

	struct stack s;
	struct queue q;

	// q girilene kadar ayni program calismaya devam edecek.
	while (1) {
		islemGirdisi(ifade, UZUNLUK);

		if ((ifade[0] == 'q' && ifade[1] == '\0') || (ifade[0] == 'Q' && ifade[1] == '\0')) {
			break;
		}
		else if (ifade[0] == 'c' && ifade[1] == 'l' && ifade[2] == 's') {
			system("cls"); // karmasikligi temizlemek icin.
			continue;
		}

		stackBelirle(&s);
		queueBelirle(&q);

		int elemanSayisi = ayristirma(ifade, elemanlar);


		postfixDizme(elemanlar, elemanSayisi, &s, &q);

		printf("\n--------------------------------------------------");
		printf("\nPostfix ciktisi: ");
		if (queueDurum(&q) == 0) {
			for (int i = q.ilk; i <= q.son; i++) {
				printf("%s ", q.veriler[i]);
			}
		}
		printf("\n--------------------------------------------------\n");
		printf("\n");

		double sonuc = postfixHesapla(&q);
		printf("Sonuc: %.2f\n", sonuc);
		printf("--------------------------------------------------\n\n");



	}

	return 0;


}