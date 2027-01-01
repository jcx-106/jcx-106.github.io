#include"nn.h"
#include<conio.h>
#include<string.h>
#ifdef _WIN32
#define cls() system("cls")
#else
#define cls() system("clear")
#endif
const int N=15;
const int BLACK=1,WHITE=2;
const double LR=0.05;
int bd[N*N];
char msg[128];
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
int pickmove(int *il){
	encode();
	fwd();
	int k=argmax();
	if(bd[k]){
		(*il)++;
		y=k;
		back();
		step(-LR);
		fwd();
	}
	setmask(bd);
	fwdm2();
	int i;
	double s=0,r=rand()*1.0/RAND_MAX,c=0;
	for(i=0;i<OUT;i++)
		if(bd[i]==0) s+=p[i];
	if(s<=0) return -1;
	r*=s;
	for(i=0;i<OUT;i++)
		if(bd[i]==0){
			c+=p[i];
			if(r<c) return i;
		}
	return -1;
}
void show(){
	cls();
	printf("五子棋  你执黑先行  棋盘 %d*%d\n\n",N,N);
	printf("%s\n\n    ",msg);
	for(int j=0;j<N;j++)
		printf("%-3d",j+1);
	printf("\n");
	for(int i=0;i<N;i++){
		printf("%2d  ",i+1);
		for(int j=0;j<N;j++){
			if(bd[i*N+j]==BLACK) printf(" X ");
			else if(bd[i*N+j]==WHITE) printf(" O ");
			else printf("＋ ");
		}
		printf("\n");
	}
	printf("\n每步输入 行 列（1-%d），输入后网络要思考几秒，X 是你，O 是网络\n",N);
}
int main(){
	int i,r,c;
	srand((unsigned)time(0));
	init();
	if(!loadw()){
		printf("未找到权重 nn.w，请先运行 cycle.exe 训练一会儿\n");
		system("pause");
		exit(0);
	}
	for(i=0;i<N*N;i++) bd[i]=0;
	strcpy(msg,"开局");
	while(1){
		show();
		printf("\n你下在：");
		scanf("%d %d",&r,&c);
		if(r<1 || r>N || c<1 || c>N){
			strcpy(msg,"坐标超出棋盘，请重新输入");
			continue;
		}
		r--,c--;
		if(bd[r*N+c]){
			strcpy(msg,"这个位置已经有棋子了，请重新输入");
			continue;
		}
		bd[r*N+c]=BLACK;
		if(winp(BLACK,r,c)){
			sprintf(msg,"你在 第 %d 行 第 %d 列 落子，五子连珠",r+1,c+1);
			show();
			printf("\n你赢了！\n");
			break;
		}
		int il=0,pos=pickmove(&il);
		if(pos<0){
			strcpy(msg,"棋盘已满，平局");
			show();
			printf("\n棋盘下满了，平局\n");
			break;
		}
		bd[pos]=WHITE;
		if(il)
			sprintf(msg,"你在 第 %d 行 第 %d 列 落子，网络首选踩到已有棋子，压了一下后下在 第 %d 行 第 %d 列",r+1,c+1,pos/N+1,pos%N+1);
		else
			sprintf(msg,"你在 第 %d 行 第 %d 列 落子，网络下在 第 %d 行 第 %d 列",r+1,c+1,pos/N+1,pos%N+1);
		if(winp(WHITE,pos/N,pos%N)){
			show();
			printf("\n网络五子连珠，你输了\n");
			break;
		}
	}
	system("pause");
}
