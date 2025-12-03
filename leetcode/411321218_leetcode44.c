#include <stdio.h>
#include <stdbool.h>
#include <string.h>
int memo[2001][2001]; 
bool MH(char* s, char* p, int i, int j) {
    if(memo[i][j] != -1) return memo[i][j];
    bool res;
    if(s[i] == '\0') {
        int k = j;
        while(p[k] == '*') k++;
        res = (p[k] == '\0');
    }
    else if(p[j] == s[i]) res=MH(s,p,i+1,j+1);
    else if(p[j] == '?' && s[i] != '\0') res=MH(s,p,i+1,j+1);
    else if(p[j] == '*') res=MH(s,p,i,j+1) || MH(s,p,i+1,j);
    else res=false;
    memo[i][j]=res;
    return res;
}
bool isMatch(char* s, char* p) {
    int m = strlen(s);
    int n = strlen(p);
    for(int i=0;i<=m;i++)
        for(int j=0;j<=n;j++) memo[i][j]=-1;
    return MH(s,p,0,0);
}
