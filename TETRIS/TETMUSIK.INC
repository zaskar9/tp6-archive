{$F+}
Procedure InChain; Interrupt;
Begin
    If MI<fl Then Begin
        If Tl<=0 Then Begin
            Sound(F[MI]);
            Inc(MI);
            Tl:=F[MI];
            Inc(MI);
        End
        Else Dec(Tl,224);
    End
    Else MI:=0;
    InLine($9C);
    IntSave;
End;
{$F-}

Procedure MusikUmschalten(VAR Musik : Boolean);
Begin
    If Musik Then NoSound Else SwapVectors;
    SetIntVec($8,Addr(InChain));
    Musik:=not Musik;
End;
