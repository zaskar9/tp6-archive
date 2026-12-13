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