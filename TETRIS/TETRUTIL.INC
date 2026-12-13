{ Initialisiert die globalen Variablen fuer das Spielfeld, die TETRIS      }
{ Elemente und den Spielzustand.                                           }
Procedure Init;
Var x, y : Integer;
Begin
    { Markiere alle Felder im Spielfeld als frei. }
    For x:=1 to Spalten Do
        For y:=1 to Zeilen Do
            Spielfeld[x,y]:=False;

    { Initialisiere Interrupt fuer Musik. }
    GetIntVec($8,Addr(IntSave));

    { Initialisiere die TETRIS Elemente. }
    W[1]:=('11122122');W[2]:=('11122122');W[3]:=('11122122');W[4]:=('11122122');
    Z[1]:=('13122221');Z[2]:=('11212232');Z[3]:=('13122221');Z[4]:=('11212232');
    S[1]:=('11122223');S[2]:=('21311222');S[3]:=('11122223');S[4]:=('21311222');
    B[1]:=('21311141');B[2]:=('12131114');B[3]:=('21311141');B[4]:=('12131114');
    T[1]:=('11122213');T[2]:=('11213122');T[3]:=('21221223');T[4]:=('21122232');
    L[1]:=('11121323');L[2]:=('11213112');L[3]:=('11212223');L[4]:=('12223132');
    J[1]:=('21221323');J[2]:=('11122232');J[3]:=('11211213');J[4]:=('11213132');

    { Initialisiere das Abspielen der Musik. }
    Musik:=False; Tl:=0; MI:=0;

    { Initialisiere den Spielzustand. }
    GameOver:=False; Platziert:=False; Bewegt:=False; Raster:=False;
    Points:=0; Lines:=0; Level:=1;

    { Initialisiere die graphische Umgebung. }
    DetectGraph(gd, gm);
    InitGraph(gd, gm, 'C:\TP\BGI');

    { Lade die Graphiken: Kuppel, TETRIS-Schriftzug, Punktetabelle, }
    { Game-Over-Schriftzug und Copyright.                           }
    ReadGraphFile('KUPPEL.PRW',Kuppel,GrKup);
    ReadGraphFile('TETRIS.PRW',Tetris,GrTet);
    ReadGraphFile('SCORE.PRW',Score,GrSco);
    ReadGraphFile('GAMEOVER.PRW',Gameov,GrGam);
    ReadGraphFile('COPY.PRW',Copyr,GrCopy);
End;

{ Verwandelt die Koordinaten eines TETRIS-Elements in Listen von x- und    }
{ y-Koordinaten, relativ zur einem (x,y)-Ursprung.                         }
Procedure ElementZuPos(Element : String;
                       X, Y : Integer;
                       VAR PosX, PosY : TPosition);
Var i,Fehler : Integer;
Begin
     For i:=1 To 4 Do
     Begin
         VAL(Element[2*i-1],PosX[i],Fehler); INC(PosX[i],X-1);
         VAL(Element[2*i],  PosY[i],Fehler); INC(PosY[i],Y-1);
     End;
End;

{ Prueft, ob die gegebenen (x,y)-Koordinaten einen TETRIS-Elements gueltig }
{ sind. Dazu muessen sie im Spielfeld liegen und noch frei sein.           }
Function TestePos(PosX, PosY : TPosition) : Boolean;
Var i : Integer;
    res : Boolean;
Begin
    res:=False;
    i:=1;
    Repeat
        res:=(PosX[i]<1) Or (PosX[i]>Spalten) Or (PosY[i]>Zeilen) Or
             Spielfeld[PosX[i],PosY[i]];
        INC(i);
    Until (i>4) Or Res;
    TestePos:=Not res;
End;

{ Prueft, ob das gegebene TETRIS-Element an die gegebene (x,y)-Position    }
{ verschoben werden kann.                                                  }
Function Passt(Element : String; X, Y : Integer) : Boolean;
Var PosX, PosY : TPosition;
Begin
    ElementZuPos(Element,X,Y,PosX,PosY);
    Passt:=TestePos(PosX,PosY);
End;

{ Platziert das TETRIS-Element an der gegebenen (x,y)-Position.            }
Procedure Platziere(Element : String; X, Y: Integer);
Var PosX, PosY : TPosition;
    i : Integer;
Begin
    ElementZuPos(Element,X,Y,PosX,PosY);
    For i:=1 To 4 Do
        Spielfeld[PosX[i],PosY[i]]:=True;
End;

{ Prueft, ob "Game Over" ist, indem nach einen belegten Feld in der ersten }
{ Zeile des Spielfelds gesucht wird.                                       }
Function IstGameOver : Boolean;
Var i : Integer;
Begin
    IstGameOver:=False;
    For i:=1 To Spalten Do
        If SpielFeld[i,1] Then IstGameOver:=True;
End;