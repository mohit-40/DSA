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

// Direct XOR of all numbers from 1 to n
int computeXOR(int n)
{
    if (n % 4 == 0)
        return n;
    if (n % 4 == 1)
        return 1;
    if (n % 4 == 2)
        return n + 1;
    else
        return 0;
}

//Function to check if n is power of 2
bool isPowerOfTwo(int n)
{
    if(n ==0) return false;
    if(n & (n - 1) ==0) return false;
    return true;
}

// Playing with ith bit:
void bit(int n, int i){

    //get_ith_bit
    int bit_i = (n >> i) & 1;

    //toggle_ith_bit
    n = n ^ (1<<i);

    //set_ith_bit
    n = n | (1<<i);

    //clear_ith_bit
    int mask = ~(1<<i);
    n= n & mask;
}



/*
1. 
BINARY NUMBER: 
0   0  1  1  0 0 1 1    BINARY NUM 
128 64 32 16 8 4 2 1    2 POW

BITWISE OPERATOR: & | ^ ~ << >> 
Mask: binary number used to perform operations like getting, setting, clearing, or toggling specific bits in another number using bitwise operations.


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
X & (X-1)   Clears the LSSB
X & (-X)                           LSSB NUMBER 
1 << (31 - __builtin_clz(X))       MSSB NUMBER
        
X & ((1 << i) - 1) Clears all bits from MSB to ith bit
X & -(1 << i+1)    Clears all bits from LSB to ith bit

6.
X >> 1 Divide by 2 
X << 1 Multiply by 2 

7.
pow(2,x) = 1<<x

8.
(X & 1) == 0 EVEN 
else ODD 

9. 
XOR (SAME 0, DIFF 1) 
X^X = 0
QUES:   SWAP TWO NUMBER 
        REPEATING NUMBER IN A ARRAY 

10. Making use of different bit as a seperator
QUES: TWO REPEATING NUMBER IN A ARRAY.

11. bitset<100001> map;

unordered_map using bitset 
map.set(nums[i]);
map.test(n);

12. 
(a+b)=(a^b)+2*(a&b)
QUES: Equal Sum and XOR

13. 
n & (n+1)  == 0, ALL BITS ARE SET 

14. 
Number of leading zeroes:   __builtin_clz(x)
Number of trailing zeroes : __builtin_ctz(x)
Number of 1-bits:           __builtin_popcount(x) 


*/



/* 
REFERENCE: 
https://www.geeksforgeeks.org/dsa/bits-manipulation-important-tactics/

*/