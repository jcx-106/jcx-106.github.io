#ifndef TRAIN_H
#define TRAIN_H
#include"nn.h"
#include"foe.h"
#include<conio.h>
namespace tra{
const int N=15;
const int BLACK=1,WHITE=2;
int bd[N*N];
int winp(int p,int r,int c){
	int dr[4]={0,1,1,1},dc[4]={1,0,1,-1};
	for(int d=0;d<4;d++){
		int cnt=1;
		for(int s=-1;s<=1;s+=2){
			for(int k=1;;k++){
				int nr=r+dr[d]*k*s,nc=c+dc[d]*k*s;
				if(nr<0 || nr>=N || nc<0 || nc>=N || bd[nr*N+nc]!=p)
					break;
				cnt++;
			}
		}
		if(cnt>=5) return 1;
	}
	return 0;
}
void encode(){
	for(int i=0;i<IN;i++)
		x[i]=0;
	for(int i=0;i<N*N;i++){
		if(bd[i]==BLACK) x[i]=1;
		else if(bd[i]==WHITE) x[N*N+i]=1;
	}
}
int argmax(){
	int b=0;
	for(int i=1;i<OUT;i++)
		if(p[i]>p[b])
			b=i;
	return b;
}
int pickmove(double lr,int *il){
	encode();
	fwd();
	int k=argmax();
	if(bd[k]){
		(*il)++;
		y=k;
		back();
		step(-lr);
		fwd();
	}
	setmask(bd);
	fwdm2();
	int i;
	double s=0,r=rand()*1.0/RAND_MAX,c=0;
	for(i=0;i<OUT;i++)
		if(bd[i]==0)
			s+=p[i];
	if(s<=0) return -1;
	r*=s;
	for(i=0;i<OUT;i++)
		if(bd[i]==0){
			c+=p[i];
			if(r<c) return i;
		}
	return -1;
}
int randpick(){
	int i,c=0;
	for(i=0;i<N*N;i++)
		if(bd[i]==0)
			c++;
	if(!c) return -1;
	int t=rand()%c;
	for(i=0;i<N*N;i++)
		if(bd[i]==0){
			if(t==0)
				return i;
			t--;
		}
	return -1;
}
int selfgame(double lr,int *stp,int *il){
	int n=0,side=BLACK,w=0;
	int sq[N*N],sd[N*N];
	*il=0;
	for(int i=0;i<N*N;i++) bd[i]=0;
	while(1){
		int pos=pickmove(lr,il);
		if(pos<0) break;
		bd[pos]=side;
		sq[n]=pos;
		sd[n]=side;
		n++;
		if(winp(side,pos/N,pos%N)){
			w=side;
			break;
		}
		if(n>=N*N) break;
		side=side==BLACK? WHITE:BLACK;
	}
	*stp=n;
	if(w){
		for(int i=0;i<N*N;i++) bd[i]=0;
		for(int i=0;i<n;i++){
			encode();
			fwd();
			y=sq[i];
			if(sd[i]==w){
				back();
				step(lr);
			}else{
				back();
				step(-lr);
			}
			bd[sq[i]]=sd[i];
		}
	}
	return w;
}
int foemove(int foe,int side){
	if(foe==0) return randpick();
	if(foe==1) return fgreedy(bd,side);
	if(foe==2) return fabpick(bd,side,2);
	return fabpick(bd,side,3);
}
int vsgame(int ns,int foe,int *ill,int *stp){
	int n=0,side=BLACK,w=0,c;
	*ill=0;
	for(int i=0;i<N*N;i++) bd[i]=0;
	while(1){
		int pos;
		if(side==ns){
			c=0;
			pos=pickmove(0,&c);
			if(c) *ill=1;
		}
		else
			pos=foemove(foe,side);
		if(pos<0) break;
		bd[pos]=side;
		n++;
		if(winp(side,pos/N,pos%N)){
			w=side;
			break;
		}
		if(n>=N*N) break;
		side=(side==BLACK? WHITE:BLACK);
	}
	*stp=n;
	return w;
}
int round1(double &lr,int G,int E1,int E2,int prog,int &r,FILE *lg){
	int bw=0,ww=0,dr=0,sp=0,sil=0,stop=0;
	for(int i=0;i<G;i++){
		int il0,sp1,w=selfgame(lr,&sp1,&il0);
		sp+=sp1;
		sil+=il0;
		if(w==BLACK) bw++;
		else if(w==WHITE) ww++;
		else dr++;
		if(kbhit()){
			int c=getch();
			if(c==27) stop=1;
			else if(c=='+' || c=='=') lr*=1.2;
			else if(c=='-' || c=='_') lr/=1.2;
			if(stop) break;
		}
	}
	if(stop) return 1;
	int ew=0,el=0,ed=0,ei=0,gw=0,gl=0,gd=0,aw2=0,al2=0,ad2=0,aw3=0,al3=0,ad3=0;
	for(int i=0;i<E1;i++){
		int ns=(i%2? WHITE:BLACK),il,sp2,w=vsgame(ns,0,&il,&sp2);
		if(il) ei++;
		if(!w) ed++;
		else if(w==ns) ew++;
		else el++;
	}
	for(int i=0;i<E2;i++){
		int ns=(i%2? WHITE:BLACK),il,sp2,w=vsgame(ns,1,&il,&sp2);
		if(!w) gd++;
		else if(w==ns) gw++;
		else gl++;
	}
	for(int i=0;i<E2;i++){
		int ns=(i%2? WHITE:BLACK),il,sp2,w=vsgame(ns,2,&il,&sp2);
		if(!w) ad2++;
		else if(w==ns) aw2++;
		else al2++;
	}
	for(int i=0;i<E2;i++){
		int ns=(i%2? WHITE:BLACK),il,sp2,w=vsgame(ns,3,&il,&sp2);
		if(!w) ad3++;
		else if(w==ns) aw3++;
		else al3++;
	}
	r++;
	double av=sp*1.0/G,rt=(sp? 100.0*sil/sp:0);
	printf("第 %d 轮\n",r);
	printf("  阶段 %s  学习率 %.6f\n",prog==1? "train":"legal",lr);
	printf("  自对弈 %d 局  黑胜 %d  白胜 %d  平 %d  平均 %.1f 手\n",G,bw,ww,dr,av);
	printf("  首选非法 %d 次  非法率 %.2f%%\n",sil,rt);
	printf("  评估随机 %d 局  胜 %d  负 %d  平 %d  踩已占格 %d 局  胜率 %.1f%%\n",E1,ew,el,ed,ei,100.0*ew/E1);
	printf("  评估贪心 %d 局  胜 %d  负 %d  平 %d  胜率 %.1f%%\n",E2,gw,gl,gd,100.0*gw/E2);
	printf("  评估 AB2 %d 局  胜 %d  负 %d  平 %d  胜率 %.1f%%\n",E2,aw2,al2,ad2,100.0*aw2/E2);
	printf("  评估 AB3 %d 局  胜 %d  负 %d  平 %d  胜率 %.1f%%\n",E2,aw3,al3,ad3,100.0*aw3/E2);
	fprintf(lg,"%d,%d,%d,%d,%d,%d,%d,%d,%d,%.1f,%d,%.2f,%d,%d,%d,%d,%d,%d,%d,%d,%d\n",r,prog,bw,ww,dr,ew,el,ed,ei,av,sil,rt,gw,gl,gd,aw2,al2,ad2,aw3,al3,ad3);
	fflush(lg);
	savew();
	return 0;
}
}
#endif
