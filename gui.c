#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <commctrl.h>
#include <stdio.h>
#include <string.h>
#include "job.h"

#define MAX_JOBS 1000
#define ID_LOAD 101
#define ID_EFT 102
#define ID_FCFS 103
#define ID_COMPARE 104
#define ID_RESET 105
#define ID_EXIT 106
#define ID_WORKLOAD 107
#define ID_LIST 108
#define ID_CHART 109

int loadJobsFromCSV(const char *filename, Job jobs[], int maxJobs);
void mergeSort(Job jobs[], int left, int right);
void scheduleEFT(Job jobs[], int n);
void scheduleFCFS(Job jobs[], int n);

static Job allJobs[MAX_JOBS], workJobs[MAX_JOBS];
static int totalJobs = 0;
static HWND hStatus, hWorkload, hList, hChart;
static HWND hCompleted, hRejected, hRate, hDeadline, hExec, hEnergy;
static HFONT hTitleFont, hSubFont, hSectionFont, hBodyFont, hSmallFont, hMetricFont, hButtonFont;
static HBRUSH hWindowBrush, hWhiteBrush;
static int chartEFT=0, chartFCFS=0, chartN=0, chartReady=0;

static const COLORREF C_NAVY = RGB(9, 35, 66);
static const COLORREF C_BLUE = RGB(13, 93, 165);
static const COLORREF C_CYAN = RGB(0, 164, 214);
static const COLORREF C_BG = RGB(240, 246, 252);
static const COLORREF C_TEXT = RGB(24, 48, 72);
static const COLORREF C_MUTED = RGB(92, 112, 132);
static const COLORREF C_GREEN = RGB(22, 143, 91);
static const COLORREF C_RED = RGB(201, 64, 71);
static const COLORREF C_AMBER = RGB(218, 142, 22);
static const COLORREF C_PURPLE = RGB(103, 73, 170);

static void copyJobs(Job dst[], Job src[], int n) { int i; for (i=0;i<n;i++) dst[i]=src[i]; }
static int selectedCount(Job jobs[], int n) { int i,c=0; for(i=0;i<n;i++) if(jobs[i].selected) c++; return c; }
static void setText(HWND h, const char *s) { SetWindowTextA(h,s); }

static int getWorkloadSize(void) {
    int idx=(int)SendMessage(hWorkload,CB_GETCURSEL,0,0);
    int n=(idx==0)?100:(idx==1)?500:1000;
    return (totalJobs>0 && n>totalJobs)?totalJobs:n;
}

static void clearResults(void) {
    ListView_DeleteAllItems(hList);
    setText(hCompleted,"-"); setText(hRejected,"-"); setText(hRate,"-");
    setText(hDeadline,"-"); setText(hExec,"-"); setText(hEnergy,"-");
}

static void showMetrics(Job jobs[], int n, const char *label) {
    int i,completed=0,rejected=0,violations=0;
    double exec=0.0,energy=0.0;
    char buf[160];
    ListView_DeleteAllItems(hList);
    for(i=0;i<n;i++) {
        if(jobs[i].selected) {
            LVITEMA item={0}; char id[24],start[32],finish[32];
            completed++; exec+=jobs[i].executionTime; energy+=jobs[i].energyScore;
            if(jobs[i].finishTime>jobs[i].deadline) violations++;
            if(completed<=100) {
                sprintf(id,"%d",jobs[i].jobID); sprintf(start,"%.2f",jobs[i].startTime); sprintf(finish,"%.2f",jobs[i].finishTime);
                item.mask=LVIF_TEXT; item.iItem=completed-1; item.pszText=id;
                ListView_InsertItem(hList,&item);
                ListView_SetItemText(hList,completed-1,1,start);
                ListView_SetItemText(hList,completed-1,2,finish);
            }
        } else rejected++;
    }
    sprintf(buf,"%d",completed); setText(hCompleted,buf);
    sprintf(buf,"%d",rejected); setText(hRejected,buf);
    sprintf(buf,"%.1f%%",n?100.0*completed/n:0.0); setText(hRate,buf);
    sprintf(buf,"%d",violations); setText(hDeadline,buf);
    sprintf(buf,"%.2f s",exec); setText(hExec,buf);
    sprintf(buf,"%.4f",energy); setText(hEnergy,buf);
    sprintf(buf,"%s complete  |  %d of %d jobs selected",label,completed,n); setText(hStatus,buf);
    InvalidateRect(GetParent(hStatus),NULL,FALSE);
}

static void runEFT(void) {
    int n;
    if(!totalJobs){MessageBoxA(NULL,"Load google_jobs.csv first.","Dataset not loaded",MB_ICONWARNING);return;}
    n=getWorkloadSize(); copyJobs(workJobs,allJobs,n); mergeSort(workJobs,0,n-1); scheduleEFT(workJobs,n); showMetrics(workJobs,n,"Greedy EFT");
}
static void runFCFS(void) {
    int n;
    if(!totalJobs){MessageBoxA(NULL,"Load google_jobs.csv first.","Dataset not loaded",MB_ICONWARNING);return;}
    n=getWorkloadSize(); copyJobs(workJobs,allJobs,n); scheduleFCFS(workJobs,n); showMetrics(workJobs,n,"FCFS");
}
static void compareBoth(void) {
    Job eft[MAX_JOBS],fcfs[MAX_JOBS]; int n,e,f;
    if(!totalJobs){MessageBoxA(NULL,"Load google_jobs.csv first.","Dataset not loaded",MB_ICONWARNING);return;}
    n=getWorkloadSize(); copyJobs(eft,allJobs,n); copyJobs(fcfs,allJobs,n);
    mergeSort(eft,0,n-1); scheduleEFT(eft,n); scheduleFCFS(fcfs,n);
    e=selectedCount(eft,n); f=selectedCount(fcfs,n);
    chartEFT=e; chartFCFS=f; chartN=n; chartReady=1;
    InvalidateRect(hChart,NULL,TRUE); UpdateWindow(hChart);
    copyJobs(workJobs,eft,n); showMetrics(workJobs,n,"Comparison complete - graph shows EFT vs FCFS");
}

static HWND makeLabel(HWND p,const char *txt,int x,int y,int w,int h,HFONT font) {
    HWND c=CreateWindowA("STATIC",txt,WS_CHILD|WS_VISIBLE|SS_LEFT,x,y,w,h,p,NULL,NULL,NULL);
    SendMessage(c,WM_SETFONT,(WPARAM)font,TRUE); return c;
}
static HWND makeButton(HWND p,const char *txt,int id,int x,int y,int w,int h) {
    HWND b=CreateWindowA("BUTTON",txt,WS_CHILD|WS_VISIBLE|BS_OWNERDRAW,x,y,w,h,p,(HMENU)(INT_PTR)id,NULL,NULL);
    SendMessage(b,WM_SETFONT,(WPARAM)hButtonFont,TRUE); return b;
}
static void roundRect(HDC dc,int l,int t,int r,int b,int radius,COLORREF fill,COLORREF border) {
    HBRUSH br=CreateSolidBrush(fill); HPEN pen=CreatePen(PS_SOLID,1,border);
    HGDIOBJ oldB=SelectObject(dc,br),oldP=SelectObject(dc,pen);
    RoundRect(dc,l,t,r,b,radius,radius);
    SelectObject(dc,oldB); SelectObject(dc,oldP); DeleteObject(br); DeleteObject(pen);
}
static void drawTextSimple(HDC dc,const char *txt,int x,int y,int w,int h,HFONT font,COLORREF color,UINT flags) {
    RECT r={x,y,x+w,y+h}; HFONT old=(HFONT)SelectObject(dc,font);
    SetBkMode(dc,TRANSPARENT); SetTextColor(dc,color); DrawTextA(dc,txt,-1,&r,flags);
    SelectObject(dc,old);
}
static void drawMetricCard(HDC dc,int x,int y,int w,int h,const char *title,COLORREF accent) {
    roundRect(dc,x,y,x+w,y+h,14,RGB(255,255,255),RGB(216,228,239));
    HBRUSH a=CreateSolidBrush(accent); RECT ar={x,y,x+6,y+h}; FillRect(dc,&ar,a); DeleteObject(a);
    drawTextSimple(dc,title,x+18,y+13,w-30,22,hSmallFont,C_MUTED,DT_LEFT|DT_SINGLELINE|DT_VCENTER);
}
static void drawPanel(HDC dc,int x,int y,int w,int h,const char *title) {
    roundRect(dc,x,y,x+w,y+h,16,RGB(255,255,255),RGB(211,225,238));
    drawTextSimple(dc,title,x+20,y+14,w-40,28,hSectionFont,C_NAVY,DT_LEFT|DT_SINGLELINE|DT_VCENTER);
}

static LRESULT CALLBACK ChartProc(HWND hwnd,UINT msg,WPARAM wParam,LPARAM lParam) {
    switch(msg) {
        case WM_PAINT: {
            PAINTSTRUCT ps; HDC dc=BeginPaint(hwnd,&ps); RECT rc; GetClientRect(hwnd,&rc);
            HBRUSH bg=CreateSolidBrush(RGB(255,255,255)); FillRect(dc,&rc,bg); DeleteObject(bg);
            HPEN border=CreatePen(PS_SOLID,1,RGB(211,225,238)); HGDIOBJ oldP=SelectObject(dc,border);
            HGDIOBJ oldB=SelectObject(dc,GetStockObject(NULL_BRUSH)); RoundRect(dc,0,0,rc.right-1,rc.bottom-1,14,14);
            SelectObject(dc,oldB); SelectObject(dc,oldP); DeleteObject(border);
            drawTextSimple(dc,"EFT vs FCFS - Completed Jobs",18,12,rc.right-36,28,hSectionFont,C_NAVY,DT_LEFT|DT_SINGLELINE|DT_VCENTER);
            if(!chartReady) {
                drawTextSimple(dc,"Click COMPARE BOTH to generate the comparison graph.",18,58,rc.right-36,50,hBodyFont,C_MUTED,DT_CENTER|DT_VCENTER|DT_WORDBREAK);
            } else {
                int rawMax=chartEFT>chartFCFS?chartEFT:chartFCFS; if(rawMax<1) rawMax=1;
                int step=((rawMax+4)/5);
                if(step<10) step=10;
                else if(step<50) step=((step+9)/10)*10;
                else step=((step+49)/50)*50;
                int maxv=step*5;
                int left=62, right=rc.right-18, top=58, base=rc.bottom-70, avail=base-top;
                int barW=58, x1=92, x2=202;
                int h1=(chartEFT*avail)/maxv, h2=(chartFCFS*avail)/maxv;
                char buf[96]; int t;
                HPEN grid=CreatePen(PS_SOLID,1,RGB(226,234,241));
                HPEN axis=CreatePen(PS_SOLID,1,RGB(130,153,174));
                for(t=0;t<=5;t++) {
                    int y=base-(t*avail/5);
                    oldP=SelectObject(dc,grid); MoveToEx(dc,left,y,NULL); LineTo(dc,right,y); SelectObject(dc,oldP);
                    sprintf(buf,"%d",t*step);
                    drawTextSimple(dc,buf,8,y-9,45,18,hSmallFont,C_MUTED,DT_RIGHT|DT_SINGLELINE);
                }
                oldP=SelectObject(dc,axis);
                MoveToEx(dc,left,top,NULL); LineTo(dc,left,base); LineTo(dc,right,base);
                SelectObject(dc,oldP); DeleteObject(grid); DeleteObject(axis);
                drawTextSimple(dc,"Selected Jobs",2,top+42,52,42,hSmallFont,C_TEXT,DT_CENTER|DT_WORDBREAK);
                HBRUSH b1=CreateSolidBrush(C_GREEN); RECT r1={x1,base-h1,x1+barW,base}; FillRect(dc,&r1,b1); DeleteObject(b1);
                HBRUSH b2=CreateSolidBrush(C_PURPLE); RECT r2={x2,base-h2,x2+barW,base}; FillRect(dc,&r2,b2); DeleteObject(b2);
                sprintf(buf,"%d",chartEFT); drawTextSimple(dc,buf,x1-10,base-h1-24,barW+20,20,hSectionFont,C_GREEN,DT_CENTER|DT_SINGLELINE);
                sprintf(buf,"%d",chartFCFS); drawTextSimple(dc,buf,x2-10,base-h2-24,barW+20,20,hSectionFont,C_PURPLE,DT_CENTER|DT_SINGLELINE);
                drawTextSimple(dc,"EFT",x1-10,base+4,barW+20,18,hSmallFont,C_TEXT,DT_CENTER|DT_SINGLELINE);
                drawTextSimple(dc,"FCFS",x2-10,base+4,barW+20,18,hSmallFont,C_TEXT,DT_CENTER|DT_SINGLELINE);
                drawTextSimple(dc,"Scheduling Algorithm",left,base+23,right-left,18,hSmallFont,C_TEXT,DT_CENTER|DT_SINGLELINE);
                sprintf(buf,"Workload: %d jobs",chartN); drawTextSimple(dc,buf,18,rc.bottom-22,rc.right-36,16,hSmallFont,C_MUTED,DT_RIGHT|DT_SINGLELINE);
            }
            EndPaint(hwnd,&ps); return 0;
        }
        case WM_ERASEBKGND: return 1;
    }
    return DefWindowProc(hwnd,msg,wParam,lParam);
}

static void createUI(HWND hwnd) {
    LVCOLUMNA col={0};
    hTitleFont=CreateFontA(-32,0,0,0,FW_BOLD,0,0,0,DEFAULT_CHARSET,OUT_DEFAULT_PRECIS,CLIP_DEFAULT_PRECIS,CLEARTYPE_QUALITY,DEFAULT_PITCH,"Segoe UI");
    hSubFont=CreateFontA(-15,0,0,0,FW_NORMAL,0,0,0,DEFAULT_CHARSET,0,0,CLEARTYPE_QUALITY,0,"Segoe UI");
    hSectionFont=CreateFontA(-18,0,0,0,FW_BOLD,0,0,0,DEFAULT_CHARSET,0,0,CLEARTYPE_QUALITY,0,"Segoe UI Semibold");
    hBodyFont=CreateFontA(-16,0,0,0,FW_NORMAL,0,0,0,DEFAULT_CHARSET,0,0,CLEARTYPE_QUALITY,0,"Segoe UI");
    hSmallFont=CreateFontA(-14,0,0,0,FW_NORMAL,0,0,0,DEFAULT_CHARSET,0,0,CLEARTYPE_QUALITY,0,"Segoe UI");
    hMetricFont=CreateFontA(-25,0,0,0,FW_BOLD,0,0,0,DEFAULT_CHARSET,0,0,CLEARTYPE_QUALITY,0,"Segoe UI Semibold");
    hButtonFont=CreateFontA(-15,0,0,0,FW_BOLD,0,0,0,DEFAULT_CHARSET,0,0,CLEARTYPE_QUALITY,0,"Segoe UI Semibold");

    makeLabel(hwnd,"Cloud Data Centre Job Scheduler",42,26,650,42,hTitleFont);
    makeLabel(hwnd,"Greedy EFT + Merge Sort  |  FCFS Baseline  |  Google ClusterData2019",44,68,700,25,hSubFont);
    makeLabel(hwnd,"C  /  DAA PROJECT",1010,42,180,24,hButtonFont);

    makeLabel(hwnd,"WORKLOAD",52,132,150,16,hSmallFont);
    hWorkload=CreateWindowA("COMBOBOX","",WS_CHILD|WS_VISIBLE|CBS_DROPDOWNLIST|WS_VSCROLL,52,158,180,160,hwnd,(HMENU)(INT_PTR)ID_WORKLOAD,NULL,NULL);
    SendMessage(hWorkload,WM_SETFONT,(WPARAM)hBodyFont,TRUE);
    SendMessageA(hWorkload,CB_ADDSTRING,0,(LPARAM)"100 jobs - Small");
    SendMessageA(hWorkload,CB_ADDSTRING,0,(LPARAM)"500 jobs - Medium");
    SendMessageA(hWorkload,CB_ADDSTRING,0,(LPARAM)"1000 jobs - Large");
    SendMessage(hWorkload,CB_SETCURSEL,2,0);

    makeButton(hwnd,"LOAD DATASET",ID_LOAD,260,148,145,42);
    makeButton(hwnd,"RUN GREEDY EFT",ID_EFT,420,148,160,42);
    makeButton(hwnd,"RUN FCFS",ID_FCFS,595,148,125,42);
    makeButton(hwnd,"COMPARE BOTH",ID_COMPARE,735,148,145,42);
    makeButton(hwnd,"RESET",ID_RESET,895,148,105,42);
    makeButton(hwnd,"EXIT",ID_EXIT,1015,148,105,42);

    hCompleted=makeLabel(hwnd,"-",62,268,145,34,hMetricFont);
    hRejected=makeLabel(hwnd,"-",257,268,145,34,hMetricFont);
    hRate=makeLabel(hwnd,"-",452,268,145,34,hMetricFont);
    hDeadline=makeLabel(hwnd,"-",647,268,145,34,hMetricFont);
    hExec=makeLabel(hwnd,"-",842,268,145,34,hMetricFont);
    hEnergy=makeLabel(hwnd,"-",1037,268,145,34,hMetricFont);

    hList=CreateWindowExA(0,WC_LISTVIEWA,"",WS_CHILD|WS_VISIBLE|LVS_REPORT|LVS_SINGLESEL|WS_TABSTOP,48,382,560,288,hwnd,(HMENU)(INT_PTR)ID_LIST,NULL,NULL);
    ListView_SetExtendedListViewStyle(hList,LVS_EX_FULLROWSELECT|LVS_EX_GRIDLINES|LVS_EX_DOUBLEBUFFER);
    ListView_SetBkColor(hList,RGB(255,255,255)); ListView_SetTextBkColor(hList,RGB(255,255,255)); ListView_SetTextColor(hList,C_TEXT);
    col.mask=LVCF_TEXT|LVCF_WIDTH|LVCF_FMT; col.fmt=LVCFMT_LEFT;
    col.cx=120; col.pszText="Job ID"; ListView_InsertColumn(hList,0,&col);
    col.cx=200; col.pszText="Start Time"; ListView_InsertColumn(hList,1,&col);
    col.cx=200; col.pszText="Finish Time"; ListView_InsertColumn(hList,2,&col);
    SendMessage(hList,WM_SETFONT,(WPARAM)hBodyFont,TRUE);

    hChart=CreateWindowExA(0,"ComparisonChart","",WS_CHILD|WS_VISIBLE,625,382,300,288,hwnd,(HMENU)(INT_PTR)ID_CHART,NULL,NULL);

    makeLabel(hwnd,"Greedy EFT (Proposed)",950,395,220,26,hSectionFont);
    makeLabel(hwnd,"Sort by finish time using Merge Sort\r\nSelect when startTime >= lastFinishTime\r\nUpdate lastFinishTime after selection",950,430,220,76,hSmallFont);
    makeLabel(hwnd,"TIME",950,512,55,20,hSmallFont); makeLabel(hwnd,"O(n log n)",1010,508,145,27,hSectionFont);
    makeLabel(hwnd,"SPACE",950,542,55,20,hSmallFont); makeLabel(hwnd,"O(n)",1010,538,145,27,hSectionFont);

    makeLabel(hwnd,"FCFS (Baseline)",950,580,220,26,hSectionFont);
    makeLabel(hwnd,"Processes jobs in original dataset order",950,615,220,42,hSmallFont);

    hStatus=makeLabel(hwnd,"Ready  |  Load the dataset to begin",66,713,1010,24,hBodyFont);
}

static void paintDashboard(HWND hwnd,HDC dc) {
    RECT client; GetClientRect(hwnd,&client);
    HBRUSH bg=CreateSolidBrush(C_BG); FillRect(dc,&client,bg); DeleteObject(bg);

    RECT header={0,0,client.right,108}; HBRUSH nav=CreateSolidBrush(C_NAVY); FillRect(dc,&header,nav); DeleteObject(nav);
    RECT stripe={0,104,client.right,108}; HBRUSH cy=CreateSolidBrush(C_CYAN); FillRect(dc,&stripe,cy); DeleteObject(cy);

    drawPanel(dc,32,120,1135,90,"Scheduler Controls");
    drawMetricCard(dc,32,226,180,100,"COMPLETED JOBS",C_GREEN);
    drawMetricCard(dc,227,226,180,100,"REJECTED JOBS",C_RED);
    drawMetricCard(dc,422,226,180,100,"COMPLETION RATE",C_BLUE);
    drawMetricCard(dc,617,226,180,100,"DEADLINE MISSES",C_AMBER);
    drawMetricCard(dc,812,226,180,100,"TOTAL EXECUTION",C_PURPLE);
    drawMetricCard(dc,1007,226,180,100,"ENERGY SCORE",C_CYAN);

    drawPanel(dc,32,344,590,344,"Selected Jobs  -  first 100 displayed");
    drawPanel(dc,936,344,251,344,"Algorithm Analysis");

    roundRect(dc,32,700,1155,50+700,14,RGB(229,240,249),RGB(199,220,237));
    HBRUSH dot=CreateSolidBrush(totalJobs?C_GREEN:C_AMBER); HGDIOBJ old=SelectObject(dc,dot); Ellipse(dc,48,715,60,727); SelectObject(dc,old); DeleteObject(dot);

    drawTextSimple(dc,"C LANGUAGE",1030,80,145,20,hSmallFont,RGB(174,210,239),DT_RIGHT|DT_SINGLELINE);
}

static COLORREF buttonColor(int id) {
    switch(id){
        case ID_LOAD:return C_BLUE;
        case ID_EFT:return C_GREEN;
        case ID_FCFS:return C_PURPLE;
        case ID_COMPARE:return C_CYAN;
        case ID_RESET:return RGB(86,107,126);
        case ID_EXIT:return C_RED;
    } return C_BLUE;
}

static void drawOwnerButton(const DRAWITEMSTRUCT *dis) {
    char txt[80]; RECT r=dis->rcItem; COLORREF c=buttonColor((int)dis->CtlID);
    if(dis->itemState & ODS_SELECTED) c=RGB(GetRValue(c)*4/5,GetGValue(c)*4/5,GetBValue(c)*4/5);
    HBRUSH br=CreateSolidBrush(c); HPEN pen=CreatePen(PS_SOLID,1,c);
    HGDIOBJ oldB=SelectObject(dis->hDC,br),oldP=SelectObject(dis->hDC,pen);
    RoundRect(dis->hDC,r.left,r.top,r.right,r.bottom,12,12);
    SelectObject(dis->hDC,oldB); SelectObject(dis->hDC,oldP); DeleteObject(br); DeleteObject(pen);
    GetWindowTextA(dis->hwndItem,txt,sizeof(txt));
    HFONT oldF=(HFONT)SelectObject(dis->hDC,hButtonFont); SetBkMode(dis->hDC,TRANSPARENT); SetTextColor(dis->hDC,RGB(255,255,255));
    DrawTextA(dis->hDC,txt,-1,&r,DT_CENTER|DT_VCENTER|DT_SINGLELINE); SelectObject(dis->hDC,oldF);
    if(dis->itemState & ODS_FOCUS){RECT f=r; InflateRect(&f,-4,-4); DrawFocusRect(dis->hDC,&f);}
}

static LRESULT CALLBACK WndProc(HWND hwnd,UINT msg,WPARAM wParam,LPARAM lParam) {
    switch(msg) {
        case WM_CREATE: createUI(hwnd); return 0;
        case WM_PAINT: { PAINTSTRUCT ps; HDC dc=BeginPaint(hwnd,&ps); paintDashboard(hwnd,dc); EndPaint(hwnd,&ps); return 0; }
        case WM_DRAWITEM: drawOwnerButton((const DRAWITEMSTRUCT*)lParam); return TRUE;
        case WM_COMMAND:
            switch(LOWORD(wParam)) {
                case ID_LOAD: {
                    char b[160];
                    totalJobs=loadJobsFromCSV("google_jobs.csv",allJobs,MAX_JOBS);
                    if(!totalJobs) totalJobs=loadJobsFromCSV("../google_jobs.csv",allJobs,MAX_JOBS);
                    if(totalJobs){sprintf(b,"Dataset ready  |  Google ClusterData2019  |  %d valid jobs loaded",totalJobs);setText(hStatus,b);InvalidateRect(hwnd,NULL,FALSE);}
                    else MessageBoxA(hwnd,"Could not find google_jobs.csv. Keep scheduler_gui.exe in the project root.","Dataset Load Error",MB_OK|MB_ICONERROR);
                    return 0;
                }
                case ID_EFT:runEFT();return 0;
                case ID_FCFS:runFCFS();return 0;
                case ID_COMPARE:compareBoth();return 0;
                case ID_RESET:clearResults();chartReady=0;chartEFT=chartFCFS=chartN=0;InvalidateRect(hChart,NULL,TRUE);setText(hStatus,totalJobs?"Reset complete  |  Dataset remains loaded":"Ready  |  Load the dataset to begin");InvalidateRect(hwnd,NULL,FALSE);return 0;
                case ID_EXIT:DestroyWindow(hwnd);return 0;
            } break;
        case WM_CTLCOLORSTATIC: {
            HDC dc=(HDC)wParam; HWND c=(HWND)lParam;
            SetBkMode(dc,TRANSPARENT);
            if(c==hCompleted) SetTextColor(dc,C_GREEN);
            else if(c==hRejected) SetTextColor(dc,C_RED);
            else if(c==hRate) SetTextColor(dc,C_BLUE);
            else if(c==hDeadline) SetTextColor(dc,C_AMBER);
            else if(c==hExec) SetTextColor(dc,C_PURPLE);
            else if(c==hEnergy) SetTextColor(dc,C_CYAN);
            else if(c==hStatus) SetTextColor(dc,C_TEXT);
            else {
                RECT rc; GetWindowRect(c,&rc); POINT p={rc.left,rc.top}; ScreenToClient(hwnd,&p);
                if(p.y<108) SetTextColor(dc,RGB(255,255,255)); else SetTextColor(dc,C_TEXT);
            }
            return (LRESULT)GetStockObject(NULL_BRUSH);
        }
        case WM_CTLCOLORLISTBOX: SetBkColor((HDC)wParam,RGB(255,255,255)); SetTextColor((HDC)wParam,C_TEXT); return (LRESULT)hWhiteBrush;
        case WM_ERASEBKGND:return 1;
        case WM_DESTROY:
            DeleteObject(hTitleFont);DeleteObject(hSubFont);DeleteObject(hSectionFont);DeleteObject(hBodyFont);DeleteObject(hSmallFont);DeleteObject(hMetricFont);DeleteObject(hButtonFont);
            DeleteObject(hWindowBrush);DeleteObject(hWhiteBrush);PostQuitMessage(0);return 0;
    }
    return DefWindowProc(hwnd,msg,wParam,lParam);
}

int WINAPI WinMain(HINSTANCE hInst,HINSTANCE hPrev,LPSTR cmd,int show) {
    WNDCLASSEXA wc={0}; HWND hwnd; MSG msg; INITCOMMONCONTROLSEX ic={sizeof(ic),ICC_LISTVIEW_CLASSES};
    InitCommonControlsEx(&ic); hWindowBrush=CreateSolidBrush(C_BG); hWhiteBrush=CreateSolidBrush(RGB(255,255,255));
    { WNDCLASSEXA cc={0}; cc.cbSize=sizeof(cc); cc.lpfnWndProc=ChartProc; cc.hInstance=hInst; cc.hCursor=LoadCursor(NULL,IDC_ARROW); cc.hbrBackground=hWhiteBrush; cc.lpszClassName="ComparisonChart"; if(!RegisterClassExA(&cc)) return 1; }
    wc.cbSize=sizeof(wc);wc.style=CS_HREDRAW|CS_VREDRAW;wc.lpfnWndProc=WndProc;wc.hInstance=hInst;wc.hCursor=LoadCursor(NULL,IDC_ARROW);wc.hIcon=LoadIcon(NULL,IDI_APPLICATION);wc.hbrBackground=hWindowBrush;wc.lpszClassName="CloudSchedulerProfessional";
    if(!RegisterClassExA(&wc)) return 1;
    hwnd=CreateWindowExA(0,"CloudSchedulerProfessional","Cloud Data Centre Job Scheduler",WS_OVERLAPPED|WS_CAPTION|WS_SYSMENU|WS_MINIMIZEBOX,CW_USEDEFAULT,CW_USEDEFAULT,1220,800,NULL,NULL,hInst,NULL);
    if(!hwnd)return 1;ShowWindow(hwnd,show);UpdateWindow(hwnd);
    while(GetMessage(&msg,NULL,0,0)>0){TranslateMessage(&msg);DispatchMessage(&msg);}return(int)msg.wParam;
}
