{$A+,B-,D+,E+,F-,G-,I+,L+,N-,O-,R-,S+,V+,X-}
{$M 16384,0,655360}
Program ProfessionalTetris;
Uses Dos, Crt, Graph;

Const fl=135;
      f : Array[0..135] of Word=
      (659,1000,587,1000,494,500,523,500,587,1000,523,500,494,500,440,500,329,
       500,440,500,523,500,659,1000,587,500,523,500,494,750,523,250,587,500,
       659,500,523,500,440,500,25000,56,440,1000,25000,250,587,500,699,250,880,500,
       784,250,699,250,659,750,523,250,659,500,587,250,523,250,494,750,523,250,
       587,500,659,500,523,500,440,500,25000,56,440,1000,25000,56,440,2000,415,2000,
       440,1000,523,1000,659,1000,329,1000,25000,250,587,500,699,250,880,500,784,
       250,699,250,659,750,523,250,659,500,587,250,523,250,494,750,523,250,587,
       500,659,500,523,500,440,500,25000,56,440,250,25000,250);
      FeldX=100;
      FeldY=125;
      ZelleW=20;
      Spalten=10;
      Zeilen=15;

Type TPosition = Array[1..4] of Integer;
     TElement = Array[1..4] of String[8];
     TSpielfeld = Array[1..Spalten,1..Zeilen] of Boolean;

Var tl, gd, gm, Zahl, I, R,
    XElm, YElm, Nr, OldX, OldY, OldNr,
    Punkte, Points, Lines, Level                          : Integer;
    Kuppel, Tetris, Score, Gameov, Copyr, HGrund          : Pointer;
    GrCopy,GrKup,GrTet,GrSco,Grgam,farbe,Mi,GrGrund       : Word;
    Spielfeld                                             : TSpielfeld;
    W, Z, S, B, T, L, J, ElementName                      : TElement;
    Taste                                                 : Char;
    GameOver, Platziert, Bewegt, Musik, Raster            : Boolean;
    Hstr, PoiStr, LiStr, LeStr                            : String;
    IntSave                                               : Procedure;
    Tick                                                  : LongInt;

{$I PCXGRAPH.INC}
{$I TETRBUGS.INC}
{$I TETRUTIL.INC}
{$I TETCOPYR.INC}
{$I TETRISCR.INC}
{$I TETRFELD.INC}
{$I TEZUFALL.INC}
{$I TETMUSIK.INC}
{$I TETTASTE.INC}
{$I TETRDRAW.INC}
{$I TETPOINT.INC}

Function GetDosTicks: LongInt;
Begin
    GetDosTicks:=MemL[$0040:$006C];
End;

Begin
    ClrScr;
    Init;
    GrundBild;
    Tetrisfeld(Raster);
    Copyright;
    Randomize;
    Repeat
        XElm:=5; YElm:=1; Nr:=1;
        ElementWaehlen(ElementName,Farbe,Punkte);
        Platziert:=False;
        { Tastaturbuffer leeren. }
        While Keypressed Do Taste:=ReadKey;
        PunkteGeben;
        Repeat
            Tick:=GetDosTicks;
            { Spielfeld zeichnen. }
            TetrisFeld(Raster);
            { Element zeichnen. }
            ZeichneElement(ElementName[Nr],XElm,YElm,Farbe);
            OldX:=XElm; OldNr:=Nr;
            Repeat
                { Tastatur abfragen; manipuliert X-Position und Rotation }
                TastenAbfrage(Bewegt);
                If Bewegt Then Begin
                    { Element loeschen. }
                    ZeichneElement(ElementName[OldNr],OldX,YElm,Black);
                    { Element zeichnen. }
                    ZeichneElement(ElementName[Nr],XElm,YElm,Farbe);
                    OldX:=XElm; OldNr:=Nr;
                End;
                Delay(10);
            Until GetDosTicks-Tick>10;
            OldY:=YElm;
            INC(YElm);
            If Passt(ElementName[Nr],XElm,YElm) Then
                { Element loeschen. }
                ZeichneElement(ElementName[OldNr],OldX,OldY,Black)
            Else Begin
                { Element platzieren. }
                Platziere(ElementName[OldNr],OldX,OldY);
                Platziert:=True;
                Lines:=Lines+EntferneZeilen;
                GameOver:=IstGameOver;
            End;
        Until Platziert Or GameOver;
        Inc(Points,Punkte);
    Until GameOver;
    PutImage(340,300,Gameov^,0);
    Freemem(Gameov,GrGam);
    Repeat Until KeyPressed;
    If Musik Then MusikUmschalten(Musik);
    CloseGraph;
End.











