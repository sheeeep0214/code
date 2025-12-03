#include <stdio.h>
int main() {
    int n = 0, input = 0;
    scanf("%d", &input);
    n = input;
    int a, b, c;
    int sub = 0;
    c = n % 10;
    n = n / 10;
    b = n % 10;
    n = n / 10;
    a = n % 10;
    n = n / 10;
    int a3, b3, c3;
    a3 = a * a * a;
    b3 = b * b * b;
    c3 = c * c * c;
    sub = a3 + b3 + c3;

    n = input;
    int frount = 0, end = 0;
    end = n % 10;
    frount = n / 100;

    n = input;
    int hun, ten, one;
    hun = n / 100;
    ten = (n / 10) % 10;
    one = n % 10;

    if(sub == n) printf("Narcissistic Number");
    else if(frount == end) printf("Palindrome");
    else if(one > ten  && ten > hun) printf("Increasing Number");
    else printf("Ordinary");
    return 0;


}