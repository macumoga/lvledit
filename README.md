# LVLEDIT - C

C implementation for lvledit. Suited to better metrics than the legacy implementation.

## Commands

 - **n:** New Level.
 - **l %s:** Load from file.
 - **s %s:** Save to file.
 - **s:** Save to session.tlb.
 - **t %x %x %d %d:** Set tile at position.
 - **t %x %x %d %d %d %d:** Set tiles in a rectangle.
 - **e %d %d %x:** Append an entity.
 - **e %u:** Delete the entity at index.
 - **v t:** View tilemap.
 - **v e:** View entities.

## About

The TEMI engine is a screen-by-screen fixed-screen platformer engine. This program Edits TLB files, which are the individual screens of a chapter. It contains both tiles, stored in run-length (graphics, property, repeats), and entities (x, y, type). Each data member is 1-byte each. Maximum of 255 entities supported. Tilemap covers for a 20x15 grid starting from top left. Points given are real points with the top left at (1,1). Defenition terminates on entity of type 0. A valid tlb will be able to produce 300 tiles, be of size 3n bytes, and be at least 9 bytes.