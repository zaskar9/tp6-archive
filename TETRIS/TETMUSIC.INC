{$F+}
Procedure InChain; Interrupt;
Begin
    If MusikIdx<MusikLen Then Begin
        { Neuen Ton spielen }
        If TonLen<=0 Then Begin
            Sound(Korobeiniki[MusikIdx]);
            TonLen:=Korobeiniki[MusikIdx+1];
            INC(MusikIdx,2);
        End
        Else Dec(TonLen,224);
    End
    Else MusikIdx:=0; { Musik von vorne beginnen }
    InLine($9C);
    IntSave;
End;
{$F-}

Procedure MusikUmschalten(VAR Musik : Boolean);
Begin
    If Musik Then Begin
        SetIntVec($8,Addr(IntSave));
        NoSound;
    End
    Else SetIntVec($8,Addr(InChain));
    Musik:=not Musik;
End;
