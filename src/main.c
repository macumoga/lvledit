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

	volatile Tile* vtp = NULL;
	volatile FILE* vfp = NULL;
	//void* useless = NULL;

	Level uLev = loadnew();

	char cmd;
	char sparams[256];
	u8 vparams[6];
	char nparams = 0;
	(void)putc('>',stdout);
	(void)putc('>',stdout);
	(void)putc(' ',stdout);

	while(1){

		(void)scanf(" %c ", &cmd);
		(void)fgets(sparams,255,stdin);
		nltonul(sparams);

		switch (cmd){
			case 'n':

				lvldelete(&uLev);
				uLev = loadnew();
				vtp = uLev.tileMap;
				if(!vtp) (void)puts("Tilemap is missing.");
				break;

			case 'l':

				vfp = fopen(sparams,"rb");
				if(!vfp){
					(void)puts("No such file.");
					break;
				}

				(void)puts("File Acquired. Attempting Load.");

				lvldelete(&uLev);
				uLev = loadfile((FILE*)vfp);
				vtp = uLev.tileMap;
				if(!vtp) (void)puts("Tilemap is missing.");
				break;

			case 't':

				if(!vtp){
					(void)puts("Tilemap is missing.");
					break;
				}
				nparams = sscanf(
					sparams,
					"%hhx %hhx %hhd %hhd %hhd %hhd",
					vparams,vparams+1,(signed char*)vparams+2,
					(signed char*)vparams+3,(signed char*)vparams+4,(signed char*)vparams+5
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
		
				(void)puts("Irregular parameter count.");
				break;

			case 'e':

				nparams = sscanf(
					sparams,
					"%hhd %hhd %hhx",
					(signed char*)vparams,(signed char*)vparams+1,vparams+2
				);
				if(nparams == 1){
					cmd = (char)delent(&uLev,vparams[0]);
					if(cmd) puts("Something went wrong.");
					break;
				}
				if(nparams == 3){
					Entity nt = {.position.x = vparams[0], .position.y = vparams[1], .entityType = vparams[2]};
					cmd = (char)addent(&uLev,nt);
					if(cmd) puts("Something went wrong.");
					break;
				}
		
				(void)puts("Irregular parameter count.");
				break;

			case 's':
				
				if(!*sparams){
					(void)savesess(&uLev);
					break;
				}
				vfp = fopen(sparams,"rb");
				if(!vfp){
					(void)puts("No such file.");
					break;
				}
				cmd = (char)savefile(&uLev,(FILE*)vfp);
				if(cmd) (void)puts("Something went wrong.");
				break;

			case 'v':

				cmd = sparams[0];

				if(cmd == 't'){
					if(!vtp){
						(void)puts("Tilemap is missing.");
						break;
					}
					vwtiles(&uLev);
					break;
				}

				if(cmd == 'e'){
					vwents(&uLev);
					break;
				}

				(void)puts("Unknown Selection.");
				break;

			default:
				(void)puts("Unknown Command.");
				break;
		}

		if(cmd == 'x') break;

	}

	(void)savesess(&uLev);
	lvldelete(&uLev);

	return 0;

}