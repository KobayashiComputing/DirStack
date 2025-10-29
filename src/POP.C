/*  D I R S T A C K  -  Directory Stack Management System              */
/*  Copyright 1990, George J. Anderson, Jr.  All rights reserved.      */

/*
**  Author          :  George J. (Andy) Anderson, Jr.
**
**  Date Started    :  07 June 1988
**
*/

/*  P O P . C  -  Program to POP a previous path from the stack        */

/*  Change History:

880629 SYS0100 MOD0101
Added #define for CURRENT_ROOT and call to set_path to set to root dir of
current drive before poping back to previous drive/dir.  If the user wants
to leave a drive at a specific dir, then just push to it, and push back to 
where you want to be.  Subsequent pops will then leave all drives logged to 
their root directories.

*/

#include "stack.h"
#include "stdio.h"
#include "dos.h"
#include "cright.h"

#define  CURRENT_ROOT  "\\"

STACK stack;

void main()
{
  char previous_path[entry_len+1];

/* set up stack pointer and check to make sure stack is installed */
	set_stack_ptr(&stack);
	if (installed(stack) != 0)
		{
		printf("DirStack resident portion not found - please install it ");
		printf("and try again...\n");
		exit(3);
		}

/* this is where the real work gets done */
	if (pop(previous_path) != 0)         /* if stack is empty            */
			{
			exit (6);                        /*    exit with error           */
			}                                /*    func has err msg          */
		else
			{                                /*  else {stack not empty}      */
			set_path(CURRENT_ROOT);          /*    set current drive to root */
		  set_path(previous_path);         /*    set to previous path      */
			exit (0);                        /*    and exit with no error    */
			}

}

pop(char *path) /* Function to get a path off the stack */
{
	int			ndx;

	if (stack->cur_top == 0)                /* if stack is empty */
			{
			printf("Memory resident stack is empty.  Cannot POP until a PUSH\n");
			return (1);
			}
		else
			{
			stack->cur_top--;                  /* decrement stack pointer */
			for (ndx = 0; ndx <= entry_len; ndx++)
				path[ndx] = 
				*(stack->loc + (long)ndx + (long)(stack->cur_top*entry_len));
			return (0);                          /* return no error */
			}
}

