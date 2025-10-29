page    60,132 
;  D I R S T A C K  -  Directory Stack Management System
;  Copyright 1990, George J. Anderson, Jr.  All rights reserved.
;
;
;  Author          :  George J. (Andy) Anderson, Jr.
;
;  Date Started    :  07 Jun 1988
;  Latest Release  :  29 Sep 1988, Version 1.30
;
;======( DIRSTACK.ASM )===================================================
;
;  This is the memory resident portion of the DirStack program.  The 
;  initialization code checks to make sure DirStack is not already in-
;  stalled, then gets the old vector and installs the new one so
;  that the utilities PUSH and POP can find the STACK, allocates the
;  memory and then TSRs.
;
;  If already resident, an error message is printed to stdout and the
;  DOS errorlevel is set to 1.
;
;  The interrupt vector used is 60h.  This is a little-used user vector,
;  one of several, and probably will not cause conflicts with other programs.
;  However, this program should be run AFTER any other TSR utilities that
;  use 60h, since this program will chain to the old vector if called as an
;  interrupt.
;

;------( Overhead )-------------------------------------------------------
;
.model    tiny
.code

;------( Equates )--------------------------------------------------------
vectorid  equ     60h                   ;vector used is 60h
stcksize  equ     0Ah                   ;maximum size of stack

;------( Resident Portion )-----------------------------------------------
;
dirstack: jmp     init                  ;jump over int handlers
ivaddr:   jmp     icode                 ;jump over data area to IntCODE

;Data Area for Memory Resident portion:
;
id        db      'DirStack',00h        ;name of memory res. util
eon       db      0FFh                  ;end-of-name byte
oldvect   equ     $
old_ip    dw      0E0E0h                ;store old int ip here
oldseg    dw      0E0E0h                ;store old int seg here
pspseg    dw      ?
loc       equ     $
stack_ip  dw      0E0E0h                ;offset of actual stack
stack_seg dw      0E0E0h                ;segment of actual stack
maxentry  dw      stcksize              ;maximum stack entries
cur_top   dw      0000h                 ;index of current top of stack

;Code of Memory Resident Portion:
;
icode:    jmp     dword ptr cs:[oldvect] ;chain to old vector
pastjmp   equ     $

;------( Non-Resident Portion )-------------------------------------------
;

;Data area for non-resident portion:
;
cright    db      0dh,0ah
          db      'DirStack,  v1.4  -  15 Nov 1990',0dh,0ah
          db      'Copyright (C) 1990  George J. Anderson, Jr',0dh,0ah
          db      'All Rights Reserved',0dh,0ah
crlf      db      0dh,0ah
          db      '$'                   ;string terminator
errmsg    db      0dh,0ah
          db      'DirStack,  v1.4  -  Already Installed...',0dh,0ah
          db      '$'                   ;string terminator

;Code for Non-Resident portion:
;

init:     mov     ax,es                 ;get addr of PSP 
          mov     pspseg,ax             ;save it for later use
          mov     ax,cs                 ;get addr of code seg
          mov     ds,ax                 ;make all segs point to same seg
          mov     es,ax                 ;won't use stack, so it don't matter

;GET address of actual stack and save it for use by PUSH and POP
;
          mov     ax,offset pastjmp     ;get addr of actual stack
          mov     stack_ip,ax           ;save @ known location
					mov     ax,cs                 ;get segment of actual stack
					mov     stack_seg,ax          ;save @ known location

;GET the current interrupt vector so we can JMP to it if needed. Also,
;  we will need it to see if we are already installed in memory...
;
          mov     ah,35h                ;function to get int vector
          mov     al,vectorid           ;our int # is 60h
          int     21h                   ;call DOS
          mov     ax,bx                 ;old int IP
          mov     bx,offset old_ip      ;get addr of save area
          mov     [bx],ax               ;store old IP
          mov     ax,es                 ;old int CS
          mov     bx,offset oldseg      ;get addr of save area
          mov     [bx],ax               ;store old int IP

;CHECK to see if we are already installed
;
          mov     bx,offset oldseg      ;addr where old seg is stored
          mov     ax,[bx]               ;get old segment 
          mov     es,ax                 ;prepare...
          mov     bx,offset old_ip      ;
          mov     ax,[bx]               ;
          add     ax,03h                ;adjust for JMP instruction
          mov     di,ax                 ;
          mov     ax,offset id          ;prepare...
          mov     si,ax                 ;          to...
          mov     cx,(eon - id)         ;
          cld
          repz    cmpsb                 ;                compare !!
          jz      errexit               ;if equal, exit - we're already here

;Get and parse parameters from PSP...
;
          mov     cx,cs:[80h]           ;get length of parms in bytes
          mov     di,81h                ;base addr of parm list
          mov     ax,cs                 ;address of our segment
          mov     es,ax                 ;into ES reg
          mov     al,2Dh                ;put '-' in AL
          cld                           ;advance auto pointers
parse:    scasb                         ;scan for a dash ('-')
          loop    parse                 ;loop until end of parms

;Release memory taken up by copy of Environment Space
;
;          mov     ax,pspseg             ;get address of PSP
;          mov     ds,ax                 ;make it the data segment also
;          mov     bx,2ch                ;addr in PSP of ENV copy
;          mov     ax,[bx]               ;get address of ENV copy
;          mov     es,ax                 ;move paragraph to ES
;          mov     ah,49h                ;deallocate mem. function
;          int     21h                   ;call DOS

;PRINT the copyright message to the screen...
;
          mov     ax,cs                 ;get addr of code segment (again)
          mov     ds,ax                 ;get segment of msg
          mov     dx,offset cright      ;get addr of msg
          mov     ah,9h                 ;function number in AH
          int     21h                   ;call dos 

;SET the new interrupt vector...
;
          mov     ax,cs                 ;get address of code segment
          mov     ds,ax                 ;put it in ds
          lea     dx,ivaddr             ;offset of handler in DX
          mov     ah,25h                ;function to set vector
          mov     al,vectorid           ;int vector number
          cli
          int     21h                   ;call DOS to set vector
          sti

;LEAVE THE program resident...
;
          mov     ax,pspseg             ;get addr of PSP
          mov     es,ax                 ;set ES and DS
          mov     ds,ax                 ; to their initial values
          mov     dx,offset cs:pastjmp  ;keep everything up to
          mov     cl,04h                ;the paragraph containing
          shr     dx,cl                 ;the initialization code.
          mov     ax,dx                 ;move to AX for arithmetic
          add     ax,10h                ;adjust for PSP
          add     ax,stcksize*04h       ;add space for stack entries (4)
          add     ax,01h                ;add one paragraph for remainder
          mov     dx,ax                 ;move back to DX for DOS call
          mov     ah,31h                ;TSR function number
          mov     al,00h                ;no error
          int     21h                   ;call DOS

;If we'er already loaded, issue error message then just quit...
;
errexit:  mov     ax,cs                 ;get addr of code segment (again)
          mov     ds,ax                 ;get segment of msg
					mov     dx,offset cright      ;get address of cright msg
					mov     ah,9h                 ;function number in AH
					int     21h                   ;call dos
          mov     dx,offset errmsg      ;get addr of msg
          mov     ah,9h                 ;function number in AH
          int     21h                   ;call dos 
          mov     ax,4C01h              ;DOS function and return code
          int     21h

;------( Underhead ? )----------------------------------------------------
;
          end     dirstack

;
;======( END-OF-SOURCE )==================================================
