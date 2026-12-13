Procedure ElementWaehlen(VAR Element : TElement;
                         VAR Color : Word;
                         VAR Punkte : Integer);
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