#include <iostream>
#include <stdio.h>
#define UZUNLUK 100 // char dizisinin boyutunu buradan degistirebiliriz.

void islemGirdisi(char ifade[], int boyut){
	printf("islem gir:");
	fgets(ifade, boyut, stdin);

	for (int i = 0; ifade[i] != '\0'; i++) {
		if (ifade[i] == '\n') { // enter'dan kaynaklanan '\n' karakterini \0 ile degistiriyoruz cunku tokanizasyon islemlerinde daha temiz bir sonuc elde etmek istiyorum.
			ifade[i] = '\0';
			break;
		}
	}
}


int ayristirma(char ifade[], char elemanlar[][20]) {
	int i = 0;
	int adet = 0;


	while (ifade[i] != '\0') {
		if (ifade[i] == ' ') {
			i++;
		}
		else if (ifade[i] >= '0' && ifade[i] <= '9') {
			int j = 0;
			while (ifade[i] >= '0' && ifade[i] <= '9') {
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

// sayiMi ve ifadeMi diye fonksiyonlar olusturulacak.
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


// stack icin olusturulan struct ve gerekli fonksionlar
struct stack {
	char veriler[UZUNLUK];
	int top;
};

void stackBelirle(struct stack* s) {
	s->top = -1;
}

int stackDurum(struct stack* s) {
	if (s->top == -1){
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


// queue icin gerekliler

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
	if(q->ilk == -1 && q->son == -1) {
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


	for (int i = 0; i<elemanSayisi; i++) {

		if (ifadeMi(elemanlar, i)) {
			while (stackDurum(s) == 0 && ifadeDegeri(stackPeek(s)) >= ifadeDegeri(elemanlar[i][0])) {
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
			}
		}
		else {
			printf("gecersiz ifade\n");
		}
	}
	while (stackDurum(s) == 0) {
		char gecici[2];
		gecici[0] = stackCikarma(s);
		gecici[1] = '\0';
		queueEkleme(q, gecici);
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
	for (int i = 0; metin[i] != '\0'; i++) {
		sonuc = sonuc * 10 + (metin[i] - '0');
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
		}
		else{
			switch (eleman[0]) {
			case '+':
				{
					double sayi2 = hesaplamaStackCikarma(&hs);
					double sayi1 = hesaplamaStackCikarma(&hs);
					hesaplamaStackEkleme(&hs, sayi1 + sayi2);
				}
				break;
			case '-':
				{
					double sayi2 = hesaplamaStackCikarma(&hs);
					double sayi1 = hesaplamaStackCikarma(&hs);
					hesaplamaStackEkleme(&hs, sayi1 - sayi2);
				}
				break;
			case '*':
				{
					double sayi2 = hesaplamaStackCikarma(&hs);
					double sayi1 = hesaplamaStackCikarma(&hs);
					hesaplamaStackEkleme(&hs, sayi1 * sayi2);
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
			}
			break;
			default:
				printf("Gecersiz operator: %c\n", eleman[0]);
				return 0;
			}
		}
	}
	return hesaplamaStackCikarma(&hs);
}

int main()
{
	/*
	char ifade[UZUNLUK]; // ilk olarak islemleri alacak bir char dizisi tanimliyoruz.
	char elemanlar[100][20];
		
	islemGirdisi(ifade,	UZUNLUK);
	printf("ifademiz:%s\n", ifade);
	int elemanSayisi = ayristirma(ifade, elemanlar);

	printf("\nelemanlar\n");
	for (int i = 0; i < elemanSayisi; i++) {
		printf("elemanlar[% d] = %s\n", i, elemanlar[i]);
	}

	struct stack s;
	stackBelirle(&s);
	
	for (int i = 0; i < elemanSayisi;i++) {
		stackEkleme(&s, elemanlar[i][0]);
		printf("stacke eklenen eleman: %c\n", elemanlar[i][0]);
	}
	for (int i = 0; i < elemanSayisi; i++) {
		printf("stackten cikan eleman: %c\n", stackCikarma(&s));
	}

	struct queue q;
	queueBelirle(&q);
	
	for (int i = 0; i < elemanSayisi; i++) {
		queueEkleme(&q, elemanlar[i]);
		printf("kuyruga eklenen eleman: %s\n", elemanlar[i]);
	}

	for (int i = 0; i < elemanSayisi; i++) {
		char cikanEleman[20];
		queueCikarma(&q, cikanEleman);
		printf("kuyruktan cikan eleman: %s\n", cikanEleman);
	}
	*/

	char ifade[UZUNLUK]; // ilk olarak islemleri alacak bir char dizisi tanimliyoruz.
	char elemanlar[100][20];
	islemGirdisi(ifade, UZUNLUK);
	int elemanSayisi = ayristirma(ifade, elemanlar);


	struct stack s;
	stackBelirle(&s);

	struct queue q;
	queueBelirle(&q);

	postfixDizme(elemanlar, elemanSayisi, &s, &q);

	printf("\nPostfix ciktisi: ");
	if (queueDurum(&q) == 0) {
		for (int i = q.ilk; i <= q.son; i++) {
			printf("%s ", q.veriler[i]);
		}
	}
	printf("\n");

	double sonuc = postfixHesapla(&q);
	printf("Sonuc: %.2f\n", sonuc);


	return 0;


}
