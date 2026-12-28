# bc-mvs – GNU bc for MVS 3.8j

[GNU bc](https://www.gnu.org/software/bc/) 1.08.2, the arbitrary precision calculator, as a batch program for
OS/VS2 MVS 3.8j. It is developed and tested on [TK5](https://www.prince-webdesign.nl/tk5) under Hercules and compiled
on MVS itself with GCC 3.2.3 and PDPCLIB.

This is a modified version and not an official GNU release. Please report problems with the port here, not to the GNU project.

## Example: pi to 100 digits

```jcl
//BCPI     JOB (1),'GNU BC',CLASS=A,MSGCLASS=A,MSGLEVEL=(1,1),
//             REGION=8192K,TIME=(1,0)
//PI       EXEC PGM=BC,PARM='-l'
//STEPLIB  DD DSN=BC.LOAD,DISP=SHR
//SYSPRINT DD SYSOUT=*
//SYSTERM  DD SYSOUT=*
//SYSIN    DD *
scale = 110
p = 4 * a(1)
scale = 100
p / 1
/*
```

`a` is the arctangent of the math library, which `PARM='-l'` loads. The job calculates ten more digits than needed and cuts
them off. Output:

```
3.141592653589793238462643383279502884197169399375105820974944592307\
8164062862089986280348253421170679
```

The job is member `BCPI` of `BC.SRC.CNTL`.

## Install the binary

### Option A: bc.xmi

You need [`bc.xmi`](bc.xmi), a library in XMIT (TRANSMIT) format. No compiler and no C library are needed to run bc.

1. Upload `bc.xmi` in **binary** to a data set with `RECFM=FB,LRECL=80` (1.5 MB), for example
   `HERC01.BC.XMIT`. With `IND$FILE` in a 3270 emulator:

       IND$FILE PUT BC.XMIT RECFM(F) LRECL(80) BLKSIZE(3120) SPACE(60,30) TRACKS

   Emulators usually enter this command themselves: choose *send*, *TSO*, *binary*, fixed records of 80.
2. In TSO, at `READY`:

       RECEIVE INDS(BC.XMIT) DSN('BC.XMI') NOPROMPT
       SUBMIT 'BC.XMI(INSTALL)'

   `RECEIVE` shows the member list; press Enter at `***` until `READY` appears. All seven steps of the job must end with RC 0.
3. Try it: `SUBMIT 'BC.SRC.CNTL(BCPI)'`

Or without `RECEIVE`, as one batch job instead of step 2: [`jcl/RECVXMI.jcl`](jcl/RECVXMI.jcl). It uses the program `RECV370`, which TK5 has too.

After that `BC.XMIT` and `BC.XMI` can be deleted.

### Option B: tape, for Hercules

[`bc.het`](bc.het) is an emulated standard label tape, VOLSER `BC0001`, with the same libraries. It needs no upload.

1. Submit [`jcl/BCREST.jcl`](jcl/BCREST.jcl).
2. When MVS asks for the tape (`IEF233A M 480,BC0001,,BCREST,C`), mount it on the Hercules console, on the drive of the message:

       devinit 0480 /path/to/bc.het

3. All seven steps must end with RC 0. Then try `BCPI` as above.

### Notes

From TSO, `SUBMIT` adds your user to a job. If you send a job through the card reader, add `USER=` and `PASSWORD=` to the job card.

Both options create these data sets. For another prefix than `BC`, change `Q=BC` on the `PROC` statement of the job
(the other jobs name `BC.*` and have to be changed too).

| Member of `BC.XMI`, tape file | Data set | Contents |
|---|---|---|
| `SRCC`, 1 | `BC.SRC.C`    | C source |
| `SRCH`, 2 | `BC.SRC.H`    | headers |
| `CNTL`, 3 | `BC.SRC.CNTL` | jobs: `BCPI`, `BCTEST`, `BCCOMP`, the test suite, `BCXMI`, `INSTALL`, `BCALLOC` |
| `LOAD`, 4 | `BC.LOAD`     | load module `BC` |
| `TESTB`, 5 | `BC.TEST.B`   | test suite, input |
| `TESTE`, 6 | `BC.TEST.EXP` | test suite, expected output |
| `DOC`, 7 | `BC.DOC`      | `README`, `COPYING` |

If a step ends with S913, the job's user may not write `BC.*` (RAKF). A job without a user may not either.

## Using bc

| DD name | Use |
|---|---|
| `SYSIN`    | the program |
| `SYSPRINT` | results |
| `SYSTERM`  | error messages |

- Options go into `PARM`: `-l` math library (sine `s`, cosine `c`, arctangent `a`, logarithm `l`, exponential `e`, Bessel `j`),
  `-w` and `-s` warnings or errors for extensions to POSIX, `-h` help.
- A program can also come from another DD statement: `PARM='-l dd:PROG'`. bc goes on with `SYSIN` afterwards.
- `read()` reads the next line of `SYSIN`.
- Do not use sequence numbers in columns 73–80 of `SYSIN`: bc would read them as part of the program.
- Errors in a bc program are reported on `SYSTERM`; the step still ends with RC 0, as bc does elsewhere.
- For a long calculation put `TIME=` on the `EXEC` statement. On TK5 a step is otherwise cancelled (S322) after about ten CPU minutes.

## Build on MVS

GCC and PDPCLIB are part of TK5. After the installation, `SUBMIT 'BC.SRC.CNTL(BCCOMP)'` compiles `BC.SRC.C` and links
`BC.LOAD(BC)`, about one CPU minute. The steps:

1. For each of the 13 members, `GCC` with `PARM='-S -O2 -o dd:out -'` makes assembler source. `INCLUDE` is `BC.SRC.H`, `SYSINCL` is `PDPCLIB.INCLUDE`.
2. `IFOX00` assembles that, with `PDPCLIB.MACLIB` in `SYSLIB`.
3. At the end `IEWL` links all objects with `PDPCLIB.NCALIB`.

`BCXMI` packs all libraries into `BC.DIST`, which is `bc.xmi`. Delete `BC.XMI` and `BC.DIST` before you submit it.

The test suite runs the test programs of GNU bc and some for this port, and compares the output with `IEBCOMPR`
(RC 0: equal, RC 8: different). The files are also in `test/`. The expected output comes from the same sources compiled on Linux.

| Job | Tests | CPU time |
|---|---|---|
| `BCSUITE`  | 16 | about a minute |
| `BCSLOW`   | 5, long calculations | about 10 minutes |
| `BCCHECK1` | math library, scale 10–50 | about 15 minutes |
| `BCCHECK2` | math library, scale 60 | about 10 minutes |

`checklib` runs in parts as `CHECK10`–`CHECK60`. `testfn` only defines a function. Both are included, but no job runs them.

## What was changed

The sources in `bc.xmi` are the untouched GNU release in `upstream/`, the patches in `patches/` and the new files in `mvs/`.
`make` puts them together, see [below](#make-the-sources-yourself).

| Patch | Contents |
|---|---|
| [`01-80-columns`](patches/01-80-columns.patch) | long lines wrapped, layout only |
| [`02-ebcdic`](patches/02-ebcdic.patch) | scanner and parser tables in EBCDIC order; digits and letters compared without assuming ASCII |
| [`03-mvs`](patches/03-mvs.patch) | includes and library calls for GCC 3.2.3 and PDPCLIB; input line by line |
| [`04-notices`](patches/04-notices.patch) | marks the files as modified, as the GPL requires |

New files are in `mvs/`:

- `config.h`: written by hand, there is no `configure` on MVS.
- `mvsnames.h`: unique 8 character names for 102 externals, because the linkage editor sees no more.
- `mvs.c`: `snprintf`, `strdup` and `random`, which PDPCLIB lacks, and the input routine. It accepts both common code points
  of `|`, `^`, `[` and `]`.

The headers have a library of their own, because `bc.c` and `bc.h` would be the same member.

## Make the sources yourself

On Linux, with make, patch and the usual tools:

    make            # src/ and h/, the same as BC.SRC.C and BC.SRC.H in bc.xmi
    make bc-host    # optional: compile them here, with gcc

The program `bc-host` is how the expected results of the test suite were made.

To build on MVS from these files, load `src/*.c` into `BC.SRC.C` and `h/*.h` into `BC.SRC.H` (both FB 80; the member name is the
file name without the suffix), and submit `BCCOMP`.

If you send the sources through a card reader, check that `|` arrives as X'4F'. The default code page of Hercules makes it X'6A',
which the compiler rejects. `bc.xmi` does not have this problem.

## License

GNU bc is free software under the GNU General Public License, version 3 or (at your option) any later version. The `getopt`
files say version 2 or later. This port, with all its own files, is under the GPL version 3 or later too: see
[`COPYING`](COPYING). There is no warranty.

GNU bc is Copyright (C) 1991–2025 Free Software Foundation, Inc., and was written by Philip A. Nelson.

MVS port by: Mathias Menzel-Nielsen

The load module contains parts of PDPCLIB, which its authors have placed in the public domain. The source that belongs to
the binary is in the same `bc.xmi` and on the same tape. If you pass them on, pass them on complete.
