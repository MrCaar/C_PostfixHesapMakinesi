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


int main()
{
	char ifade[UZUNLUK]; // ilk olarak islemleri alacak bir char dizisi tanimliyoruz.

	islemGirdisi(ifade,	UZUNLUK);
	printf("ifademiz:%s\n", ifade);
	return 0;
}
