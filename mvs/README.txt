GNU bc 1.08.2 for MVS 3.8j                                 (BC.DOC(README))

An arbitrary precision calculator.  Modified version of GNU bc, compiled
with GCC 3.2.3 and PDPCLIB.  Copyright 1991-2025 Free Software
Foundation, Inc.  MVS port by: Mathias Menzel-Nielsen.

This is free software under the GNU General Public License, version 3 or
later: see BC.DOC(COPYING).  There is NO WARRANTY.

BC.SRC.C      complete source of BC.LOAD(BC)
BC.SRC.H      headers
BC.SRC.CNTL   jobs: BCPI (example), BCTEST, BCCOMP (compile and link),
              BCSUITE, BCSLOW, BCCHECK1, BCCHECK2 (test suite),
              BCXMI (pack everything into XMIT format),
              INSTALL (unpack), BCALLOC
BC.LOAD       BC
BC.TEST.B     test suite, input
BC.TEST.EXP   test suite, expected output
BC.DOC        this text, COPYING

//BC       EXEC PGM=BC,PARM='-l'        -l loads the math library
//STEPLIB  DD DSN=BC.LOAD,DISP=SHR
//SYSPRINT DD SYSOUT=*                  results
//SYSTERM  DD SYSOUT=*                  error messages
//SYSIN    DD *                         program, no sequence numbers
scale=10; 1/3

This is not an official GNU release.  Please do not report problems with
the port to bug-bc@gnu.org.
