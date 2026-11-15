PROGRAM Klasse;
USES CRT, DOS, PRINTER;

TYPE
    Class=RECORD
                Name                                 : STRING;
                Note                                 : ARRAY[1..8] OF REAL;
                Anzahl                               : INTEGER;
          END;
    Filemodus=(FOpen,FClose);
    Outmodus=(Prn,Scr);

VAR
   Datei                                             : FILE OF CLASS;
   Datensatz                                         : ARRAY[1..26] OF CLASS;
   Taste                                             : CHAR;
   Dateiname, ClassName                              : STRING;
   Status                                            : FILEMODUS;
   AnzDaten, AnzNoten                                : INTEGER;
   Aux                                               : OUTMODUS;


{$I A:\BACKGROU.INC}
{$I A:\MACHRAHM.INC}
{$I A:\COPYRIGH.INC}
{$I A:\OUTPUTIN.INC}
{$I A:\HELP.INC    }
{$I A:\LOAD.INC    }
{$I A:\SAVE.INC    }
{$I A:\DATINPUT.INC}
{$I A:\DATOUTPU.INC}
{$I A:\DURCHSCH.INC}
{$I A:\HINZUFUE.INC}
{$I A:\ZEUGNIS.INC }
{$I A:\DATSUCHE.INC}
{$I A:\LOESCHEN.INC}
{$I A:\AUSWAHL.INC }
{$I A:\ENTSCHEI.INC}


BEGIN
   ClrScr;
   {Exec('GRINTPIC.PAS','');}
   Status:=FClose;
   Aux:=Scr;
   Copyright;
   Repeat
          WahlVerarbeiten;
   Until Taste=#27;
   Delay(500);
   TextColor(7);
   TextBackGround(0);
   ClrScr;
END.







