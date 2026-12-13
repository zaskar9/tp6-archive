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
