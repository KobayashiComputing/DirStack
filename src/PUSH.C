/*  D I R S T A C K  -  Directory Stack Management System              */
/*  Copyright 1990, George J. Anderson, Jr.  All rights reserved.      */

/*
**  Author          :  George J. (Andy) Anderson, Jr.
**
**  Date Started    :  07 June 1988
**
*/

/*  P U S H . C  -  Pushes to a new drive and/or directory                    */

#include "stack.h"
#include "stdio.h"
#include "dos.h"
#include "cright.h"

STACK stack;

void main(int argc, char *argv[])
{
  char current_path[entry_len+1];

/* assure correct number of arguments on command line */
  if (argc < 2)
    {
    printf("%s\n", cright);
    printf("Usage:  PUSH [drive:][\\]subdir[\\subdir...]\n");
    exit(1);
    }

/* get current working directory to put on stack */
	if(getcwd(current_path,entry_len) == 0)
			{
			printf("Error: could not get CWD\n");
			exit(2);
			}

/* set up stack pointer and check to make sure stack is installed */
	set_stack_ptr(&stack);
	if (installed(stack) != 0)
		{
		printf("DirStack resident portion not found - please install it ");
		printf("and try again...\n");
		exit(3);
		}

/* this is where the real work gets done */
	if (set_path(argv[1]) == 0)             /* set default to new drive/dir */
			{                                   /* if that works, then          */
			if (push(current_path) == 0)        /*    push the current path     */
					{                               /*    if that works, then       */
					exit(0);                        /*       exit with no error     */
					}
				else                              /*      else                    */
					{
					set_path(current_path);         /*       set previous path      */
					exit(4);                        /*       exit (func has err msg)*/
					}
			}
		else                                  /* if error with new drive/dir  */
			{
			exit(5);                            /*    exit (func has err msg)   */
			}
}

push(char *path) /* Function to put a path on the stack */
{
	int			ndx;

	if (stack->cur_top >= stack->maxentry) /* if stack is full, error */
			{
			printf("Memory resident stack is full.  Cannot PUSH until a POP\n");
			return 1;
			}
		else                                 /* else, copy to stack byte-by-byte */
			{
			for (ndx = 0; path[ndx] != 0; ndx++)
				*(stack->loc + (long)ndx + (long)(stack->cur_top*entry_len)) 
								= path[ndx];
			*(stack->loc + (long)ndx + (long)(stack->cur_top*entry_len)) 
								= 0;
			stack->cur_top++;                  /* increment stack pointer */
			return 0;
			}
}

