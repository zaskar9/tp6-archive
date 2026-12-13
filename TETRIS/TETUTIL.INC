{ Initialisiert die globalen Variablen fuer das Spielfeld, die TETRIS      }
{ Elemente und den Spielzustand.                                           }
Procedure Init;
Var x, y, gm, gd : Integer;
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
    Musik:=False; TonLen:=0; MusikIdx:=0;

    { Initialisiere den Spielzustand. }
    GameOver:=False; Platziert:=False; Bewegt:=False; Raster:=False;
    Lines:=0; Points:=0; Level:=1;

    { Initialisiere die graphische Umgebung. }
    DetectGraph(gd, gm);
    InitGraph(gd, gm, 'C:\TP\BGI');
End;

{ Waehlt ein zufaelliges TETRIS-Element aus und setzt die drei Variabeln.  }
Procedure ElementWaehlen(VAR Element : TElement;
                         VAR Color : Word;
                         VAR Punkte : Integer);
Var Zahl : Integer;
Begin
    Zahl:=Random(7)+1;
    Case Zahl Of
        1 : Begin Element:=W; Color:=Lightgray;  Punkte:=10; End;
        2 : Begin Element:=S; Color:=Cyan;       Punkte:=15; End;
        3 : Begin Element:=Z; Color:=Blue;       Punkte:=15; End;
        4 : begin Element:=B; Color:=Red;        Punkte:=17; End;
        5 : Begin Element:=T; Color:=Darkgray;   Punkte:=12; End;
        6 : Begin Element:=L; Color:=Lightgreen; Punkte:=13; End;
        7 : Begin Element:=J; Color:=Green;      Punkte:=13; End;
    End;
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

{ Fuehrt eine Tastenabfrage durch und veraendert den globalen Spielzustand }
{ entsprechend, falls der ausgewaehlte Befehl zulaessig ist.               }
Procedure TastenAbfrage(VAR Bewegt : Boolean);
Var Rotation : Integer;
Begin
    Bewegt:=False;
    If Keypressed Then Begin
        Taste:=Readkey;
        Case Taste Of
            #75: If Passt(ElementName[Nr],XElm-1,YElm) Then Begin
                     DEC(XElm);
                     Bewegt:=True;
                 End;
            #77: If Passt(ElementName[Nr],XElm+1,YElm) Then Begin
                     INC(XElm);
                     Bewegt:=True;
                 End;
            ' ': Begin
                     Rotation:=Nr Mod 4 + 1;
                     If Passt(ElementName[Rotation],XElm,YElm) Then Begin
                         Nr:=Rotation;
                         Bewegt:=True;
                     End;
                 End;
            'r', 'R': Raster:=not Raster;
            's', 'S': MusikUmschalten(Musik);
            #27, 'q', 'Q': GameOver:=True;
        End;
    End;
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