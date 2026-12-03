#ifndef EDIT_H

	#define EDIT_H 1

	#include<stdint.h>
	#include <stdio.h>
	#define errcode uint8_t //Error codes
	#define u8 uint8_t //Type info and indicies
	#define i8 int8_t //Coordinates

	//0 = all clear
	//1 = failure(pointer)
	//2 = failure(other)

	typedef struct{

		u8 graphics;
		u8 property;

	}Tile;

	typedef struct{

		i8 x;
		i8 y;

	}Point;

	typedef struct{

		Point position;
		u8 entityType;

	}Entity;

	typedef struct{

		Tile* tileMap;
		Entity* entities;
		u8 entityCount;
		
	}Level;

	#define width 20
	#define height 15

	//Can produce NULL or blank tilemaps if something goes wrong.
	Level loadnew();//Can fail.

	//Supply your own valid FILE pointer. Will close for you.
	Level loadfile(FILE* infield);
	errcode savefile(Level* eto, FILE* outfield);

	errcode savesess(Level* eto); // Save to session.tlb. Suited for automatic saving.
	void lvldelete(Level* eto); //Frees pointers (does not free the Level* itself).

	/* Tile control. Validate your tilemap. */
	errcode fill(Level* eto, Tile candidate, Point aa, Point bb);

	/* Entity control. */
	errcode addent(Level* eto, Entity candidate);
	errcode delent(Level* eto, u8 index);

	/* View Level */
	void vwtiles(Level* eto);
	void vwents(Level* eto);
	
#endif