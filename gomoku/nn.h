#ifndef NN_H
#define NN_H
#include<cstdio>
#include<cstdlib>
#include<ctime>
#include<cmath>
const int IN=450,H=256,OUT=225;
double w1[H][IN],b1[H],w2[OUT][H],b2[OUT];
double g1[H][IN],h1[H],g2[OUT][H],h2[OUT];
double x[IN],h[H],z[OUT],p[OUT],t[OUT];
int y,ckok=1;
void init(){
	for(int i=0;i<H;i++){
		for(int j=0;j<IN;j++)
			w1[i][j]=(rand()*2.0/RAND_MAX-1)*0.1;
		b1[i]=0;
	}
	for(int i=0;i<OUT;i++){
		for(int j=0;j<H;j++)
			w2[i][j]=(rand()*2.0/RAND_MAX-1)*0.1;
		b2[i]=0;
	}
}
void fwd(){
	for(int i=0;i<H;i++){
		double s=b1[i];
		for(int j=0;j<IN;j++)
			s+=w1[i][j]*x[j];
		h[i]=(s>0? s:0);
	}
	for(int i=0;i<OUT;i++){
		double s=b2[i];
		for(int j=0;j<H;j++)
			s+=w2[i][j]*h[j];
		z[i]=s;
	}
	double mx=z[0];
	for(int i=1;i<OUT;i++)
		if(z[i]>mx)
			mx=z[i];
	double sm=0;
	for(int i=0;i<OUT;i++){
		p[i]=exp(z[i]-mx);
		sm+=p[i];
	}
	for(int i=0;i<OUT;i++)
		p[i]/=sm;
}
double loss(){
	fwd();
	return -log(p[y]+1e-300);
}
void back(){
	for(int i=0;i<OUT;i++){
		double d=p[i]-(i==y);
		h2[i]=d;
		for(int j=0;j<H;j++)
			g2[i][j]=d*h[j];
	}
	for(int i=0;i<H;i++){
		double s=0;
		for(int j=0;j<OUT;j++)
			s+=h2[j]*w2[j][i];
		if(h[i]<=0) s=0;
		h1[i]=s;
		for(int j=0;j<IN;j++)
			g1[i][j]=s*x[j];
	}
}
void backs(double*tt){
	for(int i=0;i<OUT;i++){
		double d=p[i]-tt[i];
		h2[i]=d;
		for(int j=0;j<H;j++)
			g2[i][j]=d*h[j];
	}
	for(int i=0;i<H;i++){
		double s=0;
		for(int j=0;j<OUT;j++)
			s+=h2[j]*w2[j][i];
		if(h[i]<=0) s=0;
		h1[i]=s;
		for(int j=0;j<IN;j++)
			g1[i][j]=s*x[j];
	}
}
void step(double lr){
	for(int i=0;i<OUT;i++){
		b2[i]-=lr*h2[i];
		for(int j=0;j<H;j++)
			w2[i][j]-=lr*g2[i][j];
	}
	for(int i=0;i<H;i++){
		b1[i]-=lr*h1[i];
		for(int j=0;j<IN;j++)
			w1[i][j]-=lr*g1[i][j];
	}
}
void gchk(double&w,double g,const char*s){
	double e=1e-4,t=w,a,b,d;
	w=t+e;
	a=loss();
	w=t-e;
	b=loss();
	w=t;
	d=(a-b)/(2*e);
	if(fabs(d-g)>1e-4+1e-3*fabs(g)){
		printf("%s  解析=%+.6f  数值=%+.6f  不一致\n",s,g,d);
		ckok=0;
	}
}
int check(){
	int t=rand()%OUT;
	for(int i=0;i<IN;i++) x[i]=0;
	x[t]=1,y=t;
	fwd();
	back();
	ckok=1;
	int i=rand()%H,j=rand()%IN;
	gchk(w1[i][j],g1[i][j],"w1");
	i=rand()%OUT,j=rand()%H;
	gchk(w2[i][j],g2[i][j],"w2");
	i=rand()%H;
	gchk(b1[i],h1[i],"b1");
	i=rand()%OUT;
	gchk(b2[i],h2[i],"b2");
	return ckok;
}
void savew(){
	FILE *f=fopen("nn.w","w");
	for(int i=0;i<H;i++)
		for(int j=0;j<IN;j++)
			fprintf(f,"%.9f\n",w1[i][j]);
	for(int i=0;i<H;i++)
		fprintf(f,"%.9f\n",b1[i]);
	for(int i=0;i<OUT;i++)
		for(int j=0;j<H;j++)
			fprintf(f,"%.9f\n",w2[i][j]);
	for(int i=0;i<OUT;i++)
		fprintf(f,"%.9f\n",b2[i]);
	fclose(f);
}
static bool rdtext(FILE *f){
	for(int i=0;i<H;i++)
		for(int j=0;j<IN;j++)
			if(fscanf(f,"%lf",&w1[i][j])!=1)
				return 0;
	for(int i=0;i<H;i++)
		if(fscanf(f,"%lf",&b1[i])!=1)
			return 0;
	for(int i=0;i<OUT;i++)
		for(int j=0;j<H;j++)
			if(fscanf(f,"%lf",&w2[i][j])!=1)
				return 0;
	for(int i=0;i<OUT;i++)
		if(fscanf(f,"%lf",&b2[i])!=1)
			return 0;
	return 1;
}
bool loadw(){
	FILE*f=fopen("nn.w","rb");
	if(!f)
		return 0;
	fseek(f,0,SEEK_END);
	long sz=ftell(f);
	fseek(f,0,SEEK_SET);
	long tot=(long)H*IN+H+(long)OUT*H+OUT;
	if(sz==tot*(long)sizeof(double)){
		bool ok=true;
		if(fread(w1,sizeof(double),H*IN,f)!=(size_t)(H*IN)) ok=false;
		if(ok && fread(b1,sizeof(double),H,f)!=(size_t)H) ok=false;
		if(ok && fread(w2,sizeof(double),OUT*H,f)!=(size_t)(OUT*H)) ok=false;
		if(ok && fread(b2,sizeof(double),OUT,f)!=(size_t)OUT) ok=false;
		fclose(f);
		return ok;
	}
	char first[64];
	if(fgets(first,sizeof(first),f)){
		int a,b,c;
		if(sscanf(first,"%d %d %d",&a,&b,&c)==3 && a==IN && b==H && c==OUT){
			bool ok=rdtext(f);
			fclose(f);
			return ok;
		}
	}
	rewind(f);
	bool ok=rdtext(f);
	fclose(f);
	return ok;
}
int ok[OUT];
void fwdm(){
	int i,j,f=0;
	for(i=0;i<H;i++){
		double s=b1[i];
		for(j=0;j<IN;j++)
			s+=w1[i][j]*x[j];
		h[i]=(s>0? s:0);
	}
	for(i=0;i<OUT;i++){
		double s=b2[i];
		for(j=0;j<H;j++)
			s+=w2[i][j]*h[j];
		z[i]=s;
	}
	double mx=0;
	for(i=0;i<OUT;i++)
		if(ok[i] && (!f || z[i]>mx)){
			mx=z[i];
			f=1;
		}
	double sm=0;
	for(i=0;i<OUT;i++){
		if(!ok[i]){
			p[i]=0;
			continue;
		}
		p[i]=exp(z[i]-mx);
		sm+=p[i];
	}
	for(i=0;i<OUT;i++)
		p[i]/=sm;
}
void fwdm2(){
	int i,f=0;
	double mx=0,sm=0;
	for(i=0;i<OUT;i++)
		if(ok[i] && (!f || z[i]>mx)){
			mx=z[i];
			f=1;
		}
	for(i=0;i<OUT;i++){
		if(!ok[i]){
			p[i]=0;
			continue;
		}
		p[i]=exp(z[i]-mx);
		sm+=p[i];
	}
	for(i=0;i<OUT;i++)
		p[i]/=sm;
}
void setmask(int*bd){
	for(int i=0;i<OUT;i++)
		ok[i]=(bd[i]==0);
}
#endif
