/* every operator and token once:
   the scanner tables are converted to EBCDIC by hand */
1+2; 7-9; 6*7; 22/7; 22%7; 2^10; -5; (1+2)*3
scale=5; 22/7; 22%7; 2^-3
1<2; 2<1; 1<=1; 2>=3; 3>2; 1==1; 1!=1
1&&0; 1&&1; 0||0; 1||0; !0; !5
a=5; a+=3; a; a-=1; a; a*=4; a; a/=8; a; a%=2; a; a=3; a^=4; a
a++; ++a; a--; --a; a
x[3]=7; x[4]=x[3]^2; x[4]; x[x[3]]=1; x[7]
print "strings: |{}[]^~!#$%&'()*+,-./:;<=>?@`_ \\ \q end\n"
print "abcdefghijklmnopqrstuvwxyz ABCDEFGHIJKLMNOPQRSTUVWXYZ\n"
"bare string
over two lines
"
long_name_1 = 12; long_name_1
.5+.; last+1
length(123.456); scale(123.456); sqrt(144)
if (1) { "yes
" } else { "no
" }
if (0) "yes
" else "no
"
for (i=0;i<5;i++) { if (i==1) continue; if (i==4) break; i }
while (i>0) { i -= 1; i }
define f(a,b[],*c[]) { auto d; d=a+b[0]; c[0]=d; b[0]=99; return (d); }
b[0]=10; f(5,b[],c[]); b[0]; c[0]
define void v(x) { print "void ", x, "\n"; }
v(3)
123456789012345678901234567890\
12345678901234567890
2^300
# comment to the end | of line
