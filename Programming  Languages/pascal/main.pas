program LinkedList;
uses
  SysUtils;

type
  PNode = ^TNode;
  TNode = record
    Data: Integer;
    Next: PNode;
  end;
  PLinkedList = ^TLinkedList;
  TLinkedList = record
    Head: PNode;
    Size: Integer;
  end;
function CreateList: PLinkedList;
var
  List: PLinkedList;
begin
  New(List);
  List^.Head := nil;
  List^.Size := 0;
  CreateList := List;
end;
procedure DestroyList(var List: PLinkedList);
var
  Current, Temp: PNode;
begin
  if List = nil then
    Exit;
  
  Current := List^.Head;
  while Current <> nil do
  begin
    Temp := Current;
    Current := Current^.Next;
    Dispose(Temp);
  end;
  
  Dispose(List);
  List := nil;
end;
procedure InsertFront(List: PLinkedList; Data: Integer);
var
  NewNode: PNode;
begin
  if List = nil then
    Exit;
  
  New(NewNode);
  NewNode^.Data := Data;
  NewNode^.Next := List^.Head;
  List^.Head := NewNode;
  Inc(List^.Size);
end;
procedure InsertBack(List: PLinkedList; Data: Integer);
var
  NewNode, Current: PNode;
begin
  if List = nil then
    Exit;
  
  New(NewNode);
  NewNode^.Data := Data;
  NewNode^.Next := nil;
  
  if List^.Head = nil then
    List^.Head := NewNode
  else
  begin
    Current := List^.Head;
    while Current^.Next <> nil do
      Current := Current^.Next;
    Current^.Next := NewNode;
  end;
  
  Inc(List^.Size);
end;
function RemoveFront(List: PLinkedList; var Data: Integer): Boolean;
var
  Temp: PNode;
begin
  if (List = nil) or (List^.Head = nil) then
  begin
    RemoveFront := False;
    Exit;
  end;
  
  Temp := List^.Head;
  Data := Temp^.Data;
  List^.Head := List^.Head^.Next;
  Dispose(Temp);
  Dec(List^.Size);
  RemoveFront := True;
end;
function GetFront(List: PLinkedList; var Data: Integer): Boolean;
begin
  if (List = nil) or (List^.Head = nil) then
  begin
    GetFront := False;
    Exit;
  end;
  
  Data := List^.Head^.Data;
  GetFront := True;
end;
function IsEmpty(List: PLinkedList): Boolean;
begin
  IsEmpty := (List = nil) or (List^.Head = nil);
end;
function GetSize(List: PLinkedList): Integer;
begin
  if List = nil then
    GetSize := 0
  else
    GetSize := List^.Size;
end;
function Contains(List: PLinkedList; Data: Integer): Boolean;
var
  Current: PNode;
begin
  if (List = nil) or (List^.Head = nil) then
  begin
    Contains := False;
    Exit;
  end;
  
  Current := List^.Head;
  while Current <> nil do
  begin
    if Current^.Data = Data then
    begin
      Contains := True;
      Exit;
    end;
    Current := Current^.Next;
  end;
  
  Contains := False;
end;
procedure DisplayList(List: PLinkedList);
var
  Current: PNode;
begin
  if IsEmpty(List) then
  begin
    WriteLn('List is empty');
    Exit;
  end;
  
  Write('List contents: ');
  Current := List^.Head;
  while Current <> nil do
  begin
    Write(Current^.Data);
    if Current^.Next <> nil then
      Write(' -> ');
    Current := Current^.Next;
  end;
  WriteLn;
end;
procedure ClearList(List: PLinkedList);
var
  Current, Temp: PNode;
begin
  if List = nil then
    Exit;
  
  Current := List^.Head;
  while Current <> nil do
  begin
    Temp := Current;
    Current := Current^.Next;
    Dispose(Temp);
  end;
  
  List^.Head := nil;
  List^.Size := 0;
end;
var
  List: PLinkedList;
  Data: Integer;
  Success: Boolean;

begin

  List := CreateList;
  WriteLn('Inserting elements at front: 3, 2, 1');
  InsertFront(List, 3);
  InsertFront(List, 2);
  InsertFront(List, 1);
  DisplayList(List);
  WriteLn('Size: ', GetSize(List));
  WriteLn;
  WriteLn('Inserting elements at back: 4, 5');
  InsertBack(List, 4);
  InsertBack(List, 5);
  DisplayList(List);
  WriteLn('Size: ', GetSize(List));
  WriteLn;
  Success := GetFront(List, Data);
  if Success then
  begin
    WriteLn('Front element: ', Data);
    WriteLn;
  end;
  Success := RemoveFront(List, Data);
  if Success then
  begin
    WriteLn('Removed from front: ', Data);
    DisplayList(List);
    WriteLn('Size: ', GetSize(List));
    WriteLn;
  end;
  WriteLn('Does list contain 3? ', Contains(List, 3));
  WriteLn('Does list contain 10? ', Contains(List, 10));
  WriteLn;
  WriteLn('Is list empty? ', IsEmpty(List));
  WriteLn;
  WriteLn('Clearing the list...');
  ClearList(List);
  WriteLn('Is list empty? ', IsEmpty(List));
  WriteLn('Size: ', GetSize(List));
  WriteLn;
  DestroyList(List);
  WriteLn('List destroyed successfully');
  
  ReadLn;
end.
