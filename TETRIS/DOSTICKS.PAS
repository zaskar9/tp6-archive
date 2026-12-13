program TicksTest;
uses Crt, Dos;

var start: LongInt;

function GetDosTicks: LongInt;
begin
    GetDosTicks := MemL[$0040:$006C];
end;

begin
    start := GetDosTicks;
    Delay(600);
    WriteLn(GetDosTicks - start);
    Repeat Until Keypressed;
end.