#include<stdio.h>
#include<string.h>

char data1[50] ;
char data2[50] ;

char data3[50] ;
int m = 0  ;

int l = 0  ;

void findsame()
{
	int len1 = strlen(data1) ;
	int len2 = strlen(data2) ;
	
	int m = 0 ;
	
	for (int i = 0 ; i < len1 ; i++){
		
		for (int j = 0 ; j < len2 ; j++){
			
			int k = 0;
			
			while (data1[i+k] == data2[j+k] && i + k < len1 && j + k < len2){
				k++ ;
			}
			if ( k > m) {
				l = i ;
				m = k ;
			}
		}
		
	}
	
	
	if (m == 0) printf("NONE") ;
	else {
		
		for (int i = l ; i <= l + m - 1 ; i++){
		printf("%c" , data1[i]) ;
	}
		
	}
	
}


int main()
{
	scanf ("%s %s" , &data1 , &data2) ;
	findsame() ;
	
	return 0 ;
}
