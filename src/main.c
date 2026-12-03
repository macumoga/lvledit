#include <stdio.h>
#include "edit.h"
void nltonul(char* str){
	if(!*str){
		*str = 0;
		return;
	}
	for(u8 i = 1; i; ++i){
		if(str[i] == '\n' || !str[i]){
			str[i] = 0;
			break;
		}
	}
	return;
}

int main(){

	volatile Tile* vtp;
	volatile FILE* vfp;

	Level uLev = loadnew();

	char cmd;
	char sparams[256];
	char vparams[6];
	char nparams = 0;
	putc('>',stdout);
	putc('>',stdout);
	putc(' ',stdout);

	while(1){

		scanf(" %c ", &cmd);
		fgets(sparams,255,stdin);
		nltonul(sparams);

		switch (cmd){
			case 'n':

				lvldelete(&uLev);
				uLev = loadnew();
				vtp = uLev.tileMap;
				break;

			case 'l':

				vfp = fopen(sparams,"rb");
				if(!vfp) break;

				puts("File Acquired. Attempting Load.");

				lvldelete(&uLev);
				uLev = loadfile((FILE*)vfp);
				vtp = uLev.tileMap;
				break;

			case 't':

				if(!vtp){
					puts("Tilemap is missing.");
					break;
				}
				nparams = sscanf(
					sparams,
					"%x %x %d %d %d %d",
					vparams,vparams+1,vparams+2,vparams+3,vparams+4,vparams+5
				);
				if(nparams == 4){
					Tile tl = {.graphics = vparams[0], .property = vparams[1]};
					Point pt = {.x = vparams[2], .y = vparams[3]};
					fill(&uLev,tl,pt,pt);
					break;
				}
				if(nparams == 6){
					Tile tl = {.graphics = vparams[0], .property = vparams[1]};
					Point pt = {.x = vparams[2], .y = vparams[3]};
					Point pt2 = {.x = vparams[4], .y = vparams[5]};
					fill(&uLev,tl,pt,pt2);
					break;
				}
		
				puts("Irregular parameter count.");
				break;

			case 'e':

				nparams = sscanf(
					sparams,
					"%d %d %x",
					vparams,vparams+1,vparams+2
				);
				if(nparams == 1){
					delent(&uLev,vparams[0]);
					break;
				}
				if(nparams == 3){
					Entity nt = {.position.x = vparams[0], .position.y = vparams[1], .entityType = vparams[2]};
					addent(&uLev,nt);
					break;
				}
		
				puts("Irregular parameter count.");
				break;

			case 's':
				
				if(!*sparams){
					savesess(&uLev);
					break;
				}
				vfp = fopen(sparams,"rb");
				if(!vfp) break;
				savefile(&uLev,vfp);
				break;

			case 'v':

				cmd = sparams[0];

				if(cmd == 't'){
					vwtiles(&uLev);
					break;
				}

				if(cmd == 'e'){
					vwents(&uLev);
					break;
				}

				puts("Unknown Selection.");
				break;

			default:
				break;
		}

		if(cmd == 'x') break;

	}

	savesess(&uLev);
	lvldelete(&uLev);
	return 0;

}