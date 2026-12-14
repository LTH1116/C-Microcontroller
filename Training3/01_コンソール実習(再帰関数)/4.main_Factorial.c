/* ŠKæŒvZƒvƒƒOƒ‰ƒ€ */

#include <stdio.h>

int Rec( int n ) {

    if ( n == 0 ) {    // 0! = 1‚È‚Ì‚Å
        return 1;
    }else {
        return n * Rec( n - 1 );
    }
}

int main ( void ) {
        int ans = Rec( 4 );		// 4‚ÌŠKæ‚ğ‹‚ß‚é
        printf( "%2d\n", ans ); 	// “š‚¦‚Í24
}

