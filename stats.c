#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
static int getint(const char*s,const char*k){const char*p=strstr(s,k);return p?atoi(p+strlen(k)):0;}
int main(void){
 int port=getenv("PORT")?atoi(getenv("PORT")):8080;
 int srv=socket(AF_INET,SOCK_STREAM,0);int one=1;setsockopt(srv,SOL_SOCKET,SO_REUSEADDR,&one,sizeof one);
 struct sockaddr_in a={.sin_family=AF_INET,.sin_port=htons(port),.sin_addr={INADDR_ANY}};
 if(bind(srv,(void*)&a,sizeof a)||listen(srv,16))return 1;
 for(;;){int c=accept(srv,0,0);if(c<0)continue;char req[2048];recv(c,req,sizeof req-1,0);
  char buf[65536]="";FILE*f=popen("curl -s -H 'User-Agent: nelson-c-stats' https://api.github.com/users/Junior-Unix","r");
  if(f){size_t r=fread(buf,1,sizeof buf-1,f);(void)r;pclose(f);}
  int repos=getint(buf,"\"public_repos\":");int fol=getint(buf,"\"followers\":");int fing=getint(buf,"\"following\":");
  char svg[2048];int n=snprintf(svg,sizeof svg,
   "<svg xmlns='http://www.w3.org/2000/svg' width='460' height='170'><rect width='460' height='170' rx='10' fill='#0d1117'/>"
   "<text x='25' y='40' fill='#4CC2FF' font-family='monospace' font-size='20'>Nelson Leme — GitHub</text>"
   "<text x='25' y='85' fill='#ffffff' font-family='monospace' font-size='16'>Repositorios publicos: %d</text>"
   "<text x='25' y='115' fill='#ffffff' font-family='monospace' font-size='16'>Seguidores: %d   Seguindo: %d</text>"
   "<text x='25' y='150' fill='#8764B8' font-family='monospace' font-size='13'>servido em C, sem frameworks — Save, first!</text></svg>",repos,fol,fing);
  char head[256];int h=snprintf(head,sizeof head,"HTTP/1.1 200 OK\r\nContent-Type: image/svg+xml\r\nContent-Length: %d\r\nCache-Control: max-age=3600\r\n\r\n",n);
  send(c,head,h,0);send(c,svg,n,0);close(c);}
}
