/*  D I R S T A C K  -  Directory Stack Management System              */
/*  Copyright 1990, George J. Anderson, Jr.  All rights reserved.      */

/*
**  Author          :  George J. (Andy) Anderson, Jr.
**
**  Date Started    :  07 June 1988
**
*/

/*  S T A C K . C  -  TSR Stack specific functions                     */

#include "stack.h"
#include "dos.h"
#include "stdio.h"

void set_stack_ptr(STACK *stack)
{
	union REGS   cpuregs;            /* cpu register storage for dos calls */
	struct SREGS segregs;            /* segment register storage for dos calls */

	cpuregs.h.ah = 0x35;             /* 35h = int 21h call to get int vector */
	cpuregs.h.al = vectorid;         /* set up for the vector we want */
	intdosx(&cpuregs,&cpuregs,&segregs); /* call dos */
	FP_SEG(*stack) = segregs.es;     /* initialize segment part of far pointer */
	FP_OFF(*stack) = cpuregs.x.bx;   /* initialize offset part of far pointer */
}

installed(STACK stack)
{
	int  ndx;
	char tsr_name[9];

	for (ndx = 0; ndx < 9; ndx++)
		tsr_name[ndx] = stack->id[ndx];

	return (strcmp("DirStack",tsr_name));
}

