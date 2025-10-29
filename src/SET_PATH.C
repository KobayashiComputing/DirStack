/*  D I R S T A C K  -  Directory Stack Management System              */
/*  Copyright 1990, George J. Anderson, Jr.  All rights reserved.      */

/*
**  Author          :  George J. Anderson, Jr.
**                     1000 Moorefield Creek Road
**                     Vienna,  Va.   22180
**                     (703) 281-4216
**
**  Date Started    :  07 June 1988
**
*/

/*  S E T _ P A T H . C  -  Function to set to new drive/directory path */

#include "dos.h"
#include "stdio.h"

set_path(char *new_path)
{
	char *cptr,
			 current_drive,
			 get_current_drive(),
			 drive = 0xff;
  int	 status;
	union REGS cpuregs;

  for (cptr = new_path; (*cptr != '\0') && (drive == 0xff); cptr++)
    {
    if (*cptr == ':') drive = *(cptr - 1);
    }

  status = chdir(new_path);
  if (status && (strlen(new_path) > 2))
			{
      printf("Invalid directory\n");
			return(1);
			}
    else
      {
      if (drive != 0xff)
        {
				current_drive = get_current_drive();
        cpuregs.h.ah = 0x0e;
        cpuregs.h.dl = toupper(drive) - 65;
        intdos(&cpuregs,&cpuregs);
				if ((current_drive == get_current_drive()) &&
					  (current_drive != (toupper(drive) - 65)))
					{
					printf("Invalid drive specification\n");
					return (2);
					}
        }
      }

	return(0);
}

char get_current_drive()
{
	union REGS cpuregs;

	cpuregs.h.ah = 0x19;
	intdos(&cpuregs,&cpuregs);
	return(cpuregs.h.al);
}
