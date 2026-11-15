PROCEDURE WahlVerarbeiten;

BEGIN
     Menu;
     Repeat
           Taste:=ReadKey;
           If Taste=#0 THEN BEGIN
                                 Taste:=ReadKey;
                                 CASE Taste OF
                                    #59 : Eingabe;
                                    #60 : Ausgabe;
                                    #61 : Hinzufugen;
                                    #62 : Schnitt;
                                    #63 : Zeugnis;
                                    #64 : DateiSuchen;
                                    #65 : DateiLoeschen;
                                    #66 : LoadDatei;
                                    #67 : SaveDatei;
                                    #68 : InitDevice;
                                    #27 : Exit;
                                 END;
                                 Exit;
                            END;
     Until (Taste In[#59..#66]) OR (Taste=#27);
END;



