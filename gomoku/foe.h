#ifndef FOE_H
#define FOE_H
const int FN=15,FK=8;
int fwin(int *b,int p,int id){
	int r=id/FN,c=id%FN,dr[4]={0,1,1,1},dc[4]={1,0,1,-1};
	for(int d=0;d<4;d++){
		int cnt=1;
		for(int s=-1;s<=1;s+=2){
			for(int k=1;;k++){
				int nr=r+dr[d]*k*s,nc=c+dc[d]*k*s;
				if(nr<0 || nr>=FN || nc<0 || nc>=FN || b[nr*FN+nc]!=p)
					break;
				cnt++;
			}
		}
		if(cnt>=5) return 1;
	}
	return 0;
}
double fseg(int *a,int n,int side){
	if(n<5) return 0;
	int opp=(side==1? 2:1);
	int five=0,four=0,three=0,threeb=0,two=0,twob=0;
	for(int i=0;i+5<=n;i++){
		int own=0,bl=0;
		for(int k=0;k<5;k++){
			if(a[i+k]==side) own++;
			else if(a[i+k]==opp) bl++;
		}
		if(bl) continue;
		if(own==5) five++;
		else if(own==4) four++;
		else if(own==3){
			if(i-1>=0 && i+5<n && a[i-1]==0 && a[i+5]==0) three++;
			else threeb++;
		}
		else if(own==2){
			if(i-1>=0 && i+5<n && a[i-1]==0 && a[i+5]==0) two++;
			else twob++;
		}
	}
	if(five) return 1e6;
	if(four>=2) return 1e5;
	if(four==1 && three>=1) return 6000;
	if(four==1) return 15000;
	if(three>=1) return 2500;
	if(threeb>=1) return 200;
	if(two>=1) return 60;
	if(twob>=1) return 12;
	return 0;
}
double fboard(int *b,int side){
	double s=0;
	int line[FN*2],len;
	for(int r=0;r<FN;r++){
		for(int c=0;c<FN;c++)
			line[c]=b[r*FN+c];
		s+=fseg(line,FN,side);
	}
	for(int c=0;c<FN;c++){
		for(int r=0;r<FN;r++)
			line[r]=b[r*FN+c];
		s+=fseg(line,FN,side);
	}
	for(int c=0;c<FN;c++){
		len=0;
		for(int r=0,k=c;r<FN && k<FN;r++,k++)
			line[len++]=b[r*FN+k];
		s+=fseg(line,len,side);
	}
	for(int r=1;r<FN;r++){
		len=0;
		for(int k=0,c=r;c<FN && k<FN;c++,k++)
			line[len++]=b[c*FN+k];
		s+=fseg(line,len,side);
	}
	for(int c=0;c<FN;c++){
		len=0;
		for(int r=0,k=c;r<FN && k>=0;r++,k--)
			line[len++]=b[r*FN+k];
		s+=fseg(line,len,side);
	}
	for(int r=1;r<FN;r++){
		len=0;
		for(int k=FN-1,c=r;c<FN&&k>=0;c++,k--)
			line[len++]=b[c*FN+k];
		s+=fseg(line,len,side);
	}
	return s;
}
double fpoint(int *b,int p,int id){
	int r=id/FN,c=id%FN,dr[4]={0,1,1,1},dc[4]={1,0,1,-1},seg[9],len,stg=0;
	double sum=0,v;
	for(int d=0;d<4;d++){
		len=0;
		for(int s=-4;s<=4;s++){
			int nr=r+dr[d]*s,nc=c+dc[d]*s;
			if(nr<0 || nr>=FN || nc<0 || nc>=FN) continue;
			seg[len++]=(s==0? p:b[nr*FN+nc]);
		}
		v=fseg(seg,len,p);
		sum+=v;
		if(v>=2000) stg++;
	}
	if(stg>=2) sum+=5000;
	return sum;
}
double fpt(int *b,int p,int id){
	int q=(p==1? 2:1);
	return fpoint(b,p,id)+0.9*fpoint(b,q,id);
}
int fgen(int *b,int *out){
	int cnt=0,any=0;
	for(int i=0;i<FN*FN;i++)
		if(b[i]) any=1;
	if(!any){
		out[0]=(FN/2)*FN+FN/2;
		return 1;
	}
	for(int i=0;i<FN*FN;i++){
		if(b[i]) continue;
		int r=i/FN,c=i%FN,hit=0;
		for(int dr=-2;dr<=2 && !hit;dr++)
			for(int dc=-2;dc<=2;dc++){
				int nr=r+dr,nc=c+dc;
				if(nr<0 || nr>=FN || nc<0 || nc>=FN) continue;
				if(b[nr*FN+nc]){
					hit=1;
					break;
				}
			}
		if(hit) out[cnt++]=i;
	}
	return cnt;
}
int fcut(int *b,int p,int *cand,int n){
	double sc[225];
	for(int i=0;i<n;i++) sc[i]=fpt(b,p,cand[i]);
	for(int i=0;i<n-1;i++){
		int m=i;
		for(int j=i+1;j<n;j++)
			if(sc[j]>sc[m]) m=j;
		if(m!=i){
			double t=sc[i]; sc[i]=sc[m]; sc[m]=t;
			int u=cand[i]; cand[i]=cand[m]; cand[m]=u;
		}
		if(i>=FK-1) break;
	}
	if(n>FK) n=FK;
	return n;
}
int fgreedy(int *b,int p){
	int cand[225],n=fgen(b,cand),best=-1;
	double bv=-1;
	for(int i=0;i<n;i++){
		double v=fpt(b,p,cand[i]);
		if(v>bv){
			bv=v;
			best=cand[i];
		}
	}
	return best;
}
double feval(int *b,int me,int turn){
	int op=(me==1? 2:1);
	double v=fboard(b,me)-fboard(b,op);
	if(turn==me) v=v*1.2;
	return v;
}
double fab(int *b,int p,int d,double al,double be){
	int cand[225],n=fgen(b,cand),q=(p==1? 2:1);
	double best=-1e18,v;
	if(d<=0) return feval(b,p,p);
	if(!n) return 0;
	n=fcut(b,p,cand,n);
	for(int i=0;i<n;i++){
		b[cand[i]]=p;
		if(fwin(b,p,cand[i]))
			v=1e9;
		else
			v=-fab(b,q,d-1,-be,-al);
		b[cand[i]]=0;
		if(v>best) best=v;
		if(best>al) al=best;
		if(al>=be) break;
	}
	return best;
}
int fabpick(int *b,int p,int d){
	int cand[225],n=fgen(b,cand),best=-1,q=p==1?2:1;
	double bv=-1e18,v;
	if(!n) return FN*FN/2;
	n=fcut(b,p,cand,n);
	for(int i=0;i<n;i++){
		b[cand[i]]=p;
		if(fwin(b,p,cand[i]))
			v=1e9;
		else
			v=-fab(b,q,d-1,-1e18,1e18);
		b[cand[i]]=0;
		if(v>bv){
			bv=v;
			best=cand[i];
		}
	}
	return best;
}
#endif
