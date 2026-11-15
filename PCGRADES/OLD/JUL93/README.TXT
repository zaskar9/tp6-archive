PCGRADES\OLD\JUL93 - "KLASSE" AS OF 1 JULY 1993
================================================
The grade program as it was on 1 July 1993, undeleted in November
2026 from the image of the floppy "Diskette 2, 1993" (see the
section on the floppy images in the root README). All files had
been deleted on the disk; the directory entries and most clusters
survived. The first letter of each name was lost and was restored
from the {$I ...} directives of the main program, which expects the
includes at A:\. DATEI.EXE is the build of 1993-07-01 10:28.

Complete:  DATEI.PAS (main program, PROGRAM Klasse), AUSWAHL,
           BACKGROU, DATSUCHE, ENTSCHEI, HELP, HINZUFUE, LOAD,
           LOESCHEN, MACHRAHM, OUTPUTIN, SAVE, ZEUGNIS (.INC)
Complete, but only as the editor backup of the previous save
(stored here as .INC): COPYRIGH, DURCHSCH
Damaged:   DATINPUT.INC - three of its four clusters were overwritten
           by later files; only the last ~800 bytes are original.
           DATOUTPU.INC - the live copy had two of three clusters
           overwritten; the file here is the older backup, 1093
           bytes, clean but ending mid-declaration.
Older backups of the other includes (.BAK) and the backups of
FILEINIT and INFORMAT, which still exist in ..\, were not kept.
