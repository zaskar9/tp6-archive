PROCEDURE Hinzufugen;

VAR I,Zahl,u,z,o,j,x,y,Lang,Fehler,zi     : INTEGER;
    Noten                                 : STRING;
    ch                                    : CHAR;

BEGIN
     ClrScr;
     HintergrundII(3);
     WRITELN('H I N Z U F š G E N');
     GotoXY(1,25);
     Assign(Datei,Dateiname);
     Reset(Datei);
     TextBackGround(5);
     GotoXY(1,2);WRITE('Namen der Schler');
     Gotoxy(30,2);WRITE('Noten');
     TextBackGround(3);
     I:=0;U:=0;z:=0;
     While Not Eof(Datei) DO
           BEGIN
                Inc(I);
                Read(Datei,Datensatz[I]);
           END;
     Zahl:=I;
     Close(Datei);
     GotoXY(1,3);
     FOR I:=1 TO Zahl DO
         BEGIN
              WITH Datensatz[I] DO
                   BEGIN
                        WRITE(I:2,' : ');
                        WRITE(Name);
                        GOTOXY(30,2+I);
                        Repeat
                              Inc(u);
                              WRITE(' ³ ',Note[u]:2:1);
                        Until u>Anzahl-1;
                        U:=0;
                   END;
                   WRITE(' ³');
                   WriteLn;
         END;
     Assign(Datei,Dateiname);
     Rewrite(Datei);
     Z:=Zahl;
     Repeat
           Inc(Z);
           WITH Datensatz[z] DO
                BEGIN
                     WRITE(z:2,' :                                                                   ');
                     GotoXY(6,z+2);
                     Readln(Name);
                     IF Name='' THEN BEGIN
                                          FOR o:= 1 TO z-1 DO
                                              WRITE(Datei,Datensatz[o]);
                                          Close(Datei);
                                          o:=0;
                                          Exit;
                                     END;
                     Gotoxy(30,Z+2);
                     J:=1;
                     Repeat
                           WRITE(' ³ ');
                           Noten:='';
                           ch:=ReadKey;
                           Noten:=noten+ch;
                           IF ch<>#27{esc} THEN BEGIN
                                                Repeat
                                                      WRITE(ch);
                                                      ch:=ReadKey;
                                                      IF ch<>#8 THEN Noten:=Noten+ch
                                                                ELSE BEGIN
                                                                           X:=WhereX-1;
                                                                           Y:=WhereY;
                                                                           Gotoxy(X,Y);
                                                                           ClrEol;
                                                                           GotoXY(x+1,y);
                                                                           Lang:=Length(Noten);
                                                                           Delete(Noten,Lang,1);
                                                                           Val(Noten,Note[J],Fehler);
                                                                           IF Fehler <> 0 THEN WRITE(^G);
                                                                      END;
                                                Until ch=#13;
                                                Lang:=Length(Noten);
                                                Delete(Noten,Lang,1);
                                                Val(Noten,Note[J],Fehler);
                                                IF Fehler <> 0 THEN WRITE(^G);
                                                ch:=#0;
                                           END;
                                      Inc(J);
                                      IF Fehler <> 0 THEN BEGIN Dec(J);
                                                                Anzahl:=J-1;
                                                          END
                                                     ELSE Anzahl:=j-2;
                     Until (J>08) OR (ch=#27);
                     IF J>8 THEN Anzahl:=Anzahl+1;
                End;
                WRITELN;
     Until (z>22);
     FOR u:= 1 TO z-1 DO
             WRITE(Datei,Datensatz[u]);
     Close(Datei);
     Repeat Until KeyPressed;
END;