Procedure ElementZuPos(Element : String;
                       X, Y : Integer;
                       VAR PosX, PosY : TPosition);
Var i,Fehler : Integer;
Begin
     For i:=1 To 4 Do
     Begin
         VAL(Element[2*i-1],PosX[i],Fehler); INC(PosX[i],X);
         VAL(Element[2*i],  PosY[i],Fehler); INC(PosY[i],Y);
     End;
End;

Function TestePos(PosX, PosY : TPosition) : Boolean;
Var i : Integer;
    res : Boolean;
Begin
    res:=False;
    For i:=1 To 4 Do Begin
        res:=res Or Spielfeld[PosX[i],PosY[i]];
    End;
    TestePos:=Not res;
End;

Function Passt(Element : String; X, Y : Integer) : Boolean;
Var PosX, PosY : TPosition;
Begin
    ElementZuPos(Element,X,Y,PosX,PosY);
    Passt:=TestePos(PosX,PosY);
End;