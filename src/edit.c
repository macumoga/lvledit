#include "edit.h"
#include <stdlib.h>
#define bool u8
#define i16 int16_t

void swap(i8* x, i8* y){
	if(x == y) return;
	*x ^= *y;
	*y ^= *x;
	*x ^= *y;
	return;
}

//NOTE: A "user point" is 1-indexed (1-20),(1-15) compared to an internal point (0-19),(0-14)

//For user points
bool OOB(Point pt){
	return (pt.x > width || pt.x < 1) || (pt.y > height || pt.y < 1);
}

//Takes a user point and converts it to a tile position
i16 trupos(Point pt){
	if(OOB(pt)) return -1;
	return (pt.x - 1) + ((pt.y - 1) * width);
}

//Trupos will do this automatically before point conversion (use this for Entities)
Point rawpt(Point userpt){
	Point ptn = {userpt.x - 1, userpt.y - 1};
	return ptn;
}

bool Tile__equal(Tile jeca, Tile sugan){
	return (jeca.graphics == sugan.graphics) && (jeca.property == sugan.property);
}

/* Header Functions */

Level loadnew(){
	Level new;
	new.tileMap = calloc(height*width,sizeof(Tile));
	new.entities = NULL;
	new.entityCount = 0;
	return new;
}

errcode addent(Level* eto, Entity candidate){
	if(eto->entityCount == 0xff) return 2;
	volatile Entity* vent = realloc(eto->entities,++eto->entityCount);
	if(vent) eto->entities = (Entity*)vent;
	else return 1;
	eto->entities[eto->entityCount-1] = candidate;
	return 0;
}

errcode delent(Level* eto, u8 index){
	if(index >= eto->entityCount) return 2;
	for(u8 i = index; i < eto->entityCount-1; ++i){
		eto->entities[i] = eto->entities[i+1];
	}
	if(!--eto->entityCount) free(eto->entities);
	else eto->entities = realloc(eto->entities,eto->entityCount);
	return 0;
}

errcode fill(Level* eto, Tile candidate, Point aa, Point bb){
	if(OOB(aa) || OOB(bb)) return 1;
	if(aa.x > bb.x) swap(&aa.x,&bb.x);
	if(aa.y > bb.y) swap(&aa.y,&bb.y);
	for(u8 y = aa.y; y <= bb.y; ++y){
		for(u8 x = aa.x; x <= bb.x; ++x){
			Point localtgt = {x,y};
			eto->tileMap[trupos(localtgt)] = candidate;
		}
	}
	return 0;
}

Level loadfile(FILE* infield){
	Level new = loadnew();
	
	{//Validation
		volatile Tile* vtp = (volatile Tile*) new.tileMap;
		if(!vtp) return new;
	}

	u8 buffer[3];
	{//Tiles
		i16 readhead = 0;
		i16 run = 0;
		Tile active;
		while(fread(buffer,3,1,infield)){
			active.graphics = buffer[0];
			active.property = buffer[1];
			run = buffer[2] + 1;
			for(readhead = readhead; run; ++readhead){
				--run;
				if(readhead == 300) continue;
				new.tileMap[readhead] = active;
			}
			if(readhead >= 300) break;
		}
		if(readhead != 300) fputs("WARNING: Tile Length Mismatch.\n",stderr);
	}

	{//Entities
		Entity active;
		errcode errs = 0;
		while(fread(buffer,3,1,infield)){
			if(!buffer[2]) break;
			active.position.x = buffer[0];
			active.position.y = buffer[1];
			active.entityType = buffer[2];
			errs = addent(&new,active);
			if(errs & 1) fputs("WARNING: Insufficient memory to add entity.\n",stderr);
			if(errs & 2) fputs("WARNING: Too many entities requested.",stderr);
			if(errs){buffer[2] = 0; break;}
		}
		if(buffer[2]) fputs("WARNING: Improperly terminated level.\n",stderr);
	}

	fclose(infield);
	return new;
}

errcode savefile(Level* eto, FILE* outfield){

	u8 outbuffer[3];
	{//Tiles
		Tile active = eto->tileMap[0];
		u8 repeat = 0;
		for(i16 i = 1; i < 300; ++i){
			if(!Tile__equal(eto->tileMap[i],active) || repeat == 0xff || i == 299){
				outbuffer[0] = active.graphics;
				outbuffer[1] = active.property;
				outbuffer[2] = repeat;
				fwrite(outbuffer,3,1,outfield);
				active = eto->tileMap[i];
				repeat = 0;
				continue;
			}
			++repeat;
		}
	}

	{//Entities
		Entity active;
		const u8 count = eto->entityCount;
		for(u8 i = 0; i < count; ++i){
			active = eto->entities[i];
			outbuffer[0] = active.position.x;
			outbuffer[1] = active.position.y;
			outbuffer[2] = active.entityType;
			fwrite(outbuffer,3,1,outfield);
		}
		outbuffer[0] = 0;
		outbuffer[1] = 0;
		outbuffer[2] = 0;
		fwrite(outbuffer,3,1,outfield);
	}

	fclose(outfield);
	return 0;
}

errcode savesess(Level* eto){
	volatile FILE* vfl = fopen("session.tlb","wb");
	if(!vfl) return 1;
	FILE* sfile = (FILE*) vfl;
	savefile(eto,sfile);
	return 0;
}

void lvldelete(Level* eto){
	volatile Tile* tp = eto->tileMap;
	volatile Entity* ep = eto->entities;
	if(tp) free((Tile*)tp);
	if(ep) free((Tile*)ep);
	eto->tileMap = NULL;
	eto->entities = NULL;
	eto->entityCount = 0;
	return;
}

void vwtiles(Level* eto){
	uint8_t row = 0;
	for(uint16_t i = 0; i < 300; ++i){
		if(!(i % 20)){
			(void)putc('\n',stdout);
			(void)printf("%2hhu",++row);
		}
		(void)printf(" %02hhx(%02hhx)",
			eto->tileMap[i].graphics,
			eto->tileMap[i].property
		);
	}
	return;
}

void vwents(Level* eto){
	for(uint16_t i = 0; i < eto->entityCount; ++i){
		printf("%3hhu: %hhx (%hhd, %hhd)\n",
			i,
			eto->entities[i].entityType,
			eto->entities[i].position.x,
			eto->entities[i].position.y
		);
	}
	return;
}