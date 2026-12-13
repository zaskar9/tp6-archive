{ Zeichnet den Grundbildschirm bestehend aus dem Rahmen, den Kuppeln, dem  }
{ TETRIS-Logo, der Ergebnisanzeigen und den Saeulen.                       }
Procedure GrundBild;
Var i : Integer;
    pKuppel, pTetris, pScore : Pointer;
    grKuppel, grTetris, grScore : Word;
Begin
    ReadGraphFile('KUPPEL.PRW',pKuppel,grKuppel);
    ReadGraphFile('TETRIS.PRW',pTetris,grTetris);
    ReadGraphFile('SCORE.PRW',pScore,grScore);
    ClearDevice;
    { Kuppeln zeichen. }
    PutImage(0,0,pKuppel^,0);
    PutImage(579,0,pKuppel^,0);
    FreeMem(pKuppel,grKuppel);
    { TETRIS-Logo zeichnen. }
    PutImage(140,2,pTetris^,0);
    FreeMem(pTetris,grTetris);
    { Ergebnisanzeige zeichnen. }
    PutImage(340,125,pScore^,0);
    FreeMem(pScore,grScore);
    { Rahmen zeichnen. }
    Line(10,60,629,60); Line(10,70,629,70);
    SetFillStyle(SolidFill,Lightgray);
    SetColor(white);
    Bar(10,60,49,70);     Rectangle(10,60,49,70);
    Bar(629,60,590,70);   Rectangle(629,60,590,70);
    SetFillStyle(Solidfill,Darkgray);
    Bar(50,61,589,69);
    Rectangle(0,469,639,479);
    Bar(1,470,638,478);
    SetFillStyle(SolidFill,Lightgray);
    Bar(10,459,50,469);   Rectangle(10,459,50,469);
    Bar(630,459,590,469); Rectangle(630,459,590,469);
    { Saulen zeichnen. }
    i:=12;
    Repeat
        Line(i,71,i,458);
        Line(i+580,71,i+580,458);
        INC(i,3);
    Until i>48;
End;

{ Zeichnet das Spielfeld, wahlweise mit Raster.                            }
Procedure TetrisFeld(Raster : Boolean);
Const FeldW=Spalten*ZelleW;
      FeldH=Zeilen*ZelleW;
Var w: Integer;
Begin
    Line(FeldX-1,FeldY,FeldX-1,FeldY+FeldH);
    Line(FeldX-3,FeldY,FeldX-3,FeldY+FeldH+2);
    Line(FeldX-3,FeldY,FeldX-1,FeldY);
    Line(FeldX-1,FeldY+FeldH,FeldX+FeldW+2,FeldY+FeldH);
    Line(FeldX-3,FeldY+FeldH+2,FeldX+FeldW+4,FeldY+FeldH+2);
    Line(FeldX+FeldW+2,FeldY+FeldH,FeldX+FeldW+2,FeldY);
    Line(FeldX+FeldW+4,FeldY+FeldH+2,FeldX+FeldW+4,FeldY);
    Line(FeldX+FeldW+4,FeldY,FeldX+FeldW+2,FeldY);
    If Raster Then Begin
        w:=0;
        Repeat
            Line(FeldX-1+ZelleW+w,FeldY,FeldX-1+ZelleW+w,FeldY+FeldH);
            Inc(w,ZelleW);
        Until w>FeldW-ZelleW;
        w:=0;
        Repeat
            Line(FeldX-1,FeldY+w,FeldX-1+FeldW,FeldY+w);
            Inc(w,ZelleW);
        Until w>300;
    End;
End;

{ Zeigt den Copyright-Dialog an, bis eine Taste gedrueckt wird.            }
Procedure Copyright;
Var sCR, sHG : Word;
    pCR, pHG : Pointer;
Begin
    sHG:=ImageSize(220,190,420,290);
    GetMem(pHG, sHG);
    GetImage(220,190,420,290,pHG^);
    ReadGraphFile('COPY.PRW',pCR,sCR);
    PutImage(220,190,pCR^,0);
    Repeat Until Keypressed;
    PutImage(220,190,pHG^,0);
    FreeMem(pCR,sCR);
    FreeMem(pHG,sHG);
End;

{ Aktualisiert den Spielstand: Zeilen, Punkte und Level.                   }
Procedure PunkteGeben(Zeilen, Punkte, Level: Integer);
Var sZeilen, sPunkte, sLevel: String;
Begin
    SetTextStyle(SansSerifFont,HorizDir,UserCharSize);
    SetTextJustify(2,2);
    { Schwarze Schrift mit gelbem Hintergrund }
    SetColor(Black);
    SetFillStyle(SolidFill,Yellow);
    { Geloeschte Zeilen anzeigen }
    Str(Zeilen,sZeilen);
    Bar(440,130,535,170);
    OutTextXY(532,130,sZeilen);
    { Erhaltene Punkte anzeigen }
    Str(Punkte,sPunkte);
    Bar(440,180,535,220);
    OutTextXY(532,180,sPunkte);
    { Aktuelles Level anzeigen }
    Str(Level,sLevel);
    Bar(440,230,535,270);
    OutTextXY(532,225,sLevel);
    SetColor(white);
End;

Procedure ZeichneZelle(X, Y : Integer; Farbe : Word);
Var l, r, t, b : Integer;
Begin
    l:=FeldX+(X-1)*ZelleW; r:=l+ZelleW-1;
    t:=FeldY+(Y-1)*ZelleW; b:=t+ZelleW-1;
    SetFillStyle(SolidFill,Farbe);
    Bar(l,t,r,b);
    SetColor(Black);
    Rectangle(l+1,t+1,r-1,b-1);
    SetColor(White);
End;

Procedure ZeichneElement(Element : String; X, Y : Integer; Farbe : Word);
Var PosX, PosY : TPosition;
    i : Integer;
Begin
    ElementZuPos(Element,X,Y,PosX,PosY);
    For i:=1 To 4 Do Begin
        ZeichneZelle(PosX[i],PosY[i],Farbe);
    End;
End;

Function EntferneZeilen : Integer;
Const FeldW=Spalten*ZelleW;
Var i, j, s, z, l, r, o, u, SizeL, SizeR, anzahl : Integer;
    Voll : Boolean;
    BildL, BildR: Pointer;
Begin
    anzahl:=0;
    { Komplette Linien kollabieren. }
    For z:=1 to Zeilen Do Begin
        Voll:=True;
        For s:=1 to Spalten Do
            Voll:=Voll And Spielfeld[s,z];
        If Voll Then Begin
            { Kopiere linke Seite des Spielfeld in ein Bild. }
            l:=FeldX; r:=l+FeldW Div 2; o:=FeldY; u:=o+((z-1)*ZelleW)-1;
            SizeL:=ImageSize(l,o,r,u);
            GetMem(BildL,SizeL);
            GetImage(l,o,r,u,BildL^);
            { Kopiere rechte Seite des Spielfeld in ein Bild. }
            l:=r+1; r:=FeldX+FeldW;
            SizeR:=ImageSize(l,o,r,u);
            GetMem(BildR,SizeR);
            GetImage(l,o,r,u,BildR^);
            { Loesche die volle Zeile. }
            l:=FeldX; r:=FeldX+FeldW; o:=u; u:=o+ZelleW;
            SetFillStyle(SolidFill,black);
            Bar(l,o,r,u);
            { Bilder zurueckschreiben. }
            PutImage(l,FeldY+ZelleW,BildL^,0);
            FreeMem(BildL, SizeL);
            PutImage(l+FeldW Div 2+1,FeldY+ZelleW,BildR^,0);
            FreeMem(BildR, SizeR);
            { Zustand des Spielfelds anpassen. }
            For j:=z Downto 2 Do
                For i:=1 To Spalten Do
                    SpielFeld[i,j]:=SpielFeld[i,j-1];
            { Anzahl geloeschter Zeilen erhoehen. }
            INC(anzahl);
        End;
    End;
    EntferneZeilen:=anzahl;
End;
