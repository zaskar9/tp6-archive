PROCEDURE CopyRight;

BEGIN
     ClrScr;
     Hintergrund;
     WRITE(' C O P Y R I G H T');
     Rahmen(20,7,60,13,7);
     TextColor(red);
     GOTOXY(25,8);WRITE('PC SchoolMarks 2.3');
     TextColor(0);
     Gotoxy(29,10);Write('by');
     GOTOXY(22,11);Write('Michael Grossniklaus');
     Taste:=ReadKey;
     Halt;
END;