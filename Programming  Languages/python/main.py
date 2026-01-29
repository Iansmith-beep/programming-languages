from typing import TypeVar, Generic, Optional
T = TypeVar('T')
class LinkedList(Generic[T]):
    class __Node:
        def __init__(self, data: T):
            self.data: T = data
            self.next: Optional['LinkedList.__Node'] = None
    
    def __init__(self):
        self.__head: Optional[LinkedList.__Node] = None
        self.__size: int = 0
    
    def insert_front(self, data: T) -> None:
        new_node = self.__Node(data)
        new_node.next = self.__head
        self.__head = new_node
        self.__size += 1
    
    def insert_back(self, data: T) -> None:
        new_node = self.__Node(data)
        
        if self.__head is None:
            self.__head = new_node
        else:
            current = self.__head
            while current.next is not None:
                current = current.next
            current.next = new_node
        
        self.__size += 1
    
    def remove_front(self) -> Optional[T]:
        if self.is_empty():
            return None
        
        data = self.__head.data
        self.__head = self.__head.next
        self.__size -= 1
        return data
    
    def get_front(self) -> Optional[T]:
        if self.is_empty():
            return None
        return self.__head.data
    
    def is_empty(self) -> bool:
        return self.__head is None
    
    @property
    def size(self) -> int:
        return self.__size
    
    def clear(self) -> None:
        self.__head = None
        self.__size = 0
    
    def contains(self, data: T) -> bool:
        current = self.__head
        while current is not None:
            if current.data == data:
                return True
            current = current.next
        return False
    
    def display(self) -> None:
        if self.is_empty():
            print("List is empty")
            return
        
        print("List contents: ", end="")
        current = self.__head
        while current is not None:
            print(current.data, end="")
            if current.next is not None:
                print(" -> ", end="")
            current = current.next
        print()
    
    def __str__(self) -> str:
        if self.is_empty():
            return "[]"
        
        result = "["
        current = self.__head
        while current is not None:
            result += str(current.data)
            if current.next is not None:
                result += ", "
            current = current.next
        result += "]"
        return result
    
    def __repr__(self) -> str:
        return f"LinkedList(size={self.__size}, elements={str(self)})"
    
    def __len__(self) -> int:
        return self.__size
    
    def __iter__(self):
        current = self.__head
        while current is not None:
            yield current.data
            current = current.next
def main():
    list_int = LinkedList[int]()
    print("Inserting elements at front: 3, 2, 1")
    list_int.insert_front(3)
    list_int.insert_front(2)
    list_int.insert_front(1)
    list_int.display()
    print(f"Size: {list_int.size}\n")
    print("Inserting elements at back: 4, 5")
    list_int.insert_back(4)
    list_int.insert_back(5)
    list_int.display()
    print(f"Size: {list_int.size}\n")
    front = list_int.get_front()
    if front is not None:
        print(f"Front element: {front}\n")
    removed = list_int.remove_front()
    if removed is not None:
        print(f"Removed from front: {removed}")
        list_int.display()
        print(f"Size: {list_int.size}\n")
    print(f"Does list contain 3? {list_int.contains(3)}")
    print(f"Does list contain 10? {list_int.contains(10)}\n")
    print(f"Is list empty? {list_int.is_empty()}\n")
    print(f"Length using len(): {len(list_int)}\n")
    print("Iterating through list:")
    for item in list_int:
        print(f"  {item}")
    print()
if __name__ == "__main__":
    main()
