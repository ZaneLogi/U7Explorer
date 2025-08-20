#pragma once

#include <algorithm>
#include <vector>
#include <list>
#include <map>
#include <fstream>
using namespace std;

#include "StrUtil.h"

const int c_tiles_per_chunk		= 16; // in one direction
const int c_chunks_per_schunk	= 16;
const int c_tiles_per_schunk	= c_tiles_per_chunk*c_chunks_per_schunk;

const int c_tilesize			= 8;
const int c_chunksize			= c_tiles_per_chunk * c_tilesize;
const int c_superchunksize		= c_tiles_per_schunk * c_tilesize;

const int c_num_schunks			= 12;
const int c_num_chunks			= c_num_schunks * c_chunks_per_schunk;
const int c_num_tiles			= c_num_chunks * c_tiles_per_chunk;
const int c_num_pixels			= c_num_tiles * c_tilesize;

// Pointer Read help functions
inline UCHAR  READ_U1( PBYTE& p ) { UCHAR  n = *p;          p++;                 return n; }
inline  CHAR  READ_S1( PBYTE& p ) { CHAR   n = (CHAR)(*p);  p++;                 return n; }
inline USHORT READ_U2( PBYTE& p ) { USHORT n = *(PUSHORT)p; p += sizeof(USHORT); return n; }
inline  SHORT READ_S2( PBYTE& p ) { SHORT  n = *(PSHORT)p;  p += sizeof(SHORT);  return n; }
inline ULONG  READ_U4( PBYTE& p ) { ULONG  n = *(PULONG)p;  p += sizeof(ULONG);  return n; }
inline  LONG  READ_S4( PBYTE& p ) { LONG   n = *(PLONG)p;   p += sizeof(LONG);   return n; }

inline void SKIP( PBYTE& p, int n ) { p += n; }
inline void READ_BLOCK( PBYTE& p, PBYTE pd, int n )
{
	memcpy( pd, p, n );
	p += n;
}

//	Wrapping:
#define INCR_CHUNK(x) (((x) + 1) % c_num_chunks)
#define DECR_CHUNK(x) (((x) - 1 + c_num_chunks) % c_num_chunks)

#define INCR_TILE(x)  (((x) + 1) % c_num_tiles )
#define DECR_TILE(x)  (((x) - 1 + c_num_tiles ) % c_num_tiles )

#define OFFSET_TILE(x,step) (((x)+(step)+c_num_tiles)%c_num_tiles)

struct PAL
{
	LONG    count;
	RGBQUAD colors[256];
};

typedef WORD U7MAP[c_num_chunks][c_num_chunks];
typedef WORD (*PU7MAP)[c_num_chunks];

struct SHAPEID
{
	union {
		WORD value;
		struct {
            WORD type:10;		// b0..b9=shapeType  (0..$400-1)
			WORD frame:5;		// bA..bE=shapeFrame (0..$20-1)
			WORD reflected:1;	// bF=Reflection desired,reflecting across a line running NW to SE
								// it seems only applying to NPCs
		};
	};

	SHAPEID() {}
	SHAPEID( WORD w ) : value(w) {}
	SHAPEID( WORD t, WORD f, WORD r ) : type(t), frame(f), reflected(r) {}
};

typedef SHAPEID U7CHUNK[c_tiles_per_chunk][c_tiles_per_chunk];
typedef SHAPEID (*PU7CHUNK)[c_tiles_per_chunk];

typedef U7CHUNK U7CHUNKS[0xC00];
typedef SHAPEID (*PU7CHUNKS)[c_tiles_per_chunk][c_tiles_per_chunk];

#pragma pack(1)
struct U7IFIX
{
	BYTE ty:4;			// y coord inside chunk
	BYTE tx:4;			// x coord inside chunk

	BYTE tz:4;			// lift level
	BYTE reserved0: 4;

	SHAPEID shapeId;
};

struct U7IREG
{
    BYTE size;					// entry length

	union
	{
		// for outside items
		struct
		{
			union {
				BYTE xcoord;		// x tile coordinate inside the U7IREG??
				struct {
                    BYTE tx :4;		// x tile coordinate inside the chunk
                    BYTE xchunk:4;	// x chunk coordinate inside the superchunk
				};
			};
			union {
				BYTE ycoord;		// y tile coordinate inside the U7IREG??
				struct {
                    BYTE ty :4;		// y tile coordinate inside the chunk
					BYTE ychunk:4;	// y chunk coordinate inside the superchunk
				};
			};
		};
		// for inside items (item in content), (offset of the data inside U7IBUF.DAT)
		WORD referent;
	} xy;

	SHAPEID shapeId;

	union
	{
		struct
		{
			BYTE	reserved:4;
            BYTE	tz:4;
			union {
				BYTE quality;
				BYTE quantity;
			};
		} standard;

		// for containers, egg, gate, barge, trap
		struct
		{
			WORD	type;			// referent of the first item in the container (0000 if empty)
			BYTE	proba;			// Probability (1-100).
			WORD	data1;			// quality, quantity
			BYTE	reserved:4;
            BYTE	tz:4;			// lift level
			WORD	data2;			// resist, flags
		} extended;

		struct
		{
			WORD	type;			// referent of the first item in the container (0000 if empty)
			BYTE	region;			// (? always 00 or current region number)
			BYTE	quality;		// (00:no key 01:Dead NPC 02..F9:matching key FA..FF:trap)
			BYTE	quantity;		// (00 or 01 or npc#-$80 if corpse can become NPC)
			BYTE	regionRef:4;	// (inside:6, outside:0..3 - same for all items in region)
			BYTE	tz:4;			// lift level
			BYTE	resist;			// (attack/lockpicking resistance points)
			BYTE	flags;			// [b0:invisible, b1..b2:0, b3:?, b4..b6:0, b7:?]
		} container;

		struct
		{
			BYTE	sizeX;			// (X number of tiles covered by the barge)
			BYTE	sizeY;			// (Y number of tiles covered by the barge)
			BYTE	id;				// (? id of the barge?)
			BYTE	flags;			// [b0:0, b1:currently horizontal, b2:? same as b1 except for the flying carpet, b3..b7:0]
			BYTE	unused0;
			BYTE	regionRef:4;
			BYTE	tz:4;
			WORD	unused1;
		} barge;

		struct
		{
			WORD	type:4;			// type of egg
			WORD	criteria:3;
			WORD	nocturnal:1;
			WORD	once_ever:1;
			WORD	hatched:1;
			WORD	distance:5;
			WORD	auto_reset:1;

			BYTE	proba;			// (probability for activation 0..100)

			union {
                struct {
					BYTE alignment:2;
					BYTE mode:6;
					BYTE work_type;
					BYTE unused0:4;
					BYTE tz:4;
					WORD type;			// type of creature
				} monster; // egg type = 1

				struct {
					BYTE score;
					BYTE flags;		// b0:continuous, b1..b7=0
					BYTE unused0:4;
					BYTE tz:4;
					WORD unused1;
				} jukebox; // egg type = 2

				struct {
					BYTE sfxNum;
					BYTE flags;		// b0:continuous, b1..b7=0
					BYTE unused0:4;
					BYTE tz:4;
					WORD unused1;
				} sound_effect; // egg type = 3

				struct {
					BYTE speechNum;
					BYTE unused0:4;
					BYTE tz:4;
					WORD unused1;
				} voice; // egg type = 4

				struct {
					BYTE quality;
					BYTE quantity;
					BYTE unused:4;
					BYTE tz:4;
					WORD index;		// usecode function number
				} usecode; // egg type = 5

				struct {
					WORD type;		// type of missle
					BYTE unused:4;
					BYTE tz:4;
					BYTE direction;
					BYTE frequence;
				} missle; // egg type = 6 (must be verified?)

				struct {
					BYTE quality;	// Note: if quality = 255, jumps to the given coordinates
					BYTE mapNum;	// otherwise, jumps to the path egg (9) with the same quality
					BYTE unused:4;
					BYTE tz:4;
					BYTE x;			// x coordinate inside region
					BYTE y;			// y coordinate inside region
				} teleport; // egg type = 7

				struct {
					BYTE type;		// type of weather
					BYTE duration;	// number of minutes, null=continuous
					BYTE unused0:4;
					BYTE tz:4;
					WORD unused1;
				} weather; // egg type = 8

				struct {
					BYTE quality;
					BYTE nextQual;
					BYTE unused0:4;
					BYTE tz:4;
					WORD unused1;
				} path; // egg type = 9

				struct {
					BYTE area; // (area of effect)
					BYTE unused0;
					BYTE unused1:4;
					BYTE tz:4;
					WORD unused2;
				} button; // egg type = 10 (must be verified?)
			};
		} egg;

		// for a spellbook
		struct
		{
            BYTE	circle1;		// [b0=book contains spell 1 of this circle
			BYTE	circle2;		// ...
			BYTE	circle3;		// b7=book contains spell 8 of this circle]
			BYTE	circle4;
			BYTE	circle5;
			BYTE	reserved:4;
            BYTE	tz:4;
			BYTE	circle6;
			BYTE	circle7;
			BYTE	circle8;
			BYTE	circle9;
			LONG	flags;
		} extra;
	};
};

// SHPDIMS.DAT, $400-$96 shpdims  (one for each Game Shape)
struct SHPDIM
{
	BYTE yobsracle:1;	// obstacle in N-S direction
	BYTE ydim:7;		// Y dimension of the shape=number of tiles covered ( 2D area )?
	BYTE xobstacle:1;	// obstacle in W-E direction
	BYTE xdim:7;		// X dimension of the shape=number of tiles covered ( 2D area )?
};

typedef SHPDIM SHPDIMS[0x036a];

// WGTVOL.DAT, $400 wgtvol (one for each Game Shape & Tiles)
struct WGTVOL
{
	BYTE weight;		// weight of the shape (in 0.1 stone)
	BYTE volume;		// volume of the shape
};

typedef WGTVOL WGTVOLS[0x0400];

// TFA.DAT $400 entries (one for each Game Shape & Tiles)
struct TFA
{
	union {
		BYTE tfa1;
		struct {
			BYTE has_sfx:1;						// Has a sound effect (guessing).
			BYTE has_strange_movement:1;		// Slimes, sea monsters.
			BYTE is_animated:1;					// animated shape
			BYTE is_solid:1;					// Guessing.  Means can't walk through.
			BYTE is_water:1;					// Guessing.
			BYTE shape_height:3;				// height of shape
		};
	};

	union {
		BYTE tfa2;
		struct {
			BYTE shape_class:4;					// TFA[1][b0-b3] seems to indicate object types
			BYTE is_poisonous_or_field:1;		// Swamps.  Applies to tiles. or is_field() Applies to Game_objects??
			BYTE is_door:1;						// door
			BYTE is_barge_part:1;				// barge
			BYTE is_transparent:1;				// is transparent (cannot be selected, cannot place item on it)
		};
	};

	union {
		BYTE tfa3;
		struct {
			BYTE shape_xsize:3;					// b0..b2=X size of the shape - 1  (number of tiles covered)
			BYTE shape_ysize:3;					// b3..b5=Y size of the shape - 1  (number of tiles covered)
			BYTE is_light_source:1;				// b6    =is a light source
			BYTE has_translucency:1;			// b7    =contains transparency colors (light,dark,blood)]
		};
	};
};

typedef TFA TFAS[0x0400];

enum ShapeClassType {
	is_unusable			= 0,		// Trees.
	has_quality			= 2,
	has_quantity		= 3,		// Can have more than 1:  coins, arrs.
	has_hp				= 4,		// Breakable items (if hp != 0, that is)
	has_quality_flags	= 5,		// Item quality is set of flags: Bit 3 = okay-to-take.
	is_container		= 6,
	is_hatchable		= 7,		// Eggs, traps, moongates.
	is_spellbook		= 8,
	is_barge			= 9,
	is_virtue_stone		= 11,
	is_monster			= 12,		// Non-human's.
	is_human			= 13,		// Human NPC's.
	is_building			= 14		// Roof, window, mountain.
};

// WEAPONS.DAT
struct WEAPON
{
	WORD	shapenum;		// Bytes 0-1.
	WORD	ammo;			// This is ammo family, or a neg. #.
							// Shape to strike with, or projectile
							//   shape if shoot/throw.
	WORD	projectile;
	BYTE	damage;

	BYTE	unk0:1;
	BYTE	explodes:1;		// Projectile explodes on impact.
	BYTE	no_blocking:1;	// Can move through walls.
	BYTE	unk1:1;
	BYTE	damage_type:4;

	BYTE	unk2:1;
	BYTE	uses:2;			// 0 = hand-hand, 1,2 = throwable, 3 = missile-firing.
	BYTE	range:5;		// Distance weapon can be used.

	BYTE	unk3:1;
	BYTE	returns:1;		// Boomerang, magic axe.
	BYTE	unk4:6;

	BYTE	actor_frames_strike:2;	// Frames for NPC when using .  Low 2 bits are for 'strike',
	BYTE	actor_frames_shooting:2;// next 2 are for shooting/throwing.
	BYTE	unk5:4;

	BYTE	powers;			// Poison, sleep, charm. flags.
	BYTE	unk6;
	WORD	usecode;		// Usecode function, or 0.
	WORD	sfx;			// Sound when using/hit, or -1.
	WORD	hitsfx;
	WORD	unk7;
};

enum DamageType		// Type of damage.  These also are the
					//   bit #'s in Monster_info's 
					//   immune and vulerable fields.
{
	normal_damage = 0,
	fire_damage = 1,
	magic_damage = 2,
	poison_damage = 3	// Not sure about rest.
};

enum Powers			// Special weapon powers.
{					// Guesses from printout:
	sleep = 1,
	charm = 2,
	curse = 4,
	poison = 8,
	paralyze = 16,
	magebane = 32		// Takes away mana.
};

// AMMO.DAT
struct AMMO
{
	WORD	shapenum;		// type
	WORD	family;			// shape type of the base ammunition eg: lucky arrow->arrow
	WORD	type2;			// always same as type
	BYTE	damage;			// Extra damage points.
	WORD	unk0;

	BYTE	unk1:3;
	BYTE	no_blocking:1;	// Can move through walls.
	BYTE	damage_type:4;	// Same as for weapons.

	BYTE	powers;			// Same as for weapons.
	WORD	unk2;
};

// ARMOR.DAT
struct ARMOR
{
	WORD	shapenum;
	BYTE	prot;			// Protection value. (points of damage removed from a successful attack)
	BYTE	unk0;
	BYTE	immune;			// Weapon_info::damage_type bits.
	BYTE	unk1[5];
};

// MONSTERS.DAT
struct MONSTER
{
	WORD	shapenum;		// byte 0.1

	BYTE	str_flag:2;		// byte 2
	BYTE	strength:6;		// strength

	BYTE	dex_flag:2;		// byte 3
	BYTE	dexterity:6;	// dexterity

	BYTE	int_flag:2;		// byte 4
	BYTE	intelligence:6;	// intelligence

	BYTE	alignment:2;	// byte 5
	BYTE	combat:6;		// combat skill

	BYTE	splits:1;		// slimes, byte 6
	BYTE	can_die:1;
	BYTE	ar_flag:2;
	BYTE	armor:4;		// armor

	BYTE	unk0;			// byte 7

	BYTE	reach:4;		// byte 8
	BYTE	weapon:4;

	BYTE	flags;			// byte 9
	BYTE	vulnerable;		// byte 10
	BYTE	immune;			// byte 11

	BYTE	unk1:5;			// byte 12
	BYTE	cant_yell:1;
	BYTE	cant_bleed:1;
	BYTE	unk2:1;

	BYTE	unk3;			// byte 13
	BYTE	equip_offset;	// Offset in 'equip.dat' (1 based; if 0, there's none.)

    BYTE	unk4[10];
};

// EQUIP.DAT, describing a monster's equipment
struct EQUIP
{
	WORD	shapenum;		// What to create, or 0 for nothing.
	BYTE	probability;	// 0-100:  probabilit of creation.
	BYTE	quantity;		// # to create.
};

typedef EQUIP EQUIPS[10];

// READY.DAT
struct READY
{
	WORD	shapenum;
	BYTE	type;
	BYTE	unk[6];
};

// SCHEDULE.DAT
struct SCHEDULE
{
	BYTE	time:3;					// time slice (0,1,2..,7 = 0 AM, 3 AM, 6 AM, ... 9 PM)
	BYTE	activity:5;				// 
	BYTE	x;						// X coordinate inside the region
	BYTE	y;						// Y coordinate inside the region
	BYTE	region;					// region number 0..8F
};

enum ScheduleTypes {
	ST_COMBAT			= 0,
	ST_HORIZ_PACE		= 1,
	ST_VERT_PACE		= 2,
	ST_TALK				= 3,
	ST_DANCE			= 4,
	ST_EAT				= 5,
	ST_FARM				= 6,
	ST_TEND_SHOP		= 7,
	ST_MINER			= 8,
	ST_HOUND			= 9,
	ST_STAND			= 10,
	ST_LOITER			= 11,
	ST_WANDER			= 12,
	ST_BLACKSMITH		= 13,
	ST_SLEEP			= 14,
	ST_WAIT				= 15,
	ST_SIT				= 16,
	ST_GRAZE			= 17,
	ST_BAKE				= 18,
	ST_SEW				= 19,
	ST_SHY				= 20,
	ST_LAB				= 21,
	ST_THIEF			= 22,
	ST_WAITER			= 23,
	ST_SEPCIAL			= 24,
	ST_KID_GAMES		= 25,
	ST_EAT_AT_INN		= 26,
	ST_DUAL				= 27,
	ST_PREACH			= 28,
	ST_PATROL			= 29,
	ST_DESK_WORK		= 30,
	ST_FOLLOW_AVATAR	= 31,
};

//
struct NPCDAT
{
	// 0
	WORD	index;
	// 2
	WORD	reference;
	// 4
    WORD	status0_b0:1;
	WORD	direction:2;		// Heading direction (N:0,E:1,S:2,W:3)
	WORD	alignment:2;		// Follow/Alignment (Neutral=0,Friendly=1,Hostile=2,Unknown=3)
	WORD	status_b5:1;
	WORD	is_temporary:1;		// ?
	WORD	asleep:1;			// b7: Asleep
	WORD	charmed:1;			// b8: Charmed
	WORD	cursed:1;			// b9: Cursed
	WORD	on_moving_barge:1;	// bA: Busy???
	WORD	inparty:1;			// bB: In Party
	WORD	paralyzed:1;		// bC: Paralyzed
	WORD	poisoned:1;			// bD: Poisoned
	WORD	protection:1;		// bE: Protected
	WORD	dead:1;				// bF: Dead
	// 6, In BG - Strength (0-5), skin colour(6-7), In SI - Strength (0-4), skin colour(5-6), freeze (7)
	BYTE	strength:6;
	BYTE	skin_color:2;
	// 7
	BYTE	dexterity;
	// 8
	BYTE	intelligence:5;
	BYTE	read:1;
	BYTE	tournament:1;
	BYTE	polymorph:1;
	// 9
    BYTE	combat_skill:7;
    BYTE	petra:1;
	// 10
	BYTE	schedule_type;			// (should be 0..31)
	// 11
	BYTE	DAM;					// (default attack mode 0..9)
	// 12
	BYTE	unk0[3];
	// 15
	// If NPC 0: MaxMagic (0-4), TempHigh (5-7) and Mana(0-4), TempLow (5-7)
	// Else: ID# (0-4) ???, TempHigh (5-7) and Mat (0), No Spell Casting (1), Zombie (3), TempLow (5-7)
    WORD	max_mp:5;				// b0..b4: Maximum Magic Points (for NPC#0) or ID#
	WORD	temperatureH:3;			// b5..b7: Temperature (high 3 bits)
	WORD	cur_mp:5;				// b8..bC: Mana, Current Magic Points (for NPC#0) or b8: Met
	WORD	temperatureL:3;			// bD..bF: Temperature (low 3 bits
	// 17
	BYTE	face_num;				// (meaning? 0-based? face from FACES.VGA ?)
	// 18
	BYTE	unk1[2];
	// 20
	DWORD	experience;				// (experience points)
	// 24
	BYTE	training_pts;			// (training points)
	// 25
	SHORT	primary;				// (primary target NPC#)
	// 27
	SHORT	secondary;				// (secondary target NPC#)
	// 29
	SHORT	oppressor;				// (oppressor NPC#)
	// 31
	SHORT	I_Vr1;					// vector (called "I-Vr" in cheat menu, means?)
	SHORT	I_Vr2;
	// 35
	SHORT	schedule_loc_x;			// vector (location where the NPC is supposed to be for his schedule)
	SHORT	schedule_loc_y;
	// 39
	WORD	d_r:3;					// b0..b2: D/R (called "D/R" in cheat menu, means?)
	WORD	status3_b3:1;
	WORD	fly:1;					// b4
	WORD	walk:1;					// b5
	WORD	swim:1;					// b6
	WORD	ethereal:1;				// b7
	WORD	want_primary:1;			// b8
	WORD	sex:1;					// b9, 1:male, 0:female
	WORD	bleeding:1;				// bA
	WORD	in_party:1;				// bB (see "inparty")
	WORD	status3_bC:1;
	WORD	in_action:1;			// bD
	WORD	conjured:1;				// bE
	WORD	summonned:1;			// bF
	// 41
	BYTE	unk2[5];
	// 46
	BYTE	next_schedule;
	// 47
	BYTE	SN;
	WORD	V1;
	WORD	V2;
	// 52
	WORD	shapenum;
	// 54
	WORD	shape_polymorph;		// Polymorph Shape Number
	// 56
	DWORD	flags;
	WORD	SIflags;
	DWORD	flags2;
	// 66
    BYTE	unk3[15];
	// 81
    BYTE	food;					// food level
	// 82
	BYTE	unk4[7];
	// 89
    CHAR	name[16];				// (zero-terminated string)
	// 105
};

// MAPCOORD.DAT = coordinates of the avatar
struct MAPCOORD
{
	WORD x;							// (X coordinate 0..3071)
	WORD y;							// (Y coordinate 0..3071)
	BYTE d1, d2, d3;				// (meaning?)
	WORD d4;						// (meaning?)
};

// ITEMNODE.DAT (2059 bytes)
struct ITEMNODE
{
	WORD	firstFree;
	WORD	countFree;
	WORD	dummy;
	WORD	regions[4][16][16];		// chunksN  = 16x16 referent (of first visible shape in each chunk)
	BYTE	regionIDs[4];			// regionN  = byte (region number corresponding to chunksN)
	BYTE	currentRegion;
};

struct U7IBUFNPC
{
	WORD		next;
	BYTE		x;
	BYTE		y;
	SHAPEID		sid;
	WORD		extra;				// offset to extra info in U7IBUF
};

struct U7IBUFNPCEXTRA
{
	WORD		next;
	BYTE		region;
	BYTE		unk0;
	BYTE		id;					// index of NPC
	BYTE		lift;
	WORD		unk1;
};

struct U7IBUFITEM
{
	WORD		next;				// offset in U7IBUF, 0000 if no more items
	WORD		owner;				// offset in U7IBUF
	SHAPEID		sid;				// shape type & frame
	BYTE		lift;
	union {
        BYTE quality;
		struct {
			BYTE quantity:7;
			BYTE countable:1;
		};
	};
};

struct U7IBUFCONTAINER
{
	WORD		next;				// offset in U7IBUF, 0000 if no more items
	WORD		owner;				// offset in U7IBUF
	SHAPEID		sid;				// shape type & frame
	WORD		extra;				// offset to extra info in U7IBUF
};

struct U7IBUFITEMEXTRA
{
	WORD		next;
	BYTE		proba;
	WORD		data1;
	BYTE		lift;
	WORD		data2;
};

struct U7IBUFSPELLBOOK
{
	WORD		next;
	BYTE		x;
	BYTE		y;
	SHAPEID		sid;
	WORD		extra;
};

struct U7IBUFSPELLEXTRA1 // ??
{
	BYTE		circle0;
	BYTE		circle1;
	BYTE		circle2;
	BYTE		circle3;
	BYTE		circle4;
	BYTE		unk;
	WORD		extra;
};

struct U7IBUFSPELLEXTRA2 // ??
{
	BYTE		circle5;
	BYTE		circle6;
	BYTE		circle7;
	BYTE		circle8;
	DWORD		unk;
};

struct USECODE
{
	WORD		id;
	WORD		length;
	WORD		dsize;
	BYTE		data[1];
};

#pragma pack()

struct SHPINF
{
	SHPDIMS		shpdims;
	WGTVOLS		wgtvols;
	TFAS		tfas;
	BYTE		occlude[128];

	bool Occlude(int idx) { return ((occlude[idx/8] >> (idx%8)) & 1) == 1; }
};

enum DirectionType
{
	DT_NORTH     = 0,
	DT_NORTHEAST = 1,
	DT_EAST      = 2,
	DT_SOUTHEAST = 3,
	DT_SOUTH     = 4,
	DT_SOUTHWEST = 5,
	DT_WEST      = 6,
	DT_NORTHWEST = 7,
};

