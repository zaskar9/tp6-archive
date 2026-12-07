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

Type TPosition = Array[1..4] of Integer;
     TElement = Array[1..4] of String[8];
     TSpielfeld = Array[0..11,1..15] of Boolean;

Var tl, gd, gm, Zahl, I, R, XElm, YElm, nr, OldX, OldY, OldNr,
    Punkte, Points, Lines, Level                          : Integer;
    Kuppel, Tetris, Score, Gameov, Copyr, HGrund          : Pointer;
    GrCopy,GrKup,GrTet,GrSco,Grgam,farbe,Mi,GrGrund       : Word;
    Spielfeld                                             : TSpielfeld;
    W, Z, S, B, T, L, J, ElementName                      : TElement;
    Taste,Dummy                                           : Char;
    TurnAl1, TurnAl2, Ende, XChangeLeft, XChangeRight,
    Musik                                                 : Boolean;
    Hstr, PoiStr, LiStr, LeStr                            : String;
    IntSave                                               : Procedure;

{$I PCXGRAPH.INC}
{$I TETRBUGS.INC}
{$I TETRINIT.INC}
{$I TETCOPYR.INC}
{$I TETRISCR.INC}
{$I TETRFELD.INC}
{$I TETRDRAW.INC}
{$I TEZUFALL.INC}
{$I TETSOUND.INC}
{$I TETMUSIK.INC}
{$I TEDREHEN.INC}
{$I TETTASTE.INC}
{$I TETPOINT.INC}



Begin ClrScr;
      {Musik_Ein;}
      Musik:=false;
      Init;
      GrundBild;
      Tetrisfeld;
      Copyright;
      Randomize;
      Repeat
            XElm:=5;
            YElm:=1;
            Nr:=1;
            ElementWaehlen(farbe);
            While Keypressed Do Dummy:=ReadKey;
            PunkteGeben;
            Repeat
                { Spielfeld zeichnen. }
                TetrisFeld;
                { Aktuelles Element zeichnen. }
                SetFillStyle(solidfill,farbe);
                ElementZeichnen(ElementName[Nr],XElm,YElm);
                OldX:=XElm; OldY:=YElm; OldNr:=Nr; Inc(YElm);
                Delay(300);
                { Tastaturinput abfragen; manipuliert Position und Rotation }
                TastenAbfrage;
                { Element wieder entfernen. }
                SetFillStyle(solidfill,black);
                ElementZeichnen(ElementName[OldNr],OldX,OldY);
            Until YElm>20;
            Inc(Points,Punkte);
      Until Ende;
      PutImage(340,300,Gameov^,0);
      Freemem(Gameov,GrGam);
      Repeat Until KeyPressed;
      Musik_Aus;
      CloseGraph;
End.











