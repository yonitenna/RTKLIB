/*------------------------------------------------------------------------------
* rtklib unit test driver : write a solution file and read it back
*-----------------------------------------------------------------------------*/
#include <stdio.h>
#include <math.h>
#include <assert.h>
#include "../../src/rtklib.h"

#define FILE_POS "t_solution.pos"

static void utest_rt(const double *llh, int posf, int degf, int timef, int times)
{
    const float qr[]={4.0f,3.0f,5.0f,-1.5f,0.8f,-2.0f};
    const float qv[]={0.04f,0.03f,0.05f,-0.015f,0.008f,-0.02f};
    const double ep[]={2024,3,9,23,59,30},vel[]={12.3,-4.5,0.6};
    double pos[]={llh[0]*D2R,llh[1]*D2R,llh[2]},rb[3]={0};
    const char *files[]={FILE_POS};
    solopt_t opt=solopt_default;
    solbuf_t buf={0};
    sol_t sol={{0}},*p;
    FILE *fp;
    int i;

    opt.posf=posf; opt.degf=degf; opt.timef=timef; opt.times=times;
    opt.timeu=3; opt.outhead=1; opt.outopt=0; opt.outvel=1;

    sol.time=epoch2time(ep);
    pos2ecef(pos,sol.rr);
    for (i=0;i<3;i++) sol.rr[i+3]=vel[i];
    for (i=0;i<6;i++) {sol.qr[i]=qr[i]; sol.qv[i]=qv[i];}
    sol.stat=SOLQ_SINGLE; sol.ns=9;

    fp=fopen(FILE_POS,"w");
        assert(fp!=NULL);
    outsolhead(fp,&opt);
    outsol(fp,&sol,rb,&opt);
    fclose(fp);

    i=readsol(files,1,&buf);
        assert(i&&buf.n==1);
    p=buf.data;
        assert(fabs(timediff(p->time,sol.time))<1E-3);
    for (i=0;i<3;i++) {
        assert(fabs(p->rr[i]-sol.rr[i])<1E-2);
        assert(fabs(p->rr[i+3]-sol.rr[i+3])<1E-2);
    }
    for (i=0;i<6;i++) {
        assert(fabs(p->qr[i]-sol.qr[i])<1E-2);
        assert(fabs(p->qv[i]-sol.qv[i])<1E-3);
    }
    freesolbuf(&buf);
    remove(FILE_POS);
}
int main(void)
{
    /* the last three are less than 1 deg south or west of zero */
    const double llh[][3]={
        {37.2,-122.3,50.0},{-33.7,151.1,80.0},{51.47,-0.12,30.0},
        {-0.4,36.8,1700.0},{-0.3,-0.2,10.0}
    };
    int i,timef,times;

    for (i=0;i<5;i++) for (timef=0;timef<2;timef++) {
        for (times=TIMES_GPST;times<=TIMES_JST;times++) {
            utest_rt(llh[i],SOLF_LLH,0,timef,times); /* ddd.ddd */
            utest_rt(llh[i],SOLF_LLH,1,timef,times); /* ddd mm ss.ss */
            utest_rt(llh[i],SOLF_XYZ,0,timef,times);
        }
    }
    printf("%s : OK\n",__FILE__);
    return 0;
}
