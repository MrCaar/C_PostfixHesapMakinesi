#include <iostream>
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
			ifade[i]++;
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




int main()
{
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

	
	return 0;


}
