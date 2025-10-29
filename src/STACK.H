/*  D I R S T A C K  -  Directory Stack Management System              */
/*  Copyright 1990, George J. Anderson, Jr.  All rights reserved.      */

/*
**  Author          :  George J. (Andy) Anderson, Jr.
**
**  Date Started    :  07 June 1988
**
*/

/*  S T A C K . H  -  Header file containing stack info and structures */

/*  The vector used is 60h  */
#define		vectorid	0x60
#define		entry_len	0x40

/*  Structure for data area of memory resident portion  */
struct DS_HEADER
  {
  char				i_jump[3];				/* 3 byte jump */
	char				id[9];						/* name: DirStack with terminating null byte */
	char				eon;							/* end of name marker */
	unsigned		old_ip;						/* original vector ip */
	unsigned		old_seg;					/* original vector segment */
	unsigned		psp_seg;					/* segment of TSR psp */
	char far    *loc;							/* address of actual stack */
	int					maxentry;					/* maximum number of stack entries */
	int					cur_top;					/* index of entry @ current top of stack */
	};

typedef struct DS_HEADER far *STACK;


