PROCEDURE Ausgabe;
VAR Code          : STRING;
    I, J, u       : INTEGER;
    x             : LONGINT;
BEGIN
     ClrScr;
     
     IF Status=FClose THEN BEGIN
                                NotOpen;
                                LoadDatei;
                           END;
     HintergrundII(3);
     TextColor(0);
     GOTOXY(1,25);
     GOTOXY(1,1);
     WRITELN('D A T E N A U S G A B E');
     TextBackGround(3);
     I:=1;J:=0;
     TextBackGround(5);
     GotoXY(1,2);WRITE('Namen der Schler');
     Gotoxy(30,2);WRITE('Noten');
     TextBackGround(3);
     Repeat
           WITH Datensatz[I] DO
           BEGIN
                GOTOXY(1,I+2);
                WRITE(I:2,': ');
                WRITE(Name,'   ');
                J:=1;
                GOTOXY(30,2+I);
                Repeat
                      WRITE(' ³ ');
                      WRITE(Note[j]:2:1);
                      Inc(J);
                Until J>Anzahl;
           END;
           Inc(I);
         PROCEDURE Schnitt;

VAR Code          : STRING;
    I, J, U       