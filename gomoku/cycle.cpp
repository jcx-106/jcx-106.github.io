#include"train.h"
#include"legal.h"
int lastround(){
	FILE*f=fopen("nn_log.csv","r");
	if(!f) return 0;
	int r=-1,m;
	char b[256];
	while(fgets(b,256,f))
		if(sscanf(b,"%d,",&m)==1)
			r=m;
	fclose(f);
	return r<0? 0:r;
}
int main(){
	srand((unsigned)time(0));
	init();
	if(loadw()) printf("已载入权重 nn.w\n");
	else printf("未找到权重，随机初始化\n");
	if(!check()){
		printf("梯度自检失败，不进入训练\n");
		exit(1);
	}
	printf("梯度自检通过，开始训练\n");
	char buf[64];
	double lr=.05;
	int G=50,E1=100,E2=20,L1=5,L2=5,CY=0;
	printf("学习率（默认 0.05）：");
	if(fgets(buf,64,stdin) && atof(buf)>0)
		lr=atof(buf);
	printf("每轮自对弈局数（默认 50）：");
	if(fgets(buf,64,stdin) && atoi(buf)>0)
		G=atoi(buf);
	printf("每轮评估局数·随机对手（默认 100）：");
	if(fgets(buf,64,stdin) && atoi(buf)>0)
		E1=atoi(buf);
	printf("每轮评估局数·贪心 AB2 AB3 各多少局（默认 20）：");
	if(fgets(buf,64,stdin) && atoi(buf)>0)
		E2=atoi(buf);
	printf("每周期先跑几轮 legal（默认 5）：");
	if(fgets(buf,64,stdin) && atoi(buf)>=0)
		L1=atoi(buf);
	printf("每周期再跑几轮 train（默认 5）：");
	if(fgets(buf,64,stdin) && atoi(buf)>=0)
		L2=atoi(buf);
	printf("一共跑几个周期（0 表示一直跑到按 Esc）：");
	if(fgets(buf,64,stdin))
		CY=atoi(buf);
	if(L1+L2<=0){
		printf("两个阶段都是 0 轮，没有可跑的\n");
		exit(1);
	}
	printf("自对弈：每步先看网络首选，落在已占格就压一下，再在未占格中按概率轮盘赌抽一格；legal 只用压一下来修首选，train 里胜方每步加 lr、负方每步减 lr\n");
	printf("评估：随机对手 %d 局，贪心 AB2 AB3 各 %d 局，黑白各半交替\n",E1,E2);
	printf("周期：每周期先 %d 轮 legal 再 %d 轮 train，",L1,L2);
	printf(CY>0? "跑够周期数就停\n":"一直跑到按 Esc\n");
	printf("按 Esc 停止，+ 增大学习率，- 减小学习率\n");
	int r=lastround(),stop=0,cy=0;
	FILE *lg=fopen("nn_log.csv",(r? "a":"w"));
	if(!r)
		fprintf(lg,"round,prog,black,white,draw,evalwin,evallose,evaldraw,evalill,steps,ill,rate,gwin,glose,gdraw,awin2,alose2,adraw2,awin3,alose3,adraw3\n");
	while(!stop){
		int i;
		cy++;
		for(i=0;i<L1 && !stop;i++)
			stop=leg::round1(lr,G,E1,E2,2,r,lg);
		for(i=0;i<L2 && !stop;i++)
			stop=tra::round1(lr,G,E1,E2,1,r,lg);
		if(CY>0 && cy>=CY) break;
	}
	fclose(lg);
	printf("训练已停止，当前第 %d 轮\n",r);
	printf("权重已保存 nn.w，随时可以继续\n");
	system("pause");
}
