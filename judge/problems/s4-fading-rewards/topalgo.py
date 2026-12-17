import sys,heapq,bisect,math
from collections import defaultdict
MOD=1000000007
class BIT:
 def __init__(self,n):self.n=n;self.t=[0]*(n+2)
 def add(self,i,v):
  while i<=self.n:self.t[i]+=v;i+=i&-i
 def sum(self,i):
  s=0
  while i>0:s+=self.t[i];i-=i&-i
  return s
 def range(self,l,r):return self.sum(r)-self.sum(l-1)
 def kth(self,k):
  p=0;step=1<<(self.n.bit_length()-1)
  while step:
   q=p+step
   if q<=self.n and self.t[q]<k:p=q;k-=self.t[q]
   step>>=1
  return p+1

class BIT2:
 def __init__(self,n,m):self.n=n;self.m=m;self.t=[[0]*(m+2) for _ in range(n+2)]
 def add(self,x,y,v):
  while x<=self.n:
   j=y
   while j<=self.m:self.t[x][j]+=v;j+=j&-j
   x+=x&-x
 def sum(self,x,y):
  z=0
  while x>0:
   j=y
   while j>0:z+=self.t[x][j];j-=j&-j
   x-=x&-x
  return z
 def rect(self,x1,y1,x2,y2):return self.sum(x2,y2)-self.sum(x1-1,y2)-self.sum(x2,y1-1)+self.sum(x1-1,y1-1)

class RectAdd:
 def __init__(self,n,m):self.n=n;self.m=m;self.b=[BIT2(n+1,m+1) for _ in range(4)]
 def _add(self,x,y,v):
  if x>self.n or y>self.m:return
  for b,u in zip(self.b,(v,v*(x-1),v*(y-1),v*(x-1)*(y-1))):b.add(x,y,u)
 def add(self,x1,y1,x2,y2,v):
  for x,y,w in ((x1,y1,v),(x1,y2+1,-v),(x2+1,y1,-v),(x2+1,y2+1,v)):self._add(x,y,w)
 def prefix(self,x,y):
  a,b,c,d=[z.sum(x,y) for z in self.b]
  return a*x*y-b*y-c*x+d
 def rect(self,x1,y1,x2,y2):return self.prefix(x2,y2)-self.prefix(x1-1,y2)-self.prefix(x2,y1-1)+self.prefix(x1-1,y1-1)

def read_case(tokens,p,id):
 start=p
 def get(n):
  nonlocal p
  p+=n
 if id in ('h01','h03','h04','h07','h09','h10','f01','f03','f04','f07','f09','f10','f11'):
  n=int(tokens[p]);get(1)
  if id=='h10':get(1);get(2*n)
  elif id in ('h01','h03','h04','f07'):get(2*n)
  else:get(n)
 elif id=='h02':
  n=int(tokens[p+2]);get(3+2*n)
 elif id=='h05':
  n=int(tokens[p]);get(3+2*n)
 elif id=='h08':
  n=int(tokens[p]);get(1+n)
 elif id=='h06':
  n=int(tokens[p]);m=int(tokens[p+1]);get(3+n+m)
 elif id in ('f02','f08'):
  n=int(tokens[p]);get((2 if id=='f02' else 3)+n)
 elif id=='f05':
  q=int(tokens[p+1]);get(2+2*q)
 elif id=='f06':
  n=int(tokens[p]);q=int(tokens[p+1]);get(2+n+2*q)
 elif id=='f12':
  q=int(tokens[p+1]);get(2)
  for _ in range(q):
   t=int(tokens[p]);get(3 if t==1 else 1)
 else:
  if id=='d07':n=int(tokens[p]);q=int(tokens[p+1]);get(2)
  else:n=int(tokens[p]);m=int(tokens[p+1]);q=int(tokens[p+2]);get(3)
  for _ in range(q):
   t=int(tokens[p]);get(1)
   if id=='d01':get(3 if t==1 else 4)
   elif id=='d02':get(5 if t==1 else 2)
   elif id=='d03':get(5 if t==1 else 4)
   elif id=='d04':get(3 if t==1 else 4)
   elif id=='d05':get(4 if t==3 else 2)
   elif id=='d06':get(3 if t==1 else 6)
   elif id=='d07':get(3)
   elif id=='d08':get(4 if t==1 else 2)
 return ' '.join(tokens[start:p]),p

def h10(raw):
 it=iter(map(int,raw.split()));n=next(it);k=next(it);a=[(next(it),next(it)) for _ in range(n)];h=[(-b,idx,0) for idx,(b,d) in enumerate(a)];heapq.heapify(h);ans=0
 for _ in range(k):
  neg,i,j=heapq.heappop(h);ans-=neg;b,d=a[i];j+=1;heapq.heappush(h,(-max(0,b-j*d),i,j))
 return str(ans)

if __name__ == "__main__":
    tokens=sys.stdin.read().split()
    if tokens:
        numTest=int(tokens[0])
        ptr=1
        res=[]
        for testCase in range(numTest):
            case,ptr=read_case(tokens,ptr,"h10")
            res.append(h10(case))
        sys.stdout.write("\n".join(res))
