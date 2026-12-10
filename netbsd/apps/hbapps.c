/* Honey Badger Universe LLC - native handheld utilities, initial candidate. */
#define _XOPEN_SOURCE 700
#define _NETBSD_SOURCE 1
#include <curses.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <sys/statvfs.h>
#include <sys/utsname.h>
#ifdef __NetBSD__
#include <sys/sysctl.h>
#endif
#include <dirent.h>
#include <fcntl.h>
#include <unistd.h>
#include <signal.h>
#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <ctype.h>
#include <limits.h>
#ifndef PATH_MAX
#define PATH_MAX 1024
#endif
#define MAX_ENTRIES 256
#define NOTE_CAP 4096
static volatile sig_atomic_t interrupted;
static void stop(int sig) { (void)sig; interrupted=1; }
static void line(int y,const char *s) {
    if(y>=0 && y<LINES && COLS>1) mvaddnstr(y,0,s,COLS-1);
}
static void header(const char *s,const char *footer) {
    erase(); line(0,s); line(LINES-1,footer);
}
static void diskline(int y) {
    struct statvfs s; char b[128];
    if(statvfs(".",&s)==0) {
        unsigned long long unit=s.f_frsize?s.f_frsize:s.f_bsize;
        snprintf(b,sizeof b,"Disk free: %llu KiB / %llu KiB",
            (unsigned long long)s.f_bavail*unit/1024,
            (unsigned long long)s.f_blocks*unit/1024);
        line(y,b);
    } else line(y,"Disk information unavailable");
}
static void sysinfo(void) {
    struct utsname u; char b[160]; int ch;
    do {
        header("HB SysInfo","r: refresh   q: back");
        if(uname(&u)==0) {
            snprintf(b,sizeof b,"OS: %.35s %.35s",u.sysname,u.release); line(2,b);
            snprintf(b,sizeof b,"Machine: %.60s",u.machine); line(3,b);
            snprintf(b,sizeof b,"Host: %.60s",u.nodename); line(4,b);
        }
#ifdef __NetBSD__
        {
            uint64_t mem=0; size_t len=sizeof mem;
            if(sysctlbyname("hw.physmem64",&mem,&len,NULL,0)==0) {
                snprintf(b,sizeof b,"Physical memory: %llu KiB",(unsigned long long)(mem/1024)); line(5,b);
            } else line(5,"Physical memory: unavailable");
        }
#else
        line(5,"Host preview (not NetBSD)");
#endif
        diskline(6);
        snprintf(b,sizeof b,"Terminal: %d columns x %d rows",COLS,LINES); line(7,b);
        refresh(); ch=getch();
    } while(!interrupted && ch!='q' && ch!=27);
}
struct entry { char name[256]; int dir; };
static int cmp(const void *a,const void *b) {
    const struct entry *x=a,*y=b;
    if(x->dir!=y->dir) return y->dir-x->dir;
    return strcmp(x->name,y->name);
}
static void safe_text(char *out,size_t cap,const char *s) {
    size_t i=0;
    for(; i+1<cap && s[i];++i) out[i]=isprint((unsigned char)s[i])?s[i]:'?';
    out[i]=0;
}
static void files(void) {
    static struct entry e[MAX_ENTRIES]; char path[PATH_MAX],full[PATH_MAX],b[300],clean[256];
    int selected=0,top=0,n=0,dirty=1,truncated=0,ch; DIR *d; struct dirent *de;
    if(!getcwd(path,sizeof path)) return;
    while(!interrupted) {
        if(dirty) {
            n=0; top=selected=0; truncated=0; dirty=0; d=opendir(path);
            if(d) {
                while((de=readdir(d))!=NULL) {
                    struct stat st; int rc;
                    if(strcmp(de->d_name,".")==0) continue;
                    if(n==MAX_ENTRIES) { truncated=1; break; }
                    if(strlen(de->d_name)>=sizeof e[n].name) continue;
                    rc=snprintf(full,sizeof full,"%s/%s",path,de->d_name);
                    if(rc<0 || (size_t)rc>=sizeof full) continue;
                    strcpy(e[n].name,de->d_name);
                    e[n].dir=lstat(full,&st)==0 && S_ISDIR(st.st_mode);
                    ++n;
                }
                closedir(d); qsort(e,n,sizeof e[0],cmp);
            }
        }
        header("HB File Manager - read only","Arrows: browse  Enter: directory  r: refresh  q: back");
        safe_text(b,sizeof b,path); line(1,b);
        if(truncated) line(2,"First 256 entries only");
        if(n==0) line(3,"No readable entries");
        int rows=LINES-4;
        if(rows<1) rows=1;
        if(selected<top) top=selected;
        if(selected>=top+rows) top=selected-rows+1;
        for(int i=top;i<n && i<top+rows;i++) {
            safe_text(clean,sizeof clean,e[i].name);
            snprintf(b,sizeof b,"%s %s",e[i].dir?"[DIR]":"     ",clean);
            if(i==selected) attron(A_REVERSE);
            line(i-top+3,b);
            if(i==selected) attroff(A_REVERSE);
        }
        refresh(); ch=getch();
        if(ch=='q'||ch==27) break;
        if(ch=='r') dirty=1;
        if(ch==KEY_UP && selected>0) --selected;
        if(ch==KEY_DOWN && selected+1<n) ++selected;
        if((ch==KEY_ENTER||ch=='\n'||ch=='\r') && n && e[selected].dir) {
            int rc=snprintf(full,sizeof full,"%s/%s",path,e[selected].name);
            if(rc>=0 && (size_t)rc<sizeof full) {
                char *resolved=realpath(full,NULL);
                if(resolved) {
                    if(strlen(resolved)<sizeof path) { strcpy(path,resolved); dirty=1; }
                    free(resolved);
                }
            }
        }
    }
}
static int save_note(const char *buf,size_t n,char *path,size_t cap) {
    const char *home=getenv("HOME"); int fd,rc;
    if(!home || !*home) { errno=ENOENT; return -1; }
    rc=snprintf(path,cap,"%s/hb-note-XXXXXX",home);
    if(rc<0 || (size_t)rc>=cap) { errno=ENAMETOOLONG; return -1; }
    fd=mkstemp(path);
    if(fd<0) return -1;
    size_t off=0;
    while(off<n) {
        ssize_t z=write(fd,buf+off,n-off);
        if(z<0 && errno==EINTR) continue;
        if(z<=0) { int err=z==0?EIO:errno; close(fd); unlink(path); errno=err; return -1; }
        off+=(size_t)z;
    }
    if(fsync(fd)<0) { int err=errno; close(fd); unlink(path); errno=err; return -1; }
    if(close(fd)<0) { int err=errno; unlink(path); errno=err; return -1; }
    return 0;
}
static void notes(void) {
    char buf[NOTE_CAP]={0},path[PATH_MAX],status[256]="New note (4095 bytes maximum)";
    size_t n=0; int changed=0,ch;
    while(!interrupted) {
        int width=COLS>1?COLS-1:1,rows=LINES>4?LINES-4:1, row=0,col=0;
        for(size_t i=0;i<n;i++) { if(buf[i]=='\n'||col==width) { ++row; col=0; if(buf[i]=='\n') continue; } ++col; }
        int first=row>=rows?row-rows+1:0;
        header("HB Notes - new text note","Ctrl-S: save new file  Ctrl-Q: back  Backspace: edit");
        line(1,status); row=0; col=0;
        for(size_t i=0;i<n;i++) {
            if(buf[i]=='\n'||col==width) { ++row; col=0; if(buf[i]=='\n') continue; }
            if(row>=first && row-first<rows && row-first+2<LINES-1) mvaddch(row-first+2,col,(unsigned char)buf[i]);
            ++col;
        }
        refresh(); ch=getch();
        if(ch==17 || ch==27) {
            if(!changed) break;
            line(LINES-2,"Unsaved text: press y to discard, any other key to continue"); refresh();
            if(getch()=='y') break;
        } else if(ch==19) {
            if(save_note(buf,n,path,sizeof path)==0) {
                snprintf(status,sizeof status,"Saved: %.240s",path); changed=0;
            } else snprintf(status,sizeof status,"Save failed: %.220s",strerror(errno));
        } else if(ch==KEY_BACKSPACE || ch==127 || ch==8) {
            if(n) { buf[--n]=0; changed=1; }
        } else if(n+1<sizeof buf && (ch=='\n'||ch=='\r'||(ch>=32 && ch<=126))) {
            buf[n++]=(ch=='\r'?'\n':(char)ch); buf[n]=0; changed=1;
        }
    }
}
static void diagnostics(void) {
    char b[160]; int ch;
    do {
        header("HB Diagnostics - non-invasive","r: refresh   q: back");
        line(2,"Keyboard: press a key; no device probing");
        snprintf(b,sizeof b,"Display geometry: %d x %d",COLS,LINES); line(3,b);
        snprintf(b,sizeof b,"Terminal type: %.80s",getenv("TERM")?getenv("TERM"):"unknown"); line(4,b);
        line(5,isatty(STDIN_FILENO)?"Input is a terminal":"Input is not a terminal");
        diskline(6);
        time_t now=time(NULL); struct tm *tm=localtime(&now);
        if(tm && strftime(b,sizeof b,"Clock: %Y-%m-%d %H:%M:%S",tm)) line(7,b);
        refresh(); ch=getch();
        if(ch!=ERR && ch!='q' && ch!=27) {
            snprintf(b,sizeof b,"Key code: %d",ch); line(9,b); refresh();
            ch=getch();
        }
    } while(!interrupted && ch!='q' && ch!=27);
}
static void launcher(void) {
    const char *items[]={"HB SysInfo","HB File Manager","HB Notes","HB Diagnostics","Exit"};
    int sel=0,ch;
    while(!interrupted) {
        header("Honey Badger LX Utilities","Arrows: select   Enter: open   q: quit");
        for(int i=0;i<5;i++) { if(i==sel) attron(A_REVERSE); line(i+2,items[i]); if(i==sel) attroff(A_REVERSE); }
        refresh(); ch=getch();
        if(ch=='q'||ch==27) break;
        if(ch==KEY_UP && sel>0) --sel;
        if(ch==KEY_DOWN && sel<4) ++sel;
        if(ch=='\n'||ch=='\r'||ch==KEY_ENTER) {
            if(sel==0) sysinfo(); else if(sel==1) files(); else if(sel==2) notes(); else if(sel==3) diagnostics(); else break;
        }
    }
}
int main(int argc,char **argv) {
    const char *mode=argc>1?argv[1]:"launcher";
    if(argc>2 || (strcmp(mode,"launcher") && strcmp(mode,"sysinfo") && strcmp(mode,"files") && strcmp(mode,"notes") && strcmp(mode,"diagnostics"))) {
        fprintf(stderr,"usage: hb-lx [launcher|sysinfo|files|notes|diagnostics]\n"); return 2;
    }
    if(!isatty(STDIN_FILENO)||!isatty(STDOUT_FILENO)) { fputs("Interactive terminal required\n",stderr); return 1; }
    if(!initscr()) return 1;
    raw(); noecho(); keypad(stdscr,TRUE); curs_set(0); timeout(200);
    signal(SIGINT,stop); signal(SIGTERM,stop); signal(SIGHUP,stop);
    if(!strcmp(mode,"sysinfo")) sysinfo(); else if(!strcmp(mode,"files")) files(); else if(!strcmp(mode,"notes")) notes(); else if(!strcmp(mode,"diagnostics")) diagnostics(); else launcher();
    endwin(); return 0;
}
