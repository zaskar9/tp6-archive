Procedure Tastenabfrage;
Var Rotation : Integer;
Begin
    If Keypressed Then Begin
        Taste:=Readkey;
        If Upcase(taste)='S' Then
            If Musik Then Begin Musik_Aus; Musik:=false; End
                     Else Begin Musik_Ein; Musik:=True;  End;
        If (taste=#75) And Passt(ElementName[Nr],XElm-1,YElm) Then
            DEC(XElm);
        If (taste=#77) And Passt(ElementName[Nr],XElm+1,YElm) Then
            INC(XElm);
        If (taste=' ') Then Begin
            Rotation:=Nr Mod 4 + 1;
            If Passt(ElementName[Rotation],XElm,YElm) Then Nr:=Rotation;
        End;
        Taste:='0';
    End;
End;