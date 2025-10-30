#include<bits/stdc++.h>
using namespace std;

int count_bit(int n){
    int count=0;
    while(n){
        n>>=1;
        count++;
    }
    return count;
}
int count_set_bit(int n){
    int count_set_bit =0;
    while(n){
        if(n&1 ==1) 
            count_set_bit++;
        n>>=1;
    }
    return count_set_bit;
}

// Playing with ith bit:
int get_ith_bit(int n, int i){
    return(n & (1<<i) != 0);
}
int set_ith_bit(int n, int i){
    return(n | (1<<i));
}
int clear_ith_bit(int n , int i){
    int mask = ~(1<<i);
    return(n & mask);
}
int toggle_ith_bit(int n , int i){
    return(n ^ (1<<i));
}

/*
1. 
BITWISE OPERATOR: & | ^ ~ << >> 

2. 
For a 8 bit binary number 
MSB leftmost bit(7)
LSB rightmost bit(0)

3. 
IN SINGED VARIABLE:
if MSB == 0, number is +ve = calculate 
if MSB == 1, number is -ve = invert all bit, add 1, calculate, add negative sign 

4.
1 compliment : ~n 
2 compliment : ~n+1 = -n 

5.
X & (X-1)   Clears the lowest set bit
X & (-X)    Clears all bits except lowest set bit

X & ((1 << i) - 1) Clears all bits from MSB to ith bit
X & -(1 << i+1)    Clears all bits from LSB to ith bit

6.
X >> 1 Divide by 2 
X << 1 Multiply by 2 

7.
(X & 1) == 0 EVEN 
else ODD 

8. 
X^X = 0 

*/
