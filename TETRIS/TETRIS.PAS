{$A+,B-,D+,E+,F-,G-,I+,L+,N-,O-,R-,S+,V+,X-}
{$M 16384,0,655360}
Program ProfessionalTetris;
Uses Dos, Crt, Graph;

Const
    MusikLen=135;
    { TETRIS-Melodie als (Ton in Hz, Laenge in ms)-Paare }
    Korobeiniki : Array[0..MusikLen] of Word=(659,1000,587,1000,494,500,
        523,500,587,1000,523,500,494,500,440,500,329,500,440,500,523,500,
        659,1000,587,500,523,500,494,750,523,250,587,500,659,500,523,500,
        440,500,25000,56,440,1000,25000,250,587,500,699,250,880,500,784,250,
        699,250,659,750,523,250,659,500,587,250,523,250,494,750,523,250,
        587,500,659,500,523,500,440,500,25000,56,440,1000,25000,56,440,2000,
        415,2000,440,1000,523,1000,659,1000,329,1000,25000,250,587,500,
        699,250,880,500,784,250,699,250,659,750,523,250,659,500,587,250,
        523,250,494,750,523,250,587,500,659,500,523,500,440,500,25000,56,
        440,250,25000,250);
    { Dimensionen des Spielfeldes }
    Spalten=10; Zeilen=15;
    { X- und Y-Koordinate des Spielfeldes in Pixeln }
    FeldX=100; FeldY=125;
    { Pixel-Breite (und Hoehe) der Zellen des Spielfelds }
    ZelleW=20;

Type
    TPosition = Array[1..4] of Integer;
    TElement = Array[1..4] of String[8];
    TSpielfeld = Array[1..Spalten,1..Zeilen] of Boolean;

Var TonLen, MusikIdx,
    XElm, YElm, Nr, OldX, OldY, OldNr,
    Punkte, Lines, Points, Level                          : Integer;
    pGameover                                             : Pointer;
    grGameover, Farbe                                     : Word;
    Spielfeld                                             : TSpielfeld;
    W, Z, S, B, T, L, J, ElementName                      : TElement;
    Taste                                                 : Char;
    GameOver, Platziert, Bewegt, Musik, Raster            : Boolean;
    IntSave                                               : Procedure;
    Start, Ticks                                          : LongInt;

{$I PCXGRAPH.INC}
{$I TETMUSIC.INC}
{$I TETUTIL.INC}
{$I TETDRAW.INC}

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
        PunkteGeben(Lines,Points,Level);
        Repeat
            Start:=GetDosTicks;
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
                Ticks:=GetDosTicks-Start;
            Until (Ticks>10) Or (Ticks<0);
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
    { Game-Over-Graphik anzeigen. }
    ReadGraphFile('GAMEOVER.PRW',pGameover,grGameover);
    PutImage(340,300,pGameover^,0);
    Freemem(pGameover,grGameover);
    Repeat Until KeyPressed;
    { Musik und Graphikanzeige ausschalten. }
    If Musik Then MusikUmschalten(Musik);
    CloseGraph;
End.











