usecode 630 sextant
if event != 1 then exit
call GetObjPos(-356) to get the position of the object
keep the position in the local0[0,1,2]=(x,y,z)
local1 = (local0[0]-933)/10   =>west or east
local2 = (local0[1]-1134)/10  =>south or norht
if ( local1 < 0 ) {
	push string 0
	local1 = -local1(call 2354)
	local3 = "string 0" + "local1" + "West"
}
else {
	push string 8
	call 2354 to make sure local1 is positive
	local3 ="string 8" + "local1" + "East"
}
if ( local2 < 0 ) {
	push string 16
	local2 = -local2 (call 2354)
	local4 = "string 16" + "local2" + "North"
}
else {
	push string 25
	local2 = local2 (call 2354)
	local4 = "string 25" + "local2" + "South"
}
call intrinsic(0x62) IsPcInside
if ( pc is not inside ) {
	push local3+local4
	push itemref
	call intrinsic(0x40) ItemSay
}
else {
	push -1
	call 2359
	if (true) {
		call intrinsic(0x40) ItemSay @'Twill not function under a roof!@
	}
}
=====================
function 2295
call intrinsic 1Bh "get npc ref"
call intrinsic 2Fh "npc nearby"
call intrinsic 88h "get item flag"
=====================
function 2312 - get the name of the avatar
call intrinsic 22h "get avatar ref"
call intrinsic 27h "get npc name"
======================
function 2313 - get the avatar title
call intrinsic 5Ah "is avatar female"
if male then push "milord"
else push "milay"
======================
function 2315
call intrinsic 07h "push answer"
call intrinsic 05h "add answer"
call intrinsic 0Ah "select from menu"
call intrinsic 08h "pop answer"
======================
function 2354 (make sure the value is positive)
if ( local0 < 0 )
{
	local0 = -local0
}
push local0
return
======================
functin 2359


======================
U7IBUF.DAT
Avatar  0038h 0138 59 B2 D1 02 40 00
Iolo    00B8h 0178 5B B4 D1 01 C0 00
Spark   0138h 3290 57 B4 E9 01 40 01
Shamino 0178h 0038 59 B6 E7 01 80 01

02d1-0000 0010 1101 0001-0 00000 1011010001
                                  2   d   1h = 721
  0) Name: Avatar          , (0437,08a6), shape  721
0086: 06 38 00 39 02 06 00                            
008D: 06 38 00 3E 02 06 00                            
0094: 0C 38 00 21 03 68 00 64 00 00 06 00 08          
00A1: 06 58 00 B2 00 06 00                            
00A8: 06 58 00 52 02 06 81                            
00AF: 06 58 00 73 0A 06 83                            
00B6: 06 58 00 53 02 06 00                            
00BD: 06 58 00 84 1A 06 8A                            
00C4: 06 58 00 74 22 06 00                            
00CB: 06 58 00 68 26 06 00                            
00D2: 06 58 00 79 41 06 8C                            
00D9: 06 58 00 79 01 06 8C                            
00E1: 06 38 00 4B 02 06 08


58,70
58 = 3Ah
70 = 46h

3+4*16=43h

53,91
53/16 = 3..5
91/16 = 5..11

3+5*16=53h superchunk

superchunk(3,5), chunk(5,11), tile(9,2)
x = 5*16+9=89=59h
y =11*16+2=B2h

66     = 4...2
138/16 = 8...10
super 4+12*8=100, =>64h

exult-1.2 code analysis

=========
GAME LOOP
=========
int main( int argc, char *argv[] ) @exult.cc
int exult_main(const char *runpath) @exult.cc
int Play() @exult.cc
	call Handle_events()
void Handle_events() @exult.cc

	uint32 ticks = SDL_GetTicks();
	Game::set_ticks(ticks);
	
	if (gwin->have_focus() && !dragging)
		gwin->get_tqueue()->activate(ticks); // it's the key to animate
			
	gwin->paint();
	gwin->paint_dirty();

=======================
DUOBLE-CLICKED HANDLING
=======================
void Handle_event()
	gwin->double_clicked(x, y); @exult.cc
void Game_window::double_clicked @gamewin.cc
	usecode->init_conversation();
	obj->activate();
void Game_object::activate(int event = 1) @objs\objs.cc
	// Run usecode when double-clicked. ie. event==1
	int usefun = get_shapenum();
	ucmachine->call_usecode(usefun, this, (Usecode_machine::Usecode_events) event);
int Usecode_internal::call_usecode (int id,Game_object *obj,Usecode_events event) @ucinternal.cc
	int ret;
	if (call_function(id, event, obj, true))
		ret = run();
	else
		ret = -1; // failed to call the function
bool Usecode_internal::call_function(int funcid,int eventid,Game_object *caller,bool entrypoint = false, bool orig= false) @ucinternal.cc
	Stack_frame *frame = new Stack_frame(fun, eventid, caller, chain, depth);
int Usecode_internal::run() @ucinternal.cc
	// execute the usecode of the current function
============
NPC SCHEDULE
============
Game_window::read_npcs
	npcs[i]->restore_schedule();
Actor::restore_schedule
	從NPCDAT之欄位next_schedule，設定schedule
	Actor::set_schedule_type
Game_clock::hadle_event
	gwin->schedule_npcs(hour/3);
Game_window::schedule_npcs
	npc->update_schedule(hour3, backwards);
Npc_actor::update_schedule
	find_schedule_change(hour3);
Npc_actor::handle_event
	無action
		有schedule，執行
		無schedule，發呆
	有action，執行
		action結束，如有schedule，
			發呆，執行schedule之發呆
			否則執行now_what()
===========
MAP LOADING
===========
map loading is done when rendering.

class Shape_info			@shapes\shapeinf.h
class Ordering_info			@objs\ordinfo.h			

================
MAP CONSTRUCTION
================
class Map_chunk : public Game_singletons		@objs\chunks.h
	class Game_map::Map_chunk *objects[c_num_chunks][c_num_chunks];

@gamemap.cc
void Game_map::read_map_data()						// Read in superchunk data to cover the screen.
	void Game_map::get_superchunk_objects()			// Read in the objects in a superchunk.
		void Game_map::get_map_objects()			// Get the map objects and scenery for a superchunk.
			void Game_map::get_chunk_objects()		// Read in terrain graphics data into window's image
		void Game_map::get_ifix_objects()			// Read in the objects for a superchunk from one of the "u7ifix" files.
			void Game_map::get_ifix_chunk_objects()	// Get the objects from one ifix chunk entry onto the screen.
		void Game_map::get_ireg_objects()			// Read in the objects for a superchunk from one of the "u7ireg" files.
			void Game_map::read_ireg_objects()		// Read a list of ireg objects. They are either placed in the desired game chunk, or added to their container.

@gamerend.cc
void Game_window::paint_map_at_tile()				// Paint just the map with given top-left-corner tile
	map->read_map_data();							// Gather in all objs., etc.
	render->paint_map(0, 0, get_width(), get_height());
	
void Game_window::paint()							// Paint whole window
	map->read_map_data();							// Gather in all objs., etc.
	paint_dirty();
	
void Game_window::paint(...)						// Paint a rectangle in the window by pulling in vga chunks.
	int light_sources = render->paint_map(x, y, w, h);
	
int Game_render::paint_map()						// Paint just the map and its objects (no gumps, effects).

class Game_singletons										@singles.h
class ShapeID				: public Game_singletons		@shapeid.h
class Game_object			: public ShapeID				@objs\objs.h
class Terrain_game_object	: public Game_object			@objs\objs.h	// Object from U7CHUNKS.
class Ifix_game_object		: public Game_object			@objs\objs.h	// Object from an IFIXxx file.
class Ireg_game_object		: public Game_object			@objs\iregobjs.h// A moveable game object (from 'ireg' files)
class Animated_object		: public Terrain_game_object	@objs\animate.h	// An object that cycles through its frames, or wiggles if just one frame. The base class is for those in U7CHUNKS.
class Animated_ifix_object	: public Ifix_game_object		@objs\animate.h	// An object that cycles through its frames, or wiggles if just one frame. This is the IFIX version.
class Animated_ireg_object	: public Ireg_game_object		@objs\animate.h	// An object that cycles through its frames, or wiggles if just one frame. This is the IREG version.
class Container_game_object : public Ireg_game_object		@objs\contain.h	// A container object
class Egglike_game_object	: public Ireg_game_object
class Spellbook_object		: public Ireg_game_object		@objs\spellbook.h
class Virtue_stone_object	: public Ireg_game_object
class Actor					: public Container_game_object, public Time_sensitive @actors.h
class Dead_body				: public Container_game_object
class Barge_object			: public Container_game_object, public Time_sensitive
class Jawbone_object		: public Container_game_object
class Main_actor			: public Actor
class Npc_actor				: public Actor

*note
when a animated object is painting, it will call animator->want_animation()
then want_animation() will call start_animation() if not yet starting
start_animation() will add the animator to the time queue.

@objs\animate.h
class Time_sensitive										@tqueue.h		// An interface for entries in the queue	
class Animator : public Time_sensitive, public Game_singletons				// An animator
class Frame_animator			: public Animator							// Animate by going through frames.
class Sfx_animator				: public Animator							// Just play SFX.
class Field_frame_animator		: public Animator							// Animate by going through frames, but only do the lower frames once.
class Wiggle_animator			: public Animator							// Animate by wiggling


//
// U7Explorer
//
世界地圖是由CWorldMap處理，CWorldMap內含192*192個CMapChunk*，
每個CMapChunk代表世界中的一個Chunk，裡面內含基礎地形，固定物件，和可動地形，
存放在物件串列CMapComponent*中，每個CMapComponent以及其衍生的類別，
皆代表世界中的一個物件。

================================================================================
    MICROSOFT FOUNDATION CLASS LIBRARY : U7Explorer Project Overview
===============================================================================

The application wizard has created this U7Explorer application for 
you.  This application not only demonstrates the basics of using the Microsoft 
Foundation Classes but is also a starting point for writing your application.

This file contains a summary of what you will find in each of the files that
make up your U7Explorer application.

U7Explorer.vcproj
    This is the main project file for VC++ projects generated using an application wizard. 
    It contains information about the version of Visual C++ that generated the file, and 
    information about the platforms, configurations, and project features selected with the
    application wizard.

U7Explorer.h
    This is the main header file for the application.  It includes other
    project specific headers (including Resource.h) and declares the
    CU7ExplorerApp application class.

U7Explorer.cpp
    This is the main application source file that contains the application
    class CU7ExplorerApp.

U7Explorer.rc
    This is a listing of all of the Microsoft Windows resources that the
    program uses.  It includes the icons, bitmaps, and cursors that are stored
    in the RES subdirectory.  This file can be directly edited in Microsoft
    Visual C++. Your project resources are in 1033.

res\U7Explorer.ico
    This is an icon file, which is used as the application's icon.  This
    icon is included by the main resource file U7Explorer.rc.

res\U7Explorer.rc2
    This file contains resources that are not edited by Microsoft 
    Visual C++. You should place all resources not editable by
    the resource editor in this file.
/////////////////////////////////////////////////////////////////////////////

For the main frame window:
    The project includes a standard MFC interface.
MainFrm.h, MainFrm.cpp
    These files contain the frame class CMainFrame, which is derived from
    CFrameWnd and controls all SDI frame features.
res\Toolbar.bmp
    This bitmap file is used to create tiled images for the toolbar.
    The initial toolbar and status bar are constructed in the CMainFrame
    class. Edit this toolbar bitmap using the resource editor, and
    update the IDR_MAINFRAME TOOLBAR array in U7Explorer.rc to add
    toolbar buttons.
/////////////////////////////////////////////////////////////////////////////

The application wizard creates one document type and one view:

U7ExplorerDoc.h, U7ExplorerDoc.cpp - the document
    These files contain your CU7ExplorerDoc class.  Edit these files to
    add your special document data and to implement file saving and loading
    (via CU7ExplorerDoc::Serialize).
U7ExplorerView.h, U7ExplorerView.cpp - the view of the document
    These files contain your CU7ExplorerView class.
    CU7ExplorerView objects are used to view CU7ExplorerDoc objects.
/////////////////////////////////////////////////////////////////////////////

Other Features:

ActiveX Controls
    The application includes support to use ActiveX controls.

Printing and Print Preview support
    The application wizard has generated code to handle the print, print setup, and print preview
    commands by calling member functions in the CView class from the MFC library.
/////////////////////////////////////////////////////////////////////////////

Other standard files:

StdAfx.h, StdAfx.cpp
    These files are used to build a precompiled header (PCH) file
    named U7Explorer.pch and a precompiled types file named StdAfx.obj.

Resource.h
    This is the standard header file, which defines new resource IDs.
    Microsoft Visual C++ reads and updates this file.

U7Explorer.manifest
	Application manifest files are used by Windows XP to describe an applications 
	dependency on specific versions of Side-by-Side assemblies. The loader uses this 
	information to load the appropriate assembly from the assembly cache or private 
	from the application. The Application manifest  maybe included for redistribution 
	as an external .manifest file that is installed in the same folder as the application 
	executable or it may be included in the executable in the form of a resource. 
/////////////////////////////////////////////////////////////////////////////

Other notes:

The application wizard uses "TODO:" to indicate parts of the source code you
should add to or customize.

If your application uses MFC in a shared DLL, and your application is in a 
language other than the operating system's current language, you will need 
to copy the corresponding localized resources MFC70XXX.DLL from the Microsoft
Visual C++ CD-ROM under the Win\System directory to your computer's system or 
system32 directory, and rename it to be MFCLOC.DLL.  ("XXX" stands for the 
language abbreviation.  For example, MFC70DEU.DLL contains resources 
translated to German.)  If you don't do this, some of the UI elements of 
your application will remain in the language of the operating system.

/////////////////////////////////////////////////////////////////////////////
TEXT.FLX
0) carpet
1) sidewalk
2) 
3) lightning
4) grass
5) cavefloor
6) arrow
7) spring
8) water
9) fireball
10) sand
11) ether
12) void
13) spring
14) ford
15) ford
16) rut
17) planking
18) tile
19) 
20) 
21) stone floor
22) swamp
23) dirt
24) cobblestone
25) rut
26) 
27) carpet
28) sandy grass
29) muddy bank
30) 
31) grass
32) grass
33) grass
34) grass
35) grass
36) grass
37) grass
38) grass
39) grass
40) grass
41) grass
42) grass
43) grass
44) grass
45) grass
46) rocky grass
47) carpet
48) ethereal void
49) cavefloor
50) cavefloor
51) cavefloor
52) cavefloor
53) cavefloor
54) cavefloor
55) cavefloor
56) cavefloor
57) cavefloor
58) cavefloor
59) cavefloor
60) cavefloor
61) cavefloor
62) cavefloor
63) cavefloor
64) 
65) 
66) grass
67) muck
68) enchant missiles
69) heal
70) light
71) destroy trap
72) sleep
73) unlock magic
74) light
75) dispel field
76) heal
77) seance
78) explosion
79) reveal
80) charm
81) flamestrike
82) delayed explosion
83) 
84) ford
85) muddy bank
86) muddy bank
87) muddy bank
88) muddy bank
89) muddy bank
90) muddy bank
91) muddy bank
92) muddy bank
93) muddy bank
94) muddy bank
95) muddy bank
96) muddy bank
97) muddy bank
98) muddy bank
99) muddy bank
100) muddy bank
101) muddy bank
102) muddy bank
103) muddy bank
104) muddy bank
105) muddy bank
106) muddy bank
107) muddy bank
108) muddy bank
109) muddy bank
110) 
111) sandy ground
112) ford
113) swamp
114) swamp
115) swamp
116) swamp
117) swamp
118) sandy grass
119) sandy grass
120) sandy grass
121) sandy grass
122) sandy grass
123) sandy grass
124) sandy grass
125) sandy grass
126) sandy grass
127) sandy grass
128) sandy grass
129) sandy grass
130) sandy grass
131) sandy grass
132) sandy grass
133) sandy grass
134) grassy mud
135) grassy mud
136) grassy mud
137) grassy mud
138) grassy mud
139) grassy mud
140) grassy mud
141) grassy mud
142) grassy mud
143) grassy mud
144) grassy mud
145) grassy mud
146) grass
147) grass
148) grass
149) mud
150) gangplank
151) wall
152) wall
153) oppressor
154) mage
155) The Ferryman
156) tile roof
157) Moongate
158) stand
159) pocketwatch
160) greer plant
161) 
162) 
163) rock outcropping
164) slate roof
165) slate roof
166) slate roof
167) slate roof
168) beam of light
169) slate roof
170) wood roof
171) wood roof
172) wood roof
173) wood roof
174) wood roof
175) wood roof
176) wood roof
177) alchemist device
178) cloth map
179) lightning
180) mountain
181) tree
182) mountain
183) mountain
184) Caddelite meteor
185) dead tree
186) carpet
187) carpet
188) rug
189) floor
190) carpet
191) fortress
192) fortress
193) floor
194) Knight's Bridge piece
195) mountain
196) mountain
197) mountain
198) light
199) mast
200) trap
201) debris
202) debris
203) small rock
204) scorch mark
205) wall
206) wall
207) scorch mark
208) broken door
209) dust
210) chicken coop
211) broken door
212) bridge
213) bridge
214) bridge
215) bridge
216) broken wall
217) broken wall
218) wall
219) wall
220) wall
221) wall
222) blue flag
223) broken roof
224) dust
225) Abbey door
226) flying Gargoyle
227) Alagner
228) Papa
229) Mama
230) ethereal monster
231) blinker
232) red flag
233) platform
234) Sphere Generator
235) Sphere Generator
236) Sphere Generator
237) Sphere Generator
238) Cube Generator
239) Cube Generator
240) Cube Generator
241) Cube Generator
242) Tetrahedron Generator
243) Tetrahedron Generator
244) Tetrahedron Generator
245) Tetrahedron Generator
246) Abbey door
247) paladin
248) green flag
249) top
250) Abbey door
251) sails
252) grandfather clock
253) wall
254) wall
255) broken wall
256) delta
257) fortress gateway
258) keg
259) fighter
260) fortress
261) loom
262) Go away!
263) fortress
264) iron bars
265) townsman
266) wall
267) mysterious craft
268) mirror
269) carpet
270) door
271) portcullis
272) portcullis
273) wall
274) Gargoyle warrior
275) Egg
276) crossbeam
277) crossbeam
278) musket
279) cavern
280) ignite
281) curse
282) painting
283) desk
284) sundial
285) cloak
286) banner
287) swordstrike
288) slime attack
289) The Passion Play Theatre
290) closed shutters
291) closed shutters
292) seat
293) tapestry
294) carpet
295) wedding ring
296) ring of invisibility
297) ring of protection
298) ring of regeneration
299) ghost
300) cooking utensils
301) cart
302) pumpkin
303) metal wall
304) blacksmith
305) The Black Gate
306) evergreen
307) laboratory burner
308) wall
309) fallen tree
310) tree
311) trophy
312) gargoyle futon
313) stump
314) weeds
315) fallen tree
316) large rock
317) ghost
318) sage
319) peasant
320) brambles
321) reeds
322) open shutters
323) cattails
324) mountain
325) dead tree
326) tropical plant
327) cypress tree
328) baobab tree
329) kite
330) Virtue Stone
331) rock
332) tree
333) table
334) bubbles
335) bubbles
336) light source
337) ghost
338) lit light source
339) dispel magic
340) /potion//s
341) rock
342) boulder
343) boulder
344) wall
345) wall
346) wall
347) broken wall
348) wall
349) wall
350) wall
351) wall
352) fortress
353) greaves
354) liche
355) wall
356) broken wall
357) wall
358) wall
359) wall
360) sign
361) sign
362) wall
363) gargoyle futon
364) platform
365) wall
366) wall
367) floor
368) floor
369) floor
370) floor
371) wall
372) open shutters
373) glass wall
374) wall
375) Unicorn
376) door
377) /food item//s
378) fence
379) sign
380) cyclops
381) three headed hydra
382) Kissme
383) magic helm
384) waves
385) stairs
386) stairs
387) stairs
388) eating utensils
389) cavern
390) cavern
391) cavern
392) Abbey door
393) wall
394) guard
395) mountain
396) mountain
397) 
398) 
399) energy mist
400) body
401) pirate
402) ferry
403) Batlin
404) honeycomb
405) ship's hold
406) nightstand
407) desk
408) paralyze
409) trophy
410) mining machine
411) conveyer belt
412) The Black Gate Dais
413) carpet
414) body
415) garbage
416) drawers
417) /magic bolt//s
418) giant bones
419) delta
420) fence
421) fence
422) fence
423) crops
424) poison
425) wall
426) stairs
427) stairs
428) stairs
429) stairs
430) stairs
431) bellows
432) door
433) door
434) cask
435) lit sconce
436) wagon floor
437) wagon wheel
438) window
439) chimney
440) light
441) floor
442) fireplace
443) telekinesis
444) hood
445) mage
446) mage
447) wounded man
448) sage
449) beggar
450) beggar
451) noble
452) peasant
453) tree
454) shopkeeper
455) shopkeeper
456) noble
457) gypsy
458) pirate
459) wench
460) ranger
461) ranger
462) fighter
463) fighter
464) paladin
465) Iolo
466) Lord British
467) jester
468) entertainer
469) entertainer
470) well
471) child
472) child
473) Gargoyle noble
474) sling
475) Gargoyle worker
476) Smith the Horse
477) Frank the Fox
478) Sherry the Mouse
479) emp
480) Draxinusom
481) sconce
482) Batlin
483) rug
484) bars
485) highwayman
486) statue
487) Shamino
488) Dupre
489) Spark
490) Jaana
491) acid slug
492) alligator
493) bat
494) bee
495) cat
496) dog
497) wall
498) chicken
499) corpser
500) cow
501) cyclops
502) deer
503) puppet show
504) dragon
505) drake
506) Hook
507) corpse
508) stained glass window
509) fish
510) fox
511) gazer
512) stained glass window
513) gremlin
514) headless
515) closed drawbridge
516) delta
517) insects
518) glass counter tops
519) liche
520) Virtue Roulette Table
521) mouse
522) locked chest
523) rat
524) reaper
525) sea serpent
526) lit lamp
527) death bolt
528) skeleton
529) slime
530) snake
531) cavern
532) harpie
533) troll
534) wisp
535) spent sconce
536) tentacles
537) wolf
538) fence
539) chain coif
540) douse
541) great helm
542) crested helm
543) buckler
544) broken columns
545) curved heater
546) broken dish
547) magic sword
548) Hoe of Destruction
549) lightning whip
550) magic boomerang
551) fire sword
552) magic axe
553) firedoom staff
554) /burst arrow//s
555) hawk
556) /magic arrow//s
557) juggernaut hammer
558) /lucky arrow//s
559) Magebane
560) /love arrow//s
561) great dagger
562) The Death Scythe
563) blowgun
564) poison dagger
565) /starburst//s
566) glimmer
567) sword of defense
568) /Tseramed Arrow//s
569) leather armour
570) scale armour
571) chain armour
572) wooden shield
573) plate armour
574) leather leggings
575) chain leggings
576) plate leggings
577) pedestal
578) spiked shield
579) leather gloves
580) gauntlets
581) ammunition
582) leather collar
583) bed roll
584) kidney belt
585) shoes
586) gorget
587) boots
588) swamp boots
589) pitchfork
590) club
591) main gauche
592) /spear//s
593) /throwing axe//s
594) /dagger//s
595) torch
596) morning star
597) bow
598) crossbow
599) sword
600) two-handed hammer
601) two handed axe 
602) two-handed sword
603) halberd
604) Glass Sword
605) boomerang
606) magic bow
607) path
608) decorative sword
609) kite shield
610) delta
611) lily pads
612) surf
613) surf
614) cleaver
615) /kni/fe/ves
616) bottle
617) The Time Lord
618) scythe
619) fern
620) rake
621) delayed explosion
622) whip
623) /hammer//s
624) pick
625) shovel
626) hoe
627) /lockpick//s
628) cup
629) lightning wand
630) fire wand
631) tree
632) surf
633) table
634) standing stone
635) custom sword
636) /serpentine dagger//s
637) serpentine sword
638) Caddellite Helmet
639) death vortex
640) ring
641) /key//s
642) book
643) tree
644) /gold coin//s
645) /gold nugget//s
646) /gold bar//s
647) triple crossbow
648) sleeping powder
649) venom
650) sextant
651) spinning wheel
652) cart
653) bale of wool
654) spindle of thread
655) topiary
656) wine press
657) curtain
658) dough
659) mace
660) cart
661) mongbat
662) fishing rod
663) magic shield
664) stove
665) prow
666) magic armor
667) cobwebs
668) sword blank
669) cactus
670) maple tree
671) mushrooms
672) shrubbery
673) plant
674) silverleaf tree
675) desk item
676) 
677) sack of wheat
678) curtain
679) drawers
680) deck
681) jar
682) glass item
683) tree
684) trellis
685) mechanism
686) magic leggings
687) pillar
688) blank type
689) harpsichord
690) xylophone
691) lyre
692) lute
693) whistle
694) cave door
695) grandfather clock
696) bed 
697) podium
698) shears
699) surf
700) deck
701) lit torch
702) cannon
703) cannon ball
704) powder keg
705) rope ladder
706) scorpion
707) The Black Sword
708) Stocks
709) guillotine
710) log saw
711) mill stone
712) stove
713) post
714) rope ladder
715) tombstone
716) bird
717) plate
718) pedestal
719) water trough
720) guard
721) Avatar
722) /arrow//s
723) /bolt//s
724) Fellowship Icon
725) Virtue Roulette Wheel
726) lens
727) horse
728) Caddellite chunks
729) crystal ball
730) baby
731) 
732) window
733) carpet
734) guillotine
735) archery target
736) surf
737) surf
738) pants
739) firepit
740) well
741) water trough
742) stuffed toy
743) strength tester
744) telescope
745) harp
746) The Orrery Crystal
747) Soul Cage
748) Well of Souls
749) alchemist aparatus
750) carpet
751) surf
752) music box
753) stone harpie
754) vial
755) orrery paths
756) caltrops
757) cart
758) carpet
759) ethereal ring
760) gem
761) spellbook
762) body
763) The Rat Race Game
764) The Rat Race Game
765) The Planet Britannia
766) The Moon Trammel
767) small orrery
768) energy field
769) /smokebomb//s
770) orrery viewer
771) Rudyom's Wand
772) honey
773) cart
774) cart
775) ship rails
776) moongate
777) moongate
778) body
779) Moongate
780) bubbles
781) gang plank
782) flaming oil
783) tree
784) emp
785) Orb of the Moons
786) The Vortex Cube
787) lever
788) switch
789) sword in a stone
790) invisibility dust
791) ship
792) Magician's Wand
793) 
794) water
795) mantle
796) draft horse
797) scroll
798) sealed box
799) unsealed box
800) chest
801) backpack
802) bag
803) basket
804) crate
805) Forskis
806) guard
807) lightning
808) surf
809) The Triples Game
810) bucket
811) rabbit
812) Iron Maiden
813) The Rack
814) The Triples Game
815) stone chips
816) nest
817) cactus
818) The Triples Game
819) barrel
820) plaque
821) painting
822) diaper
823) artist's equipment
824) pitcher
825) campfire
826) tree top
827) /bandage//s
828) wall
829) floor
830) gear
831) baking hearth
832) glass wall
833) glass wall
834) surf
835) magic gauntlets
836) antique armor
837) easel
838) Avatar Costume
839) hourglass
840) flying carpet
841) glass wall
842) /reagent//s
843) magic gorget
844) sea serpent
845) wall
846) mantle
847) table 
848) mirror
849) tapestry
850) carpet
851) cloth
852) crenellations
853) greenhouse roof
854) statue
855) Rats Face Cage
856) fire bolt
857) dragon breath
858) bookshelf
859) casting frames
860) fencing dummy
861) troll
862) shaft
863) kitchen items
864) toddler
865) spider
866) Thumbscrews
867) victim
868) wall mount
869) wall
870) drawbridge
871) wall
872) stove
873) chair
874) 
875) surf
876) metal wall
877) Rune
878) crenellations
879) wall
880) shaft
881) Elizabeth
882) Abraham
883) wingless Gargoyle
884) Fellowship member
885) Fellowship Staff
886) anchor
887) test tubes
888) horn
889) lamp post
890) table
891) wood roof
892) body
893) pool of water
894) monolith
895) fire field
896) crenellations
897) seat
898) altar
899) wall
900) poison field
901) crenellations
902) sleep field
903) crenellations
904) wall
905) cavern
906) Statue
907) surf
908) tile roof
909) wall
910) wall
911) surf
912) blood
913) pillar
914) blackrock
915) chunks of lead
916) chunks of iron ore
917) shaft
918) surf
919) bookshelf
920) pillar
921) betting marker
922) small bush
923) piece of wood
924) cavern
925) cavern
926) delta
927) delta
928) cavern
929) Fellowship member
930) delta
931) mountain
932) tree
933) millsaw
934) water wheel
935) portcullis door
936) portcullis door
937) Gargoyle jewelry
938) delta
939) wall
940) wall
941) water wheel
942) water wheel
943) wall
944) pot
945) Guardian Statue
946) guard
947) /bee stinger//s
948) /bolt//s
949) winch
950) winch
951) water wheel
952) The Ferryman
953) wall
954) greenhouse roof
955) amulet
956) wood roof
957) barkeep
958) The Moon Felucca
959) mountain
960) mushroom
961) barge
962) slate roof
963) slate roof
964) table
965) child
966) tile roof
967) broken wall
968) Enclosed Prism
969) mountain
970) sheep
971) table
972) wall
973) stairs
974) stairs
975) wagon door
976) wagon
977) wagon
978) wagon
979) wagon roof
980) wall
981) Prism
982) chimney
983) mountain
984) piece of wood
985) waves
986) stove top
987) baby in a cradle
988) planet
989) Avatar
990) The Dark Core
991) anvil
992) cradle
993) mushroom
994) tongs
995) cauldron
996) glass wall
997) spent light source
998) horseshoe
999) plant
1000) table
1001) table
1002) table
1003) table
1004) leather helm
1005) glass wall
1006) broken wall
1007) glass wall
1008) waves
1009) waves
1010) prism
1011) bed 
1012) surf
1013) rocking horse
1014) floor
1015) Golem
1016) floor
1017) ship
1018) table
1019) glass wall
1020) surf
1021) time barrier
1022) surf
1023) haystack

NPC.DAT
  0 FFFF 0038) Zane             x(660) y(4e1) z(0) shape( 721) frame( 0), reflected(0), chunk(102, 78), dir(0), schedule(31 FOLLOW_AVATAR    0    0)
  1 FFFF 00B8) Iolo             x(660) y(4e2) z(0) shape( 465) frame( 0), reflected(0), chunk(102, 78), dir(0), schedule(31 FOLLOW_AVATAR  375  516)
  2 FFFF 0138) Spark            x(661) y(4e4) z(0) shape( 489) frame( 0), reflected(0), chunk(102, 78), dir(0), schedule(31 FOLLOW_AVATAR  375  51A)
  3 0004 0178) Shamino          x(660) y(4e6) z(0) shape( 487) frame( 0), reflected(0), chunk(102, 78), dir(0), schedule(31 FOLLOW_AVATAR  377  518)
  4 0005 01C0) Dupre            x(10c) y(a28) z(0) shape( 488) frame( 0), reflected(0), chunk( 16,162), dir(0), schedule(26 EAT_AT_INN    0    0)
  5 0006 0218) Jaana            x(616) y(538) z(0) shape( 490) frame( 0), reflected(0), chunk( 97, 83), dir(0), schedule(11 LOITER      616  538)
  6 0007 0258) Trellek          x(408) y(237) z(0) shape( 479) frame( 0), reflected(0), chunk( 64, 35), dir(0), schedule(11 LOITER        0    0)
  7 0008 0268) Sentri           x(2f4) y(563) z(0) shape( 462) frame( 0), reflected(1), chunk( 47, 86), dir(3), schedule(27 DUAL        388  55A)
  8 0009 02A8) Julia            x(69a) y(1fe) z(0) shape( 454) frame( 0), reflected(0), chunk(105, 31), dir(0), schedule(15 WAIT          0    0)
  9 000A 02C8) Katrina          x(856) y(7da) z(0) shape( 452) frame( 0), reflected(0), chunk(133,125), dir(0), schedule(11 LOITER        0    0)
 10 000B 02E8) Tseramed         x(169) y(263) z(0) shape( 460) frame( 0), reflected(0), chunk( 22, 38), dir(0), schedule(16 SIT           0    0)
 11 FFFF 0328) Petre            x(437) y(879) z(0) shape( 319) frame(16), reflected(1), chunk( 67,135), dir(1), schedule( 7 TEND_SHOP   437  87C)
 12 000D 0338) Finnigan         x(3d7) y(89f) z(0) shape( 451) frame(10), reflected(0), chunk( 61,137), dir(0), schedule(16 SIT         431  8A6)
 13 FFFF 0348) Gilberto         x(419) y(849) z(1) shape( 720) frame(13), reflected(1), chunk( 65,132), dir(3), schedule(14 SLEEP       41E  84F)
 14 000F 0360) Johnson          x(446) y(8a7) z(0) shape( 720) frame( 2), reflected(0), chunk( 68,138), dir(0), schedule( 2 VERT_PACE     0    0)
 15 0030 0380) Eiko             x(a37) y(44b) z(0) shape( 459) frame(16), reflected(0), chunk(163, 68), dir(0), schedule(11 LOITER        0    0)
 16 00EC 03A0) Klog             x(405) y(8b1) z(0) shape( 318) frame(18), reflected(0), chunk( 64,139), dir(2), schedule(29 PATROL      3F6  8A9)
 17 0012 03C0) Chantu           x(3b6) y(8d2) z(0) shape( 445) frame(16), reflected(1), chunk( 59,141), dir(1), schedule(29 PATROL      3B4  8D7)
 18 0014 03D0) Dell             x(3b6) y(884) z(0) shape( 455) frame( 0), reflected(0), chunk( 59,136), dir(0), schedule( 7 TEND_SHOP   3B6  884)
 19 0014 03E8) Apollonia        x(43a) y(8c5) z(0) shape( 454) frame( 0), reflected(1), chunk( 67,140), dir(3), schedule(23 WAITER        0    0)
 20 0015 03F8) Markus           x(3e1) y(867) z(0) shape( 462) frame( 0), reflected(0), chunk( 62,134), dir(0), schedule( 7 TEND_SHOP   3E1  867)
 21 0016 0410) Gargan           x(41a) y(877) z(0) shape( 455) frame( 0), reflected(1), chunk( 65,135), dir(3), schedule(30 DESK_WORK     0    0)
 22 0017 0420) Caroline         x(3c8) y(876) z(0) shape( 452) frame( 0), reflected(1), chunk( 60,135), dir(3), schedule(12 WANDER        0    0)
 23 0018 0438) Lord_British     x(3c4) y(4ab) z(0) shape( 466) frame(26), reflected(0), chunk( 60, 74), dir(2), schedule(16 SIT           0    0)
 24 0019 0458) Nystul           x(39a) y(484) z(0) shape( 445) frame(26), reflected(1), chunk( 57, 72), dir(1), schedule(11 LOITER        0    0)
 25 001A 0488) Chuckles         x(3a5) y(4b4) z(0) shape( 467) frame(16), reflected(1), chunk( 58, 75), dir(1), schedule( 4 DANCE       3BE  475)
 26 001B 0498) Batlin           x(337) y(529) z(0) shape( 482) frame(26), reflected(0), chunk( 51, 82), dir(2), schedule(11 LOITER      337  530)
 27 001C 0500) Raymundo         x(328) y(509) z(0) shape( 468) frame( 0), reflected(1), chunk( 50, 80), dir(3), schedule( 7 TEND_SHOP   32B  508)
 28 001D 0510) Jesse            x(339) y(509) z(1) shape( 468) frame(18), reflected(1), chunk( 51, 80), dir(1), schedule(29 PATROL      386  569)
 29 001E 0528) Stuart           x(33b) y(507) z(1) shape( 468) frame(16), reflected(1), chunk( 51, 80), dir(1), schedule(29 PATROL        0    0)
 30 001F 0538) Amber            x(332) y(505) z(1) shape( 469) frame( 0), reflected(1), chunk( 51, 80), dir(3), schedule(29 PATROL        0    0)
 31 FFFF 0548) Kristy           x(33a) y(4dc) z(1) shape( 864) frame(13), reflected(1), chunk( 51, 77), dir(3), schedule(25 KID_GAMES     0    0)
 32 FFFF 0558) Max              x(34a) y(4de) z(0) shape( 864) frame( 0), reflected(0), chunk( 52, 77), dir(0), schedule(25 KID_GAMES     0    0)
 33 FFFF 0568) Nicholas         x(33e) y(4dc) z(1) shape( 864) frame(13), reflected(1), chunk( 51, 77), dir(3), schedule(25 KID_GAMES     0    0)
 34 0023 0578) Nanna            x(3bf) y(481) z(0) shape( 452) frame(16), reflected(0), chunk( 59, 72), dir(2), schedule( 7 TEND_SHOP   333  531)
 35 0024 0590) Csil             x(32c) y(595) z(0) shape( 445) frame( 0), reflected(0), chunk( 50, 89), dir(0), schedule( 7 TEND_SHOP   32A  595)
 36 0025 05A0) Zella            x(2e3) y(532) z(0) shape( 462) frame(18), reflected(0), chunk( 46, 83), dir(2), schedule(29 PATROL      2E3  52F)
 37 0026 05B0) Lucy             x(38c) y(557) z(0) shape( 454) frame(16), reflected(0), chunk( 56, 85), dir(2), schedule(23 WAITER        0    0)
 38 0027 05C0) Greg             x(339) y(5a7) z(0) shape( 455) frame( 0), reflected(0), chunk( 51, 90), dir(0), schedule( 7 TEND_SHOP   339  5A7)
 39 0028 05D0) Neno             x(37f) y(4f3) z(0) shape( 468) frame(10), reflected(1), chunk( 55, 79), dir(3), schedule(16 SIT         377  560)
 40 0029 05E0) Judith           x(37d) y(500) z(0) shape( 469) frame(10), reflected(0), chunk( 55, 80), dir(0), schedule(16 SIT           0    0)
 41 002A 05F0) Candice          x(367) y(527) z(0) shape( 456) frame(16), reflected(1), chunk( 54, 82), dir(1), schedule( 7 TEND_SHOP   378  52B)
 42 002B 0608) Cynthia          x(3c9) y(507) z(0) shape( 456) frame(10), reflected(1), chunk( 60, 80), dir(3), schedule(30 DESK_WORK     0    0)
 43 002C 0630) Patterson        x(3b7) y(512) z(0) shape( 451) frame(26), reflected(0), chunk( 59, 81), dir(2), schedule(30 DESK_WORK   33A  52B)
 44 002D 0648) Carrocio         x(344) y(4e3) z(0) shape( 265) frame(16), reflected(1), chunk( 52, 78), dir(1), schedule( 7 TEND_SHOP   343  4E0)
 45 002E 0658) Figg             x(338) y(4c3) z(0) shape( 265) frame( 0), reflected(0), chunk( 51, 76), dir(0), schedule(11 LOITER      33F  4C7)
 46 002F 0670) James            x(33f) y(568) z(0) shape( 265) frame( 0), reflected(0), chunk( 51, 86), dir(0), schedule( 7 TEND_SHOP   33F  566)
 47 0030 0680) Jeanette         x(399) y(557) z(0) shape( 452) frame( 0), reflected(1), chunk( 57, 85), dir(3), schedule(23 WAITER        0    0)
 48 006B 0690) Amanda           x(a37) y(447) z(0) shape( 454) frame(16), reflected(0), chunk(163, 68), dir(0), schedule(11 LOITER        0    0)
 49 0032 06B0) Denby            x(339) y(58e) z(0) shape( 462) frame(16), reflected(0), chunk( 51, 88), dir(2), schedule( 7 TEND_SHOP   339  587)
 50 0033 06C8) Fred             x(331) y(5df) z(0) shape( 265) frame( 0), reflected(1), chunk( 51, 93), dir(3), schedule( 7 TEND_SHOP   332  5E5)
 51 0034 06D8) Kelly            x(330) y(5eb) z(0) shape( 452) frame( 0), reflected(1), chunk( 51, 94), dir(3), schedule( 7 TEND_SHOP   330  5EB)
 52 0035 06E8) Willy            x(362) y(589) z(0) shape( 455) frame( 0), reflected(1), chunk( 54, 88), dir(3), schedule(18 BAKE        376  555)
 53 0036 06F8) Gaye             x(376) y(591) z(0) shape( 454) frame(11), reflected(1), chunk( 55, 89), dir(3), schedule(19 SEW         376  591)
 54 FFFF 0710) Coop             x(367) y(5a0) z(0) shape( 472) frame( 0), reflected(0), chunk( 54, 90), dir(0), schedule( 7 TEND_SHOP   36E  5A6)
 55 0038 0720) Grayson          x(375) y(5b8) z(0) shape( 455) frame(16), reflected(1), chunk( 55, 91), dir(1), schedule( 7 TEND_SHOP   36F  5B5)
 56 0039 0738) Diane            x(361) y(5f8) z(0) shape( 452) frame( 0), reflected(1), chunk( 54, 95), dir(3), schedule( 7 TEND_SHOP   366  5F8)
 57 003A 0748) Clint            x(3af) y(5ba) z(0) shape( 455) frame(16), reflected(1), chunk( 58, 91), dir(1), schedule( 7 TEND_SHOP   3A8  5BB)
 58 003B 0758) Gordon           x(33e) y(5d6) z(0) shape( 455) frame(16), reflected(1), chunk( 51, 93), dir(1), schedule( 7 TEND_SHOP   342  5D2)
 59 003C 0770) Sean             x(37a) y(5c7) z(0) shape( 455) frame(16), reflected(0), chunk( 55, 92), dir(2), schedule( 7 TEND_SHOP   374  5C6)
 60 003D 0788) Brownie          x(446) y(4e0) z(0) shape( 265) frame( 0), reflected(0), chunk( 68, 78), dir(0), schedule( 6 FARM        374  555)
 61 003E 07A0) Mack             x(48f) y(561) z(0) shape( 265) frame(17), reflected(1), chunk( 72, 86), dir(1), schedule(11 LOITER      496  569)
 62 003F 07B8) Snaz             x(34e) y(519) z(0) shape( 449) frame( 0), reflected(0), chunk( 52, 81), dir(0), schedule(12 WANDER        0    0)
 63 0040 07C8) Millie           x(354) y(577) z(1) shape( 452) frame( 0), reflected(0), chunk( 53, 87), dir(0), schedule(12 WANDER      33B  52B)
 64 0041 07E0) Geoffrey         x(3c7) y(4b8) z(0) shape( 464) frame(26), reflected(1), chunk( 60, 75), dir(1), schedule(27 DUAL          0    0)
 65 FFFF 07F8) Wislem           x(3ae) y(49a) z(0) shape( 473) frame(16), reflected(0), chunk( 58, 73), dir(0), schedule(11 LOITER        0    0)
 66 0043 0818) Sherry           x(33f) y(4da) z(0) shape( 478) frame(16), reflected(1), chunk( 51, 77), dir(1), schedule(25 KID_GAMES   3BD  485)
 67 FFFF 0828) Boots            x(3c8) y(477) z(0) shape( 452) frame( 0), reflected(0), chunk( 60, 71), dir(0), schedule(18 BAKE          0    0)
 68 0045 0838) Bennie           x(3c7) y(477) z(0) shape( 265) frame( 0), reflected(1), chunk( 60, 71), dir(3), schedule(11 LOITER      3C8  47B)
 69 FFFF 0848) Weston           x(37a) y(4ca) z(5) shape( 319) frame( 0), reflected(0), chunk( 55, 76), dir(0), schedule(29 PATROL        0    0)
 70 0047 0858) Miranda          x(3cb) y(4aa) z(0) shape( 456) frame( 0), reflected(0), chunk( 60, 74), dir(0), schedule(16 SIT           0    0)
 71 FFFF 0868) Inwisloklem      x(3ca) y(4a2) z(0) shape( 473) frame(16), reflected(0), chunk( 60, 74), dir(0), schedule(10 STAND         0    0)
 72 0049 0878) Nell             x(3b6) y(47b) z(0) shape( 452) frame(16), reflected(0), chunk( 59, 71), dir(2), schedule( 5 EAT         3C7  499)
 73 FFFF 0888) Charles          x(3bb) y(48e) z(0) shape( 265) frame( 0), reflected(1), chunk( 59, 72), dir(3), schedule(12 WANDER        0    0)
 74 004B 0898) Rudyom           x(66a) y(4ea) z(0) shape( 445) frame(26), reflected(0), chunk(102, 78), dir(2), schedule(21 LAB           0    0)
 75 004C 08C8) Nastassia        x(5b5) y(568) z(0) shape( 452) frame( 0), reflected(0), chunk( 91, 86), dir(0), schedule(11 LOITER        0    0)
 76 004D 08D8) Rayburt          x(627) y(4da) z(0) shape( 462) frame(17), reflected(0), chunk( 98, 77), dir(2), schedule(27 DUAL          0    0)
 77 004E 08F0) Lord_Heather     x(65b) y(512) z(0) shape( 451) frame(16), reflected(0), chunk(101, 81), dir(2), schedule(11 LOITER      65B  512)
 78 004F 0900) Pamela           x(668) y(54c) z(0) shape( 454) frame( 0), reflected(0), chunk(102, 84), dir(0), schedule(16 SIT           0    0)
 79 0050 0910) Zinaida          x(614) y(504) z(0) shape( 454) frame(16), reflected(0), chunk( 97, 80), dir(2), schedule(23 WAITER        0    0)
 80 0051 0920) De_Maria         x(60a) y(500) z(0) shape( 457) frame( 0), reflected(1), chunk( 96, 80), dir(3), schedule(11 LOITER      602  502)
 81 0052 0930) Elynor           x(688) y(1f7) z(0) shape( 448) frame( 0), reflected(0), chunk(104, 31), dir(0), schedule(15 WAIT          0    0)
 82 0053 0950) Gregor           x(683) y(1f9) z(0) shape( 265) frame( 0), reflected(0), chunk(104, 31), dir(0), schedule(15 WAIT          0    0)
 83 FFFF 0970) Margareta        x(6f3) y(205) z(0) shape( 459) frame( 0), reflected(0), chunk(111, 32), dir(0), schedule(16 SIT           0    0)
 84 0055 0980) Sasha            x(6ef) y(1f9) z(0) shape( 457) frame( 0), reflected(0), chunk(110, 31), dir(0), schedule(11 LOITER        0    0)
 85 00F8 0998) Gladstone        x(697) y(1fa) z(0) shape( 455) frame(16), reflected(0), chunk(105, 31), dir(0), schedule(15 WAIT          0    0)
 86 0057 09A8) Xanthia          x(648) y(190) z(0) shape( 454) frame( 0), reflected(0), chunk(100, 25), dir(0), schedule(15 WAIT          0    0)
 87 0058 09B8) Zorn             x(644) y(190) z(0) shape( 304) frame( 0), reflected(0), chunk(100, 25), dir(0), schedule(15 WAIT          0    0)
 88 0059 09C8) Seara            x(696) y(1fe) z(0) shape( 455) frame( 0), reflected(0), chunk(105, 31), dir(0), schedule(15 WAIT          0    0)
 89 005A 09D8) Karl             x(5fd) y(1ab) z(0) shape( 460) frame( 0), reflected(0), chunk( 95, 26), dir(0), schedule(26 EAT_AT_INN    0    0)
 90 FFFF 09E8) Owen             x(54b) y(1c7) z(0) shape( 455) frame(16), reflected(0), chunk( 84, 28), dir(0), schedule(15 WAIT          0    0)
 91 005C 0A20) Burnside         x(684) y(1f6) z(0) shape( 451) frame( 0), reflected(0), chunk(104, 31), dir(0), schedule(15 WAIT          0    0)
 92 00F8 0A38) Rutherford       x(646) y(18c) z(0) shape( 957) frame(16), reflected(0), chunk(100, 24), dir(0), schedule(15 WAIT          0    0)
 93 00F8 0A48) William          x(684) y(1f3) z(0) shape( 455) frame(16), reflected(0), chunk(104, 31), dir(0), schedule(15 WAIT          0    0)
 94 00F8 0A60) Karenna          x(6bb) y(1f6) z(0) shape( 461) frame(16), reflected(0), chunk(107, 31), dir(0), schedule(15 WAIT          0    0)
 95 0060 0A78) Jakher           x(6b8) y(1f9) z(0) shape( 462) frame( 0), reflected(0), chunk(107, 31), dir(0), schedule(15 WAIT          0    0)
 96 0061 0A90) Jergi            x(702) y(205) z(0) shape( 457) frame( 0), reflected(0), chunk(112, 32), dir(0), schedule(11 LOITER        0    0)
 97 0062 0AA0) Mikos            x(63a) y(236) z(0) shape( 265) frame( 0), reflected(0), chunk( 99, 35), dir(0), schedule( 8 MINER         0    0)
 98 0064 0AC0) Saralek          x(413) y(232) z(0) shape( 479) frame( 0), reflected(0), chunk( 65, 35), dir(0), schedule(11 LOITER        0    0)
 99 0062 0AD0) Fodus            x(63e) y(257) z(0) shape( 475) frame( 0), reflected(0), chunk( 99, 37), dir(0), schedule( 8 MINER         0    0)
100 0065 0AE8) Tavenor          x(41a) y(255) z(0) shape( 479) frame( 0), reflected(0), chunk( 65, 37), dir(0), schedule(11 LOITER        0    0)
101 0066 0AF8) Salamon          x(417) y(209) z(0) shape( 479) frame( 0), reflected(0), chunk( 65, 32), dir(0), schedule(11 LOITER        0    0)
102 0067 0B08) Nicodemus        x(176) y(1c7) z(0) shape( 445) frame( 0), reflected(0), chunk( 23, 28), dir(0), schedule(22 THIEF         0    0)
103 0068 0B30) Thad             x(207) y(340) z(0) shape( 485) frame( 0), reflected(0), chunk( 32, 52), dir(0), schedule(11 LOITER        0    0)
104 0069 0B48) Bradman          x(250) y(2f2) z(0) shape( 460) frame( 0), reflected(0), chunk( 37, 47), dir(0), schedule(27 DUAL          0    0)
105 006A 0B60) Sir_Jeff         x(183) y(133) z(0) shape( 451) frame( 0), reflected(0), chunk( 24, 19), dir(0), schedule(30 DESK_WORK     0    0)
106 006B 0B70) Tiery            x(0df) y(105) z(0) shape( 265) frame( 0), reflected(0), chunk( 13, 16), dir(0), schedule(11 LOITER        0    0)
107 006D 0B80) Iskander         x(a85) y(3f4) z(0) shape( 380) frame( 0), reflected(0), chunk(168, 63), dir(0), schedule(11 LOITER        0    0)
108 FFFF 0B98) Reyna            x(108) y(196) z(0) shape( 454) frame( 0), reflected(0), chunk( 16, 25), dir(0), schedule( 7 TEND_SHOP     0    0)
109 006E 0BA8) Wayne            x(220) y(3b7) z(0) shape( 318) frame(16), reflected(0), chunk( 34, 59), dir(0), schedule(11 LOITER        0    0)
110 0080 0BB8) Garok            x(2dc) y(384) z(0) shape( 445) frame( 0), reflected(0), chunk( 45, 56), dir(0), schedule(11 LOITER        0    0)
111 FFFF 0BC8) Gharl            x(18a) y(124) z(0) shape( 861) frame( 0), reflected(0), chunk( 24, 18), dir(0), schedule(10 STAND         0    0)
112 0071 0BD8) D_Rel            x(189) y(12a) z(0) shape( 265) frame( 0), reflected(0), chunk( 24, 18), dir(0), schedule(10 STAND         0    0)
113 0072 0BE8) Smith            x(218) y(23c) z(0) shape( 476) frame( 0), reflected(0), chunk( 33, 35), dir(0), schedule(11 LOITER        0    0)
114 0073 0BF8) Aimi             x(135) y(130) z(0) shape( 448) frame( 0), reflected(0), chunk( 19, 19), dir(0), schedule(11 LOITER        0    0)
115 FFFF 0C08) Penni            x(230) y(299) z(0) shape( 461) frame( 0), reflected(0), chunk( 35, 41), dir(0), schedule( 7 TEND_SHOP     0    0)
116 0075 0C20) Ben              x(1df) y(2c9) z(0) shape( 265) frame( 0), reflected(0), chunk( 29, 44), dir(0), schedule(12 WANDER        0    0)
117 0076 0C30) Goth             x(194) y(125) z(0) shape( 720) frame( 0), reflected(0), chunk( 25, 18), dir(0), schedule(16 SIT           0    0)
118 00FF 0C48) Carlyn           x(a79) y(5e3) z(0) shape( 454) frame(17), reflected(0), chunk(167, 94), dir(0), schedule(19 SEW           0    0)
119 0078 0C58) De_Snel          x(1cb) y(9d6) z(0) shape( 462) frame( 0), reflected(0), chunk( 28,157), dir(0), schedule( 7 TEND_SHOP     0    0)
120 0079 0C78) Joseph           x(1f9) y(9aa) z(0) shape( 451) frame( 0), reflected(0), chunk( 31,154), dir(0), schedule(16 SIT           0    0)
121 007A 0C88) Kliftin          x(18b) y(9f6) z(0) shape( 462) frame( 0), reflected(0), chunk( 24,159), dir(0), schedule( 7 TEND_SHOP     0    0)
122 007B 0C98) Ophelia          x(118) y(a1b) z(0) shape( 452) frame( 0), reflected(0), chunk( 17,161), dir(0), schedule(16 SIT           0    0)
123 FFFF 0CA8) Daphne           x(112) y(a1b) z(0) shape( 454) frame( 0), reflected(0), chunk( 17,161), dir(0), schedule(23 WAITER        0    0)
124 007D 0CB8) Sprellic         x(0eb) y(9f4) z(0) shape( 455) frame( 0), reflected(0), chunk( 14,159), dir(0), schedule(11 LOITER        0    0)
125 007E 0CC8) Vokes            x(1d4) y(9d5) z(0) shape( 462) frame( 0), reflected(0), chunk( 29,157), dir(0), schedule(11 LOITER        0    0)
126 007F 0CE0) Syria            x(1cf) y(9d9) z(0) shape( 463) frame( 0), reflected(0), chunk( 28,157), dir(0), schedule(11 LOITER        0    0)
127 0080 0CF8) Timmons          x(1ed) y(9cf) z(0) shape( 460) frame( 0), reflected(0), chunk( 30,156), dir(0), schedule(11 LOITER        0    0)
128 008A 0D10) Iriale           x(6c9) y(af7) z(0) shape( 463) frame(16), reflected(0), chunk(108,175), dir(0), schedule( 3 TALK          0    0)
129 0082 0D38) Russell          x(8b9) y(747) z(0) shape( 451) frame( 0), reflected(0), chunk(139,116), dir(0), schedule( 7 TEND_SHOP     0    0)
130 0083 0D48) Boris            x(7f3) y(881) z(0) shape( 455) frame( 0), reflected(0), chunk(127,136), dir(0), schedule(23 WAITER        0    0)
131 0084 0D58) Magenta          x(859) y(872) z(0) shape( 456) frame( 0), reflected(0), chunk(133,135), dir(0), schedule(30 DESK_WORK     0    0)
132 0085 0D68) Henry            x(878) y(8e4) z(0) shape( 265) frame( 0), reflected(0), chunk(135,142), dir(0), schedule(12 WANDER        0    0)
133 0086 0D78) Constance        x(877) y(82a) z(0) shape( 452) frame( 0), reflected(0), chunk(135,130), dir(0), schedule(12 WANDER        0    0)
134 0087 0D88) Robin            x(8c4) y(92c) z(0) shape( 451) frame( 0), reflected(0), chunk(140,146), dir(0), schedule(12 WANDER        0    0)
135 0088 0DA0) Battles          x(8c2) y(92a) z(0) shape( 458) frame( 0), reflected(0), chunk(140,146), dir(0), schedule(12 WANDER        0    0)
136 0089 0DB8) Leavell          x(8c7) y(92c) z(0) shape( 462) frame( 0), reflected(0), chunk(140,146), dir(0), schedule(12 WANDER        0    0)
137 008A 0DD0) Sam              x(8da) y(967) z(0) shape( 265) frame( 0), reflected(0), chunk(141,150), dir(0), schedule( 7 TEND_SHOP     0    0)
138 0095 0DE0) Gorn             x(6be) y(b43) z(0) shape( 458) frame(16), reflected(0), chunk(107,180), dir(0), schedule(11 LOITER        0    0)
139 0094 0000)                  x(000) y(000) z(0) shape(   0) frame( 0), reflected(0), chunk(  0,  0), dir(0), schedule( 0 COMBAT        0    0)
140 FFFF 0DF8) Markham          x(171) y(676) z(0) shape( 317) frame( 0), reflected(0), chunk( 23,103), dir(0), schedule(11 LOITER        0    0)
141 FFFF 0E08) Horance          x(09f) y(545) z(0) shape( 519) frame( 0), reflected(0), chunk(  9, 84), dir(0), schedule(29 PATROL        0    0)
142 FFFF 0E28) Trent            x(0e9) y(634) z(0) shape( 317) frame( 0), reflected(0), chunk( 14, 99), dir(0), schedule(29 PATROL        0    0)
143 FFFF 0E38) Mordra           x(129) y(657) z(0) shape( 299) frame( 0), reflected(0), chunk( 18,101), dir(0), schedule(11 LOITER        0    0)
144 FFFF 0E60) Rowena           x(0ad) y(561) z(0) shape( 299) frame( 0), reflected(0), chunk( 10, 86), dir(0), schedule(16 SIT           0    0)
145 FFFF 0E78) Paulette         x(183) y(670) z(0) shape( 299) frame( 0), reflected(0), chunk( 24,103), dir(0), schedule(11 LOITER        0    0)
146 FFFF 0E88) Quenton          x(179) y(662) z(0) shape( 317) frame( 0), reflected(0), chunk( 23,102), dir(0), schedule(16 SIT           0    0)
147 FFFF 0E98) Forsythe         x(123) y(612) z(0) shape( 317) frame( 0), reflected(0), chunk( 18, 97), dir(0), schedule(16 SIT           0    0)
148 FFFF 0000)                  x(000) y(000) z(0) shape(   0) frame( 0), reflected(0), chunk(  0,  0), dir(0), schedule( 0 COMBAT        0    0)
149 0097 0EA8) Brothers         x(a88) y(139) z(0) shape( 381) frame( 0), reflected(0), chunk(168, 19), dir(0), schedule(11 LOITER        0    0)
150 FFFF 0EE8) Penumbra         x(ab3) y(569) z(1) shape( 446) frame(13), reflected(0), chunk(171, 86), dir(0), schedule(14 SLEEP         0    0)
151 FFFF 0F10) Kissme           x(af8) y(0cb) z(0) shape( 382) frame(16), reflected(0), chunk(175, 12), dir(0), schedule( 4 DANCE         0    0)
152 0099 0F28) Zelda            x(a8f) y(605) z(0) shape( 448) frame( 0), reflected(0), chunk(168, 96), dir(0), schedule(30 DESK_WORK     0    0)
153 009A 0F38) Mariah           x(a7a) y(60a) z(0) shape( 446) frame( 0), reflected(0), chunk(167, 96), dir(0), schedule(11 LOITER        0    0)
154 00DC 0F58) Grod             x(613) y(6e7) z(0) shape( 861) frame(16), reflected(0), chunk( 97,110), dir(0), schedule( 7 TEND_SHOP     0    0)
155 009E 0F98) Cubolt           x(aae) y(6d9) z(0) shape( 265) frame( 0), reflected(0), chunk(170,109), dir(0), schedule( 6 FARM          0    0)
156 009D 0FB0) Balayna          x(ac8) y(5db) z(0) shape( 452) frame( 0), reflected(0), chunk(172, 93), dir(0), schedule(11 LOITER        0    0)
157 009B 0FC8) Tolemac          x(aae) y(6d9) z(0) shape( 265) frame( 0), reflected(0), chunk(170,109), dir(0), schedule( 6 FARM          0    0)
158 009F 0FE8) Morz             x(abd) y(6d5) z(0) shape( 265) frame( 0), reflected(0), chunk(171,109), dir(0), schedule( 6 FARM          0    0)
159 00A0 1000) Jillian          x(a77) y(61f) z(0) shape( 448) frame( 0), reflected(0), chunk(167, 97), dir(0), schedule(30 DESK_WORK     0    0)
160 00A1 1010) Effrem           x(a58) y(5b8) z(0) shape( 265) frame( 0), reflected(0), chunk(165, 91), dir(0), schedule(11 LOITER        0    0)
161 00A2 1020) Chad             x(ab0) y(730) z(0) shape( 462) frame( 0), reflected(0), chunk(171,115), dir(0), schedule(11 LOITER        0    0)
162 00A3 1038) Elad             x(aa5) y(654) z(0) shape( 445) frame( 0), reflected(0), chunk(170,101), dir(0), schedule(16 SIT           0    0)
163 00A4 1048) Phearcy          x(b1b) y(66e) z(0) shape( 455) frame( 0), reflected(0), chunk(177,102), dir(0), schedule(23 WAITER        0    0)
164 00A5 1060) Addom            x(b20) y(670) z(0) shape( 462) frame( 0), reflected(0), chunk(178,103), dir(0), schedule(16 SIT           0    0)
165 00A6 1078) Frank            x(aaf) y(617) z(0) shape( 477) frame( 0), reflected(0), chunk(170, 97), dir(0), schedule(11 LOITER        0    0)
166 00A7 1088) Thurston         x(388) y(6b6) z(0) shape( 455) frame(16), reflected(0), chunk( 56,107), dir(2), schedule( 7 TEND_SHOP   388  6B6)
167 00A8 1098) Feridwyn         x(347) y(6c1) z(0) shape( 455) frame(16), reflected(0), chunk( 52,108), dir(2), schedule( 7 TEND_SHOP   347  6C1)
168 00A9 10B8) Brita            x(33f) y(6c6) z(1) shape( 454) frame(16), reflected(0), chunk( 51,108), dir(2), schedule(11 LOITER      336  6C8)
169 00AA 10D0) Alina            x(335) y(6a7) z(0) shape( 452) frame( 0), reflected(1), chunk( 51,106), dir(3), schedule(11 LOITER      335  6A7)
170 00AB 10E0) Merrick          x(346) y(6a8) z(0) shape( 265) frame(16), reflected(1), chunk( 52,106), dir(1), schedule(11 LOITER      346  6A8)
171 00AC 10F0) Garritt          x(355) y(695) z(0) shape( 471) frame( 0), reflected(1), chunk( 53,105), dir(3), schedule(25 KID_GAMES   355  695)
172 00AD 1108) Morfin           x(39a) y(717) z(0) shape( 455) frame(16), reflected(1), chunk( 57,113), dir(1), schedule( 7 TEND_SHOP   39A  717)
173 00AE 1120) Beverlea         x(3b5) y(6e8) z(0) shape( 454) frame( 0), reflected(1), chunk( 59,110), dir(3), schedule( 7 TEND_SHOP   3B5  6E8)
174 00AF 1130) Komor            x(399) y(6bf) z(0) shape( 449) frame(18), reflected(0), chunk( 57,107), dir(2), schedule(11 LOITER      3AF  6D1)
175 00B0 1140) Fenn             x(3b4) y(6d5) z(0) shape( 450) frame( 0), reflected(1), chunk( 59,109), dir(3), schedule(11 LOITER      3B8  6D3)
176 00B1 1150) Andrew           x(349) y(6f0) z(0) shape( 455) frame(16), reflected(0), chunk( 52,111), dir(2), schedule( 7 TEND_SHOP   349  6F0)
177 00B2 1160) Camille          x(3cf) y(71e) z(0) shape( 452) frame( 1), reflected(1), chunk( 60,113), dir(3), schedule(26 EAT_AT_INN  3CF  71E)
178 00B3 1178) Tobias           x(3d0) y(717) z(0) shape( 471) frame(16), reflected(1), chunk( 61,113), dir(1), schedule(26 EAT_AT_INN  3D3  719)
179 00B4 1190) Polly            x(3e0) y(71e) z(0) shape( 454) frame( 0), reflected(1), chunk( 62,113), dir(3), schedule(23 WAITER        0    0)
180 00B5 11A0) Draxinusom       x(83f) y(abb) z(0) shape( 473) frame( 0), reflected(0), chunk(131,171), dir(0), schedule(11 LOITER        0    0)
181 00B6 11C8) Inforlem         x(834) y(b53) z(0) shape( 274) frame( 0), reflected(0), chunk(131,181), dir(0), schedule(27 DUAL          0    0)
182 00B7 11D8) Inmanilem        x(7ff) y(b2e) z(0) shape( 473) frame( 0), reflected(0), chunk(127,178), dir(0), schedule( 7 TEND_SHOP     0    0)
183 00B8 11E8) Teregus          x(848) y(abb) z(0) shape( 473) frame( 0), reflected(0), chunk(132,171), dir(0), schedule(11 LOITER        0    0)
184 00B9 11F8) Runeb            x(868) y(b23) z(0) shape( 473) frame( 0), reflected(0), chunk(134,178), dir(0), schedule(11 LOITER        0    0)
185 00BA 1210) Quan             x(866) y(b18) z(0) shape( 473) frame( 0), reflected(0), chunk(134,177), dir(0), schedule(11 LOITER        0    0)
186 00BB 1230) Quaeven          x(829) y(b03) z(0) shape( 475) frame( 0), reflected(0), chunk(130,176), dir(0), schedule(11 LOITER        0    0)
187 00BC 1248) Silamo           x(938) y(b69) z(0) shape( 475) frame( 0), reflected(0), chunk(147,182), dir(0), schedule(12 WANDER        0    0)
188 00BD 1258) Sarpling         x(883) y(b30) z(0) shape( 475) frame( 0), reflected(0), chunk(136,179), dir(0), schedule( 7 TEND_SHOP     0    0)
189 00BE 1270) Forbrak          x(868) y(b7c) z(0) shape( 274) frame( 0), reflected(0), chunk(134,183), dir(0), schedule( 7 TEND_SHOP     0    0)
190 00BF 1280) Betra            x(824) y(b7f) z(0) shape( 475) frame( 0), reflected(0), chunk(130,183), dir(0), schedule( 7 TEND_SHOP     0    0)
191 00C0 1290) Martingo         x(72a) y(a02) z(0) shape( 451) frame( 0), reflected(0), chunk(114,160), dir(0), schedule(16 SIT           0    0)
192 00C1 12A0) Menion           x(590) y(b17) z(0) shape( 304) frame( 0), reflected(0), chunk( 89,177), dir(0), schedule( 7 TEND_SHOP     0    0)
193 00C2 12B0) Pendaran         x(5b6) y(adb) z(0) shape( 464) frame( 0), reflected(0), chunk( 91,173), dir(0), schedule(12 WANDER        0    0)
194 00C3 12C8) Jehanne          x(5e4) y(aa9) z(0) shape( 454) frame( 0), reflected(0), chunk( 94,170), dir(0), schedule( 7 TEND_SHOP     0    0)
195 FFFF 12D8) John_Paul        x(5b6) y(afa) z(0) shape( 451) frame( 0), reflected(0), chunk( 91,175), dir(0), schedule(12 WANDER        0    0)
196 FFFF 12E8) Richter          x(5a6) y(a98) z(0) shape( 304) frame( 0), reflected(0), chunk( 90,169), dir(0), schedule(13 BLACKSMITH    0    0)
197 00C6 1308) Horffe           x(5bf) y(afb) z(0) shape( 274) frame( 0), reflected(0), chunk( 91,175), dir(0), schedule(12 WANDER        0    0)
198 00C7 1318) Jordan           x(5a1) y(b07) z(0) shape( 462) frame( 0), reflected(0), chunk( 90,176), dir(0), schedule( 7 TEND_SHOP     0    0)
199 FFFF 1330) Denton           x(5c0) y(ad2) z(0) shape( 464) frame( 0), reflected(0), chunk( 92,173), dir(0), schedule( 7 TEND_SHOP     0    0)
200 FFFF 1348) Tory             x(5c5) y(a97) z(0) shape( 469) frame( 0), reflected(0), chunk( 92,169), dir(0), schedule( 7 TEND_SHOP     0    0)
201 00CA 1358) Leigh            x(589) y(aa9) z(0) shape( 456) frame( 0), reflected(0), chunk( 88,170), dir(0), schedule( 7 TEND_SHOP     0    0)
202 FFFF 1368) Ian              x(6e8) y(b70) z(0) shape( 451) frame(16), reflected(0), chunk(110,183), dir(0), schedule(10 STAND         0    0)
203 00CC 1388) Cador            x(848) y(3b8) z(0) shape( 455) frame( 0), reflected(0), chunk(132, 59), dir(0), schedule( 8 MINER         0    0)
204 007B 13A8) Mara             x(82f) y(3b5) z(0) shape( 463) frame( 0), reflected(0), chunk(130, 59), dir(0), schedule( 8 MINER         0    0)
205 00CE 13C0) Zaksam           x(89f) y(4a6) z(0) shape( 462) frame( 0), reflected(0), chunk(137, 74), dir(0), schedule( 7 TEND_SHOP     0    0)
206 00CF 13D8) Eldroth          x(8a8) y(464) z(0) shape( 455) frame( 0), reflected(0), chunk(138, 70), dir(0), schedule( 7 TEND_SHOP     0    0)
207 00D0 13E8) Yongi            x(891) y(4e2) z(0) shape( 455) frame( 0), reflected(0), chunk(137, 78), dir(0), schedule(23 WAITER        0    0)
208 00D1 13F8) Blorn            x(897) y(4eb) z(0) shape( 265) frame( 0), reflected(0), chunk(137, 78), dir(0), schedule(16 SIT           0    0)
209 00D2 1410) Auston           x(875) y(47a) z(0) shape( 451) frame( 0), reflected(0), chunk(135, 71), dir(0), schedule(30 DESK_WORK     0    0)
210 00D3 1420) Liana            x(884) y(475) z(0) shape( 454) frame( 0), reflected(0), chunk(136, 71), dir(0), schedule( 7 TEND_SHOP     0    0)
211 00D4 1430) Laplem           x(7f8) y(3b8) z(0) shape( 475) frame( 0), reflected(0), chunk(127, 59), dir(0), schedule( 8 MINER         0    0)
212 00D5 1440) Yvella           x(889) y(427) z(0) shape( 452) frame( 0), reflected(0), chunk(136, 66), dir(0), schedule(11 LOITER        0    0)
213 00D6 1458) Catherine        x(895) y(42c) z(0) shape( 471) frame( 0), reflected(0), chunk(137, 66), dir(0), schedule(11 LOITER        0    0)
214 FFFF 1468) Forlem           x(7fc) y(4ac) z(0) shape( 475) frame( 0), reflected(0), chunk(127, 74), dir(0), schedule(12 WANDER        0    0)
215 00D8 1478) Ansikart         x(7fb) y(47a) z(0) shape( 473) frame( 0), reflected(0), chunk(127, 71), dir(0), schedule( 7 TEND_SHOP     0    0)
216 00D9 1488) Wis_Sur          x(7d8) y(4b7) z(0) shape( 473) frame( 0), reflected(0), chunk(125, 75), dir(0), schedule( 7 TEND_SHOP     0    0)
217 00DA 14A8) Anmanivas        x(7e8) y(48b) z(0) shape( 475) frame( 0), reflected(0), chunk(126, 72), dir(0), schedule(16 SIT           0    0)
218 00DB 14B8) Foranamo         x(7e7) y(48a) z(0) shape( 475) frame( 0), reflected(0), chunk(126, 72), dir(0), schedule(16 SIT           0    0)
219 00DC 14C8) Aurvidlem        x(7c5) y(49a) z(0) shape( 473) frame( 0), reflected(0), chunk(124, 73), dir(0), schedule( 7 TEND_SHOP     0    0)
220 00FF 14D8) Sullivan         x(608) y(6d9) z(0) shape( 462) frame(16), reflected(0), chunk( 96,109), dir(0), schedule( 7 TEND_SHOP     0    0)
221 00DE 14F0) Wench            x(638) y(71c) z(0) shape( 459) frame( 0), reflected(0), chunk( 99,113), dir(0), schedule(26 EAT_AT_INN    0    0)
222 00DF 1500) Glenno           x(645) y(7b8) z(0) shape( 451) frame( 0), reflected(0), chunk(100,123), dir(0), schedule( 5 EAT           0    0)
223 00E0 1520) Martine          x(640) y(729) z(0) shape( 459) frame( 0), reflected(0), chunk(100,114), dir(0), schedule(26 EAT_AT_INN    0    0)
224 00E1 1538) Roberto          x(640) y(716) z(0) shape( 457) frame( 0), reflected(0), chunk(100,113), dir(0), schedule(26 EAT_AT_INN    0    0)
225 00E2 1550) Sintag           x(5e9) y(7a9) z(0) shape( 720) frame( 0), reflected(0), chunk( 94,122), dir(0), schedule( 7 TEND_SHOP     0    0)
226 00E3 1570) Blacktooth       x(603) y(7b4) z(0) shape( 458) frame( 0), reflected(0), chunk( 96,123), dir(0), schedule(11 LOITER        0    0)
227 00E4 1580) Mole             x(633) y(71a) z(0) shape( 458) frame( 0), reflected(0), chunk( 99,113), dir(0), schedule(11 LOITER        0    0)
228 00E5 1598) Lucky            x(66a) y(79a) z(0) shape( 458) frame( 0), reflected(0), chunk(102,121), dir(0), schedule( 7 TEND_SHOP     0    0)
229 00E6 15B0) Budo             x(65b) y(804) z(0) shape( 455) frame( 0), reflected(0), chunk(101,128), dir(0), schedule( 7 TEND_SHOP     0    0)
230 00E7 15C8) Gordy            x(5f8) y(7bb) z(0) shape( 458) frame( 0), reflected(0), chunk( 95,123), dir(0), schedule(30 DESK_WORK     0    0)
231 00E8 15E8) Mandy            x(645) y(717) z(0) shape( 454) frame( 0), reflected(0), chunk(100,113), dir(0), schedule(23 WAITER        0    0)
232 00E9 15F8) Smithy           x(601) y(7a9) z(0) shape( 458) frame( 0), reflected(0), chunk( 96,122), dir(0), schedule(10 STAND         0    0)
233 FFFF 1618) Paul             x(3f8) y(7e0) z(0) shape( 468) frame(17), reflected(0), chunk( 63,126), dir(2), schedule(29 PATROL        0    0)
234 FFFF 1630) Meryl            x(3fd) y(7e0) z(2) shape( 469) frame( 1), reflected(1), chunk( 63,126), dir(3), schedule(29 PATROL        0    0)
235 FFFF 1648) Dustin           x(3f1) y(7e0) z(2) shape( 468) frame(26), reflected(0), chunk( 63,126), dir(2), schedule(29 PATROL        0    0)
236 00FF 1660) Ellen            x(409) y(8a8) z(0) shape( 452) frame(16), reflected(1), chunk( 64,138), dir(1), schedule(11 LOITER      409  8A4)
237 00EE 1678) Kessler          x(347) y(5a6) z(0) shape( 318) frame( 1), reflected(0), chunk( 52, 90), dir(0), schedule( 7 TEND_SHOP   346  5A7)
238 00F2 1688) Perrin           x(0f6) y(134) z(0) shape( 318) frame( 0), reflected(0), chunk( 15, 19), dir(0), schedule(30 DESK_WORK     0    0)
239 00F3 1698) Owings           x(5f7) y(2d3) z(0) shape( 319) frame(16), reflected(0), chunk( 95, 45), dir(0), schedule( 8 MINER         0    0)
240 00F1 16B8) Anton            x(617) y(6d8) z(0) shape( 319) frame(16), reflected(0), chunk( 97,109), dir(0), schedule( 7 TEND_SHOP     0    0)
241 FFFF 16C8) Papa             x(19a) y(1f5) z(0) shape( 228) frame(16), reflected(0), chunk( 25, 31), dir(0), schedule(11 LOITER        0    0)
242 00F5 16D8) Taylor           x(157) y(128) z(0) shape( 318) frame( 0), reflected(0), chunk( 21, 18), dir(0), schedule(16 SIT           0    0)
243 FFFF 16E8) Malloy           x(5ff) y(2d7) z(0) shape( 265) frame(16), reflected(0), chunk( 95, 45), dir(0), schedule( 8 MINER         0    0)
244 00FC 1708) Cairbre          x(28b) y(74e) z(0) shape( 460) frame( 0), reflected(0), chunk( 40,116), dir(0), schedule(11 LOITER        0    0)
245 00F6 1720) Kreg             x(14f) y(13d) z(0) shape( 318) frame( 0), reflected(0), chunk( 20, 19), dir(0), schedule(22 THIEF         0    0)
246 00F7 1738) Alagner          x(8b4) y(766) z(0) shape( 318) frame( 0), reflected(0), chunk(139,118), dir(0), schedule(21 LAB           0    0)
247 FFFF 1748) Caine            x(12a) y(5c4) z(0) shape( 317) frame( 0), reflected(0), chunk( 18, 92), dir(0), schedule(11 LOITER        0    0)
248 FFFF 1758) Brion            x(b38) y(5cf) z(0) shape( 318) frame( 0), reflected(0), chunk(179, 92), dir(0), schedule(29 PATROL        0    0)
249 00FA 1768) Nelson           x(a96) y(620) z(0) shape( 318) frame( 0), reflected(0), chunk(169, 98), dir(0), schedule(30 DESK_WORK     0    0)
250 00FB 1778) Rankin           x(ad8) y(5d3) z(0) shape( 318) frame( 0), reflected(0), chunk(173, 93), dir(0), schedule(11 LOITER        0    0)
251 00FC 1798) Danag            x(5b2) y(797) z(0) shape( 318) frame( 0), reflected(0), chunk( 91,121), dir(0), schedule(11 LOITER        0    0)
252 00FD 17B8) Kallibrus        x(296) y(74c) z(0) shape( 473) frame(16), reflected(0), chunk( 41,116), dir(0), schedule(11 LOITER        0    0)
253 00FE 17D0) Cosmo            x(28d) y(747) z(0) shape( 462) frame(16), reflected(0), chunk( 40,116), dir(0), schedule(11 LOITER        0    0)
254 FFFF 17E8) Lasher           x(338) y(89a) z(0) shape( 375) frame(16), reflected(0), chunk( 51,137), dir(0), schedule(11 LOITER        0    0)
255 FFFF 17F8) Mama             x(19d) y(1f1) z(0) shape( 229) frame(16), reflected(0), chunk( 25, 31), dir(0), schedule(11 LOITER        0    0)

USECODE
0x00000000 ID: 150( 96h),  166Byte(s), CODE(  57bytes), ARGS(1) VARS(0) EXTERNS(2)
0x000000A6 ID: 154( 9Ah), 19315Byte(s), CODE(2367bytes), ARGS(1) VARS(26) EXTERNS(7)
0x00004C19 ID: 155( 9Bh), 3516Byte(s), CODE( 662bytes), ARGS(1) VARS(9) EXTERNS(4)
0x000059D5 ID: 159( 9Fh),  172Byte(s), CODE( 145bytes), ARGS(1) VARS(4) EXTERNS(0)
0x00005A81 ID: 178( B2h),   28Byte(s), CODE(  16bytes), ARGS(1) VARS(1) EXTERNS(0)
0x00005A9D ID: 210( D2h),  196Byte(s), CODE( 184bytes), ARGS(1) VARS(7) EXTERNS(0)
0x00005B61 ID: 225( E1h),  217Byte(s), CODE( 193bytes), ARGS(1) VARS(1) EXTERNS(6)
0x00005C3A ID: 246( F6h),  217Byte(s), CODE( 193bytes), ARGS(1) VARS(1) EXTERNS(6)
0x00005D13 ID: 250( FAh),  217Byte(s), CODE( 193bytes), ARGS(1) VARS(1) EXTERNS(6)
0x00005DEC ID: 251( FBh),  376Byte(s), CODE( 238bytes), ARGS(1) VARS(5) EXTERNS(5)
0x00005F64 ID: 252( FCh),  123Byte(s), CODE( 105bytes), ARGS(1) VARS(3) EXTERNS(0)
0x00005FDF ID: 258(102h),  202Byte(s), CODE( 166bytes), ARGS(1) VARS(3) EXTERNS(2)
0x000060A9 ID: 261(105h),  325Byte(s), CODE( 256bytes), ARGS(1) VARS(5) EXTERNS(2)
0x000061EE ID: 267(10Bh),   29Byte(s), CODE(  17bytes), ARGS(1) VARS(0) EXTERNS(0)
0x0000620B ID: 270(10Eh),  217Byte(s), CODE( 193bytes), ARGS(1) VARS(1) EXTERNS(6)
0x000062E4 ID: 284(11Ch),  231Byte(s), CODE( 131bytes), ARGS(1) VARS(2) EXTERNS(2)
0x000063CB ID: 290(122h),   37Byte(s), CODE(  25bytes), ARGS(1) VARS(0) EXTERNS(0)
0x000063F0 ID: 291(123h),   37Byte(s), CODE(  25bytes), ARGS(1) VARS(0) EXTERNS(0)
0x00006415 ID: 292(124h),  704Byte(s), CODE( 680bytes), ARGS(1) VARS(21) EXTERNS(6)
0x000066D5 ID: 296(128h),  121Byte(s), CODE( 109bytes), ARGS(1) VARS(1) EXTERNS(0)
0x0000674E ID: 298(12Ah),  219Byte(s), CODE( 207bytes), ARGS(1) VARS(4) EXTERNS(0)
0x00006829 ID: 301(12Dh),   27Byte(s), CODE(  13bytes), ARGS(1) VARS(0) EXTERNS(1)
0x00006844 ID: 303(12Fh),   55Byte(s), CODE(  41bytes), ARGS(1) VARS(0) EXTERNS(1)
0x0000687B ID: 307(133h),  746Byte(s), CODE( 732bytes), ARGS(1) VARS(22) EXTERNS(1)
0x00006B65 ID: 322(142h),   37Byte(s), CODE(  25bytes), ARGS(1) VARS(0) EXTERNS(0)
0x00006B8A ID: 329(149h),  309Byte(s), CODE( 275bytes), ARGS(1) VARS(6) EXTERNS(2)
0x00006CBF ID: 336(150h),   36Byte(s), CODE(  22bytes), ARGS(1) VARS(0) EXTERNS(1)
0x00006CE3 ID: 338(152h),  106Byte(s), CODE(  90bytes), ARGS(1) VARS(2) EXTERNS(2)
0x00006D4D ID: 340(154h),  467Byte(s), CODE( 371bytes), ARGS(1) VARS(6) EXTERNS(6)
0x00006F20 ID: 372(174h),   37Byte(s), CODE(  25bytes), ARGS(1) VARS(0) EXTERNS(0)
0x00006F45 ID: 376(178h),  217Byte(s), CODE( 193bytes), ARGS(1) VARS(1) EXTERNS(6)
0x0000701E ID: 377(179h),  142Byte(s), CODE( 128bytes), ARGS(1) VARS(2) EXTERNS(1)
0x000070AC ID: 379(17Bh), 6341Byte(s), CODE(4190bytes), ARGS(1) VARS(2) EXTERNS(1)
0x00008971 ID: 392(188h),  217Byte(s), CODE( 193bytes), ARGS(1) VARS(1) EXTERNS(6)
0x00008A4A ID: 394(18Ah),  561Byte(s), CODE( 225bytes), ARGS(1) VARS(4) EXTERNS(0)
0x00008C7B ID: 410(19Ah),  210Byte(s), CODE( 198bytes), ARGS(1) VARS(5) EXTERNS(0)
0x00008D4D ID: 418(1A2h),  173Byte(s), CODE( 161bytes), ARGS(1) VARS(5) EXTERNS(0)
0x00008DFA ID: 431(1AFh), 1476Byte(s), CODE(1458bytes), ARGS(1) VARS(16) EXTERNS(3)
0x000093BE ID: 432(1B0h),  217Byte(s), CODE( 193bytes), ARGS(1) VARS(1) EXTERNS(6)
0x00009497 ID: 433(1B1h),  217Byte(s), CODE( 193bytes), ARGS(1) VARS(1) EXTERNS(6)
0x00009570 ID: 434(1B2h),  202Byte(s), CODE( 166bytes), ARGS(1) VARS(3) EXTERNS(2)
0x0000963A ID: 435(1B3h),   92Byte(s), CODE(  78bytes), ARGS(1) VARS(2) EXTERNS(1)
0x00009696 ID: 447(1BFh),   35Byte(s), CODE(  17bytes), ARGS(1) VARS(0) EXTERNS(0)
0x000096B9 ID: 470(1D6h),   90Byte(s), CODE(  76bytes), ARGS(1) VARS(3) EXTERNS(1)
0x00009713 ID: 479(1DFh), 1445Byte(s), CODE( 501bytes), ARGS(1) VARS(10) EXTERNS(4)
0x00009CB8 ID: 481(1E1h),   36Byte(s), CODE(  22bytes), ARGS(1) VARS(0) EXTERNS(1)
0x00009CDC ID: 495(1EFh),  146Byte(s), CODE(  92bytes), ARGS(1) VARS(1) EXTERNS(0)
0x00009D6E ID: 496(1F0h),  123Byte(s), CODE(  84bytes), ARGS(1) VARS(1) EXTERNS(0)
0x00009DE9 ID: 500(1F4h),  139Byte(s), CODE( 107bytes), ARGS(1) VARS(5) EXTERNS(0)
0x00009E74 ID: 503(1F7h),  323Byte(s), CODE( 178bytes), ARGS(1) VARS(1) EXTERNS(1)
0x00009FB7 ID: 504(1F8h), 3102Byte(s), CODE( 641bytes), ARGS(1) VARS(15) EXTERNS(1)
0x0000ABD5 ID: 506(1FAh),  490Byte(s), CODE(  66bytes), ARGS(1) VARS(1) EXTERNS(1)
0x0000ADBF ID: 522(20Ah),   36Byte(s), CODE(  17bytes), ARGS(1) VARS(0) EXTERNS(0)
0x0000ADE3 ID: 526(20Eh),  176Byte(s), CODE( 164bytes), ARGS(1) VARS(6) EXTERNS(0)
0x0000AE93 ID: 534(216h),   19Byte(s), CODE(   5bytes), ARGS(1) VARS(0) EXTERNS(1)
0x0000AEA6 ID: 583(247h),  340Byte(s), CODE( 282bytes), ARGS(1) VARS(5) EXTERNS(2)
0x0000AFFA ID: 595(253h),   36Byte(s), CODE(  22bytes), ARGS(1) VARS(0) EXTERNS(1)
0x0000B01E ID: 616(268h),   25Byte(s), CODE(  11bytes), ARGS(1) VARS(0) EXTERNS(1)
0x0000B037 ID: 617(269h), 9972Byte(s), CODE( 973bytes), ARGS(1) VARS(3) EXTERNS(3)
0x0000D72B ID: 623(26Fh),  572Byte(s), CODE( 502bytes), ARGS(1) VARS(10) EXTERNS(3)
0x0000D967 ID: 624(270h),  767Byte(s), CODE( 620bytes), ARGS(1) VARS(23) EXTERNS(3)
0x0000DC66 ID: 627(273h),  497Byte(s), CODE( 358bytes), ARGS(1) VARS(10) EXTERNS(5)
0x0000DE57 ID: 629(275h),   76Byte(s), CODE(  64bytes), ARGS(1) VARS(2) EXTERNS(0)
0x0000DEA3 ID: 630(276h),   83Byte(s), CODE(  71bytes), ARGS(1) VARS(2) EXTERNS(0)
0x0000DEF6 ID: 641(281h),  317Byte(s), CODE( 276bytes), ARGS(1) VARS(6) EXTERNS(1)
0x0000E033 ID: 642(282h), 49254Byte(s), CODE(2227bytes), ARGS(1) VARS(4) EXTERNS(0)
0x0001A099 ID: 644(284h),  250Byte(s), CODE( 164bytes), ARGS(1) VARS(1) EXTERNS(3)
0x0001A193 ID: 645(285h),  132Byte(s), CODE(  25bytes), ARGS(1) VARS(1) EXTERNS(1)
0x0001A217 ID: 646(286h),  132Byte(s), CODE(  25bytes), ARGS(1) VARS(1) EXTERNS(1)
0x0001A29B ID: 648(288h),   86Byte(s), CODE(  49bytes), ARGS(1) VARS(1) EXTERNS(2)
0x0001A2F1 ID: 649(289h),  268Byte(s), CODE( 252bytes), ARGS(1) VARS(5) EXTERNS(2)
0x0001A3FD ID: 650(28Ah),  275Byte(s), CODE( 189bytes), ARGS(1) VARS(5) EXTERNS(2)
0x0001A510 ID: 651(28Bh),  396Byte(s), CODE( 299bytes), ARGS(1) VARS(7) EXTERNS(1)
0x0001A69C ID: 652(28Ch),   27Byte(s), CODE(  13bytes), ARGS(1) VARS(0) EXTERNS(1)
0x0001A6B7 ID: 653(28Dh),  165Byte(s), CODE( 149bytes), ARGS(1) VARS(5) EXTERNS(2)
0x0001A75C ID: 654(28Eh),  165Byte(s), CODE( 149bytes), ARGS(1) VARS(5) EXTERNS(2)
0x0001A801 ID: 657(291h),   76Byte(s), CODE(  64bytes), ARGS(1) VARS(2) EXTERNS(0)
0x0001A84D ID: 658(292h),  423Byte(s), CODE( 332bytes), ARGS(1) VARS(8) EXTERNS(1)
0x0001A9F4 ID: 660(294h),   27Byte(s), CODE(  13bytes), ARGS(1) VARS(0) EXTERNS(1)
0x0001AA0F ID: 662(296h),  661Byte(s), CODE( 458bytes), ARGS(1) VARS(10) EXTERNS(2)
0x0001ACA4 ID: 668(29Ch),  990Byte(s), CODE( 923bytes), ARGS(1) VARS(13) EXTERNS(5)
0x0001B082 ID: 675(2A3h),  921Byte(s), CODE( 660bytes), ARGS(1) VARS(6) EXTERNS(0)
0x0001B41B ID: 678(2A6h),   76Byte(s), CODE(  64bytes), ARGS(1) VARS(2) EXTERNS(0)
0x0001B467 ID: 689(2B1h),   29Byte(s), CODE(  17bytes), ARGS(1) VARS(0) EXTERNS(0)
0x0001B484 ID: 690(2B2h),   29Byte(s), CODE(  17bytes), ARGS(1) VARS(0) EXTERNS(0)
0x0001B4A1 ID: 691(2B3h),   29Byte(s), CODE(  17bytes), ARGS(1) VARS(0) EXTERNS(0)
0x0001B4BE ID: 692(2B4h),   29Byte(s), CODE(  17bytes), ARGS(1) VARS(0) EXTERNS(0)
0x0001B4DB ID: 693(2B5h),   80Byte(s), CODE(  68bytes), ARGS(1) VARS(4) EXTERNS(0)
0x0001B52B ID: 695(2B7h),   27Byte(s), CODE(  13bytes), ARGS(1) VARS(0) EXTERNS(1)
0x0001B546 ID: 696(2B8h),   27Byte(s), CODE(  13bytes), ARGS(1) VARS(0) EXTERNS(1)
0x0001B561 ID: 698(2BAh),  154Byte(s), CODE(  75bytes), ARGS(1) VARS(2) EXTERNS(1)
0x0001B5FB ID: 701(2BDh),  103Byte(s), CODE(  85bytes), ARGS(1) VARS(2) EXTERNS(3)
0x0001B662 ID: 702(2BEh),  485Byte(s), CODE( 423bytes), ARGS(1) VARS(14) EXTERNS(3)
0x0001B847 ID: 704(2C0h),   65Byte(s), CODE(  53bytes), ARGS(1) VARS(2) EXTERNS(0)
0x0001B888 ID: 707(2C3h),   81Byte(s), CODE(  67bytes), ARGS(1) VARS(1) EXTERNS(1)
0x0001B8D9 ID: 708(2C4h),   83Byte(s), CODE(  71bytes), ARGS(1) VARS(2) EXTERNS(0)
0x0001B92C ID: 709(2C5h),   93Byte(s), CODE(  79bytes), ARGS(1) VARS(6) EXTERNS(1)
0x0001B989 ID: 715(2CBh), 6738Byte(s), CODE(3442bytes), ARGS(1) VARS(2) EXTERNS(1)
0x0001D3DB ID: 719(2CFh),  240Byte(s), CODE( 226bytes), ARGS(1) VARS(3) EXTERNS(1)
0x0001D4CB ID: 723(2D3h),  235Byte(s), CODE(  52bytes), ARGS(1) VARS(1) EXTERNS(1)
0x0001D5B6 ID: 725(2D5h),  317Byte(s), CODE( 264bytes), ARGS(1) VARS(7) EXTERNS(2)
0x0001D6F3 ID: 728(2D8h),  172Byte(s), CODE(  40bytes), ARGS(1) VARS(0) EXTERNS(0)
0x0001D79F ID: 729(2D9h),  277Byte(s), CODE( 263bytes), ARGS(1) VARS(2) EXTERNS(1)
0x0001D8B4 ID: 730(2DAh),  289Byte(s), CODE( 109bytes), ARGS(1) VARS(3) EXTERNS(3)
0x0001D9D5 ID: 734(2DEh),  203Byte(s), CODE( 191bytes), ARGS(1) VARS(2) EXTERNS(0)
0x0001DAA0 ID: 735(2DFh),  153Byte(s), CODE(  29bytes), ARGS(1) VARS(1) EXTERNS(1)
0x0001DB39 ID: 739(2E3h),   14Byte(s), CODE(   2bytes), ARGS(1) VARS(0) EXTERNS(0)
0x0001DB47 ID: 740(2E4h),  112Byte(s), CODE(  98bytes), ARGS(1) VARS(4) EXTERNS(1)
0x0001DBB7 ID: 741(2E5h),  240Byte(s), CODE( 226bytes), ARGS(1) VARS(3) EXTERNS(1)
0x0001DCA7 ID: 742(2E6h),   71Byte(s), CODE(  36bytes), ARGS(1) VARS(0) EXTERNS(1)
0x0001DCEE ID: 743(2E7h),  558Byte(s), CODE( 516bytes), ARGS(1) VARS(6) EXTERNS(3)
0x0001DF1C ID: 744(2E8h),   31Byte(s), CODE(  19bytes), ARGS(1) VARS(0) EXTERNS(0)
0x0001DF3B ID: 745(2E9h),   29Byte(s), CODE(  17bytes), ARGS(1) VARS(0) EXTERNS(0)
0x0001DF58 ID: 747(2EBh),  195Byte(s), CODE( 183bytes), ARGS(1) VARS(4) EXTERNS(0)
0x0001E01B ID: 752(2F0h),  101Byte(s), CODE(  85bytes), ARGS(1) VARS(1) EXTERNS(2)
0x0001E080 ID: 754(2F2h),  554Byte(s), CODE( 301bytes), ARGS(1) VARS(9) EXTERNS(1)
0x0001E2AA ID: 757(2F5h),   27Byte(s), CODE(  13bytes), ARGS(1) VARS(0) EXTERNS(1)
0x0001E2C5 ID: 760(2F8h),  626Byte(s), CODE( 433bytes), ARGS(1) VARS(9) EXTERNS(5)
0x0001E537 ID: 763(2FBh),   63Byte(s), CODE(  49bytes), ARGS(1) VARS(0) EXTERNS(1)
0x0001E576 ID: 769(301h),  390Byte(s), CODE( 378bytes), ARGS(1) VARS(5) EXTERNS(0)
0x0001E6FC ID: 770(302h),   72Byte(s), CODE(  56bytes), ARGS(1) VARS(0) EXTERNS(2)
0x0001E744 ID: 771(303h),  297Byte(s), CODE( 225bytes), ARGS(1) VARS(6) EXTERNS(1)
0x0001E86D ID: 773(305h),   27Byte(s), CODE(  13bytes), ARGS(1) VARS(0) EXTERNS(1)
0x0001E888 ID: 774(306h),   27Byte(s), CODE(  13bytes), ARGS(1) VARS(0) EXTERNS(1)
0x0001E8A3 ID: 781(30Dh),  156Byte(s), CODE(  43bytes), ARGS(1) VARS(0) EXTERNS(2)
0x0001E93F ID: 782(30Eh),  252Byte(s), CODE( 196bytes), ARGS(1) VARS(6) EXTERNS(2)
0x0001EA3B ID: 785(311h),  804Byte(s), CODE( 716bytes), ARGS(1) VARS(17) EXTERNS(6)
0x0001ED5F ID: 787(313h),  127Byte(s), CODE( 109bytes), ARGS(1) VARS(5) EXTERNS(3)
0x0001EDDE ID: 788(314h),  297Byte(s), CODE( 277bytes), ARGS(1) VARS(12) EXTERNS(4)
0x0001EF07 ID: 790(316h),  117Byte(s), CODE(  80bytes), ARGS(1) VARS(1) EXTERNS(2)
0x0001EF7C ID: 796(31Ch),   27Byte(s), CODE(  13bytes), ARGS(1) VARS(0) EXTERNS(1)
0x0001EF97 ID: 797(31Dh), 16558Byte(s), CODE(1160bytes), ARGS(1) VARS(2) EXTERNS(2)
0x00023045 ID: 798(31Eh),   37Byte(s), CODE(  25bytes), ARGS(1) VARS(0) EXTERNS(0)
0x0002306A ID: 806(326h),  722Byte(s), CODE( 219bytes), ARGS(1) VARS(4) EXTERNS(2)
0x0002333C ID: 809(329h),  298Byte(s), CODE( 267bytes), ARGS(1) VARS(12) EXTERNS(3)
0x00023466 ID: 810(32Ah), 3651Byte(s), CODE(3256bytes), ARGS(1) VARS(35) EXTERNS(5)
0x000242A9 ID: 820(334h), 4291Byte(s), CODE(2565bytes), ARGS(1) VARS(12) EXTERNS(5)
0x0002536C ID: 822(336h),  295Byte(s), CODE( 226bytes), ARGS(1) VARS(3) EXTERNS(2)
0x00025493 ID: 823(337h),  502Byte(s), CODE( 287bytes), ARGS(1) VARS(6) EXTERNS(1)
0x00025689 ID: 827(33Bh),  411Byte(s), CODE( 242bytes), ARGS(1) VARS(4) EXTERNS(4)
0x00025824 ID: 828(33Ch),   43Byte(s), CODE(  29bytes), ARGS(1) VARS(1) EXTERNS(1)
0x0002584F ID: 837(345h),   92Byte(s), CODE(  29bytes), ARGS(1) VARS(1) EXTERNS(2)
0x000258AB ID: 839(347h),   65Byte(s), CODE(  51bytes), ARGS(1) VARS(1) EXTERNS(1)
0x000258EC ID: 840(348h),  209Byte(s), CODE( 140bytes), ARGS(1) VARS(2) EXTERNS(4)
0x000259BD ID: 842(34Ah),   37Byte(s), CODE(  23bytes), ARGS(1) VARS(0) EXTERNS(1)
0x000259E2 ID: 845(34Dh),   43Byte(s), CODE(  29bytes), ARGS(1) VARS(1) EXTERNS(1)
0x00025A0D ID: 848(350h),  100Byte(s), CODE(  86bytes), ARGS(1) VARS(2) EXTERNS(1)
0x00025A71 ID: 851(353h),  186Byte(s), CODE(  29bytes), ARGS(1) VARS(1) EXTERNS(1)
0x00025B2B ID: 854(356h), 4700Byte(s), CODE(1222bytes), ARGS(1) VARS(7) EXTERNS(1)
0x00026D87 ID: 863(35Fh),  424Byte(s), CODE( 339bytes), ARGS(1) VARS(9) EXTERNS(2)
0x00026F2F ID: 873(369h),   45Byte(s), CODE(  31bytes), ARGS(1) VARS(1) EXTERNS(1)
0x00026F5C ID: 876(36Ch),   55Byte(s), CODE(  41bytes), ARGS(1) VARS(0) EXTERNS(1)
0x00026F93 ID: 888(378h),  205Byte(s), CODE( 189bytes), ARGS(1) VARS(6) EXTERNS(2)
0x00027060 ID: 889(379h),  126Byte(s), CODE( 114bytes), ARGS(1) VARS(2) EXTERNS(0)
0x000270DE ID: 893(37Dh),  265Byte(s), CODE( 251bytes), ARGS(1) VARS(4) EXTERNS(1)
0x000271E7 ID: 935(3A7h),   55Byte(s), CODE(  41bytes), ARGS(1) VARS(0) EXTERNS(1)
0x0002721E ID: 936(3A8h),   55Byte(s), CODE(  41bytes), ARGS(1) VARS(0) EXTERNS(1)
0x00027255 ID: 944(3B0h),   83Byte(s), CODE(  63bytes), ARGS(1) VARS(1) EXTERNS(1)
0x000272A8 ID: 946(3B2h),  350Byte(s), CODE( 105bytes), ARGS(1) VARS(1) EXTERNS(0)
0x00027406 ID: 949(3B5h),   24Byte(s), CODE(  10bytes), ARGS(1) VARS(0) EXTERNS(1)
0x0002741E ID: 950(3B6h),   24Byte(s), CODE(  10bytes), ARGS(1) VARS(0) EXTERNS(1)
0x00027436 ID: 968(3C8h),  132Byte(s), CODE( 114bytes), ARGS(1) VARS(2) EXTERNS(3)
0x000274BA ID: 981(3D5h),  131Byte(s), CODE( 117bytes), ARGS(1) VARS(4) EXTERNS(1)
0x0002753D ID: 987(3DBh),  226Byte(s), CODE( 202bytes), ARGS(1) VARS(4) EXTERNS(0)
0x0002761F ID: 990(3DEh),  758Byte(s), CODE( 186bytes), ARGS(1) VARS(1) EXTERNS(0)
0x00027915 ID: 991(3DFh),  165Byte(s), CODE( 151bytes), ARGS(1) VARS(4) EXTERNS(1)
0x000279BA ID: 992(3E0h),  119Byte(s), CODE( 107bytes), ARGS(1) VARS(2) EXTERNS(0)
0x00027A31 ID:1011(3F3h),   27Byte(s), CODE(  13bytes), ARGS(1) VARS(0) EXTERNS(1)
0x00027A4C ID:1013(3F5h),  129Byte(s), CODE( 117bytes), ARGS(1) VARS(2) EXTERNS(0)
0x00027ACD ID:1015(3F7h), 1162Byte(s), CODE( 313bytes), ARGS(1) VARS(6) EXTERNS(7)
0x00027F57 ID:1021(3FDh),   25Byte(s), CODE(  11bytes), ARGS(1) VARS(0) EXTERNS(1)
0x00027F70 ID:1025(401h), 8300Byte(s), CODE(1858bytes), ARGS(1) VARS(19) EXTERNS(7)
0x00029FDC ID:1026(402h), 8823Byte(s), CODE(1635bytes), ARGS(1) VARS(19) EXTERNS(6)
0x0002C253 ID:1027(403h), 5067Byte(s), CODE(1217bytes), ARGS(1) VARS(12) EXTERNS(4)
0x0002D61E ID:1028(404h), 7103Byte(s), CODE(1303bytes), ARGS(1) VARS(20) EXTERNS(5)
0x0002F1DD ID:1029(405h), 4031Byte(s), CODE(1067bytes), ARGS(1) VARS(15) EXTERNS(7)
0x0003019C ID:1030(406h), 4488Byte(s), CODE(1136bytes), ARGS(1) VARS(16) EXTERNS(6)
0x00031324 ID:1031(407h), 4674Byte(s), CODE(1053bytes), ARGS(1) VARS(15) EXTERNS(7)
0x00032566 ID:1032(408h), 5128Byte(s), CODE(1169bytes), ARGS(1) VARS(14) EXTERNS(7)
0x0003396E ID:1033(409h), 5132Byte(s), CODE(1099bytes), ARGS(1) VARS(12) EXTERNS(5)
0x00034D7A ID:1034(40Ah), 11045Byte(s), CODE(2710bytes), ARGS(1) VARS(43) EXTERNS(10)
0x0003789F ID:1035(40Bh), 3035Byte(s), CODE( 635bytes), ARGS(1) VARS(9) EXTERNS(3)
0x0003847A ID:1036(40Ch), 7695Byte(s), CODE(1407bytes), ARGS(1) VARS(15) EXTERNS(11)
0x0003A289 ID:1037(40Dh), 2785Byte(s), CODE( 591bytes), ARGS(1) VARS(4) EXTERNS(2)
0x0003AD6A ID:1038(40Eh), 2011Byte(s), CODE( 492bytes), ARGS(1) VARS(5) EXTERNS(4)
0x0003B545 ID:1039(40Fh), 2393Byte(s), CODE( 421bytes), ARGS(1) VARS(2) EXTERNS(2)
0x0003BE9E ID:1040(410h), 3633Byte(s), CODE( 692bytes), ARGS(1) VARS(4) EXTERNS(6)
0x0003CCCF ID:1041(411h), 1458Byte(s), CODE( 373bytes), ARGS(1) VARS(5) EXTERNS(3)
0x0003D281 ID:1042(412h), 2263Byte(s), CODE( 627bytes), ARGS(1) VARS(10) EXTERNS(11)
0x0003DB58 ID:1043(413h), 2462Byte(s), CODE( 605bytes), ARGS(1) VARS(15) EXTERNS(5)
0x0003E4F6 ID:1044(414h),  913Byte(s), CODE( 258bytes), ARGS(1) VARS(2) EXTERNS(3)
0x0003E887 ID:1045(415h), 3765Byte(s), CODE( 963bytes), ARGS(1) VARS(9) EXTERNS(5)
0x0003F73C ID:1046(416h), 1447Byte(s), CODE( 408bytes), ARGS(1) VARS(5) EXTERNS(4)
0x0003FCE3 ID:1047(417h), 14864Byte(s), CODE(2238bytes), ARGS(1) VARS(18) EXTERNS(8)
0x000436F3 ID:1048(418h), 1808Byte(s), CODE( 377bytes), ARGS(1) VARS(3) EXTERNS(4)
0x00043E03 ID:1049(419h), 2750Byte(s), CODE( 741bytes), ARGS(1) VARS(6) EXTERNS(4)
0x000448C1 ID:1050(41Ah), 12816Byte(s), CODE(1700bytes), ARGS(1) VARS(14) EXTERNS(11)
0x00047AD1 ID:1051(41Bh), 4490Byte(s), CODE( 726bytes), ARGS(1) VARS(10) EXTERNS(4)
0x00048C5B ID:1052(41Ch), 2469Byte(s), CODE( 481bytes), ARGS(1) VARS(6) EXTERNS(1)
0x00049600 ID:1053(41Dh), 2061Byte(s), CODE( 476bytes), ARGS(1) VARS(5) EXTERNS(2)
0x00049E0D ID:1054(41Eh), 2377Byte(s), CODE( 530bytes), ARGS(1) VARS(5) EXTERNS(2)
0x0004A756 ID:1055(41Fh), 1357Byte(s), CODE( 439bytes), ARGS(1) VARS(4) EXTERNS(1)
0x0004ACA3 ID:1056(420h), 1505Byte(s), CODE( 384bytes), ARGS(1) VARS(4) EXTERNS(1)
0x0004B284 ID:1057(421h), 1439Byte(s), CODE( 486bytes), ARGS(1) VARS(4) EXTERNS(1)
0x0004B823 ID:1058(422h), 3715Byte(s), CODE( 640bytes), ARGS(1) VARS(7) EXTERNS(5)
0x0004C6A6 ID:1059(423h), 3504Byte(s), CODE( 494bytes), ARGS(1) VARS(5) EXTERNS(4)
0x0004D456 ID:1060(424h), 2058Byte(s), CODE( 343bytes), ARGS(1) VARS(2) EXTERNS(3)
0x0004DC60 ID:1061(425h), 2890Byte(s), CODE( 713bytes), ARGS(1) VARS(8) EXTERNS(6)
0x0004E7AA ID:1062(426h), 4343Byte(s), CODE( 683bytes), ARGS(1) VARS(7) EXTERNS(4)
0x0004F8A1 ID:1063(427h), 1842Byte(s), CODE( 272bytes), ARGS(1) VARS(2) EXTERNS(2)
0x0004FFD3 ID:1064(428h), 2399Byte(s), CODE( 401bytes), ARGS(1) VARS(2) EXTERNS(2)
0x00050932 ID:1065(429h), 4318Byte(s), CODE( 588bytes), ARGS(1) VARS(6) EXTERNS(3)
0x00051A10 ID:1066(42Ah), 4835Byte(s), CODE( 785bytes), ARGS(1) VARS(16) EXTERNS(4)
0x00052CF3 ID:1067(42Bh), 6179Byte(s), CODE( 767bytes), ARGS(1) VARS(4) EXTERNS(4)
0x00054516 ID:1068(42Ch), 6421Byte(s), CODE( 817bytes), ARGS(1) VARS(10) EXTERNS(4)
0x00055E2B ID:1069(42Dh), 5009Byte(s), CODE( 757bytes), ARGS(1) VARS(10) EXTERNS(6)
0x000571BC ID:1070(42Eh), 4833Byte(s), CODE( 788bytes), ARGS(1) VARS(12) EXTERNS(3)
0x0005849D ID:1071(42Fh), 2428Byte(s), CODE( 479bytes), ARGS(1) VARS(4) EXTERNS(4)
0x00058E19 ID:1072(430h), 3726Byte(s), CODE( 543bytes), ARGS(1) VARS(3) EXTERNS(2)
0x00059CA7 ID:1073(431h), 1716Byte(s), CODE( 277bytes), ARGS(1) VARS(2) EXTERNS(3)
0x0005A35B ID:1074(432h), 2083Byte(s), CODE( 513bytes), ARGS(1) VARS(6) EXTERNS(4)
0x0005AB7E ID:1075(433h), 3045Byte(s), CODE( 553bytes), ARGS(1) VARS(6) EXTERNS(4)
0x0005B763 ID:1076(434h), 6106Byte(s), CODE(1028bytes), ARGS(1) VARS(15) EXTERNS(9)
0x0005CF3D ID:1077(435h), 3095Byte(s), CODE( 645bytes), ARGS(1) VARS(12) EXTERNS(6)
0x0005DB54 ID:1078(436h), 3604Byte(s), CODE( 785bytes), ARGS(1) VARS(9) EXTERNS(5)
0x0005E968 ID:1079(437h), 2761Byte(s), CODE( 595bytes), ARGS(1) VARS(7) EXTERNS(6)
0x0005F431 ID:1080(438h), 2641Byte(s), CODE( 487bytes), ARGS(1) VARS(7) EXTERNS(3)
0x0005FE82 ID:1081(439h), 3394Byte(s), CODE( 737bytes), ARGS(1) VARS(12) EXTERNS(3)
0x00060BC4 ID:1082(43Ah), 3758Byte(s), CODE( 736bytes), ARGS(1) VARS(11) EXTERNS(6)
0x00061A72 ID:1083(43Bh), 3936Byte(s), CODE( 919bytes), ARGS(1) VARS(19) EXTERNS(7)
0x000629D2 ID:1084(43Ch), 3479Byte(s), CODE( 610bytes), ARGS(1) VARS(10) EXTERNS(4)
0x00063769 ID:1085(43Dh), 5770Byte(s), CODE( 760bytes), ARGS(1) VARS(3) EXTERNS(4)
0x00064DF3 ID:1086(43Eh), 6500Byte(s), CODE(1071bytes), ARGS(1) VARS(19) EXTERNS(3)
0x00066757 ID:1087(43Fh), 3217Byte(s), CODE( 546bytes), ARGS(1) VARS(8) EXTERNS(6)
0x000673E8 ID:1088(440h), 2268Byte(s), CODE( 310bytes), ARGS(1) VARS(1) EXTERNS(2)
0x00067CC4 ID:1089(441h), 1725Byte(s), CODE( 271bytes), ARGS(1) VARS(1) EXTERNS(1)
0x00068381 ID:1090(442h), 2591Byte(s), CODE( 603bytes), ARGS(1) VARS(9) EXTERNS(5)
0x00068DA0 ID:1091(443h), 2173Byte(s), CODE( 342bytes), ARGS(1) VARS(1) EXTERNS(3)
0x0006961D ID:1092(444h), 1897Byte(s), CODE( 443bytes), ARGS(1) VARS(11) EXTERNS(3)
0x00069D86 ID:1093(445h), 5450Byte(s), CODE( 821bytes), ARGS(1) VARS(2) EXTERNS(2)
0x0006B2D0 ID:1094(446h), 3677Byte(s), CODE( 677bytes), ARGS(1) VARS(8) EXTERNS(6)
0x0006C12D ID:1095(447h), 2602Byte(s), CODE( 410bytes), ARGS(1) VARS(0) EXTERNS(1)
0x0006CB57 ID:1096(448h), 2365Byte(s), CODE( 443bytes), ARGS(1) VARS(5) EXTERNS(4)
0x0006D494 ID:1097(449h), 2994Byte(s), CODE( 497bytes), ARGS(1) VARS(8) EXTERNS(2)
0x0006E046 ID:1098(44Ah), 3199Byte(s), CODE( 458bytes), ARGS(1) VARS(2) EXTERNS(4)
0x0006ECC5 ID:1099(44Bh), 5251Byte(s), CODE( 863bytes), ARGS(1) VARS(9) EXTERNS(3)
0x00070148 ID:1100(44Ch), 1596Byte(s), CODE( 357bytes), ARGS(1) VARS(2) EXTERNS(3)
0x00070784 ID:1101(44Dh), 3276Byte(s), CODE( 644bytes), ARGS(1) VARS(6) EXTERNS(3)
0x00071450 ID:1102(44Eh), 1471Byte(s), CODE( 461bytes), ARGS(1) VARS(10) EXTERNS(2)
0x00071A0F ID:1103(44Fh), 1475Byte(s), CODE( 317bytes), ARGS(1) VARS(1) EXTERNS(2)
0x00071FD2 ID:1104(450h), 1530Byte(s), CODE( 401bytes), ARGS(1) VARS(3) EXTERNS(4)
0x000725CC ID:1105(451h), 9624Byte(s), CODE(1181bytes), ARGS(1) VARS(11) EXTERNS(7)
0x00074B64 ID:1106(452h), 3224Byte(s), CODE( 575bytes), ARGS(1) VARS(5) EXTERNS(4)
0x000757FC ID:1107(453h), 1948Byte(s), CODE( 430bytes), ARGS(1) VARS(2) EXTERNS(2)
0x00075F98 ID:1108(454h), 1702Byte(s), CODE( 305bytes), ARGS(1) VARS(1) EXTERNS(3)
0x0007663E ID:1109(455h), 4776Byte(s), CODE( 488bytes), ARGS(1) VARS(3) EXTERNS(3)
0x000778E6 ID:1110(456h), 3209Byte(s), CODE( 431bytes), ARGS(1) VARS(2) EXTERNS(3)
0x0007856F ID:1111(457h), 4139Byte(s), CODE( 856bytes), ARGS(1) VARS(10) EXTERNS(6)
0x0007959A ID:1112(458h), 3865Byte(s), CODE( 525bytes), ARGS(1) VARS(3) EXTERNS(3)
0x0007A4B3 ID:1113(459h), 4385Byte(s), CODE( 541bytes), ARGS(1) VARS(4) EXTERNS(2)
0x0007B5D4 ID:1114(45Ah), 10092Byte(s), CODE(1447bytes), ARGS(1) VARS(18) EXTERNS(7)
0x0007DD40 ID:1115(45Bh), 5319Byte(s), CODE( 706bytes), ARGS(1) VARS(6) EXTERNS(4)
0x0007F207 ID:1116(45Ch), 4571Byte(s), CODE( 774bytes), ARGS(1) VARS(14) EXTERNS(6)
0x000803E2 ID:1117(45Dh), 2827Byte(s), CODE( 447bytes), ARGS(1) VARS(6) EXTERNS(6)
0x00080EED ID:1118(45Eh), 3369Byte(s), CODE( 626bytes), ARGS(1) VARS(4) EXTERNS(5)
0x00081C16 ID:1119(45Fh), 4384Byte(s), CODE( 618bytes), ARGS(1) VARS(5) EXTERNS(5)
0x00082D36 ID:1120(460h), 3326Byte(s), CODE( 442bytes), ARGS(1) VARS(2) EXTERNS(2)
0x00083A34 ID:1121(461h), 2253Byte(s), CODE( 325bytes), ARGS(1) VARS(3) EXTERNS(2)
0x00084301 ID:1122(462h), 2718Byte(s), CODE( 589bytes), ARGS(1) VARS(4) EXTERNS(3)
0x00084D9F ID:1123(463h), 1083Byte(s), CODE( 236bytes), ARGS(1) VARS(1) EXTERNS(1)
0x000851DA ID:1124(464h), 2348Byte(s), CODE( 506bytes), ARGS(1) VARS(4) EXTERNS(4)
0x00085B06 ID:1125(465h), 3654Byte(s), CODE( 818bytes), ARGS(1) VARS(10) EXTERNS(3)
0x0008694C ID:1126(466h), 6058Byte(s), CODE( 787bytes), ARGS(1) VARS(12) EXTERNS(5)
0x000880F6 ID:1127(467h), 2319Byte(s), CODE( 405bytes), ARGS(1) VARS(6) EXTERNS(2)
0x00088A05 ID:1128(468h), 2360Byte(s), CODE( 444bytes), ARGS(1) VARS(3) EXTERNS(5)
0x0008933D ID:1129(469h), 1608Byte(s), CODE( 321bytes), ARGS(1) VARS(2) EXTERNS(2)
0x00089985 ID:1130(46Ah), 2433Byte(s), CODE( 406bytes), ARGS(1) VARS(2) EXTERNS(3)
0x0008A306 ID:1131(46Bh), 5953Byte(s), CODE( 727bytes), ARGS(1) VARS(5) EXTERNS(3)
0x0008BA47 ID:1132(46Ch), 5001Byte(s), CODE(1116bytes), ARGS(1) VARS(25) EXTERNS(4)
0x0008CDD0 ID:1133(46Dh), 3051Byte(s), CODE( 511bytes), ARGS(1) VARS(1) EXTERNS(2)
0x0008D9BB ID:1134(46Eh), 4643Byte(s), CODE( 756bytes), ARGS(1) VARS(11) EXTERNS(2)
0x0008EBDE ID:1135(46Fh), 1338Byte(s), CODE( 338bytes), ARGS(1) VARS(4) EXTERNS(3)
0x0008F118 ID:1136(470h), 2537Byte(s), CODE( 491bytes), ARGS(1) VARS(7) EXTERNS(5)
0x0008FB01 ID:1137(471h), 3620Byte(s), CODE( 708bytes), ARGS(1) VARS(7) EXTERNS(3)
0x00090925 ID:1138(472h), 2973Byte(s), CODE( 609bytes), ARGS(1) VARS(9) EXTERNS(4)
0x000914C2 ID:1139(473h), 2704Byte(s), CODE( 529bytes), ARGS(1) VARS(8) EXTERNS(6)
0x00091F52 ID:1140(474h), 2761Byte(s), CODE( 531bytes), ARGS(1) VARS(5) EXTERNS(5)
0x00092A1B ID:1141(475h), 2645Byte(s), CODE( 745bytes), ARGS(1) VARS(13) EXTERNS(2)
0x00093470 ID:1142(476h), 2466Byte(s), CODE( 569bytes), ARGS(1) VARS(5) EXTERNS(6)
0x00093E12 ID:1143(477h), 4731Byte(s), CODE( 751bytes), ARGS(1) VARS(11) EXTERNS(7)
0x0009508D ID:1144(478h), 5622Byte(s), CODE( 647bytes), ARGS(1) VARS(2) EXTERNS(2)
0x00096683 ID:1145(479h), 5169Byte(s), CODE( 888bytes), ARGS(1) VARS(8) EXTERNS(5)
0x00097AB4 ID:1146(47Ah), 6844Byte(s), CODE(1369bytes), ARGS(1) VARS(26) EXTERNS(4)
0x00099570 ID:1147(47Bh), 4543Byte(s), CODE(1002bytes), ARGS(1) VARS(21) EXTERNS(5)
0x0009A72F ID:1148(47Ch), 8036Byte(s), CODE(1111bytes), ARGS(1) VARS(8) EXTERNS(3)
0x0009C693 ID:1149(47Dh), 3873Byte(s), CODE( 597bytes), ARGS(1) VARS(7) EXTERNS(4)
0x0009D5B4 ID:1150(47Eh), 3851Byte(s), CODE( 866bytes), ARGS(1) VARS(7) EXTERNS(4)
0x0009E4BF ID:1151(47Fh), 2758Byte(s), CODE( 425bytes), ARGS(1) VARS(5) EXTERNS(3)
0x0009EF85 ID:1152(480h), 1520Byte(s), CODE( 357bytes), ARGS(1) VARS(3) EXTERNS(4)
0x0009F575 ID:1153(481h), 4274Byte(s), CODE( 886bytes), ARGS(1) VARS(12) EXTERNS(4)
0x000A0627 ID:1154(482h), 6004Byte(s), CODE(1192bytes), ARGS(1) VARS(16) EXTERNS(5)
0x000A1D9B ID:1155(483h), 4430Byte(s), CODE( 706bytes), ARGS(1) VARS(5) EXTERNS(4)
0x000A2EE9 ID:1156(484h), 3377Byte(s), CODE( 659bytes), ARGS(1) VARS(5) EXTERNS(5)
0x000A3C1A ID:1157(485h), 4824Byte(s), CODE( 845bytes), ARGS(1) VARS(7) EXTERNS(4)
0x000A4EF2 ID:1158(486h), 6523Byte(s), CODE( 919bytes), ARGS(1) VARS(11) EXTERNS(5)
0x000A686D ID:1159(487h), 3080Byte(s), CODE( 629bytes), ARGS(1) VARS(4) EXTERNS(3)
0x000A7475 ID:1160(488h), 4707Byte(s), CODE( 824bytes), ARGS(1) VARS(4) EXTERNS(3)
0x000A86D8 ID:1161(489h), 5749Byte(s), CODE( 919bytes), ARGS(1) VARS(16) EXTERNS(5)
0x000A9D4D ID:1162(48Ah), 6606Byte(s), CODE( 859bytes), ARGS(1) VARS(7) EXTERNS(4)
0x000AB71B ID:1164(48Ch), 6295Byte(s), CODE( 736bytes), ARGS(1) VARS(9) EXTERNS(1)
0x000ACFB2 ID:1165(48Dh), 5457Byte(s), CODE( 831bytes), ARGS(1) VARS(10) EXTERNS(8)
0x000AE503 ID:1166(48Eh), 5314Byte(s), CODE( 614bytes), ARGS(1) VARS(6) EXTERNS(4)
0x000AF9C5 ID:1167(48Fh), 7419Byte(s), CODE(1009bytes), ARGS(1) VARS(21) EXTERNS(8)
0x000B16C0 ID:1168(490h), 1925Byte(s), CODE( 384bytes), ARGS(1) VARS(4) EXTERNS(6)
0x000B1E45 ID:1169(491h), 4836Byte(s), CODE( 849bytes), ARGS(1) VARS(12) EXTERNS(3)
0x000B3129 ID:1170(492h), 8257Byte(s), CODE(1023bytes), ARGS(1) VARS(10) EXTERNS(2)
0x000B516A ID:1171(493h), 7619Byte(s), CODE(1024bytes), ARGS(1) VARS(9) EXTERNS(3)
0x000B6F2D ID:1173(495h), 4460Byte(s), CODE(1142bytes), ARGS(1) VARS(6) EXTERNS(0)
0x000B8099 ID:1174(496h), 6222Byte(s), CODE( 881bytes), ARGS(1) VARS(8) EXTERNS(7)
0x000B98E7 ID:1175(497h), 4391Byte(s), CODE( 995bytes), ARGS(1) VARS(10) EXTERNS(3)
0x000BAA0E ID:1176(498h), 5332Byte(s), CODE( 760bytes), ARGS(1) VARS(9) EXTERNS(4)
0x000BBEE2 ID:1177(499h), 3443Byte(s), CODE( 758bytes), ARGS(1) VARS(6) EXTERNS(6)
0x000BCC55 ID:1178(49Ah), 3445Byte(s), CODE( 955bytes), ARGS(1) VARS(15) EXTERNS(5)
0x000BD9CA ID:1179(49Bh), 3343Byte(s), CODE( 402bytes), ARGS(1) VARS(4) EXTERNS(3)
0x000BE6D9 ID:1180(49Ch), 5225Byte(s), CODE( 718bytes), ARGS(1) VARS(8) EXTERNS(4)
0x000BFB42 ID:1181(49Dh), 3127Byte(s), CODE( 511bytes), ARGS(1) VARS(4) EXTERNS(3)
0x000C0779 ID:1182(49Eh), 1546Byte(s), CODE( 374bytes), ARGS(1) VARS(2) EXTERNS(3)
0x000C0D83 ID:1183(49Fh), 1331Byte(s), CODE( 303bytes), ARGS(1) VARS(3) EXTERNS(5)
0x000C12B6 ID:1184(4A0h), 3227Byte(s), CODE( 522bytes), ARGS(1) VARS(10) EXTERNS(5)
0x000C1F51 ID:1185(4A1h), 1935Byte(s), CODE( 539bytes), ARGS(1) VARS(8) EXTERNS(7)
0x000C26E0 ID:1186(4A2h), 3602Byte(s), CODE( 507bytes), ARGS(1) VARS(3) EXTERNS(4)
0x000C34F2 ID:1187(4A3h), 5173Byte(s), CODE(1071bytes), ARGS(1) VARS(9) EXTERNS(8)
0x000C4927 ID:1188(4A4h), 3129Byte(s), CODE( 630bytes), ARGS(1) VARS(7) EXTERNS(3)
0x000C5560 ID:1189(4A5h), 3108Byte(s), CODE( 602bytes), ARGS(1) VARS(6) EXTERNS(3)
0x000C6184 ID:1190(4A6h), 4234Byte(s), CODE( 784bytes), ARGS(1) VARS(10) EXTERNS(3)
0x000C720E ID:1191(4A7h), 8142Byte(s), CODE(1159bytes), ARGS(1) VARS(8) EXTERNS(5)
0x000C91DC ID:1192(4A8h), 4368Byte(s), CODE( 645bytes), ARGS(1) VARS(4) EXTERNS(5)
0x000CA2EC ID:1193(4A9h), 2638Byte(s), CODE( 425bytes), ARGS(1) VARS(2) EXTERNS(2)
0x000CAD3A ID:1194(4AAh), 3121Byte(s), CODE( 642bytes), ARGS(1) VARS(7) EXTERNS(6)
0x000CB96B ID:1195(4ABh), 5408Byte(s), CODE( 961bytes), ARGS(1) VARS(9) EXTERNS(6)
0x000CCE8B ID:1196(4ACh), 7570Byte(s), CODE(1555bytes), ARGS(1) VARS(27) EXTERNS(6)
0x000CEC1D ID:1197(4ADh), 6188Byte(s), CODE( 984bytes), ARGS(1) VARS(20) EXTERNS(3)
0x000D0449 ID:1198(4AEh), 3155Byte(s), CODE( 825bytes), ARGS(1) VARS(9) EXTERNS(5)
0x000D109C ID:1199(4AFh), 3884Byte(s), CODE( 972bytes), ARGS(1) VARS(9) EXTERNS(5)
0x000D1FC8 ID:1200(4B0h), 3416Byte(s), CODE( 844bytes), ARGS(1) VARS(13) EXTERNS(3)
0x000D2D20 ID:1201(4B1h), 4476Byte(s), CODE( 755bytes), ARGS(1) VARS(10) EXTERNS(3)
0x000D3E9C ID:1202(4B2h), 5083Byte(s), CODE( 724bytes), ARGS(1) VARS(3) EXTERNS(3)
0x000D5277 ID:1203(4B3h), 2356Byte(s), CODE( 581bytes), ARGS(1) VARS(12) EXTERNS(4)
0x000D5BAB ID:1204(4B4h), 5359Byte(s), CODE( 645bytes), ARGS(1) VARS(3) EXTERNS(3)
0x000D709A ID:1205(4B5h), 1795Byte(s), CODE( 488bytes), ARGS(1) VARS(2) EXTERNS(5)
0x000D779D ID:1206(4B6h), 2230Byte(s), CODE( 501bytes), ARGS(1) VARS(2) EXTERNS(2)
0x000D8053 ID:1207(4B7h), 5936Byte(s), CODE( 708bytes), ARGS(1) VARS(6) EXTERNS(3)
0x000D9783 ID:1208(4B8h), 1251Byte(s), CODE( 348bytes), ARGS(1) VARS(4) EXTERNS(2)
0x000D9C66 ID:1209(4B9h), 4440Byte(s), CODE( 754bytes), ARGS(1) VARS(5) EXTERNS(4)
0x000DADBE ID:1210(4BAh), 3371Byte(s), CODE( 588bytes), ARGS(1) VARS(4) EXTERNS(2)
0x000DBAE9 ID:1211(4BBh), 1238Byte(s), CODE( 254bytes), ARGS(1) VARS(0) EXTERNS(0)
0x000DBFBF ID:1212(4BCh), 2451Byte(s), CODE( 532bytes), ARGS(1) VARS(5) EXTERNS(5)
0x000DC952 ID:1213(4BDh), 4089Byte(s), CODE( 852bytes), ARGS(1) VARS(7) EXTERNS(4)
0x000DD94B ID:1214(4BEh), 2851Byte(s), CODE( 491bytes), ARGS(1) VARS(3) EXTERNS(3)
0x000DE46E ID:1215(4BFh), 5646Byte(s), CODE( 691bytes), ARGS(1) VARS(10) EXTERNS(5)
0x000DFA7C ID:1216(4C0h), 2042Byte(s), CODE( 451bytes), ARGS(1) VARS(5) EXTERNS(4)
0x000E0276 ID:1217(4C1h), 2665Byte(s), CODE( 478bytes), ARGS(1) VARS(2) EXTERNS(2)
0x000E0CDF ID:1218(4C2h), 4335Byte(s), CODE( 889bytes), ARGS(1) VARS(13) EXTERNS(4)
0x000E1DCE ID:1219(4C3h), 5377Byte(s), CODE( 911bytes), ARGS(1) VARS(7) EXTERNS(5)
0x000E32CF ID:1220(4C4h), 4546Byte(s), CODE( 885bytes), ARGS(1) VARS(10) EXTERNS(9)
0x000E4491 ID:1221(4C5h), 2232Byte(s), CODE( 497bytes), ARGS(1) VARS(3) EXTERNS(2)
0x000E4D49 ID:1222(4C6h), 2697Byte(s), CODE( 758bytes), ARGS(1) VARS(8) EXTERNS(7)
0x000E57D2 ID:1223(4C7h), 6192Byte(s), CODE(1088bytes), ARGS(1) VARS(9) EXTERNS(6)
0x000E7002 ID:1224(4C8h), 4952Byte(s), CODE( 810bytes), ARGS(1) VARS(9) EXTERNS(7)
0x000E835A ID:1225(4C9h), 2662Byte(s), CODE( 487bytes), ARGS(1) VARS(3) EXTERNS(4)
0x000E8DC0 ID:1226(4CAh), 3272Byte(s), CODE( 526bytes), ARGS(1) VARS(3) EXTERNS(2)
0x000E9A88 ID:1227(4CBh), 2693Byte(s), CODE( 591bytes), ARGS(1) VARS(9) EXTERNS(3)
0x000EA50D ID:1228(4CCh), 2278Byte(s), CODE( 517bytes), ARGS(1) VARS(9) EXTERNS(4)
0x000EADF3 ID:1229(4CDh), 2585Byte(s), CODE( 624bytes), ARGS(1) VARS(6) EXTERNS(4)
0x000EB80C ID:1230(4CEh), 2683Byte(s), CODE( 595bytes), ARGS(1) VARS(5) EXTERNS(2)
0x000EC287 ID:1231(4CFh), 3381Byte(s), CODE( 842bytes), ARGS(1) VARS(14) EXTERNS(6)
0x000ECFBC ID:1232(4D0h), 2150Byte(s), CODE( 399bytes), ARGS(1) VARS(5) EXTERNS(2)
0x000ED822 ID:1233(4D1h), 3788Byte(s), CODE( 558bytes), ARGS(1) VARS(6) EXTERNS(2)
0x000EE6EE ID:1234(4D2h), 3214Byte(s), CODE( 555bytes), ARGS(1) VARS(6) EXTERNS(2)
0x000EF37C ID:1235(4D3h), 2507Byte(s), CODE( 476bytes), ARGS(1) VARS(3) EXTERNS(4)
0x000EFD47 ID:1236(4D4h), 4235Byte(s), CODE( 773bytes), ARGS(1) VARS(12) EXTERNS(5)
0x000F0DD2 ID:1237(4D5h), 1432Byte(s), CODE( 338bytes), ARGS(1) VARS(3) EXTERNS(2)
0x000F136A ID:1238(4D6h), 2160Byte(s), CODE( 352bytes), ARGS(1) VARS(2) EXTERNS(4)
0x000F1BDA ID:1239(4D7h), 2835Byte(s), CODE( 555bytes), ARGS(1) VARS(6) EXTERNS(3)
0x000F26ED ID:1240(4D8h), 1886Byte(s), CODE( 498bytes), ARGS(1) VARS(2) EXTERNS(5)
0x000F2E4B ID:1241(4D9h), 1410Byte(s), CODE( 455bytes), ARGS(1) VARS(16) EXTERNS(4)
0x000F33CD ID:1242(4DAh), 1185Byte(s), CODE( 430bytes), ARGS(1) VARS(15) EXTERNS(4)
0x000F386E ID:1243(4DBh), 1758Byte(s), CODE( 349bytes), ARGS(1) VARS(3) EXTERNS(2)
0x000F3F4C ID:1244(4DCh), 4616Byte(s), CODE( 779bytes), ARGS(1) VARS(8) EXTERNS(5)
0x000F5154 ID:1245(4DDh), 3967Byte(s), CODE( 671bytes), ARGS(1) VARS(10) EXTERNS(3)
0x000F60D3 ID:1246(4DEh), 4229Byte(s), CODE( 782bytes), ARGS(1) VARS(10) EXTERNS(4)
0x000F7158 ID:1247(4DFh), 3846Byte(s), CODE( 658bytes), ARGS(1) VARS(11) EXTERNS(3)
0x000F805E ID:1248(4E0h), 3838Byte(s), CODE( 649bytes), ARGS(1) VARS(12) EXTERNS(3)
0x000F8F5C ID:1249(4E1h), 2951Byte(s), CODE( 632bytes), ARGS(1) VARS(6) EXTERNS(3)
0x000F9AE3 ID:1250(4E2h), 3944Byte(s), CODE( 750bytes), ARGS(1) VARS(12) EXTERNS(5)
0x000FAA4B ID:1251(4E3h), 4337Byte(s), CODE( 654bytes), ARGS(1) VARS(7) EXTERNS(4)
0x000FBB3C ID:1252(4E4h), 1881Byte(s), CODE( 407bytes), ARGS(1) VARS(4) EXTERNS(3)
0x000FC295 ID:1253(4E5h), 4693Byte(s), CODE( 863bytes), ARGS(1) VARS(13) EXTERNS(7)
0x000FD4EA ID:1254(4E6h), 3845Byte(s), CODE( 592bytes), ARGS(1) VARS(9) EXTERNS(6)
0x000FE3EF ID:1255(4E7h), 6632Byte(s), CODE(1211bytes), ARGS(1) VARS(15) EXTERNS(6)
0x000FFDD7 ID:1256(4E8h), 1990Byte(s), CODE( 440bytes), ARGS(1) VARS(6) EXTERNS(4)
0x0010059D ID:1257(4E9h), 1618Byte(s), CODE( 499bytes), ARGS(1) VARS(13) EXTERNS(4)
0x00100BEF ID:1258(4EAh),  473Byte(s), CODE( 158bytes), ARGS(1) VARS(4) EXTERNS(1)
0x00100DC8 ID:1259(4EBh),  465Byte(s), CODE( 158bytes), ARGS(1) VARS(4) EXTERNS(1)
0x00100F99 ID:1260(4ECh), 1306Byte(s), CODE( 294bytes), ARGS(1) VARS(2) EXTERNS(3)
0x001014B3 ID:1261(4EDh), 5059Byte(s), CODE( 792bytes), ARGS(1) VARS(10) EXTERNS(5)
0x00102876 ID:1262(4EEh), 2183Byte(s), CODE( 395bytes), ARGS(1) VARS(4) EXTERNS(5)
0x001030FD ID:1263(4EFh), 8038Byte(s), CODE( 748bytes), ARGS(1) VARS(5) EXTERNS(2)
0x00105063 ID:1264(4F0h), 3778Byte(s), CODE( 769bytes), ARGS(1) VARS(7) EXTERNS(2)
0x00105F25 ID:1265(4F1h), 3859Byte(s), CODE( 714bytes), ARGS(1) VARS(3) EXTERNS(2)
0x00106E38 ID:1266(4F2h), 4354Byte(s), CODE( 687bytes), ARGS(1) VARS(6) EXTERNS(3)
0x00107F3A ID:1267(4F3h), 6478Byte(s), CODE( 732bytes), ARGS(1) VARS(6) EXTERNS(3)
0x00109888 ID:1268(4F4h), 2127Byte(s), CODE( 433bytes), ARGS(1) VARS(3) EXTERNS(3)
0x0010A0D7 ID:1269(4F5h), 3038Byte(s), CODE( 601bytes), ARGS(1) VARS(8) EXTERNS(4)
0x0010ACB5 ID:1270(4F6h), 5021Byte(s), CODE( 737bytes), ARGS(1) VARS(5) EXTERNS(5)
0x0010C052 ID:1271(4F7h), 7351Byte(s), CODE( 931bytes), ARGS(1) VARS(5) EXTERNS(3)
0x0010DD09 ID:1272(4F8h), 6280Byte(s), CODE(1075bytes), ARGS(1) VARS(18) EXTERNS(5)
0x0010F591 ID:1273(4F9h), 5786Byte(s), CODE( 978bytes), ARGS(1) VARS(20) EXTERNS(3)
0x00110C2B ID:1274(4FAh), 6288Byte(s), CODE(1237bytes), ARGS(1) VARS(12) EXTERNS(9)
0x001124BB ID:1275(4FBh), 6632Byte(s), CODE( 763bytes), ARGS(1) VARS(3) EXTERNS(3)
0x00113EA3 ID:1276(4FCh), 2117Byte(s), CODE( 456bytes), ARGS(1) VARS(5) EXTERNS(4)
0x001146E8 ID:1277(4FDh), 2332Byte(s), CODE( 509bytes), ARGS(1) VARS(3) EXTERNS(3)
0x00115004 ID:1278(4FEh), 8416Byte(s), CODE(1050bytes), ARGS(1) VARS(7) EXTERNS(3)
0x001170E4 ID:1279(4FFh), 1870Byte(s), CODE( 493bytes), ARGS(1) VARS(5) EXTERNS(1)
0x00117832 ID:1280(500h), 5982Byte(s), CODE( 570bytes), ARGS(1) VARS(5) EXTERNS(3)
0x00118F90 ID:1281(501h),   19Byte(s), CODE(   5bytes), ARGS(1) VARS(0) EXTERNS(1)
0x00118FA3 ID:1282(502h),   19Byte(s), CODE(   5bytes), ARGS(1) VARS(0) EXTERNS(1)
0x00118FB6 ID:1286(506h),   19Byte(s), CODE(   5bytes), ARGS(1) VARS(0) EXTERNS(1)
0x00118FC9 ID:1287(507h),   19Byte(s), CODE(   5bytes), ARGS(1) VARS(0) EXTERNS(1)
0x00118FDC ID:1288(508h),   19Byte(s), CODE(   5bytes), ARGS(1) VARS(0) EXTERNS(1)
0x00118FEF ID:1289(509h),   19Byte(s), CODE(   5bytes), ARGS(1) VARS(0) EXTERNS(1)
0x00119002 ID:1290(50Ah),   19Byte(s), CODE(   5bytes), ARGS(1) VARS(0) EXTERNS(1)
0x00119015 ID:1293(50Dh),   19Byte(s), CODE(   5bytes), ARGS(1) VARS(0) EXTERNS(1)
0x00119028 ID:1536(600h),  153Byte(s), CODE( 141bytes), ARGS(1) VARS(4) EXTERNS(0)
0x001190C1 ID:1539(603h),  185Byte(s), CODE( 142bytes), ARGS(1) VARS(4) EXTERNS(2)
0x0011917A ID:1542(606h),   91Byte(s), CODE(  79bytes), ARGS(1) VARS(3) EXTERNS(0)
0x001191D5 ID:1543(607h),   33Byte(s), CODE(  21bytes), ARGS(1) VARS(1) EXTERNS(0)
0x001191F6 ID:1544(608h), 1081Byte(s), CODE( 305bytes), ARGS(1) VARS(12) EXTERNS(2)
0x0011962F ID:1545(609h),   33Byte(s), CODE(  21bytes), ARGS(1) VARS(1) EXTERNS(0)
0x00119650 ID:1546(60Ah),  771Byte(s), CODE( 658bytes), ARGS(1) VARS(18) EXTERNS(3)
0x00119953 ID:1547(60Bh),   60Byte(s), CODE(  46bytes), ARGS(1) VARS(0) EXTERNS(1)
0x0011998F ID:1548(60Ch),  707Byte(s), CODE( 669bytes), ARGS(1) VARS(24) EXTERNS(2)
0x00119C52 ID:1549(60Dh),  388Byte(s), CODE( 376bytes), ARGS(1) VARS(18) EXTERNS(0)
0x00119DD6 ID:1550(60Eh), 1152Byte(s), CODE(1134bytes), ARGS(1) VARS(31) EXTERNS(3)
0x0011A256 ID:1551(60Fh),   85Byte(s), CODE(  73bytes), ARGS(1) VARS(2) EXTERNS(0)
0x0011A2AB ID:1552(610h), 1231Byte(s), CODE( 351bytes), ARGS(1) VARS(11) EXTERNS(4)
0x0011A77A ID:1553(611h),  108Byte(s), CODE(  96bytes), ARGS(1) VARS(5) EXTERNS(0)
0x0011A7E6 ID:1554(612h),   18Byte(s), CODE(   6bytes), ARGS(1) VARS(0) EXTERNS(0)
0x0011A7F8 ID:1555(613h),   54Byte(s), CODE(  42bytes), ARGS(1) VARS(4) EXTERNS(0)
0x0011A82E ID:1556(614h), 1933Byte(s), CODE( 558bytes), ARGS(1) VARS(1) EXTERNS(0)
0x0011AFBB ID:1557(615h),   37Byte(s), CODE(  25bytes), ARGS(1) VARS(0) EXTERNS(0)
0x0011AFE0 ID:1559(617h),  227Byte(s), CODE( 121bytes), ARGS(1) VARS(2) EXTERNS(0)
0x0011B0C3 ID:1560(618h),   85Byte(s), CODE(  73bytes), ARGS(1) VARS(1) EXTERNS(0)
0x0011B118 ID:1561(619h),   26Byte(s), CODE(  14bytes), ARGS(1) VARS(0) EXTERNS(0)
0x0011B132 ID:1562(61Ah),   17Byte(s), CODE(   5bytes), ARGS(1) VARS(0) EXTERNS(0)
0x0011B143 ID:1563(61Bh),   73Byte(s), CODE(  59bytes), ARGS(1) VARS(2) EXTERNS(1)
0x0011B18C ID:1564(61Ch),  108Byte(s), CODE(  96bytes), ARGS(1) VARS(2) EXTERNS(0)
0x0011B1F8 ID:1565(61Dh),   61Byte(s), CODE(  47bytes), ARGS(1) VARS(2) EXTERNS(1)
0x0011B235 ID:1566(61Eh),   62Byte(s), CODE(  46bytes), ARGS(1) VARS(3) EXTERNS(2)
0x0011B273 ID:1567(61Fh),   21Byte(s), CODE(   9bytes), ARGS(1) VARS(0) EXTERNS(0)
0x0011B288 ID:1568(620h),   21Byte(s), CODE(   9bytes), ARGS(1) VARS(0) EXTERNS(0)
0x0011B29D ID:1569(621h), 2614Byte(s), CODE(1484bytes), ARGS(1) VARS(5) EXTERNS(3)
0x0011BCD3 ID:1570(622h),  526Byte(s), CODE( 378bytes), ARGS(1) VARS(13) EXTERNS(7)
0x0011BEE1 ID:1571(623h),  202Byte(s), CODE( 144bytes), ARGS(1) VARS(6) EXTERNS(3)
0x0011BFAB ID:1572(624h),  220Byte(s), CODE( 206bytes), ARGS(1) VARS(3) EXTERNS(1)
0x0011C087 ID:1573(625h), 1719Byte(s), CODE( 651bytes), ARGS(1) VARS(26) EXTERNS(8)
0x0011C73E ID:1574(626h),  348Byte(s), CODE( 330bytes), ARGS(1) VARS(14) EXTERNS(3)
0x0011C89A ID:1575(627h),  234Byte(s), CODE( 222bytes), ARGS(1) VARS(3) EXTERNS(0)
0x0011C984 ID:1576(628h),  423Byte(s), CODE( 340bytes), ARGS(1) VARS(9) EXTERNS(1)
0x0011CB2B ID:1577(629h),  372Byte(s), CODE( 320bytes), ARGS(1) VARS(9) EXTERNS(1)
0x0011CC9F ID:1580(62Ch),  365Byte(s), CODE( 349bytes), ARGS(1) VARS(20) EXTERNS(2)
0x0011CE0C ID:1581(62Dh),  308Byte(s), CODE( 242bytes), ARGS(1) VARS(10) EXTERNS(3)
0x0011CF40 ID:1582(62Eh),  328Byte(s), CODE( 248bytes), ARGS(1) VARS(10) EXTERNS(3)
0x0011D088 ID:1585(631h),  989Byte(s), CODE( 771bytes), ARGS(1) VARS(8) EXTERNS(4)
0x0011D465 ID:1586(632h),  123Byte(s), CODE( 111bytes), ARGS(1) VARS(2) EXTERNS(0)
0x0011D4E0 ID:1587(633h),  249Byte(s), CODE( 183bytes), ARGS(1) VARS(0) EXTERNS(3)
0x0011D5D9 ID:1588(634h),  184Byte(s), CODE( 162bytes), ARGS(1) VARS(4) EXTERNS(5)
0x0011D691 ID:1589(635h),  316Byte(s), CODE( 225bytes), ARGS(1) VARS(6) EXTERNS(1)
0x0011D7CD ID:1590(636h),   77Byte(s), CODE(  65bytes), ARGS(1) VARS(1) EXTERNS(0)
0x0011D81A ID:1591(637h),   28Byte(s), CODE(  16bytes), ARGS(1) VARS(0) EXTERNS(0)
0x0011D836 ID:1592(638h), 41388Byte(s), CODE(1576bytes), ARGS(1) VARS(7) EXTERNS(1)
0x001279E2 ID:1593(639h),  158Byte(s), CODE( 130bytes), ARGS(1) VARS(2) EXTERNS(1)
0x00127A80 ID:1594(63Ah),  174Byte(s), CODE( 108bytes), ARGS(1) VARS(2) EXTERNS(2)
0x00127B2E ID:1596(63Ch),   77Byte(s), CODE(  65bytes), ARGS(1) VARS(2) EXTERNS(0)
0x00127B7B ID:1597(63Dh),  123Byte(s), CODE(  98bytes), ARGS(1) VARS(3) EXTERNS(1)
0x00127BF6 ID:1598(63Eh),  780Byte(s), CODE( 372bytes), ARGS(1) VARS(6) EXTERNS(0)
0x00127F02 ID:1599(63Fh),   80Byte(s), CODE(  68bytes), ARGS(1) VARS(1) EXTERNS(0)
0x00127F52 ID:1600(640h),  190Byte(s), CODE( 164bytes), ARGS(1) VARS(3) EXTERNS(3)
0x00128010 ID:1601(641h),  171Byte(s), CODE( 147bytes), ARGS(1) VARS(4) EXTERNS(1)
0x001280BB ID:1602(642h),  213Byte(s), CODE( 185bytes), ARGS(1) VARS(4) EXTERNS(3)
0x00128190 ID:1603(643h),  155Byte(s), CODE( 131bytes), ARGS(1) VARS(2) EXTERNS(1)
0x0012822B ID:1604(644h),  117Byte(s), CODE(  93bytes), ARGS(1) VARS(1) EXTERNS(1)
0x001282A0 ID:1605(645h),  226Byte(s), CODE( 202bytes), ARGS(1) VARS(6) EXTERNS(1)
0x00128382 ID:1606(646h),  212Byte(s), CODE( 184bytes), ARGS(1) VARS(4) EXTERNS(3)
0x00128456 ID:1607(647h),   95Byte(s), CODE(  71bytes), ARGS(1) VARS(1) EXTERNS(1)
0x001284B5 ID:1608(648h),  208Byte(s), CODE( 179bytes), ARGS(1) VARS(8) EXTERNS(1)
0x00128585 ID:1609(649h),  213Byte(s), CODE( 188bytes), ARGS(1) VARS(3) EXTERNS(2)
0x0012865A ID:1610(64Ah),  314Byte(s), CODE( 288bytes), ARGS(1) VARS(13) EXTERNS(2)
0x00128794 ID:1611(64Bh),  228Byte(s), CODE( 200bytes), ARGS(1) VARS(12) EXTERNS(1)
0x00128878 ID:1612(64Ch),  228Byte(s), CODE( 200bytes), ARGS(1) VARS(12) EXTERNS(1)
0x0012895C ID:1613(64Dh),  116Byte(s), CODE(  93bytes), ARGS(1) VARS(1) EXTERNS(1)
0x001289D0 ID:1614(64Eh),  297Byte(s), CODE( 238bytes), ARGS(1) VARS(6) EXTERNS(2)
0x00128AF9 ID:1615(64Fh),  223Byte(s), CODE( 197bytes), ARGS(1) VARS(7) EXTERNS(1)
0x00128BD8 ID:1616(650h),  338Byte(s), CODE( 313bytes), ARGS(1) VARS(9) EXTERNS(2)
0x00128D2A ID:1617(651h),  255Byte(s), CODE( 228bytes), ARGS(1) VARS(10) EXTERNS(2)
0x00128E29 ID:1618(652h),  154Byte(s), CODE( 127bytes), ARGS(1) VARS(4) EXTERNS(2)
0x00128EC3 ID:1619(653h),  117Byte(s), CODE(  93bytes), ARGS(1) VARS(1) EXTERNS(1)
0x00128F38 ID:1620(654h),  206Byte(s), CODE( 179bytes), ARGS(1) VARS(6) EXTERNS(1)
0x00129006 ID:1621(655h),  212Byte(s), CODE( 184bytes), ARGS(1) VARS(5) EXTERNS(2)
0x001290DA ID:1622(656h),  330Byte(s), CODE( 299bytes), ARGS(1) VARS(6) EXTERNS(2)
0x00129224 ID:1623(657h),  133Byte(s), CODE( 105bytes), ARGS(1) VARS(2) EXTERNS(1)
0x001292A9 ID:1624(658h),  156Byte(s), CODE( 128bytes), ARGS(1) VARS(4) EXTERNS(2)
0x00129345 ID:1625(659h),  231Byte(s), CODE( 208bytes), ARGS(1) VARS(6) EXTERNS(2)
0x0012942C ID:1626(65Ah),  169Byte(s), CODE( 141bytes), ARGS(1) VARS(4) EXTERNS(1)
0x001294D5 ID:1627(65Bh),  213Byte(s), CODE( 183bytes), ARGS(1) VARS(6) EXTERNS(1)
0x001295AA ID:1628(65Ch),  154Byte(s), CODE( 129bytes), ARGS(1) VARS(4) EXTERNS(2)
0x00129644 ID:1629(65Dh),  119Byte(s), CODE(  95bytes), ARGS(1) VARS(1) EXTERNS(1)
0x001296BB ID:1630(65Eh),  148Byte(s), CODE( 123bytes), ARGS(1) VARS(4) EXTERNS(2)
0x0012974F ID:1631(65Fh),  147Byte(s), CODE( 123bytes), ARGS(1) VARS(4) EXTERNS(2)
0x001297E2 ID:1632(660h),  287Byte(s), CODE( 261bytes), ARGS(1) VARS(9) EXTERNS(2)
0x00129901 ID:1633(661h),  158Byte(s), CODE( 131bytes), ARGS(1) VARS(3) EXTERNS(2)
0x0012999F ID:1634(662h),  206Byte(s), CODE( 177bytes), ARGS(1) VARS(3) EXTERNS(1)
0x00129A6D ID:1635(663h),  298Byte(s), CODE( 266bytes), ARGS(1) VARS(8) EXTERNS(2)
0x00129B97 ID:1636(664h),  205Byte(s), CODE( 177bytes), ARGS(1) VARS(3) EXTERNS(1)
0x00129C64 ID:1637(665h),  473Byte(s), CODE( 448bytes), ARGS(1) VARS(16) EXTERNS(1)
0x00129E3D ID:1638(666h),  410Byte(s), CODE( 381bytes), ARGS(1) VARS(7) EXTERNS(1)
0x00129FD7 ID:1639(667h),  279Byte(s), CODE( 254bytes), ARGS(1) VARS(8) EXTERNS(2)
0x0012A0EE ID:1640(668h),  145Byte(s), CODE( 117bytes), ARGS(1) VARS(3) EXTERNS(2)
0x0012A17F ID:1641(669h),  438Byte(s), CODE( 321bytes), ARGS(1) VARS(11) EXTERNS(4)
0x0012A335 ID:1642(66Ah),  207Byte(s), CODE( 181bytes), ARGS(1) VARS(7) EXTERNS(2)
0x0012A404 ID:1643(66Bh),  158Byte(s), CODE( 127bytes), ARGS(1) VARS(3) EXTERNS(2)
0x0012A4A2 ID:1644(66Ch),  186Byte(s), CODE( 159bytes), ARGS(1) VARS(6) EXTERNS(2)
0x0012A55C ID:1645(66Dh),  168Byte(s), CODE( 140bytes), ARGS(1) VARS(3) EXTERNS(2)
0x0012A604 ID:1646(66Eh),  252Byte(s), CODE( 221bytes), ARGS(1) VARS(10) EXTERNS(2)
0x0012A700 ID:1647(66Fh),  239Byte(s), CODE( 216bytes), ARGS(1) VARS(8) EXTERNS(1)
0x0012A7EF ID:1648(670h),  219Byte(s), CODE( 194bytes), ARGS(1) VARS(6) EXTERNS(1)
0x0012A8CA ID:1649(671h),  179Byte(s), CODE( 149bytes), ARGS(1) VARS(3) EXTERNS(2)
0x0012A97D ID:1650(672h),  564Byte(s), CODE( 532bytes), ARGS(1) VARS(14) EXTERNS(2)
0x0012ABB1 ID:1651(673h),  292Byte(s), CODE( 257bytes), ARGS(1) VARS(14) EXTERNS(2)
0x0012ACD5 ID:1652(674h),  282Byte(s), CODE( 251bytes), ARGS(1) VARS(6) EXTERNS(2)
0x0012ADEF ID:1653(675h),  217Byte(s), CODE( 187bytes), ARGS(1) VARS(9) EXTERNS(2)
0x0012AEC8 ID:1654(676h),  216Byte(s), CODE( 187bytes), ARGS(1) VARS(9) EXTERNS(2)
0x0012AFA0 ID:1655(677h),  644Byte(s), CODE( 614bytes), ARGS(1) VARS(13) EXTERNS(1)
0x0012B224 ID:1656(678h),  243Byte(s), CODE( 216bytes), ARGS(1) VARS(6) EXTERNS(2)
0x0012B317 ID:1657(679h),  266Byte(s), CODE( 237bytes), ARGS(1) VARS(6) EXTERNS(3)
0x0012B421 ID:1658(67Ah),  337Byte(s), CODE( 306bytes), ARGS(1) VARS(6) EXTERNS(2)
0x0012B572 ID:1659(67Bh),  273Byte(s), CODE( 243bytes), ARGS(1) VARS(11) EXTERNS(1)
0x0012B683 ID:1660(67Ch),  156Byte(s), CODE( 121bytes), ARGS(1) VARS(3) EXTERNS(2)
0x0012B71F ID:1661(67Dh),  330Byte(s), CODE( 298bytes), ARGS(1) VARS(9) EXTERNS(2)
0x0012B869 ID:1662(67Eh),  244Byte(s), CODE( 217bytes), ARGS(1) VARS(7) EXTERNS(1)
0x0012B95D ID:1663(67Fh),  216Byte(s), CODE( 191bytes), ARGS(1) VARS(7) EXTERNS(1)
0x0012BA35 ID:1664(680h),  253Byte(s), CODE( 203bytes), ARGS(1) VARS(2) EXTERNS(1)
0x0012BB32 ID:1665(681h),  144Byte(s), CODE( 113bytes), ARGS(1) VARS(4) EXTERNS(2)
0x0012BBC2 ID:1666(682h),  417Byte(s), CODE( 390bytes), ARGS(1) VARS(14) EXTERNS(2)
0x0012BD63 ID:1667(683h),  245Byte(s), CODE( 216bytes), ARGS(1) VARS(8) EXTERNS(1)
0x0012BE58 ID:1668(684h),  347Byte(s), CODE( 316bytes), ARGS(1) VARS(9) EXTERNS(2)
0x0012BFB3 ID:1669(685h),  428Byte(s), CODE( 400bytes), ARGS(1) VARS(10) EXTERNS(2)
0x0012C15F ID:1670(686h),  169Byte(s), CODE( 135bytes), ARGS(1) VARS(4) EXTERNS(2)
0x0012C208 ID:1671(687h),  114Byte(s), CODE(  91bytes), ARGS(1) VARS(1) EXTERNS(1)
0x0012C27A ID:1672(688h),   38Byte(s), CODE(  24bytes), ARGS(1) VARS(0) EXTERNS(1)
0x0012C2A0 ID:1673(689h),   68Byte(s), CODE(  54bytes), ARGS(1) VARS(2) EXTERNS(1)
0x0012C2E4 ID:1674(68Ah),   24Byte(s), CODE(  12bytes), ARGS(1) VARS(0) EXTERNS(0)
0x0012C2FC ID:1675(68Bh),   66Byte(s), CODE(  50bytes), ARGS(1) VARS(2) EXTERNS(2)
0x0012C33E ID:1676(68Ch),   66Byte(s), CODE(  50bytes), ARGS(1) VARS(2) EXTERNS(2)
0x0012C380 ID:1677(68Dh),  154Byte(s), CODE( 114bytes), ARGS(1) VARS(3) EXTERNS(0)
0x0012C41A ID:1678(68Eh),  152Byte(s), CODE( 138bytes), ARGS(1) VARS(3) EXTERNS(1)
0x0012C4B2 ID:1679(68Fh),   65Byte(s), CODE(  53bytes), ARGS(1) VARS(2) EXTERNS(0)
0x0012C4F3 ID:1680(690h),  132Byte(s), CODE( 118bytes), ARGS(1) VARS(2) EXTERNS(1)
0x0012C577 ID:1681(691h),  699Byte(s), CODE( 253bytes), ARGS(1) VARS(4) EXTERNS(0)
0x0012C832 ID:1682(692h),  119Byte(s), CODE( 107bytes), ARGS(1) VARS(3) EXTERNS(0)
0x0012C8A9 ID:1683(693h),   91Byte(s), CODE(  79bytes), ARGS(1) VARS(2) EXTERNS(0)
0x0012C904 ID:1684(694h),  307Byte(s), CODE( 295bytes), ARGS(1) VARS(10) EXTERNS(0)
0x0012CA37 ID:1685(695h),  201Byte(s), CODE( 189bytes), ARGS(1) VARS(5) EXTERNS(0)
0x0012CB00 ID:1686(696h), 3409Byte(s), CODE( 803bytes), ARGS(1) VARS(14) EXTERNS(2)
0x0012D851 ID:1687(697h), 1080Byte(s), CODE(1048bytes), ARGS(1) VARS(15) EXTERNS(1)
0x0012DC89 ID:1688(698h),  278Byte(s), CODE( 266bytes), ARGS(1) VARS(4) EXTERNS(0)
0x0012DD9F ID:1689(699h),  636Byte(s), CODE( 622bytes), ARGS(1) VARS(17) EXTERNS(1)
0x0012E01B ID:1690(69Ah),  224Byte(s), CODE( 208bytes), ARGS(1) VARS(5) EXTERNS(2)
0x0012E0FB ID:1691(69Bh),   32Byte(s), CODE(  18bytes), ARGS(1) VARS(0) EXTERNS(1)
0x0012E11B ID:1692(69Ch),  229Byte(s), CODE( 215bytes), ARGS(1) VARS(5) EXTERNS(1)
0x0012E200 ID:1693(69Dh),  383Byte(s), CODE( 365bytes), ARGS(1) VARS(6) EXTERNS(3)
0x0012E37F ID:1694(69Eh),  680Byte(s), CODE( 178bytes), ARGS(1) VARS(2) EXTERNS(0)
0x0012E627 ID:1695(69Fh),  774Byte(s), CODE( 760bytes), ARGS(1) VARS(17) EXTERNS(1)
0x0012E92D ID:1696(6A0h), 1535Byte(s), CODE( 696bytes), ARGS(1) VARS(23) EXTERNS(0)
0x0012EF2C ID:1697(6A1h),  294Byte(s), CODE( 282bytes), ARGS(1) VARS(11) EXTERNS(0)
0x0012F052 ID:1698(6A2h),  320Byte(s), CODE( 291bytes), ARGS(1) VARS(12) EXTERNS(0)
0x0012F192 ID:1699(6A3h), 2096Byte(s), CODE(2080bytes), ARGS(1) VARS(30) EXTERNS(2)
0x0012F9C2 ID:1700(6A4h),   25Byte(s), CODE(  13bytes), ARGS(1) VARS(0) EXTERNS(0)
0x0012F9DB ID:1701(6A5h),   86Byte(s), CODE(  51bytes), ARGS(1) VARS(0) EXTERNS(2)
0x0012FA31 ID:1702(6A6h),   38Byte(s), CODE(  24bytes), ARGS(1) VARS(0) EXTERNS(1)
0x0012FA57 ID:1703(6A7h),   38Byte(s), CODE(  24bytes), ARGS(1) VARS(0) EXTERNS(1)
0x0012FA7D ID:1704(6A8h),   38Byte(s), CODE(  24bytes), ARGS(1) VARS(0) EXTERNS(1)
0x0012FAA3 ID:1705(6A9h),   25Byte(s), CODE(  13bytes), ARGS(1) VARS(0) EXTERNS(0)
0x0012FABC ID:1706(6AAh),  170Byte(s), CODE( 158bytes), ARGS(1) VARS(3) EXTERNS(0)
0x0012FB66 ID:1707(6ABh),   68Byte(s), CODE(  56bytes), ARGS(1) VARS(4) EXTERNS(0)
0x0012FBAA ID:1708(6ACh),   87Byte(s), CODE(  75bytes), ARGS(1) VARS(4) EXTERNS(0)
0x0012FC01 ID:1709(6ADh),   27Byte(s), CODE(  13bytes), ARGS(1) VARS(0) EXTERNS(1)
0x0012FC1C ID:1710(6AEh),   33Byte(s), CODE(  19bytes), ARGS(1) VARS(0) EXTERNS(1)
0x0012FC3D ID:1711(6AFh),  124Byte(s), CODE( 110bytes), ARGS(1) VARS(6) EXTERNS(1)
0x0012FCB9 ID:1712(6B0h),   87Byte(s), CODE(  75bytes), ARGS(1) VARS(4) EXTERNS(0)
0x0012FD10 ID:1713(6B1h),  128Byte(s), CODE( 114bytes), ARGS(1) VARS(6) EXTERNS(1)
0x0012FD90 ID:1714(6B2h),  160Byte(s), CODE( 142bytes), ARGS(1) VARS(9) EXTERNS(3)
0x0012FE30 ID:1715(6B3h),  160Byte(s), CODE( 142bytes), ARGS(1) VARS(9) EXTERNS(3)
0x0012FED0 ID:1716(6B4h),   92Byte(s), CODE(  76bytes), ARGS(1) VARS(4) EXTERNS(2)
0x0012FF2C ID:1717(6B5h),  211Byte(s), CODE( 191bytes), ARGS(1) VARS(7) EXTERNS(4)
0x0012FFFF ID:1718(6B6h),  200Byte(s), CODE( 186bytes), ARGS(1) VARS(8) EXTERNS(1)
0x001300C7 ID:1719(6B7h),   64Byte(s), CODE(  48bytes), ARGS(1) VARS(2) EXTERNS(2)
0x00130107 ID:1720(6B8h),  173Byte(s), CODE( 157bytes), ARGS(1) VARS(8) EXTERNS(2)
0x001301B4 ID:1721(6B9h),   43Byte(s), CODE(  17bytes), ARGS(1) VARS(0) EXTERNS(0)
0x001301DF ID:1722(6BAh),  403Byte(s), CODE( 352bytes), ARGS(1) VARS(13) EXTERNS(3)
0x00130372 ID:1723(6BBh),  162Byte(s), CODE( 148bytes), ARGS(1) VARS(6) EXTERNS(1)
0x00130414 ID:1724(6BCh),  123Byte(s), CODE( 109bytes), ARGS(1) VARS(5) EXTERNS(1)
0x0013048F ID:1725(6BDh),  548Byte(s), CODE( 535bytes), ARGS(1) VARS(13) EXTERNS(0)
0x001306B3 ID:1726(6BEh),   30Byte(s), CODE(  18bytes), ARGS(1) VARS(0) EXTERNS(0)
0x001306D1 ID:1727(6BFh),   75Byte(s), CODE(  61bytes), ARGS(1) VARS(6) EXTERNS(1)
0x0013071C ID:1728(6C0h),   85Byte(s), CODE(  71bytes), ARGS(1) VARS(5) EXTERNS(1)
0x00130771 ID:1729(6C1h),  401Byte(s), CODE( 387bytes), ARGS(1) VARS(17) EXTERNS(1)
0x00130902 ID:1730(6C2h),  173Byte(s), CODE( 159bytes), ARGS(1) VARS(10) EXTERNS(1)
0x001309AF ID:1731(6C3h),   73Byte(s), CODE(  59bytes), ARGS(1) VARS(1) EXTERNS(1)
0x001309F8 ID:1732(6C4h),   25Byte(s), CODE(  13bytes), ARGS(1) VARS(0) EXTERNS(0)
0x00130A11 ID:1733(6C5h),   25Byte(s), CODE(  13bytes), ARGS(1) VARS(0) EXTERNS(0)
0x00130A2A ID:1734(6C6h),   97Byte(s), CODE(  83bytes), ARGS(1) VARS(0) EXTERNS(1)
0x00130A8B ID:1735(6C7h),   68Byte(s), CODE(  54bytes), ARGS(1) VARS(4) EXTERNS(1)
0x00130ACF ID:1736(6C8h),   62Byte(s), CODE(  48bytes), ARGS(1) VARS(4) EXTERNS(1)
0x00130B0D ID:1737(6C9h),   59Byte(s), CODE(  45bytes), ARGS(1) VARS(4) EXTERNS(1)
0x00130B48 ID:1738(6CAh),   62Byte(s), CODE(  48bytes), ARGS(1) VARS(4) EXTERNS(1)
0x00130B86 ID:1739(6CBh),   27Byte(s), CODE(  15bytes), ARGS(1) VARS(1) EXTERNS(0)
0x00130BA1 ID:1740(6CCh),  126Byte(s), CODE( 114bytes), ARGS(1) VARS(6) EXTERNS(0)
0x00130C1F ID:1743(6CFh),   77Byte(s), CODE(  65bytes), ARGS(1) VARS(2) EXTERNS(0)
0x00130C6C ID:1744(6D0h),   44Byte(s), CODE(  30bytes), ARGS(1) VARS(2) EXTERNS(1)
0x00130C98 ID:1745(6D1h),   44Byte(s), CODE(  30bytes), ARGS(1) VARS(2) EXTERNS(1)
0x00130CC4 ID:1746(6D2h),   44Byte(s), CODE(  30bytes), ARGS(1) VARS(2) EXTERNS(1)
0x00130CF0 ID:1747(6D3h),   44Byte(s), CODE(  30bytes), ARGS(1) VARS(2) EXTERNS(1)
0x00130D1C ID:1748(6D4h),   61Byte(s), CODE(  47bytes), ARGS(1) VARS(1) EXTERNS(1)
0x00130D59 ID:1749(6D5h),   61Byte(s), CODE(  47bytes), ARGS(1) VARS(1) EXTERNS(1)
0x00130D96 ID:1750(6D6h),  155Byte(s), CODE( 139bytes), ARGS(1) VARS(9) EXTERNS(2)
0x00130E31 ID:1751(6D7h),   40Byte(s), CODE(  26bytes), ARGS(1) VARS(0) EXTERNS(1)
0x00130E59 ID:1752(6D8h),   40Byte(s), CODE(  26bytes), ARGS(1) VARS(0) EXTERNS(1)
0x00130E81 ID:1753(6D9h),   40Byte(s), CODE(  26bytes), ARGS(1) VARS(0) EXTERNS(1)
0x00130EA9 ID:1754(6DAh),   30Byte(s), CODE(  16bytes), ARGS(1) VARS(0) EXTERNS(1)
0x00130EC7 ID:1755(6DBh),   27Byte(s), CODE(  13bytes), ARGS(1) VARS(0) EXTERNS(1)
0x00130EE2 ID:1756(6DCh),   26Byte(s), CODE(  14bytes), ARGS(1) VARS(0) EXTERNS(0)
0x00130EFC ID:1757(6DDh),   30Byte(s), CODE(  16bytes), ARGS(1) VARS(0) EXTERNS(1)
0x00130F1A ID:1758(6DEh),   30Byte(s), CODE(  16bytes), ARGS(1) VARS(0) EXTERNS(1)
0x00130F38 ID:1759(6DFh),   92Byte(s), CODE(  78bytes), ARGS(1) VARS(1) EXTERNS(1)
0x00130F94 ID:1760(6E0h),   92Byte(s), CODE(  78bytes), ARGS(1) VARS(4) EXTERNS(1)
0x00130FF0 ID:1761(6E1h),  215Byte(s), CODE( 203bytes), ARGS(1) VARS(2) EXTERNS(0)
0x001310C7 ID:1762(6E2h),   35Byte(s), CODE(  23bytes), ARGS(1) VARS(0) EXTERNS(0)
0x001310EA ID:1781(6F5h), 1147Byte(s), CODE( 234bytes), ARGS(1) VARS(9) EXTERNS(1)
0x00131565 ID:1782(6F6h), 18481Byte(s), CODE(3317bytes), ARGS(1) VARS(30) EXTERNS(13)
0x00135D96 ID:1783(6F7h), 2264Byte(s), CODE(2250bytes), ARGS(1) VARS(44) EXTERNS(1)
0x0013666E ID:1784(6F8h), 3095Byte(s), CODE(2415bytes), ARGS(1) VARS(49) EXTERNS(4)
0x00137285 ID:1785(6F9h), 2374Byte(s), CODE(2358bytes), ARGS(1) VARS(49) EXTERNS(2)
0x00137BCB ID:1786(6FAh),  212Byte(s), CODE(  47bytes), ARGS(1) VARS(0) EXTERNS(1)
0x00137C9F ID:1787(6FBh),  143Byte(s), CODE( 129bytes), ARGS(1) VARS(1) EXTERNS(1)
0x00137D2E ID:1788(6FCh),  800Byte(s), CODE( 786bytes), ARGS(1) VARS(19) EXTERNS(1)
0x0013804E ID:1789(6FDh),  793Byte(s), CODE( 777bytes), ARGS(1) VARS(15) EXTERNS(2)
0x00138367 ID:1800(708h),   19Byte(s), CODE(   7bytes), ARGS(1) VARS(0) EXTERNS(0)
0x0013837A ID:1801(709h),   19Byte(s), CODE(   7bytes), ARGS(1) VARS(1) EXTERNS(0)
0x0013838D ID:1802(70Ah), 1906Byte(s), CODE(1874bytes), ARGS(1) VARS(46) EXTERNS(1)
0x00138AFF ID:1803(70Bh),  319Byte(s), CODE( 301bytes), ARGS(1) VARS(9) EXTERNS(3)
0x00138C3E ID:1804(70Ch),  186Byte(s), CODE( 174bytes), ARGS(1) VARS(6) EXTERNS(0)
0x00138CF8 ID:1805(70Dh),  458Byte(s), CODE( 446bytes), ARGS(1) VARS(15) EXTERNS(0)
0x00138EC2 ID:1806(70Eh),  626Byte(s), CODE( 614bytes), ARGS(1) VARS(19) EXTERNS(0)
0x00139134 ID:1807(70Fh),  924Byte(s), CODE( 910bytes), ARGS(1) VARS(25) EXTERNS(1)
0x001394D0 ID:1808(710h), 1228Byte(s), CODE( 596bytes), ARGS(1) VARS(21) EXTERNS(4)
0x0013999C ID:1810(712h),   79Byte(s), CODE(  65bytes), ARGS(1) VARS(4) EXTERNS(1)
0x001399EB ID:1811(713h),  177Byte(s), CODE( 165bytes), ARGS(1) VARS(6) EXTERNS(0)
0x00139A9C ID:1812(714h), 1066Byte(s), CODE( 615bytes), ARGS(1) VARS(19) EXTERNS(5)
0x00139EC6 ID:1813(715h),  300Byte(s), CODE( 288bytes), ARGS(1) VARS(13) EXTERNS(0)
0x00139FF2 ID:1814(716h),  144Byte(s), CODE( 132bytes), ARGS(1) VARS(6) EXTERNS(0)
0x0013A082 ID:1815(717h),  151Byte(s), CODE( 137bytes), ARGS(1) VARS(4) EXTERNS(1)
0x0013A119 ID:2048(800h),  424Byte(s), CODE( 315bytes), ARGS(1) VARS(12) EXTERNS(4)
0x0013A2C1 ID:2049(801h),   58Byte(s), CODE(  46bytes), ARGS(1) VARS(2) EXTERNS(0)
0x0013A2FB ID:2050(802h),   59Byte(s), CODE(  47bytes), ARGS(2) VARS(4) EXTERNS(0)
0x0013A336 ID:2051(803h),  188Byte(s), CODE( 172bytes), ARGS(1) VARS(6) EXTERNS(2)
0x0013A3F2 ID:2052(804h),  118Byte(s), CODE( 106bytes), ARGS(3) VARS(7) EXTERNS(0)
0x0013A468 ID:2053(805h),  154Byte(s), CODE( 140bytes), ARGS(1) VARS(6) EXTERNS(1)
0x0013A502 ID:2054(806h),  173Byte(s), CODE( 161bytes), ARGS(2) VARS(6) EXTERNS(0)
0x0013A5AF ID:2055(807h),  113Byte(s), CODE(  99bytes), ARGS(1) VARS(2) EXTERNS(1)
0x0013A620 ID:2056(808h),   75Byte(s), CODE(  61bytes), ARGS(0) VARS(5) EXTERNS(1)
0x0013A66B ID:2057(809h),  337Byte(s), CODE( 196bytes), ARGS(1) VARS(4) EXTERNS(4)
0x0013A7BC ID:2058(80Ah),  278Byte(s), CODE( 266bytes), ARGS(2) VARS(18) EXTERNS(0)
0x0013A8D2 ID:2059(80Bh),   92Byte(s), CODE(  80bytes), ARGS(1) VARS(0) EXTERNS(0)
0x0013A92E ID:2060(80Ch),  123Byte(s), CODE( 111bytes), ARGS(1) VARS(7) EXTERNS(0)
0x0013A9A9 ID:2061(80Dh),   69Byte(s), CODE(  57bytes), ARGS(0) VARS(5) EXTERNS(0)
0x0013A9EE ID:2062(80Eh),  400Byte(s), CODE( 353bytes), ARGS(1) VARS(14) EXTERNS(1)
0x0013AB7E ID:2063(80Fh),  189Byte(s), CODE( 177bytes), ARGS(0) VARS(11) EXTERNS(0)
0x0013AC3B ID:2064(810h),  268Byte(s), CODE( 256bytes), ARGS(2) VARS(10) EXTERNS(0)
0x0013AD47 ID:2065(811h),   61Byte(s), CODE(  47bytes), ARGS(0) VARS(4) EXTERNS(1)
0x0013AD84 ID:2066(812h),   95Byte(s), CODE(  83bytes), ARGS(1) VARS(3) EXTERNS(0)
0x0013ADE3 ID:2067(813h),  711Byte(s), CODE( 449bytes), ARGS(3) VARS(7) EXTERNS(3)
0x0013B0AA ID:2068(814h),  165Byte(s), CODE( 153bytes), ARGS(0) VARS(6) EXTERNS(0)
0x0013B14F ID:2069(815h),  399Byte(s), CODE( 200bytes), ARGS(1) VARS(4) EXTERNS(3)
0x0013B2DE ID:2070(816h), 1073Byte(s), CODE(1053bytes), ARGS(1) VARS(33) EXTERNS(4)
0x0013B70F ID:2071(817h),  158Byte(s), CODE( 146bytes), ARGS(1) VARS(6) EXTERNS(0)
0x0013B7AD ID:2072(818h),   49Byte(s), CODE(   7bytes), ARGS(0) VARS(0) EXTERNS(1)
0x0013B7DE ID:2073(819h),   30Byte(s), CODE(  11bytes), ARGS(1) VARS(0) EXTERNS(0)
0x0013B7FC ID:2074(81Ah),   40Byte(s), CODE(  11bytes), ARGS(1) VARS(0) EXTERNS(0)
0x0013B824 ID:2075(81Bh),   25Byte(s), CODE(  13bytes), ARGS(1) VARS(0) EXTERNS(0)
0x0013B83D ID:2076(81Ch),   51Byte(s), CODE(  39bytes), ARGS(2) VARS(2) EXTERNS(0)
0x0013B870 ID:2077(81Dh),   98Byte(s), CODE(  84bytes), ARGS(6) VARS(2) EXTERNS(1)
0x0013B8D2 ID:2078(81Eh),  135Byte(s), CODE( 119bytes), ARGS(9) VARS(7) EXTERNS(2)
0x0013B959 ID:2079(81Fh),  130Byte(s), CODE( 112bytes), ARGS(1) VARS(1) EXTERNS(3)
0x0013B9DB ID:2080(820h),  130Byte(s), CODE( 112bytes), ARGS(1) VARS(1) EXTERNS(3)
0x0013BA5D ID:2081(821h),   45Byte(s), CODE(  33bytes), ARGS(1) VARS(1) EXTERNS(0)
0x0013BA8A ID:2082(822h),   53Byte(s), CODE(  41bytes), ARGS(1) VARS(1) EXTERNS(0)
0x0013BABF ID:2083(823h),  187Byte(s), CODE( 175bytes), ARGS(1) VARS(5) EXTERNS(0)
0x0013BB7A ID:2084(824h),  231Byte(s), CODE( 215bytes), ARGS(1) VARS(4) EXTERNS(2)
0x0013BC61 ID:2085(825h),  218Byte(s), CODE( 206bytes), ARGS(3) VARS(4) EXTERNS(0)
0x0013BD3B ID:2086(826h),   46Byte(s), CODE(  34bytes), ARGS(1) VARS(1) EXTERNS(0)
0x0013BD69 ID:2087(827h),   24Byte(s), CODE(  12bytes), ARGS(2) VARS(0) EXTERNS(0)
0x0013BD81 ID:2088(828h),  467Byte(s), CODE( 455bytes), ARGS(7) VARS(8) EXTERNS(0)
0x0013BF54 ID:2089(829h),  313Byte(s), CODE( 297bytes), ARGS(1) VARS(10) EXTERNS(2)
0x0013C08D ID:2090(82Ah),   66Byte(s), CODE(  54bytes), ARGS(3) VARS(1) EXTERNS(0)
0x0013C0CF ID:2091(82Bh),   63Byte(s), CODE(  51bytes), ARGS(2) VARS(1) EXTERNS(0)
0x0013C10E ID:2092(82Ch),  176Byte(s), CODE( 162bytes), ARGS(4) VARS(5) EXTERNS(1)
0x0013C1BE ID:2093(82Dh),   83Byte(s), CODE(  67bytes), ARGS(3) VARS(0) EXTERNS(2)
0x0013C211 ID:2094(82Eh),  329Byte(s), CODE( 315bytes), ARGS(1) VARS(15) EXTERNS(1)
0x0013C35A ID:2095(82Fh),  910Byte(s), CODE( 898bytes), ARGS(0) VARS(32) EXTERNS(0)
0x0013C6E8 ID:2096(830h),  146Byte(s), CODE( 134bytes), ARGS(2) VARS(8) EXTERNS(0)
0x0013C77A ID:2097(831h),  239Byte(s), CODE( 148bytes), ARGS(1) VARS(6) EXTERNS(3)
0x0013C869 ID:2098(832h),   56Byte(s), CODE(  44bytes), ARGS(2) VARS(1) EXTERNS(0)
0x0013C8A1 ID:2099(833h),   51Byte(s), CODE(  39bytes), ARGS(2) VARS(1) EXTERNS(0)
0x0013C8D4 ID:2100(834h),  538Byte(s), CODE( 526bytes), ARGS(0) VARS(18) EXTERNS(0)
0x0013CAEE ID:2101(835h),   46Byte(s), CODE(  34bytes), ARGS(3) VARS(2) EXTERNS(0)
0x0013CB1C ID:2102(836h),  282Byte(s), CODE( 266bytes), ARGS(2) VARS(6) EXTERNS(2)
0x0013CC36 ID:2103(837h),  183Byte(s), CODE( 171bytes), ARGS(5) VARS(4) EXTERNS(0)
0x0013CCED ID:2104(838h),  326Byte(s), CODE( 314bytes), ARGS(1) VARS(2) EXTERNS(0)
0x0013CE33 ID:2105(839h),  133Byte(s), CODE( 121bytes), ARGS(3) VARS(0) EXTERNS(0)
0x0013CEB8 ID:2106(83Ah),   53Byte(s), CODE(  41bytes), ARGS(0) VARS(2) EXTERNS(0)
0x0013CEED ID:2107(83Bh),  232Byte(s), CODE( 220bytes), ARGS(0) VARS(12) EXTERNS(0)
0x0013CFD5 ID:2108(83Ch),  146Byte(s), CODE( 134bytes), ARGS(1) VARS(6) EXTERNS(0)
0x0013D067 ID:2109(83Dh),  961Byte(s), CODE( 797bytes), ARGS(0) VARS(23) EXTERNS(4)
0x0013D428 ID:2110(83Eh),  218Byte(s), CODE( 200bytes), ARGS(2) VARS(7) EXTERNS(3)
0x0013D502 ID:2111(83Fh),  150Byte(s), CODE( 136bytes), ARGS(2) VARS(6) EXTERNS(1)
0x0013D598 ID:2112(840h), 1223Byte(s), CODE( 163bytes), ARGS(0) VARS(4) EXTERNS(2)
0x0013DA5F ID:2113(841h),  783Byte(s), CODE( 446bytes), ARGS(0) VARS(13) EXTERNS(4)
0x0013DD6E ID:2114(842h), 1076Byte(s), CODE( 505bytes), ARGS(0) VARS(15) EXTERNS(5)
0x0013E1A2 ID:2115(843h),   59Byte(s), CODE(  47bytes), ARGS(0) VARS(1) EXTERNS(0)
0x0013E1DD ID:2116(844h),   56Byte(s), CODE(  44bytes), ARGS(1) VARS(4) EXTERNS(0)
0x0013E215 ID:2117(845h),  381Byte(s), CODE( 117bytes), ARGS(1) VARS(4) EXTERNS(0)
0x0013E392 ID:2118(846h),  121Byte(s), CODE( 109bytes), ARGS(0) VARS(0) EXTERNS(0)
0x0013E40B ID:2119(847h),  101Byte(s), CODE(  89bytes), ARGS(1) VARS(0) EXTERNS(0)
0x0013E470 ID:2120(848h),  269Byte(s), CODE( 257bytes), ARGS(1) VARS(0) EXTERNS(0)
0x0013E57D ID:2121(849h),  101Byte(s), CODE(  89bytes), ARGS(1) VARS(0) EXTERNS(0)
0x0013E5E2 ID:2122(84Ah),  236Byte(s), CODE( 224bytes), ARGS(0) VARS(14) EXTERNS(0)
0x0013E6CE ID:2123(84Bh),   85Byte(s), CODE(  73bytes), ARGS(1) VARS(2) EXTERNS(0)
0x0013E723 ID:2124(84Ch),  902Byte(s), CODE( 519bytes), ARGS(0) VARS(14) EXTERNS(4)
0x0013EAA9 ID:2125(84Dh), 1069Byte(s), CODE( 125bytes), ARGS(0) VARS(3) EXTERNS(3)
0x0013EED6 ID:2126(84Eh), 7309Byte(s), CODE( 388bytes), ARGS(0) VARS(9) EXTERNS(3)
0x00140B63 ID:2127(84Fh), 5612Byte(s), CODE( 818bytes), ARGS(0) VARS(20) EXTERNS(6)
0x0014214F ID:2128(850h), 5546Byte(s), CODE( 530bytes), ARGS(0) VARS(14) EXTERNS(3)
0x001436F9 ID:2129(851h),  934Byte(s), CODE( 122bytes), ARGS(0) VARS(4) EXTERNS(2)
0x00143A9F ID:2130(852h), 1281Byte(s), CODE( 626bytes), ARGS(0) VARS(27) EXTERNS(0)
0x00143FA0 ID:2131(853h), 1040Byte(s), CODE( 597bytes), ARGS(0) VARS(13) EXTERNS(4)
0x001443B0 ID:2132(854h),  520Byte(s), CODE( 160bytes), ARGS(0) VARS(6) EXTERNS(1)
0x001445B8 ID:2133(855h),  864Byte(s), CODE( 482bytes), ARGS(0) VARS(14) EXTERNS(5)
0x00144918 ID:2134(856h), 1095Byte(s), CODE( 347bytes), ARGS(2) VARS(10) EXTERNS(4)
0x00144D5F ID:2135(857h),  756Byte(s), CODE( 222bytes), ARGS(0) VARS(9) EXTERNS(1)
0x00145053 ID:2136(858h),  877Byte(s), CODE( 496bytes), ARGS(0) VARS(13) EXTERNS(4)
0x001453C0 ID:2137(859h),  744Byte(s), CODE( 386bytes), ARGS(0) VARS(13) EXTERNS(4)
0x001456A8 ID:2138(85Ah),  809Byte(s), CODE( 469bytes), ARGS(0) VARS(13) EXTERNS(4)
0x001459D1 ID:2139(85Bh),  208Byte(s), CODE( 124bytes), ARGS(0) VARS(4) EXTERNS(0)
0x00145AA1 ID:2140(85Ch),  821Byte(s), CODE( 389bytes), ARGS(0) VARS(13) EXTERNS(4)
0x00145DD6 ID:2141(85Dh), 1039Byte(s), CODE( 473bytes), ARGS(0) VARS(14) EXTERNS(5)
0x001461E5 ID:2142(85Eh),  547Byte(s), CODE( 302bytes), ARGS(0) VARS(14) EXTERNS(5)
0x00146408 ID:2143(85Fh), 1012Byte(s), CODE( 359bytes), ARGS(2) VARS(14) EXTERNS(7)
0x001467FC ID:2144(860h), 1481Byte(s), CODE( 382bytes), ARGS(3) VARS(11) EXTERNS(7)
0x00146DC5 ID:2145(861h),   89Byte(s), CODE(   6bytes), ARGS(0) VARS(0) EXTERNS(0)
0x00146E1E ID:2146(862h), 1750Byte(s), CODE( 502bytes), ARGS(0) VARS(7) EXTERNS(4)
0x001474F4 ID:2147(863h),  807Byte(s), CODE( 454bytes), ARGS(0) VARS(13) EXTERNS(4)
0x0014781B ID:2148(864h),  239Byte(s), CODE( 124bytes), ARGS(0) VARS(4) EXTERNS(0)
0x0014790A ID:2149(865h),  447Byte(s), CODE( 232bytes), ARGS(0) VARS(4) EXTERNS(0)
0x00147AC9 ID:2150(866h),  536Byte(s), CODE( 256bytes), ARGS(0) VARS(4) EXTERNS(0)
0x00147CE1 ID:2151(867h),  593Byte(s), CODE( 225bytes), ARGS(0) VARS(4) EXTERNS(0)
0x00147F32 ID:2152(868h),  674Byte(s), CODE( 370bytes), ARGS(0) VARS(5) EXTERNS(0)
0x001481D4 ID:2153(869h),  600Byte(s), CODE( 304bytes), ARGS(0) VARS(5) EXTERNS(0)
0x0014842C ID:2154(86Ah),  244Byte(s), CODE(  79bytes), ARGS(0) VARS(3) EXTERNS(0)
0x00148520 ID:2155(86Bh),  246Byte(s), CODE(  75bytes), ARGS(0) VARS(3) EXTERNS(0)
0x00148616 ID:2156(86Ch),  464Byte(s), CODE( 240bytes), ARGS(0) VARS(4) EXTERNS(0)
0x001487E6 ID:2157(86Dh),  483Byte(s), CODE( 242bytes), ARGS(0) VARS(4) EXTERNS(0)
0x001489C9 ID:2158(86Eh),  270Byte(s), CODE( 101bytes), ARGS(0) VARS(3) EXTERNS(0)
0x00148AD7 ID:2159(86Fh), 4085Byte(s), CODE(2432bytes), ARGS(0) VARS(20) EXTERNS(10)
0x00149ACC ID:2160(870h), 1241Byte(s), CODE( 370bytes), ARGS(3) VARS(10) EXTERNS(6)
0x00149FA5 ID:2161(871h), 1066Byte(s), CODE( 547bytes), ARGS(0) VARS(14) EXTERNS(5)
0x0014A3CF ID:2162(872h), 1065Byte(s), CODE( 575bytes), ARGS(0) VARS(14) EXTERNS(4)
0x0014A7F8 ID:2163(873h),  800Byte(s), CODE( 372bytes), ARGS(0) VARS(13) EXTERNS(4)
0x0014AB18 ID:2164(874h),  871Byte(s), CODE( 440bytes), ARGS(0) VARS(14) EXTERNS(4)
0x0014AE7F ID:2165(875h), 1627Byte(s), CODE( 443bytes), ARGS(2) VARS(15) EXTERNS(8)
0x0014B4DA ID:2166(876h), 1158Byte(s), CODE( 602bytes), ARGS(0) VARS(14) EXTERNS(5)
0x0014B960 ID:2167(877h), 1674Byte(s), CODE(  45bytes), ARGS(0) VARS(0) EXTERNS(0)
0x0014BFEA ID:2168(878h), 1187Byte(s), CODE( 236bytes), ARGS(2) VARS(8) EXTERNS(6)
0x0014C48D ID:2169(879h), 1121Byte(s), CODE( 368bytes), ARGS(3) VARS(10) EXTERNS(6)
0x0014C8EE ID:2170(87Ah), 1039Byte(s), CODE( 516bytes), ARGS(0) VARS(13) EXTERNS(4)
0x0014CCFD ID:2171(87Bh), 3472Byte(s), CODE( 374bytes), ARGS(0) VARS(9) EXTERNS(1)
0x0014DA8D ID:2172(87Ch),  504Byte(s), CODE( 154bytes), ARGS(0) VARS(2) EXTERNS(2)
0x0014DC85 ID:2173(87Dh),  154Byte(s), CODE( 142bytes), ARGS(0) VARS(3) EXTERNS(0)
0x0014DD1F ID:2174(87Eh),  188Byte(s), CODE( 172bytes), ARGS(4) VARS(6) EXTERNS(2)
0x0014DDDB ID:2175(87Fh),  612Byte(s), CODE( 600bytes), ARGS(1) VARS(21) EXTERNS(0)
0x0014E03F ID:2176(880h),  612Byte(s), CODE( 600bytes), ARGS(2) VARS(3) EXTERNS(0)
0x0014E2A3 ID:2177(881h),   85Byte(s), CODE(  73bytes), ARGS(0) VARS(4) EXTERNS(0)
0x0014E2F8 ID:2178(882h),  132Byte(s), CODE( 114bytes), ARGS(1) VARS(3) EXTERNS(3)
0x0014E37C ID:2179(883h),  393Byte(s), CODE(  85bytes), ARGS(0) VARS(1) EXTERNS(2)
0x0014E505 ID:2180(884h), 3402Byte(s), CODE( 668bytes), ARGS(0) VARS(6) EXTERNS(5)
0x0014F24F ID:2181(885h),  724Byte(s), CODE( 142bytes), ARGS(0) VARS(2) EXTERNS(2)
0x0014F523 ID:2182(886h), 1899Byte(s), CODE( 750bytes), ARGS(0) VARS(31) EXTERNS(0)
0x0014FC8E ID:2183(887h),  760Byte(s), CODE( 746bytes), ARGS(3) VARS(13) EXTERNS(1)
0x0014FF86 ID:2184(888h),  393Byte(s), CODE( 381bytes), ARGS(1) VARS(20) EXTERNS(0)
0x0015010F ID:2185(889h), 1018Byte(s), CODE( 590bytes), ARGS(0) VARS(13) EXTERNS(4)
0x00150509 ID:2186(88Ah),  686Byte(s), CODE( 116bytes), ARGS(0) VARS(8) EXTERNS(1)
0x001507B7 ID:2187(88Bh),  198Byte(s), CODE( 186bytes), ARGS(0) VARS(10) EXTERNS(0)
0x0015087D ID:2188(88Ch),  891Byte(s), CODE( 441bytes), ARGS(0) VARS(13) EXTERNS(4)
0x00150BF8 ID:2189(88Dh),  258Byte(s), CODE(  71bytes), ARGS(0) VARS(2) EXTERNS(1)
0x00150CFA ID:2190(88Eh),  788Byte(s), CODE( 431bytes), ARGS(0) VARS(13) EXTERNS(4)
0x0015100E ID:2191(88Fh),  621Byte(s), CODE( 306bytes), ARGS(0) VARS(13) EXTERNS(4)
0x0015127B ID:2192(890h), 4879Byte(s), CODE( 558bytes), ARGS(0) VARS(1) EXTERNS(3)
0x0015258A ID:2193(891h), 1176Byte(s), CODE(  40bytes), ARGS(0) VARS(0) EXTERNS(1)
0x00152A22 ID:2194(892h), 1554Byte(s), CODE( 225bytes), ARGS(0) VARS(2) EXTERNS(3)
0x00153034 ID:2195(893h),  587Byte(s), CODE(  89bytes), ARGS(0) VARS(0) EXTERNS(0)
0x0015327F ID:2196(894h), 4055Byte(s), CODE( 721bytes), ARGS(1) VARS(4) EXTERNS(3)
0x00154256 ID:2197(895h),  795Byte(s), CODE( 213bytes), ARGS(0) VARS(4) EXTERNS(0)
0x00154571 ID:2198(896h),  517Byte(s), CODE( 106bytes), ARGS(0) VARS(0) EXTERNS(0)
0x00154776 ID:2199(897h),  722Byte(s), CODE( 390bytes), ARGS(0) VARS(13) EXTERNS(4)
0x00154A48 ID:2200(898h),  891Byte(s), CODE( 530bytes), ARGS(0) VARS(13) EXTERNS(4)
0x00154DC3 ID:2201(899h),  994Byte(s), CODE( 569bytes), ARGS(0) VARS(13) EXTERNS(4)
0x001551A5 ID:2202(89Ah),  904Byte(s), CODE( 275bytes), ARGS(2) VARS(9) EXTERNS(5)
0x0015552D ID:2203(89Bh),  934Byte(s), CODE( 337bytes), ARGS(2) VARS(11) EXTERNS(6)
0x001558D3 ID:2204(89Ch),  554Byte(s), CODE( 287bytes), ARGS(0) VARS(13) EXTERNS(4)
0x00155AFD ID:2205(89Dh), 1583Byte(s), CODE( 564bytes), ARGS(3) VARS(16) EXTERNS(5)
0x0015612C ID:2206(89Eh), 1923Byte(s), CODE( 670bytes), ARGS(3) VARS(21) EXTERNS(6)
0x001568AF ID:2207(89Fh), 1225Byte(s), CODE( 277bytes), ARGS(2) VARS(9) EXTERNS(7)
0x00156D78 ID:2208(8A0h), 1166Byte(s), CODE( 511bytes), ARGS(0) VARS(14) EXTERNS(5)
0x00157206 ID:2209(8A1h), 1009Byte(s), CODE( 543bytes), ARGS(0) VARS(15) EXTERNS(5)
0x001575F7 ID:2210(8A2h), 1014Byte(s), CODE( 304bytes), ARGS(2) VARS(11) EXTERNS(5)
0x001579ED ID:2211(8A3h),  579Byte(s), CODE( 283bytes), ARGS(0) VARS(14) EXTERNS(5)
0x00157C30 ID:2212(8A4h),  588Byte(s), CODE( 312bytes), ARGS(0) VARS(14) EXTERNS(5)
0x00157E7C ID:2213(8A5h),  227Byte(s), CODE( 124bytes), ARGS(0) VARS(4) EXTERNS(0)
0x00157F5F ID:2214(8A6h), 1322Byte(s), CODE( 381bytes), ARGS(2) VARS(12) EXTERNS(7)
0x00158489 ID:2215(8A7h),  930Byte(s), CODE( 483bytes), ARGS(0) VARS(13) EXTERNS(4)
0x0015882B ID:2216(8A8h),  749Byte(s), CODE( 366bytes), ARGS(0) VARS(13) EXTERNS(4)
0x00158B18 ID:2217(8A9h),  829Byte(s), CODE( 489bytes), ARGS(0) VARS(13) EXTERNS(4)
0x00158E55 ID:2218(8AAh),  569Byte(s), CODE( 306bytes), ARGS(0) VARS(13) EXTERNS(4)
0x0015908E ID:2219(8ABh), 2869Byte(s), CODE( 288bytes), ARGS(0) VARS(6) EXTERNS(1)
0x00159BC3 ID:2220(8ACh), 1116Byte(s), CODE( 372bytes), ARGS(3) VARS(10) EXTERNS(6)
0x0015A01F ID:2221(8ADh), 2480Byte(s), CODE( 212bytes), ARGS(0) VARS(4) EXTERNS(4)
0x0015A9CF ID:2222(8AEh),  510Byte(s), CODE(  44bytes), ARGS(1) VARS(1) EXTERNS(1)
0x0015ABCD ID:2223(8AFh),  872Byte(s), CODE( 144bytes), ARGS(0) VARS(4) EXTERNS(4)
0x0015AF35 ID:2224(8B0h),  201Byte(s), CODE(  21bytes), ARGS(0) VARS(0) EXTERNS(0)
0x0015AFFE ID:2225(8B1h), 1133Byte(s), CODE( 103bytes), ARGS(0) VARS(4) EXTERNS(2)
0x0015B46B ID:2226(8B2h),  920Byte(s), CODE( 138bytes), ARGS(0) VARS(1) EXTERNS(1)
0x0015B803 ID:2227(8B3h),  266Byte(s), CODE( 250bytes), ARGS(1) VARS(14) EXTERNS(2)
0x0015B90D ID:2228(8B4h), 1176Byte(s), CODE( 335bytes), ARGS(3) VARS(9) EXTERNS(7)
0x0015BDA5 ID:2229(8B5h), 1167Byte(s), CODE( 178bytes), ARGS(0) VARS(6) EXTERNS(0)
0x0015C234 ID:2230(8B6h), 1492Byte(s), CODE( 297bytes), ARGS(2) VARS(10) EXTERNS(5)
0x0015C808 ID:2231(8B7h), 1152Byte(s), CODE( 517bytes), ARGS(0) VARS(15) EXTERNS(5)
0x0015CC88 ID:2232(8B8h),  678Byte(s), CODE( 173bytes), ARGS(0) VARS(7) EXTERNS(1)
0x0015CF2E ID:2233(8B9h),  951Byte(s), CODE( 449bytes), ARGS(0) VARS(14) EXTERNS(5)
0x0015D2E5 ID:2234(8BAh), 2276Byte(s), CODE( 191bytes), ARGS(0) VARS(3) EXTERNS(2)
0x0015DBC9 ID:2235(8BBh), 1441Byte(s), CODE( 709bytes), ARGS(1) VARS(10) EXTERNS(3)
0x0015E16A ID:2236(8BCh),  963Byte(s), CODE( 507bytes), ARGS(1) VARS(15) EXTERNS(4)
0x0015E52D ID:2237(8BDh), 1309Byte(s), CODE( 262bytes), ARGS(2) VARS(8) EXTERNS(4)
0x0015EA4A ID:2238(8BEh), 1039Byte(s), CODE( 307bytes), ARGS(2) VARS(10) EXTERNS(6)
0x0015EE59 ID:2239(8BFh),   73Byte(s), CODE(  57bytes), ARGS(1) VARS(3) EXTERNS(2)
0x0015EEA2 ID:2240(8C0h), 9027Byte(s), CODE( 824bytes), ARGS(0) VARS(7) EXTERNS(0)
0x001611E5 ID:2241(8C1h),  555Byte(s), CODE(  53bytes), ARGS(0) VARS(1) EXTERNS(1)
0x00161410 ID:2242(8C2h), 1589Byte(s), CODE( 170bytes), ARGS(0) VARS(2) EXTERNS(2)
0x00161A45 ID:2243(8C3h), 1449Byte(s), CODE( 709bytes), ARGS(0) VARS(10) EXTERNS(3)
0x00161FEE ID:2244(8C4h),  630Byte(s), CODE( 330bytes), ARGS(0) VARS(13) EXTERNS(4)
0x00162264 ID:2245(8C5h), 1460Byte(s), CODE( 709bytes), ARGS(0) VARS(10) EXTERNS(3)
0x00162818 ID:2246(8C6h),  665Byte(s), CODE( 330bytes), ARGS(0) VARS(13) EXTERNS(4)
0x00162AB1 ID:2247(8C7h), 4064Byte(s), CODE( 384bytes), ARGS(0) VARS(2) EXTERNS(1)
0x00163A91 ID:2248(8C8h),  994Byte(s), CODE( 330bytes), ARGS(2) VARS(11) EXTERNS(5)
0x00163E73 ID:2249(8C9h),  223Byte(s), CODE( 209bytes), ARGS(0) VARS(16) EXTERNS(1)
0x00163F52 ID:2250(8CAh), 1258Byte(s), CODE( 328bytes), ARGS(2) VARS(12) EXTERNS(5)
0x0016443C ID:2251(8CBh),  992Byte(s), CODE( 455bytes), ARGS(0) VARS(15) EXTERNS(5)
0x0016481C ID:2252(8CCh),  609Byte(s), CODE( 350bytes), ARGS(0) VARS(14) EXTERNS(5)
0x00164A7D ID:2253(8CDh),  959Byte(s), CODE( 530bytes), ARGS(0) VARS(13) EXTERNS(4)
0x00164E3C ID:2254(8CEh), 1199Byte(s), CODE( 227bytes), ARGS(0) VARS(6) EXTERNS(2)
0x001652EB ID:2255(8CFh), 1493Byte(s), CODE( 209bytes), ARGS(0) VARS(5) EXTERNS(2)
0x001658C0 ID:2256(8D0h), 1280Byte(s), CODE( 376bytes), ARGS(2) VARS(12) EXTERNS(8)
0x00165DC0 ID:2257(8D1h), 1398Byte(s), CODE( 199bytes), ARGS(0) VARS(2) EXTERNS(2)
0x00166336 ID:2258(8D2h), 1155Byte(s), CODE( 392bytes), ARGS(3) VARS(11) EXTERNS(7)
0x001667B9 ID:2259(8D3h),  788Byte(s), CODE( 341bytes), ARGS(0) VARS(14) EXTERNS(5)
0x00166ACD ID:2260(8D4h),  839Byte(s), CODE( 437bytes), ARGS(0) VARS(14) EXTERNS(5)
0x00166E14 ID:2261(8D5h), 1324Byte(s), CODE( 209bytes), ARGS(0) VARS(1) EXTERNS(0)
0x00167340 ID:2262(8D6h),  703Byte(s), CODE( 138bytes), ARGS(0) VARS(2) EXTERNS(2)
0x001675FF ID:2263(8D7h), 1631Byte(s), CODE( 273bytes), ARGS(0) VARS(10) EXTERNS(3)
0x00167C5E ID:2264(8D8h), 2085Byte(s), CODE( 182bytes), ARGS(0) VARS(5) EXTERNS(3)
0x00168483 ID:2265(8D9h),  274Byte(s), CODE(  21bytes), ARGS(0) VARS(0) EXTERNS(0)
0x00168595 ID:2266(8DAh),  223Byte(s), CODE(  18bytes), ARGS(0) VARS(1) EXTERNS(1)
0x00168674 ID:2267(8DBh), 1431Byte(s), CODE( 709bytes), ARGS(0) VARS(10) EXTERNS(3)
0x00168C0B ID:2268(8DCh),  665Byte(s), CODE( 330bytes), ARGS(0) VARS(13) EXTERNS(4)
0x00168EA4 ID:2269(8DDh),  525Byte(s), CODE( 512bytes), ARGS(0) VARS(11) EXTERNS(0)
0x001690B1 ID:2270(8DEh), 1017Byte(s), CODE( 493bytes), ARGS(0) VARS(14) EXTERNS(5)
0x001694AA ID:2271(8DFh),  441Byte(s), CODE( 127bytes), ARGS(0) VARS(2) EXTERNS(2)
0x00169663 ID:2272(8E0h),  441Byte(s), CODE( 127bytes), ARGS(0) VARS(2) EXTERNS(2)
0x0016981C ID:2273(8E1h),  763Byte(s), CODE( 410bytes), ARGS(0) VARS(13) EXTERNS(4)
0x00169B17 ID:2274(8E2h),  659Byte(s), CODE( 332bytes), ARGS(0) VARS(13) EXTERNS(4)
0x00169DAA ID:2275(8E3h),  585Byte(s), CODE( 314bytes), ARGS(0) VARS(13) EXTERNS(4)
0x00169FF3 ID:2276(8E4h),   19Byte(s), CODE(   7bytes), ARGS(0) VARS(1) EXTERNS(0)
0x0016A006 ID:2277(8E5h), 1503Byte(s), CODE( 433bytes), ARGS(2) VARS(13) EXTERNS(4)
0x0016A5E5 ID:2278(8E6h),   70Byte(s), CODE(  58bytes), ARGS(1) VARS(4) EXTERNS(0)
0x0016A62B ID:2279(8E7h),  123Byte(s), CODE( 111bytes), ARGS(0) VARS(3) EXTERNS(0)
0x0016A6A6 ID:2280(8E8h),   68Byte(s), CODE(  56bytes), ARGS(1) VARS(5) EXTERNS(0)
0x0016A6EA ID:2281(8E9h),  106Byte(s), CODE(  94bytes), ARGS(1) VARS(2) EXTERNS(0)
0x0016A754 ID:2282(8EAh),   60Byte(s), CODE(  48bytes), ARGS(1) VARS(2) EXTERNS(0)
0x0016A790 ID:2283(8EBh), 1017Byte(s), CODE(1005bytes), ARGS(3) VARS(18) EXTERNS(0)
0x0016AB89 ID:2284(8ECh),  990Byte(s), CODE(  52bytes), ARGS(0) VARS(3) EXTERNS(1)
0x0016AF67 ID:2285(8EDh),  441Byte(s), CODE( 127bytes), ARGS(0) VARS(2) EXTERNS(2)
0x0016B120 ID:2286(8EEh),  441Byte(s), CODE( 127bytes), ARGS(0) VARS(2) EXTERNS(2)
0x0016B2D9 ID:2287(8EFh), 2629Byte(s), CODE( 362bytes), ARGS(0) VARS(6) EXTERNS(4)
0x0016BD1E ID:2288(8F0h),  750Byte(s), CODE( 137bytes), ARGS(0) VARS(2) EXTERNS(2)
0x0016C00C ID:2289(8F1h),  133Byte(s), CODE(  71bytes), ARGS(1) VARS(2) EXTERNS(0)
0x0016C091 ID:2290(8F2h), 1387Byte(s), CODE( 507bytes), ARGS(2) VARS(8) EXTERNS(2)
0x0016C5FC ID:2291(8F3h), 2043Byte(s), CODE( 348bytes), ARGS(1) VARS(8) EXTERNS(0)
0x0016CDF7 ID:2292(8F4h),  463Byte(s), CODE( 130bytes), ARGS(2) VARS(1) EXTERNS(0)
0x0016CFC6 ID:2293(8F5h), 1592Byte(s), CODE( 587bytes), ARGS(2) VARS(15) EXTERNS(4)
0x0016D5FE ID:2294(8F6h),   83Byte(s), CODE(  71bytes), ARGS(1) VARS(3) EXTERNS(0)
0x0016D651 ID:2295(8F7h),   54Byte(s), CODE(  42bytes), ARGS(1) VARS(2) EXTERNS(0)
0x0016D687 ID:2296(8F8h),  414Byte(s), CODE( 330bytes), ARGS(7) VARS(12) EXTERNS(0)
0x0016D825 ID:2297(8F9h),   79Byte(s), CODE(  67bytes), ARGS(3) VARS(4) EXTERNS(0)
0x0016D874 ID:2298(8FAh),   51Byte(s), CODE(  37bytes), ARGS(1) VARS(0) EXTERNS(1)
0x0016D8A7 ID:2299(8FBh),   22Byte(s), CODE(  10bytes), ARGS(0) VARS(0) EXTERNS(0)
0x0016D8BD ID:2300(8FCh),   38Byte(s), CODE(  26bytes), ARGS(2) VARS(1) EXTERNS(0)
0x0016D8E3 ID:2301(8FDh),   43Byte(s), CODE(  31bytes), ARGS(1) VARS(0) EXTERNS(0)
0x0016D90E ID:2302(8FEh),   33Byte(s), CODE(  17bytes), ARGS(1) VARS(1) EXTERNS(2)
0x0016D92F ID:2303(8FFh),   32Byte(s), CODE(  16bytes), ARGS(1) VARS(1) EXTERNS(2)
0x0016D94F ID:2304(900h),   45Byte(s), CODE(  29bytes), ARGS(0) VARS(0) EXTERNS(2)
0x0016D97C ID:2305(901h),   93Byte(s), CODE(  79bytes), ARGS(0) VARS(3) EXTERNS(1)
0x0016D9D9 ID:2306(902h),  100Byte(s), CODE(  88bytes), ARGS(0) VARS(5) EXTERNS(0)
0x0016DA3D ID:2307(903h),  114Byte(s), CODE(  94bytes), ARGS(2) VARS(4) EXTERNS(0)
0x0016DAAF ID:2308(904h),   97Byte(s), CODE(  76bytes), ARGS(2) VARS(4) EXTERNS(1)
0x0016DB10 ID:2309(905h),   53Byte(s), CODE(  41bytes), ARGS(1) VARS(1) EXTERNS(0)
0x0016DB45 ID:2310(906h),   31Byte(s), CODE(  19bytes), ARGS(0) VARS(0) EXTERNS(0)
0x0016DB64 ID:2311(907h),   25Byte(s), CODE(  13bytes), ARGS(1) VARS(0) EXTERNS(0)
0x0016DB7D ID:2312(908h),   22Byte(s), CODE(  10bytes), ARGS(0) VARS(0) EXTERNS(0)
0x0016DB93 ID:2313(909h),   49Byte(s), CODE(  23bytes), ARGS(0) VARS(0) EXTERNS(0)
0x0016DBC4 ID:2314(90Ah),   79Byte(s), CODE(  53bytes), ARGS(0) VARS(0) EXTERNS(0)
0x0016DC13 ID:2315(90Bh),   39Byte(s), CODE(  27bytes), ARGS(1) VARS(1) EXTERNS(0)
0x0016DC3A ID:2316(90Ch),   39Byte(s), CODE(  27bytes), ARGS(1) VARS(1) EXTERNS(0)
0x0016DC61 ID:2317(90Dh),   95Byte(s), CODE(  72bytes), ARGS(0) VARS(5) EXTERNS(2)
0x0016DCC0 ID:2318(90Eh),   98Byte(s), CODE(  77bytes), ARGS(0) VARS(5) EXTERNS(1)
0x0016DD22 ID:2319(90Fh),   25Byte(s), CODE(  13bytes), ARGS(1) VARS(0) EXTERNS(0)
0x0016DD3B ID:2320(910h),   28Byte(s), CODE(  16bytes), ARGS(2) VARS(0) EXTERNS(0)
0x0016DD57 ID:2321(911h),   51Byte(s), CODE(  39bytes), ARGS(1) VARS(5) EXTERNS(0)
0x0016DD8A ID:2322(912h),   33Byte(s), CODE(  21bytes), ARGS(3) VARS(1) EXTERNS(0)
0x0016DDAB ID:2323(913h),   62Byte(s), CODE(  50bytes), ARGS(2) VARS(4) EXTERNS(0)
0x0016DDE9 ID:2324(914h),   80Byte(s), CODE(  66bytes), ARGS(2) VARS(1) EXTERNS(1)
0x0016DE39 ID:2325(915h),  142Byte(s), CODE( 126bytes), ARGS(2) VARS(5) EXTERNS(2)
0x0016DEC7 ID:2326(916h),   82Byte(s), CODE(  66bytes), ARGS(2) VARS(2) EXTERNS(2)
0x0016DF19 ID:2327(917h),  152Byte(s), CODE( 136bytes), ARGS(2) VARS(4) EXTERNS(2)
0x0016DFB1 ID:2328(918h),  152Byte(s), CODE( 136bytes), ARGS(2) VARS(4) EXTERNS(2)
0x0016E049 ID:2329(919h), 1336Byte(s), CODE(  84bytes), ARGS(0) VARS(2) EXTERNS(0)
0x0016E581 ID:2330(91Ah), 1076Byte(s), CODE(  53bytes), ARGS(0) VARS(2) EXTERNS(1)
0x0016E9B5 ID:2331(91Bh),  118Byte(s), CODE(  78bytes), ARGS(5) VARS(1) EXTERNS(0)
0x0016EA2B ID:2332(91Ch),   74Byte(s), CODE(  39bytes), ARGS(5) VARS(1) EXTERNS(0)
0x0016EA75 ID:2333(91Dh),  222Byte(s), CODE( 121bytes), ARGS(2) VARS(5) EXTERNS(2)
0x0016EB53 ID:2334(91Eh),  148Byte(s), CODE(  65bytes), ARGS(2) VARS(2) EXTERNS(0)
0x0016EBE7 ID:2335(91Fh),  232Byte(s), CODE(  48bytes), ARGS(2) VARS(2) EXTERNS(0)
0x0016ECCF ID:2336(920h),   61Byte(s), CODE(  15bytes), ARGS(0) VARS(1) EXTERNS(1)
0x0016ED0C ID:2337(921h),  303Byte(s), CODE( 189bytes), ARGS(1) VARS(12) EXTERNS(3)
0x0016EE3B ID:2338(922h),  137Byte(s), CODE( 123bytes), ARGS(4) VARS(7) EXTERNS(1)
0x0016EEC4 ID:2339(923h),  175Byte(s), CODE( 148bytes), ARGS(2) VARS(4) EXTERNS(1)
0x0016EF73 ID:2340(924h),  181Byte(s), CODE( 148bytes), ARGS(2) VARS(4) EXTERNS(1)
0x0016F028 ID:2341(925h),   69Byte(s), CODE(  57bytes), ARGS(1) VARS(2) EXTERNS(0)
0x0016F06D ID:2342(926h),  177Byte(s), CODE( 165bytes), ARGS(1) VARS(13) EXTERNS(0)
0x0016F11E ID:2343(927h),  571Byte(s), CODE( 209bytes), ARGS(1) VARS(7) EXTERNS(4)
0x0016F359 ID:2344(928h),  629Byte(s), CODE( 268bytes), ARGS(1) VARS(11) EXTERNS(4)
0x0016F5CE ID:2345(929h),  188Byte(s), CODE(  51bytes), ARGS(0) VARS(2) EXTERNS(3)
0x0016F68A ID:2346(92Ah),  116Byte(s), CODE( 104bytes), ARGS(2) VARS(3) EXTERNS(0)
0x0016F6FE ID:2347(92Bh),   48Byte(s), CODE(  36bytes), ARGS(1) VARS(4) EXTERNS(0)
0x0016F72E ID:2348(92Ch),   20Byte(s), CODE(   8bytes), ARGS(1) VARS(0) EXTERNS(0)
0x0016F742 ID:2349(92Dh),   24Byte(s), CODE(  12bytes), ARGS(1) VARS(0) EXTERNS(0)
0x0016F75A ID:2350(92Eh), 1018Byte(s), CODE( 521bytes), ARGS(1) VARS(4) EXTERNS(1)
0x0016FB54 ID:2351(92Fh),  777Byte(s), CODE( 373bytes), ARGS(1) VARS(4) EXTERNS(1)
0x0016FE5D ID:2352(930h),   33Byte(s), CODE(  21bytes), ARGS(2) VARS(1) EXTERNS(0)
0x0016FE7E ID:2353(931h),   49Byte(s), CODE(  37bytes), ARGS(5) VARS(1) EXTERNS(0)
0x0016FEAF ID:2354(932h),   37Byte(s), CODE(  25bytes), ARGS(1) VARS(0) EXTERNS(0)
0x0016FED4 ID:2355(933h),   51Byte(s), CODE(  37bytes), ARGS(3) VARS(1) EXTERNS(1)
0x0016FF07 ID:2356(934h),  101Byte(s), CODE(  89bytes), ARGS(1) VARS(6) EXTERNS(0)
0x0016FF6C ID:2357(935h),   71Byte(s), CODE(  59bytes), ARGS(2) VARS(4) EXTERNS(0)
0x0016FFB3 ID:2358(936h),   26Byte(s), CODE(  14bytes), ARGS(2) VARS(0) EXTERNS(0)
0x0016FFCD ID:2359(937h),   96Byte(s), CODE(  84bytes), ARGS(1) VARS(0) EXTERNS(0)
0x0017002D ID:2360(938h),   81Byte(s), CODE(  67bytes), ARGS(1) VARS(0) EXTERNS(1)
0x0017007E ID:2361(939h),   54Byte(s), CODE(  42bytes), ARGS(1) VARS(1) EXTERNS(0)
0x001700B4 ID:2362(93Ah),  364Byte(s), CODE( 350bytes), ARGS(2) VARS(11) EXTERNS(1)
0x00170220 ID:2363(93Bh),   90Byte(s), CODE(  78bytes), ARGS(4) VARS(3) EXTERNS(0)
0x0017027A ID:2364(93Ch),   59Byte(s), CODE(  47bytes), ARGS(2) VARS(4) EXTERNS(0)
0x001702B5 ID:2365(93Dh),  183Byte(s), CODE( 171bytes), ARGS(2) VARS(4) EXTERNS(0)
0x0017036C ID:2366(93Eh),   62Byte(s), CODE(  48bytes), ARGS(0) VARS(2) EXTERNS(1)
0x001703AA ID:2367(93Fh),   53Byte(s), CODE(  39bytes), ARGS(2) VARS(1) EXTERNS(1)
0x001703DF ID:2368(940h),   39Byte(s), CODE(  25bytes), ARGS(1) VARS(0) EXTERNS(1)
0x00170406 ID:2369(941h),   39Byte(s), CODE(  25bytes), ARGS(1) VARS(0) EXTERNS(1)
0x0017042D ID:2370(942h),  182Byte(s), CODE( 162bytes), ARGS(2) VARS(4) EXTERNS(1)
0x001704E3 ID:2371(943h),   54Byte(s), CODE(  42bytes), ARGS(1) VARS(1) EXTERNS(0)
0x00170519 ID:2372(944h),   64Byte(s), CODE(  52bytes), ARGS(1) VARS(1) EXTERNS(0)
0x00170559 ID:2373(945h),   50Byte(s), CODE(  38bytes), ARGS(1) VARS(2) EXTERNS(0)
0x0017058B ID:2374(946h),  696Byte(s), CODE( 354bytes), ARGS(0) VARS(13) EXTERNS(4)
0x00170843 ID:2375(947h),  799Byte(s), CODE( 318bytes), ARGS(0) VARS(15) EXTERNS(2)
0x00170B62 ID:2376(948h),  725Byte(s), CODE( 224bytes), ARGS(0) VARS(9) EXTERNS(1)
0x00170E37 ID:2377(949h),  763Byte(s), CODE( 439bytes), ARGS(0) VARS(15) EXTERNS(5)
0x00171132 ID:2378(94Ah),  782Byte(s), CODE( 437bytes), ARGS(0) VARS(15) EXTERNS(5)
0x00171440 ID:2379(94Bh), 1097Byte(s), CODE( 677bytes), ARGS(2) VARS(12) EXTERNS(3)
0x00171889 ID:2380(94Ch), 1257Byte(s), CODE( 604bytes), ARGS(0) VARS(10) EXTERNS(3)
0x00171D72 ID:2381(94Dh),  770Byte(s), CODE( 336bytes), ARGS(0) VARS(13) EXTERNS(4)
0x00172074 ID:2382(94Eh),  658Byte(s), CODE( 287bytes), ARGS(0) VARS(13) EXTERNS(4)
0x00172306 ID:2383(94Fh),  957Byte(s), CODE( 338bytes), ARGS(2) VARS(12) EXTERNS(5)
0x001726C3 ID:2384(950h), 1555Byte(s), CODE( 455bytes), ARGS(2) VARS(17) EXTERNS(5)
0x00172CD6 ID:2385(951h), 1151Byte(s), CODE( 481bytes), ARGS(0) VARS(14) EXTERNS(5)
0x00173155 ID:2386(952h),  610Byte(s), CODE( 314bytes), ARGS(0) VARS(13) EXTERNS(4)
0x001733B7 ID:2387(953h),  801Byte(s), CODE( 422bytes), ARGS(0) VARS(13) EXTERNS(4)


SCHEDULE.DAT loading...
  0: 00000204   0 -   3, (0 SLEEP R25 X232 Y68) (3 SIT R25 X232 Y87) (4 LOITER R26 X22 Y62) (5 LOITER R25 X230 Y75) 
  1: 00000214   4 -   8, (0 SLEEP R99 X199 Y86) (2 LOITER R99 X202 Y87) (4 EAT_AT_INN R100 X38 Y183) (5 LOITER R111 X197 Y3) (6 LOITER R99 X200 Y87) 
  2: 00000228   9 -  11, (0 SLEEP R63 X187 Y83) (3 SIT R63 X115 Y103) (6 EAT_AT_INN R63 X120 Y83) 
  3: 00000234  12 -  15, (3 LOITER R121 X11 Y39) (4 EAT_AT_INN R121 X12 Y40) (6 PATROL R121 X6 Y32) (0 SLEEP R120 X232 Y20) 
  4: 00000244  16 -  22, (0 SLEEP R66 X4 Y71) (2 LOITER R66 X6 Y74) (3 LOITER R66 X35 Y70) (4 SIT R66 X20 Y68) (5 LOITER R66 X22 Y56) (6 EAT_AT_INN R66 X14 Y3) (7 LOITER R66 X9 Y74) 
  5: 00000260  23 -  23, (0 LOITER R28 X10 Y58) 
  6: 00000264  24 -  26, (0 SLEEP R63 X9 Y103) (2 DUAL R62 X245 Y89) (7 EAT_AT_INN R63 X128 Y91) 
  7: 00000270  27 -  29, (0 SLEEP R18 X91 Y104) (2 LOITER R18 X113 Y87) (7 EAT_AT_INN R18 X9 Y169) 
  8: 0000027C  30 -  34, (0 SLEEP R92 X106 Y248) (2 LOITER R92 X86 Y218) (4 LOITER R92 X87 Y199) (6 EAT_AT_INN R103 X232 Y130) (7 PATROL R92 X104 Y247) 
  9: 00000290  35 -  39, (2 WANDER R25 X167 Y92) (4 WANDER R25 X135 Y51) (7 SLEEP R25 X152 Y103) (6 EAT R25 X150 Y101) (5 SIT R25 X105 Y99) 
 10: 000002A4  40 -  42, (2 TEND_SHOP R100 X55 Y121) (6 EAT_AT_INN R100 X38 Y192) (7 SLEEP R100 X6 Y120) 
 11: 000002B0  43 -  47, (4 EAT R99 X217 Y179) (5 SIT R99 X215 Y159) (7 EAT_AT_INN R100 X38 Y183) (0 SLEEP R100 X7 Y216) (2 SIT R99 X212 Y148) 
 12: 000002C4  48 -  50, (7 VERT_PACE R100 X70 Y167) (2 SLEEP R100 X25 Y73) (6 EAT_AT_INN R100 X39 Y200) 
 13: 000002D0  51 -  53, (2 VERT_PACE R100 X70 Y167) (0 SLEEP R111 X230 Y5) (7 SIT R100 X3 Y166) 
 14: 000002DC  54 -  54, (0 LOITER R58 X56 Y72) 
 15: 000002E0  55 -  60, (0 SLEEP R100 X6 Y150) (4 EAT R100 X6 Y180) (5 PATROL R100 X5 Y177) (6 EAT R100 X6 Y180) (7 PREACH R99 X243 Y167) (2 PATROL R100 X5 Y179) 
 16: 000002F8  61 -  64, (0 SLEEP R99 X230 Y231) (2 PATROL R99 X182 Y210) (4 EAT R99 X182 Y210) (5 PATROL R99 X182 Y210) 
 17: 00000308  65 -  68, (7 SIT R99 X252 Y167) (2 TEND_SHOP R99 X182 Y132) (6 EAT_AT_INN R100 X36 Y190) (0 SLEEP R99 X213 Y235) 
 18: 00000318  69 -  70, (1 SLEEP R100 X23 Y233) (2 WAITER R100 X46 Y207) 
 19: 00000320  71 -  73, (7 SLEEP R100 X6 Y87) (2 TEND_SHOP R99 X225 Y103) (6 EAT_AT_INN R100 X39 Y177) 
 20: 0000032C  74 -  76, (7 SLEEP R100 X39 Y119) (2 DESK_WORK R100 X26 Y119) (6 EAT R100 X37 Y121) 
 21: 00000338  77 -  80, (0 SLEEP R100 X35 Y85) (3 WANDER R99 X248 Y122) (5 WANDER R99 X200 Y118) (7 SIT R99 X255 Y168) 
 22: 00000348  81 -  87, (2 SIT R51 X167 Y118) (6 EAT R51 X185 Y113) (7 LOITER R51 X169 Y155) (5 SIT R51 X196 Y171) (3 PATROL R51 X168 Y145) (4 SIT R51 X167 Y118) (0 SLEEP R51 X141 Y118) 
 23: 00000364  88 -  92, (2 LOITER R51 X172 Y160) (6 EAT R51 X183 Y114) (7 SLEEP R51 X154 Y132) (3 LOITER R51 X154 Y132) (4 LOITER R51 X162 Y153) 
 24: 00000378  93 -  96, (0 SLEEP R51 X137 Y177) (2 DANCE R51 X165 Y180) (6 EAT R51 X190 Y117) (7 DANCE R51 X167 Y182) 
 25: 00000388  97 - 101, (0 SLEEP R63 X72 Y52) (4 EAT R63 X69 Y57) (5 LOITER R63 X55 Y41) (7 PREACH R63 X55 Y35) (2 LOITER R63 X55 Y48) 
 26: 0000039C 102 - 104, (0 SLEEP R52 X27 Y119) (7 SIT R63 X138 Y105) (3 TEND_SHOP R63 X43 Y8) 
 27: 000003A8 105 - 107, (0 SLEEP R62 X230 Y137) (3 PATROL R63 X65 Y6) (7 SIT R63 X133 Y100) 
 28: 000003B4 108 - 110, (0 SLEEP R62 X232 Y152) (3 PATROL R51 X55 Y253) (7 SIT R63 X133 Y106) 
 29: 000003C0 111 - 113, (0 SLEEP R63 X177 Y86) (3 PATROL R63 X45 Y8) (7 SIT R63 X132 Y101) 
 30: 000003CC 114 - 118, (2 TEND_SHOP R51 X184 Y132) (6 SLEEP R51 X180 Y131) (3 KID_GAMES R51 X58 Y220) (4 TEND_SHOP R51 X184 Y132) (5 KID_GAMES R51 X58 Y220) 
 31: 000003E0 119 - 124, (2 TEND_SHOP R51 X189 Y132) (6 EAT R52 X4 Y132) (7 SLEEP R52 X40 Y131) (3 KID_GAMES R51 X74 Y222) (4 TEND_SHOP R51 X190 Y132) (5 KID_GAMES R51 X74 Y222) 
 32: 000003F8 125 - 129, (2 TEND_SHOP R51 X192 Y132) (6 SLEEP R51 X189 Y132) (3 KID_GAMES R51 X62 Y220) (4 TEND_SHOP R51 X194 Y132) (5 KID_GAMES R51 X62 Y220) 
 33: 0000040C 130 - 132, (2 TEND_SHOP R51 X191 Y129) (7 SIT R63 X53 Y49) (0 SLEEP R51 X196 Y131) 
 34: 00000418 133 - 136, (0 SLEEP R63 X43 Y133) (2 TEND_SHOP R63 X42 Y149) (4 DESK_WORK R63 X34 Y147) (5 TEND_SHOP R63 X44 Y149) 
 35: 00000428 137 - 139, (0 SLEEP R63 X10 Y37) (3 PATROL R62 X227 Y47) (7 SIT R63 X4 Y39) 
 36: 00000434 140 - 141, (1 SLEEP R63 X228 Y84) (3 WAITER R63 X140 Y87) 
 37: 0000043C 142 - 144, (0 SLEEP R63 X41 Y197) (3 EAT_AT_INN R63 X119 Y83) (4 TEND_SHOP R63 X57 Y167) 
 38: 00000448 145 - 147, (0 SLEEP R62 X232 Y211) (3 SIT R51 X120 Y244) (7 SIT R63 X125 Y102) 
 39: 00000454 148 - 151, (0 SLEEP R52 X27 Y167) (3 SIT R51 X126 Y244) (6 EAT R52 X5 Y163) (7 SIT R63 X117 Y104) 
 40: 00000464 152 - 159, (1 SLEEP R52 X27 Y71) (0 LOITER R52 X25 Y70) (2 EAT R52 X4 Y69) (3 TEND_SHOP R63 X120 Y43) (5 TEND_SHOP R63 X103 Y39) (6 EAT_AT_INN R63 X138 Y84) (7 SIT R63 X48 Y42) (4 TEND_SHOP R63 X147 Y38) 
 41: 00000484 160 - 164, (0 SLEEP R52 X3 Y249) (2 LOITER R52 X6 Y251) (3 DESK_WORK R63 X202 Y4) (6 EAT_AT_INN R63 X130 Y90) (7 LOITER R52 X26 Y248) 
 42: 00000498 165 - 170, (2 EAT R52 X4 Y170) (3 DESK_WORK R63 X202 Y17) (6 EAT R52 X4 Y170) (7 SIT R63 X52 Y43) (0 LOITER R52 X21 Y67) (1 SLEEP R52 X24 Y70) 
 43: 000004B0 171 - 173, (0 SLEEP R63 X7 Y149) (7 EAT_AT_INN R63 X120 Y91) (2 TEND_SHOP R51 X67 Y224) 
 44: 000004BC 174 - 176, (0 SLEEP R63 X4 Y162) (2 LOITER R51 X63 Y199) (7 SIT R63 X56 Y47) 
 45: 000004C8 177 - 180, (0 SLEEP R52 X11 Y245) (2 TEND_SHOP R63 X43 Y103) (4 TEND_SHOP R63 X63 Y102) (6 TEND_SHOP R63 X42 Y102) 
 46: 000004D8 181 - 182, (1 SLEEP R63 X244 Y88) (3 WAITER R63 X146 Y87) 
 47: 000004E0 183 - 183, (0 LOITER R58 X55 Y67) 
 48: 000004E4 184 - 185, (7 SLEEP R63 X68 Y203) (2 TEND_SHOP R63 X57 Y135) 
 49: 000004EC 186 - 188, (7 SLEEP R63 X56 Y246) (2 EAT R63 X34 Y249) (3 TEND_SHOP R63 X50 Y229) 
 50: 000004F8 189 - 191, (2 EAT R63 X40 Y244) (3 TEND_SHOP R63 X48 Y235) (7 SLEEP R63 X48 Y246) 
 51: 00000504 192 - 194, (0 SLEEP R52 X5 Y215) (2 BAKE R63 X103 Y133) (7 EAT_AT_INN R63 X113 Y84) 
 52: 00000510 195 - 198, (0 SLEEP R62 X228 Y194) (6 EAT_AT_INN R63 X119 Y83) (7 SIT R63 X53 Y46) (2 SEW R63 X116 Y150) 
 53: 00000520 199 - 202, (0 SLEEP R62 X232 Y169) (6 EAT_AT_INN R63 X130 Y83) (7 STAND R63 X128 Y101) (2 TEND_SHOP R63 X110 Y166) 
 54: 00000530 203 - 206, (0 SLEEP R63 X9 Y180) (6 EAT_AT_INN R63 X128 Y91) (7 SIT R63 X54 Y49) (2 TEND_SHOP R63 X111 Y181) 
 55: 00000540 207 - 210, (0 SLEEP R63 X7 Y197) (2 DESK_WORK R63 X116 Y247) (3 TEND_SHOP R63 X102 Y248) (7 EAT_AT_INN R63 X113 Y91) 
 56: 00000550 211 - 215, (0 SLEEP R63 X182 Y181) (2 TEND_SHOP R63 X172 Y202) (3 TEND_SHOP R63 X168 Y187) (6 EAT_AT_INN R63 X128 Y83) (7 LOITER R63 X193 Y176) 
 57: 00000564 216 - 218, (0 SLEEP R63 X7 Y218) (7 SIT R63 X58 Y45) (2 TEND_SHOP R63 X66 Y210) 
 58: 00000570 219 - 222, (0 SLEEP R63 X244 Y35) (7 SIT R63 X53 Y43) (6 EAT_AT_INN R63 X138 Y91) (2 TEND_SHOP R63 X116 Y198) 
 59: 00000580 223 - 227, (0 SLEEP R64 X57 Y30) (2 FARM R52 X60 Y247) (4 FARM R52 X70 Y224) (6 EAT_AT_INN R63 X120 Y91) (7 SIT R63 X121 Y91) 
 60: 00000594 228 - 232, (0 SLEEP R64 X149 Y89) (2 FARM R64 X109 Y27) (4 LOITER R64 X150 Y105) (6 EAT_AT_INN R63 X113 Y91) (7 LOITER R64 X154 Y86) 
 61: 000005A8 233 - 236, (0 SLEEP R51 X184 Y249) (2 WANDER R63 X168 Y2) (4 WANDER R63 X87 Y25) (6 WANDER R63 X86 Y117) 
 62: 000005B8 237 - 241, (0 SLEEP R62 X228 Y183) (5 WANDER R63 X84 Y119) (6 WANDER R63 X92 Y25) (7 SIT R63 X58 Y45) (2 WANDER R62 X246 Y171) 
 63: 000005CC 242 - 245, (2 DUAL R51 X199 Y184) (6 EAT R51 X183 Y119) (7 DUAL R51 X198 Y185) (0 SLEEP R51 X183 Y184) 
 64: 000005DC 246 - 250, (2 STAND R51 X170 Y124) (6 LOITER R64 X22 Y71) (7 SLEEP R64 X27 Y86) (3 LOITER R51 X170 Y184) (4 LOITER R51 X174 Y154) 
 65: 000005F0 251 - 256, (2 TEND_SHOP R51 X185 Y133) (6 TEND_SHOP R51 X189 Y133) (0 WANDER R51 X159 Y153) (3 KID_GAMES R51 X63 Y218) (4 TEND_SHOP R51 X185 Y133) (5 KID_GAMES R51 X63 Y218) 
 66: 00000608 257 - 258, (2 BAKE R51 X200 Y119) (7 SLEEP R51 X135 Y169) 
 67: 00000610 259 - 261, (2 LOITER R51 X199 Y119) (6 LOITER R51 X184 Y114) (7 SLEEP R51 X135 Y163) 
 68: 0000061C 262 - 261, 
 69: 0000061C 262 - 264, (2 SIT R51 X203 Y170) (6 EAT R52 X10 Y139) (7 SLEEP R52 X19 Y118) 
 70: 00000628 265 - 267, (2 STAND R51 X202 Y162) (6 LOITER R64 X23 Y73) (7 SLEEP R64 X19 Y86) 
 71: 00000634 268 - 272, (0 SLEEP R51 X199 Y153) (2 WANDER R51 X188 Y147) (4 WANDER R51 X145 Y145) (5 EAT R51 X182 Y123) (6 LOITER R51 X199 Y153) 
 72: 00000648 273 - 277, (0 SLEEP R51 X135 Y134) (2 LOITER R51 X145 Y121) (3 WANDER R51 X144 Y141) (5 WANDER R51 X187 Y142) (7 LOITER R51 X144 Y121) 
 73: 0000065C 278 - 280, (0 SLEEP R54 X89 Y199) (2 LAB R54 X102 Y231) (7 LOITER R54 X86 Y214) 
 74: 00000668 281 - 283, (2 LOITER R65 X181 Y104) (7 EAT R54 X9 Y215) (0 SLEEP R54 X7 Y216) 
 75: 00000674 284 - 287, (0 SLEEP R66 X130 Y6) (2 DUAL R54 X39 Y211) (6 EAT_AT_INN R66 X25 Y2) (7 LOITER R65 X186 Y61) 
 76: 00000684 288 - 293, (0 SLEEP R66 X11 Y70) (2 LOITER R66 X19 Y75) (3 DESK_WORK R66 X89 Y3) (5 LOITER R66 X91 Y18) (6 EAT_AT_INN R66 X14 Y11) (7 SIT R66 X4 Y75) 
 77: 0000069C 294 - 297, (0 SLEEP R66 X139 Y5) (2 SIT R66 X104 Y76) (6 EAT_AT_INN R66 X24 Y11) (7 LOITER R65 X189 Y56) 
 78: 000006AC 298 - 301, (1 SLEEP R54 X11 Y246) (3 LOITER R54 X11 Y248) (5 WAITER R66 X1 Y6) (4 EAT R66 X2 Y3) 
 79: 000006BC 302 - 308, (6 EAT_AT_INN R66 X18 Y1) (7 LOITER R54 X3 Y248) (0 LOITER R66 X14 Y1) (3 LOITER R66 X36 Y2) (5 LOITER R66 X2 Y2) (1 SLEEP R54 X3 Y246) (4 EAT_AT_INN R66 X2 Y10) 
 80: 000006D8 309 - 314, (0 SIT R30 X190 Y3) (1 SLEEP R17 X218 Y87) (3 LOITER R17 X213 Y115) (5 LOITER R17 X215 Y101) (6 EAT_AT_INN R18 X7 Y172) (7 PREACH R17 X202 Y103) 
 81: 000006F0 315 - 319, (0 SIT R30 X191 Y9) (1 SLEEP R17 X216 Y59) (3 SIT R30 X217 Y5) (6 EAT_AT_INN R18 X14 Y169) (7 SIT R17 X204 Y105) 
 82: 00000704 320 - 322, (0 SLEEP R30 X241 Y6) (2 LOITER R30 X242 Y7) (3 SIT R30 X243 Y5) 
 83: 00000710 323 - 324, (0 SLEEP R18 X237 Y247) (2 LOITER R18 X239 Y249) 
 84: 00000718 325 - 329, (0 SLEEP R18 X57 Y92) (2 TEND_SHOP R18 X58 Y113) (5 EAT_AT_INN R18 X17 Y161) (6 SIT R18 X57 Y117) (7 LOITER R18 X55 Y92) 
 85: 0000072C 330 - 335, (0 SLEEP R18 X12 Y135) (2 TEND_SHOP R18 X36 Y132) (5 SIT R18 X36 Y132) (6 LOITER R18 X22 Y120) (7 EAT_AT_INN R18 X25 Y165) (3 LOITER R18 X23 Y104) 
 86: 00000744 336 - 339, (0 SLEEP R17 X185 Y225) (2 BLACKSMITH R17 X176 Y214) (6 EAT_AT_INN R17 X242 Y165) (7 LOITER R17 X180 Y213) 
 87: 00000754 340 - 345, (0 SLEEP R18 X12 Y72) (2 TEND_SHOP R18 X33 Y70) (3 SIT R18 X37 Y68) (4 LOITER R18 X23 Y82) (6 LOITER R18 X30 Y74) (7 EAT_AT_INN R18 X9 Y165) 
 88: 0000076C 346 - 351, (0 SLEEP R31 X41 Y151) (2 WANDER R31 X54 Y126) (5 EAT_AT_INN R17 X253 Y171) (6 WANDER R31 X18 Y128) (3 WANDER R31 X20 Y117) (7 LOITER R31 X42 Y151) 
 89: 00000784 352 - 357, (7 SIT R17 X201 Y106) (0 SLEEP R17 X184 Y168) (2 LOITER R17 X175 Y179) (4 TEND_SHOP R17 X123 Y247) (3 TEND_SHOP R17 X131 Y248) (6 EAT_AT_INN R17 X248 Y170) 
 90: 0000079C 358 - 362, (0 SLEEP R17 X231 Y8) (3 DESK_WORK R18 X25 Y5) (4 EAT_AT_INN R18 X26 Y165) (5 DESK_WORK R18 X35 Y21) (7 SIT R17 X211 Y104) 
 91: 000007B0 363 - 364, (0 SLEEP R17 X230 Y180) (2 WAITER R18 X3 Y172) 
 92: 000007B8 365 - 368, (0 SLEEP R18 X119 Y233) (2 LOITER R18 X122 Y216) (6 EAT_AT_INN R18 X1 Y165) (7 SIT R17 X205 Y102) 
 93: 000007C8 369 - 371, (0 SLEEP R18 X105 Y56) (2 DUAL R18 X94 Y39) (7 EAT_AT_INN R17 X247 Y165) 
 94: 000007D4 372 - 375, (0 SLEEP R18 X104 Y23) (2 DUAL R18 X102 Y38) (4 EAT_AT_INN R18 X8 Y164) (5 DUAL R18 X103 Y38) 
 95: 000007E4 376 - 377, (0 SLEEP R30 X249 Y10) (2 LOITER R31 X2 Y5) 
 96: 000007EC 378 - 382, (7 SIT R17 X204 Y105) (0 SLEEP R30 X207 Y40) (2 MINER R30 X59 Y55) (4 SIT R30 X76 Y65) (5 MINER R30 X58 Y54) 
 97: 00000800 383 - 385, (0 LOITER R28 X19 Y50) (3 LOITER R27 X255 Y34) (6 LOITER R28 X20 Y14) 
 98: 0000080C 386 - 386, (0 MINER R30 X62 Y87) 
 99: 00000810 387 - 388, (0 LOITER R27 X241 Y80) (4 LOITER R28 X26 Y85) 
100: 00000818 389 - 391, (0 LOITER R28 X32 Y7) (3 LOITER R28 X31 Y0) (6 LOITER R28 X20 Y8) 
101: 00000824 392 - 396, (0 SLEEP R13 X104 Y201) (2 DANCE R13 X119 Y210) (7 HOUND R13 X118 Y199) (4 THIEF R13 X118 Y199) (6 PATROL R13 X118 Y210) 
102: 00000838 397 - 400, (2 LOITER R38 X7 Y64) (4 LOITER R38 X16 Y72) (6 LOITER R38 X6 Y74) (7 SLEEP R38 X152 Y8) 
103: 00000848 401 - 404, (7 SLEEP R26 X54 Y215) (3 DUAL R26 X80 Y242) (6 EAT R26 X58 Y232) (2 WANDER R26 X105 Y225) 
104: 00000858 405 - 408, (0 SLEEP R13 X165 Y6) (3 DESK_WORK R13 X131 Y51) (6 EAT R13 X170 Y5) (7 LOITER R13 X166 Y6) 
105: 00000868 409 - 413, (7 SLEEP R12 X219 Y39) (1 LOITER R12 X241 Y6) (3 LOITER R0 X213 Y243) (4 EAT R12 X212 Y36) (5 LOITER R12 X223 Y5) 
106: 0000087C 414 - 414, (0 LOITER R46 X132 Y245) 
107: 00000880 415 - 418, (7 SLEEP R12 X247 Y169) (3 TEND_SHOP R13 X8 Y150) (6 EAT R12 X249 Y149) (2 STAND R0 X235 Y236) 
108: 00000890 419 - 419, (0 LOITER R38 X34 Y183) 
109: 00000894 420 - 420, (0 LOITER R38 X222 Y131) 
110: 00000898 421 - 422, (7 SLEEP R13 X137 Y36) (3 STAND R13 X138 Y36) 
111: 000008A0 423 - 424, (7 SLEEP R13 X137 Y43) (3 STAND R13 X137 Y42) 
112: 000008A8 425 - 426, (0 LOITER R26 X25 Y55) (3 LOITER R26 X22 Y71) 
113: 000008B0 427 - 432, (3 LOITER R13 X71 Y123) (7 SLEEP R13 X75 Y42) (2 LOITER R13 X73 Y121) (4 LOITER R13 X53 Y48) (5 LOITER R13 X65 Y36) (6 EAT R13 X69 Y39) 
114: 000008C8 433 - 436, (7 SLEEP R26 X42 Y135) (2 LOITER R26 X49 Y164) (3 TEND_SHOP R26 X48 Y153) (6 LOITER R26 X37 Y163) 
115: 000008D8 437 - 441, (2 WANDER R25 X224 Y206) (5 WANDER R25 X223 Y201) (4 EAT R25 X194 Y182) (6 EAT R25 X195 Y182) (7 SLEEP R25 X183 Y182) 
116: 000008EC 442 - 447, (0 SLEEP R13 X155 Y39) (4 LOITER R13 X151 Y41) (5 SIT R13 X148 Y37) (6 EAT R13 X148 Y35) (7 LOITER R13 X155 Y41) (2 SIT R13 X147 Y36) 
117: 00000904 448 - 450, (7 WAITER R83 X27 Y111) (0 SLEEP R70 X103 Y232) (3 SEW R70 X121 Y227) 
118: 00000910 451 - 456, (0 SLEEP R109 X217 Y167) (3 TEND_SHOP R109 X208 Y214) (4 DUAL R109 X168 Y231) (5 TEND_SHOP R109 X203 Y214) (7 EAT_AT_INN R120 X249 Y38) (2 TEND_SHOP R109 X201 Y201) 
119: 00000928 457 - 462, (0 SLEEP R110 X3 Y167) (3 SIT R109 X248 Y170) (4 DUAL R109 X171 Y254) (5 SIT R109 X249 Y170) (6 EAT_AT_INN R121 X1 Y43) (7 LOITER R121 X5 Y33) 
120: 00000940 463 - 468, (0 SLEEP R109 X133 Y231) (2 TEND_SHOP R109 X146 Y244) (3 SEW R109 X152 Y233) (4 DUAL R121 X170 Y1) (5 TEND_SHOP R109 X139 Y246) (7 EAT_AT_INN R121 X8 Y33) 
121: 00000958 469 - 471, (0 SLEEP R121 X170 Y23) (3 SIT R121 X24 Y27) (6 LOITER R121 X23 Y32) 
122: 00000964 472 - 474, (0 SLEEP R121 X183 Y20) (3 WAITER R121 X18 Y27) (2 LOITER R121 X12 Y22) 
123: 00000970 475 - 476, (0 SLEEP R108 X229 Y246) (2 LOITER R108 X235 Y244) 
124: 00000978 477 - 480, (0 SLEEP R109 X23 Y244) (3 EAT_AT_INN R121 X17 Y33) (4 DUAL R109 X170 Y227) (5 LOITER R109 X212 Y213) 
125: 00000988 481 - 484, (0 SLEEP R109 X37 Y231) (3 EAT_AT_INN R120 X250 Y39) (4 DUAL R109 X145 Y205) (5 LOITER R109 X207 Y217) 
126: 00000998 485 - 488, (0 SLEEP R109 X58 Y247) (3 EAT_AT_INN R120 X247 Y33) (4 DUAL R109 X150 Y204) (5 LOITER R109 X237 Y207) 
127: 000009A8 489 - 489, (0 TALK R126 X198 Y248) 
128: 000009AC 490 - 495, (0 SLEEP R92 X199 Y70) (3 TEND_SHOP R92 X199 Y71) (6 EAT_AT_INN R103 X242 Y132) (7 LOITER R103 X239 Y129) (4 TEND_SHOP R92 X185 Y71) (2 TEND_SHOP R92 X185 Y71) 
129: 000009C4 496 - 497, (0 SLEEP R103 X247 Y166) (2 WAITER R103 X243 Y129) 
130: 000009CC 498 - 502, (0 SLEEP R103 X241 Y167) (2 EAT_AT_INN R103 X243 Y138) (3 DESK_WORK R104 X89 Y114) (6 EAT_AT_INN R103 X240 Y138) (7 LOITER R103 X236 Y140) 
131: 000009E0 503 - 508, (0 SLEEP R104 X105 Y163) (3 WANDER R104 X121 Y147) (4 WANDER R104 X120 Y76) (5 WANDER R104 X120 Y228) (6 EAT R104 X103 Y163) (7 LOITER R104 X105 Y169) 
132: 000009F8 509 - 513, (0 SLEEP R104 X88 Y199) (2 WANDER R104 X119 Y193) (4 WANDER R104 X119 Y42) (6 EAT R104 X89 Y199) (7 LOITER R92 X107 Y244) 
133: 00000A0C 514 - 519, (1 SLEEP R116 X215 Y38) (4 LOITER R103 X236 Y139) (5 WANDER R116 X196 Y44) (6 WANDER R104 X135 Y234) (7 WANDER R104 X118 Y77) (0 WANDER R92 X154 Y220) 
134: 00000A24 520 - 525, (1 SLEEP R116 X209 Y38) (4 LOITER R103 X229 Y130) (5 WANDER R116 X194 Y42) (6 WANDER R104 X133 Y236) (7 WANDER R104 X119 Y84) (0 WANDER R92 X148 Y220) 
135: 00000A3C 526 - 531, (1 SLEEP R116 X220 Y38) (4 LOITER R103 X226 Y139) (5 WANDER R116 X199 Y44) (6 WANDER R104 X130 Y235) (7 WANDER R104 X122 Y147) (0 WANDER R92 X152 Y221) 
136: 00000A54 532 - 535, (0 SLEEP R116 X233 Y103) (6 EAT_AT_INN R103 X232 Y131) (7 LOITER R103 X235 Y129) (2 TEND_SHOP R116 X218 Y103) 
137: 00000A64 536 - 536, (0 LOITER R138 X193 Y66) 
138: 00000A68 537 - 536, 
139: 00000A68 537 - 541, (0 SLEEP R60 X172 Y112) (3 LOITER R73 X113 Y118) (4 LOITER R73 X124 Y103) (1 SIT R73 X116 Y102) (6 SIT R73 X116 Y102) 
140: 00000A7C 542 - 546, (3 LOITER R60 X169 Y85) (0 SLEEP R60 X168 Y107) (1 SIT R60 X162 Y97) (5 PATROL R60 X159 Y69) (7 PATROL R60 X167 Y99) 
141: 00000A90 547 - 547, (2 PATROL R72 X233 Y52) 
142: 00000A94 548 - 552, (3 WANDER R73 X66 Y108) (0 SLEEP R60 X178 Y107) (5 LOITER R73 X41 Y87) (6 SIT R73 X40 Y92) (1 SIT R73 X35 Y83) 
143: 00000AA8 553 - 556, (0 SLEEP R60 X174 Y104) (1 SIT R60 X173 Y97) (3 LOITER R60 X168 Y108) (5 SIT R60 X173 Y97) 
144: 00000AB8 557 - 564, (4 LOITER R73 X138 Y103) (0 SLEEP R60 X161 Y111) (1 LOITER R73 X124 Y99) (2 LOITER R73 X131 Y112) (6 LOITER R73 X116 Y117) (3 LOITER R73 X124 Y104) (5 LOITER R73 X116 Y104) (7 TEND_SHOP R73 X152 Y101) 
145: 00000AD8 565 - 568, (0 SLEEP R60 X162 Y104) (3 WANDER R73 X135 Y106) (4 SIT R73 X121 Y98) (1 SIT R73 X121 Y98) 
146: 00000AE8 569 - 572, (0 SLEEP R60 X156 Y107) (1 STAND R73 X33 Y17) (4 SIT R73 X35 Y18) (6 STAND R73 X33 Y17) 
147: 00000AF8 573 - 572, 
148: 00000AF8 573 - 573, (0 LOITER R22 X136 Y57) 
149: 00000AFC 574 - 574, (0 SLEEP R70 X180 Y107) 
150: 00000B00 575 - 575, (0 DANCE R10 X247 Y212) 
151: 00000B04 576 - 579, (7 SLEEP R82 X151 Y6) (2 LOITER R82 X148 Y4) (3 DESK_WORK R82 X143 Y5) (6 EAT R82 X151 Y14) 
152: 00000B14 580 - 584, (0 SLEEP R82 X114 Y18) (3 LOITER R82 X122 Y10) (5 LOITER R82 X130 Y18) (6 LOITER R82 X130 Y36) (7 EAT R82 X120 Y10) 
153: 00000B28 585 - 585, (0 TEND_SHOP R78 X14 Y230) 
154: 00000B2C 586 - 588, (7 SLEEP R82 X148 Y199) (2 FARM R82 X174 Y217) (6 EAT R82 X154 Y218) 
155: 00000B38 589 - 593, (0 SLEEP R71 X8 Y216) (2 LOITER R70 X200 Y219) (4 LOITER R70 X194 Y207) (6 EAT R71 X7 Y216) (7 SIT R70 X213 Y207) 
156: 00000B4C 594 - 597, (2 FARM R82 X174 Y217) (6 EAT_AT_INN R83 X18 Y118) (7 SIT R70 X213 Y204) (0 SLEEP R82 X155 Y198) 
157: 00000B5C 598 - 600, (2 FARM R82 X189 Y213) (6 EAT R82 X133 Y132) (7 SLEEP R82 X135 Y138) 
158: 00000B68 601 - 603, (7 SLEEP R70 X89 Y182) (2 EAT R70 X92 Y194) (3 DESK_WORK R82 X119 Y31) 
159: 00000B74 604 - 605, (1 SLEEP R70 X82 Y181) (2 LOITER R70 X95 Y183) 
160: 00000B7C 606 - 609, (0 SLEEP R94 X198 Y37) (3 LOITER R94 X176 Y48) (6 EAT_AT_INN R83 X32 Y117) (7 SIT R83 X32 Y117) 
161: 00000B8C 610 - 613, (7 SLEEP R82 X183 Y101) (2 LOITER R82 X184 Y89) (4 SIT R82 X165 Y84) (6 EAT R82 X181 Y98) 
162: 00000B9C 614 - 617, (1 SLEEP R83 X36 Y87) (4 WAITER R83 X27 Y110) (0 LOITER R83 X36 Y103) (7 SIT R70 X214 Y203) 
163: 00000BAC 618 - 623, (2 WANDER R82 X162 Y135) (4 EAT_AT_INN R83 X32 Y112) (5 SIT R83 X32 Y112) (6 EAT_AT_INN R83 X32 Y112) (7 SIT R83 X32 Y112) (0 SLEEP R82 X180 Y90) 
164: 00000BC4 624 - 624, (0 LOITER R82 X175 Y23) 
165: 00000BC8 625 - 628, (0 SLEEP R75 X153 Y168) (2 TEND_SHOP R75 X136 Y182) (6 EAT_AT_INN R87 X208 Y23) (7 LOITER R87 X213 Y42) 
166: 00000BD8 629 - 629, (0 TEND_SHOP R75 X71 Y193) 
167: 00000BDC 630 - 633, (0 SLEEP R75 X52 Y200) (6 LOITER R75 X67 Y184) (7 LOITER R75 X65 Y169) (2 LOITER R75 X63 Y198) 
168: 00000BEC 634 - 637, (0 SLEEP R75 X54 Y166) (4 EAT R75 X57 Y176) (5 LOITER R75 X53 Y167) (2 LOITER R75 X53 Y165) 
169: 00000BFC 638 - 641, (0 SLEEP R75 X75 Y166) (3 LOITER R75 X69 Y167) (4 EAT R75 X56 Y183) (5 LOITER R75 X70 Y168) 
170: 00000C0C 642 - 644, (2 KID_GAMES R75 X85 Y149) (6 LOITER R75 X56 Y194) (7 SLEEP R75 X51 Y198) 
171: 00000C18 645 - 648, (0 SLEEP R75 X186 Y182) (6 EAT_AT_INN R87 X222 Y24) (2 TEND_SHOP R87 X154 Y23) (7 SIT R87 X221 Y24) 
172: 00000C28 649 - 651, (7 SLEEP R75 X167 Y231) (3 EAT_AT_INN R87 X213 Y31) (4 TEND_SHOP R75 X181 Y232) 
173: 00000C34 652 - 652, (0 LOITER R75 X176 Y206) 
174: 00000C38 653 - 653, (0 LOITER R75 X185 Y210) 
175: 00000C3C 654 - 656, (2 TEND_SHOP R75 X73 Y240) (7 EAT_AT_INN R87 X223 Y31) (0 SLEEP R75 X56 Y248) 
176: 00000C48 657 - 660, (2 FARM R75 X40 Y112) (5 EAT_AT_INN R87 X207 Y30) (6 LOITER R75 X68 Y134) (7 SLEEP R75 X70 Y139) 
177: 00000C58 661 - 664, (2 FARM R75 X36 Y120) (5 EAT_AT_INN R87 X208 Y23) (6 SHY R75 X71 Y119) (7 SLEEP R75 X70 Y118) 
178: 00000C68 665 - 667, (2 LOITER R87 X220 Y20) (3 WAITER R87 X224 Y30) (0 SLEEP R87 X195 Y39) 
179: 00000C74 668 - 671, (7 SLEEP R128 X25 Y251) (2 LOITER R128 X20 Y246) (5 LOITER R128 X63 Y187) (6 LOITER R140 X97 Y106) 
180: 00000C84 672 - 674, (0 SLEEP R140 X37 Y85) (3 DUAL R140 X52 Y83) (6 LOITER R140 X90 Y106) 
181: 00000C90 675 - 678, (7 SLEEP R140 X11 Y44) (2 TEND_SHOP R139 X255 Y46) (4 TEND_SHOP R139 X253 Y55) (6 LOITER R139 X253 Y44) 
182: 00000CA0 679 - 685, (0 SLEEP R128 X72 Y201) (2 LOITER R128 X73 Y187) (3 LOITER R128 X24 Y208) (4 LOITER R128 X110 Y208) (5 LOITER R128 X72 Y187) (6 LOITER R140 X94 Y100) (7 LOITER R128 X68 Y199) 
183: 00000CBC 686 - 689, (0 SLEEP R129 X52 Y166) (3 LOITER R140 X104 Y35) (6 LOITER R129 X55 Y167) (7 STAND R140 X92 Y26) 
184: 00000CCC 690 - 692, (0 SLEEP R140 X107 Y8) (3 LOITER R140 X102 Y24) (7 PREACH R140 X91 Y23) 
185: 00000CD8 693 - 698, (0 SLEEP R140 X41 Y5) (3 LOITER R140 X57 Y7) (4 LOITER R140 X43 Y27) (6 LOITER R140 X42 Y4) (2 LOITER R140 X41 Y3) (7 SIT R140 X94 Y20) 
186: 00000CF0 699 - 704, (0 SLEEP R129 X21 Y247) (2 TEND_SHOP R129 X23 Y244) (3 WANDER R129 X71 Y251) (5 WANDER R141 X56 Y105) (7 LOITER R129 X26 Y246) (6 EAT_AT_INN R140 X87 Y98) 
187: 00000D08 705 - 708, (0 SLEEP R140 X146 Y39) (3 TEND_SHOP R140 X131 Y48) (6 LOITER R140 X82 Y106) (7 SIT R140 X96 Y24) 
188: 00000D18 709 - 713, (0 SLEEP R140 X88 Y131) (2 TEND_SHOP R140 X104 Y124) (3 TEND_SHOP R140 X107 Y103) (6 TEND_SHOP R140 X96 Y106) (7 TEND_SHOP R140 X95 Y139) 
189: 00000D2C 714 - 718, (7 SLEEP R140 X52 Y119) (2 LOITER R140 X57 Y118) (3 TEND_SHOP R140 X36 Y127) (4 TEND_SHOP R140 X52 Y133) (6 LOITER R140 X56 Y117) 
190: 00000D40 719 - 722, (0 SLEEP R127 X53 Y1) (6 EAT R127 X26 Y1) (7 SIT R127 X42 Y2) (2 SIT R127 X42 Y2) 
191: 00000D50 723 - 729, (0 SLEEP R137 X137 Y36) (3 TEND_SHOP R137 X137 Y25) (4 BLACKSMITH R137 X136 Y7) (5 TEND_SHOP R137 X144 Y23) (6 EAT R137 X136 Y38) (7 LOITER R137 X135 Y40) (2 BLACKSMITH R137 X136 Y7) 
192: 00000D6C 730 - 733, (0 SLEEP R125 X226 Y198) (3 WANDER R125 X182 Y219) (6 EAT_AT_INN R125 X178 Y207) (7 SIT R125 X179 Y212) 
193: 00000D7C 734 - 737, (0 SLEEP R125 X234 Y200) (6 EAT_AT_INN R125 X184 Y207) (7 SIT R125 X185 Y207) (2 TEND_SHOP R125 X228 Y169) 
194: 00000D8C 738 - 743, (0 SLEEP R125 X156 Y164) (2 WANDER R125 X148 Y182) (4 EAT_AT_INN R125 X177 Y200) (5 WANDER R125 X182 Y250) (6 EAT_AT_INN R125 X184 Y202) (7 SIT R125 X184 Y202) 
195: 00000DA4 744 - 748, (0 SLEEP R125 X135 Y200) (6 EAT_AT_INN R125 X184 Y208) (7 SIT R125 X184 Y209) (2 TEND_SHOP R125 X168 Y151) (3 BLACKSMITH R125 X166 Y152) 
196: 00000DB8 749 - 753, (0 SLEEP R125 X152 Y201) (2 WANDER R125 X140 Y184) (4 STAND R125 X171 Y207) (5 WANDER R125 X191 Y251) (6 STAND R125 X171 Y207) 
197: 00000DCC 754 - 757, (0 SLEEP R125 X216 Y200) (6 EAT R125 X216 Y197) (7 SIT R125 X170 Y211) (2 TEND_SHOP R137 X161 Y7) 
198: 00000DDC 758 - 764, (0 TEND_SHOP R125 X191 Y205) (2 TEND_SHOP R125 X181 Y188) (1 TEND_SHOP R125 X171 Y189) (3 TEND_SHOP R125 X193 Y200) (4 WAITER R125 X190 Y201) (5 TEND_SHOP R125 X192 Y210) (6 WAITER R125 X190 Y202) 
199: 00000DF8 765 - 769, (7 SLEEP R125 X214 Y173) (3 LOITER R125 X212 Y167) (4 EAT_AT_INN R125 X177 Y205) (5 TEND_SHOP R125 X197 Y151) (6 EAT_AT_INN R125 X179 Y205) 
200: 00000E0C 770 - 772, (7 SLEEP R125 X146 Y164) (2 TEND_SHOP R125 X137 Y169) (6 EAT_AT_INN R125 X175 Y208) 
201: 00000E18 773 - 774, (2 STAND R138 X232 Y112) (7 SLEEP R139 X6 Y89) 
202: 00000E20 775 - 779, (2 TEND_SHOP R56 X102 Y39) (3 MINER R44 X72 Y184) (6 EAT_AT_INN R56 X153 Y225) (7 SIT R56 X155 Y226) (0 SLEEP R56 X129 Y38) 
203: 00000E34 780 - 784, (2 LOITER R56 X103 Y56) (3 MINER R44 X47 Y181) (6 EAT_AT_INN R56 X147 Y225) (7 SIT R56 X147 Y226) (0 SLEEP R56 X166 Y40) 
204: 00000E48 785 - 787, (7 SLEEP R56 X164 Y150) (2 TEND_SHOP R56 X159 Y166) (6 EAT_AT_INN R56 X133 Y230) 
205: 00000E54 788 - 790, (7 SLEEP R56 X166 Y86) (2 EAT R56 X169 Y84) (3 TEND_SHOP R56 X168 Y100) 
206: 00000E60 791 - 792, (1 SLEEP R56 X120 Y216) (4 WAITER R56 X145 Y226) 
207: 00000E68 793 - 795, (1 SLEEP R56 X120 Y170) (4 SIT R56 X151 Y235) (7 THIEF R56 X144 Y230) 
208: 00000E74 796 - 799, (2 LOITER R56 X136 Y105) (3 DESK_WORK R56 X117 Y122) (6 LOITER R56 X136 Y105) (7 SLEEP R56 X133 Y101) 
209: 00000E84 800 - 803, (2 LOITER R56 X135 Y133) (3 TEND_SHOP R56 X132 Y117) (6 LOITER R56 X134 Y131) (7 SLEEP R56 X135 Y134) 
210: 00000E94 804 - 807, (2 LOITER R56 X101 Y53) (3 MINER R43 X248 Y184) (7 LOITER R56 X38 Y133) (0 SLEEP R56 X40 Y132) 
211: 00000EA4 808 - 811, (2 LOITER R56 X137 Y39) (3 LOITER R56 X147 Y40) (6 EAT R56 X135 Y36) (7 SLEEP R56 X135 Y38) 
212: 00000EB4 812 - 817, (2 LOITER R56 X139 Y43) (3 LOITER R56 X148 Y44) (4 SIT R55 X243 Y202) (5 LOITER R56 X149 Y44) (6 EAT R56 X141 Y35) (7 SLEEP R56 X139 Y43) 
213: 00000ECC 818 - 822, (7 SLEEP R55 X245 Y199) (2 LOITER R55 X249 Y199) (3 WANDER R56 X9 Y198) (4 STAND R55 X245 Y201) (5 WANDER R55 X252 Y172) 
214: 00000EE0 823 - 825, (2 LOITER R56 X6 Y119) (3 TEND_SHOP R55 X251 Y122) (0 SLEEP R55 X215 Y118) 
215: 00000EEC 826 - 828, (0 SLEEP R55 X219 Y179) (3 TEND_SHOP R55 X216 Y183) (6 STAND R55 X216 Y185) 
216: 00000EF8 829 - 830, (0 SLEEP R56 X24 Y166) (2 SIT R55 X232 Y139) 
217: 00000F00 831 - 832, (0 SLEEP R56 X23 Y178) (2 SIT R55 X231 Y138) 
218: 00000F08 833 - 835, (7 SLEEP R55 X181 Y152) (2 TEND_SHOP R55 X197 Y154) (6 LOITER R55 X186 Y149) 
219: 00000F14 836 - 836, (0 TEND_SHOP R78 X9 Y218) 
220: 00000F18 837 - 840, (1 SLEEP R89 X197 Y85) (4 LOITER R89 X199 Y86) (5 EAT_AT_INN R90 X56 Y28) (6 TEND_SHOP R90 X15 Y102) 
221: 00000F28 841 - 844, (1 SLEEP R90 X71 Y183) (4 LOITER R90 X72 Y185) (5 EAT R90 X69 Y184) (6 SIT R90 X20 Y147) 
222: 00000F38 845 - 848, (1 SLEEP R89 X215 Y68) (4 LOITER R89 X215 Y71) (5 EAT_AT_INN R90 X64 Y41) (6 TEND_SHOP R90 X6 Y113) 
223: 00000F48 849 - 852, (1 SLEEP R90 X87 Y34) (4 LOITER R90 X89 Y39) (5 EAT_AT_INN R90 X64 Y22) (6 TEND_SHOP R90 X37 Y116) 
224: 00000F58 853 - 855, (1 SLEEP R90 X89 Y54) (4 EAT_AT_INN R90 X56 Y29) (5 TEND_SHOP R89 X233 Y169) 
225: 00000F64 856 - 860, (1 SLEEP R90 X199 Y58) (4 LOITER R90 X3 Y180) (5 LOITER R89 X245 Y163) (6 EAT_AT_INN R90 X70 Y33) (7 LOITER R89 X247 Y163) 
226: 00000F78 861 - 866, (1 SLEEP R90 X56 Y213) (4 EAT_AT_INN R90 X57 Y21) (5 LOITER R90 X51 Y26) (6 LOITER R90 X11 Y168) (7 LOITER R90 X69 Y34) (0 LOITER R89 X251 Y164) 
227: 00000F90 867 - 869, (0 EAT_AT_INN R90 X64 Y21) (1 SLEEP R90 X86 Y151) (4 TEND_SHOP R90 X106 Y154) 
228: 00000F9C 870 - 873, (0 SLEEP R102 X72 Y24) (2 LOITER R102 X84 Y7) (3 TEND_SHOP R102 X91 Y4) (7 EAT_AT_INN R90 X64 Y28) 
229: 00000FAC 874 - 876, (1 SLEEP R90 X39 Y164) (4 EAT_AT_INN R90 X63 Y33) (5 DESK_WORK R89 X248 Y187) 
230: 00000FB8 877 - 879, (1 SLEEP R90 X231 Y84) (3 LOITER R90 X78 Y21) (4 WAITER R90 X69 Y23) 
231: 00000FC4 880 - 883, (1 SLEEP R90 X135 Y72) (4 EAT_AT_INN R90 X64 Y21) (5 STAND R90 X1 Y169) (0 STAND R90 X1 Y169) 
232: 00000FD4 884 - 885, (0 SLEEP R88 X0 Y210) (2 PATROL R87 X248 Y224) 
233: 00000FDC 886 - 887, (0 SLEEP R87 X236 Y208) (2 PATROL R87 X253 Y224) 
234: 00000FE4 888 - 889, (0 SLEEP R88 X0 Y204) (2 PATROL R87 X241 Y224) 
235: 00000FEC 890 - 895, (0 SLEEP R100 X11 Y151) (4 EAT R100 X7 Y186) (5 LOITER R100 X9 Y168) (6 EAT R100 X7 Y186) (7 SIT R99 X249 Y164) (2 LOITER R100 X7 Y153) 
236: 00001004 896 - 898, (0 SLEEP R63 X3 Y135) (3 EAT_AT_INN R63 X129 Y91) (4 TEND_SHOP R63 X70 Y167) 
237: 00001010 899 - 902, (7 SLEEP R13 X3 Y53) (3 DESK_WORK R12 X246 Y52) (6 EAT R12 X249 Y59) (2 WANDER R13 X244 Y215) 
238: 00001020 903 - 903, (0 MINER R29 X248 Y210) 
239: 00001024 904 - 904, (0 TEND_SHOP R78 X22 Y215) 
240: 00001028 905 - 906, (0 SLEEP R13 X155 Y232) (2 LOITER R13 X154 Y245) 
241: 00001030 907 - 909, (2 WANDER R14 X28 Y254) (4 SIT R13 X87 Y40) (0 SLEEP R13 X86 Y36) 
242: 0000103C 910 - 910, (0 MINER R29 X251 Y215) 
243: 00001040 911 - 911, (0 LOITER R86 X138 Y76) 
244: 00001044 912 - 916, (0 STAND R13 X90 Y64) (2 THIEF R13 X77 Y53) (4 STAND R13 X66 Y64) (5 THIEF R13 X79 Y61) (6 STAND R13 X66 Y74) 
245: 00001058 917 - 919, (7 SLEEP R92 X200 Y120) (2 LAB R92 X180 Y102) (6 EAT R92 X165 Y101) 
246: 00001064 920 - 920, (2 LOITER R61 X42 Y199) 
247: 00001068 921 - 922, (1 SLEEP R71 X52 Y210) (3 PATROL R71 X56 Y207) 
248: 00001070 923 - 927, (1 SLEEP R82 X155 Y40) (3 LOITER R82 X143 Y39) (4 DESK_WORK R82 X150 Y32) (6 EAT R82 X143 Y40) (7 DESK_WORK R82 X144 Y32) 
249: 00001084 928 - 931, (0 SLEEP R70 X233 Y214) (3 LOITER R70 X216 Y211) (6 EAT R70 X228 Y217) (7 PREACH R70 X215 Y199) 
250: 00001094 932 - 937, (0 SLEEP R89 X187 Y169) (4 EAT R89 X182 Y165) (5 LOITER R89 X178 Y151) (6 LOITER R89 X166 Y148) (7 LOITER R90 X7 Y169) (2 LOITER R89 X185 Y162) 
251: 000010AC 938 - 938, (0 LOITER R86 X149 Y78) 
252: 000010B0 939 - 939, (0 LOITER R86 X139 Y72) 
253: 000010B4 940 - 940, (0 LOITER R99 X71 Y155) 
254: 000010B8 941 - 942, (0 SLEEP R13 X160 Y232) (2 LOITER R13 X157 Y241) 
