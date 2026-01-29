/**
 * Linked List Implementation in Java
 * Demonstrates data abstraction and encapsulation
 */
public class program {
    public static class LinkedList<T> {
        private class Node {
            private T data;
            private Node next;
            
            public Node(T data) {
                this.data = data;
                this.next = null;
            }
        }
        private Node head;
        private int size;
        public LinkedList() {
            this.head = null;
            this.size = 0;
        }
        public void insertFront(T data) {
            Node newNode = new Node(data);
            newNode.next = head;
            head = newNode;
            size++;
        }
 
        public void insertBack(T data) {
            Node newNode = new Node(data);
            
            if (head == null) {
                head = newNode;
            } else {
                Node current = head;
                while (current.next != null) {
                    current = current.next;
                }
                current.next = newNode;
            }
            size++;
        }
        public T removeFront() {
            if (isEmpty()) {
                return null;
            }
            
            T data = head.data;
            head = head.next;
            size--;
            return data;
        }
        public T getFront() {
            if (isEmpty()) {
                return null;
            }
            return head.data;
        }

        public boolean isEmpty() {
            return head == null;
        }

        public int size() {
            return size;
        }
        public void clear() {
            head = null;
            size = 0;
        }
        public boolean contains(T data) {
            Node current = head;
            while (current != null) {
                if (current.data.equals(data)) {
                    return true;
                }
                current = current.next;
            }
            return false;
        }
        public void display() {
            if (isEmpty()) {
                System.out.println("List is empty");
                return;
            }
            
            System.out.print("List contents: ");
            Node current = head;
            while (current != null) {
                System.out.print(current.data);
                if (current.next != null) {
                    System.out.print(" -> ");
                }
                current = current.next;
            }
            System.out.println();
        }
        @Override
        public String toString() {
            if (isEmpty()) {
                return "[]";
            }
            
            StringBuilder sb = new StringBuilder("[");
            Node current = head;
            while (current != null) {
                sb.append(current.data);
                if (current.next != null) {
                    sb.append(", ");
                }
                current = current.next;
            }
            sb.append("]");
            return sb.toString();
        }
    }
    
   
    public static void main(String[] args) {
        LinkedList<Integer> list = new LinkedList<>();
        System.out.println("Inserting elements at front: 3, 2, 1");
        list.insertFront(3);
        list.insertFront(2);
        list.insertFront(1);
        list.display();
        System.out.println("Size: " + list.size() + "\n");
        System.out.println("Inserting elements at back: 4, 5");
        list.insertBack(4);
        list.insertBack(5);
        list.display();
        System.out.println("Size: " + list.size() + "\n");
        Integer front = list.getFront();
        if (front != null) {
            System.out.println("Front element: " + front + "\n");
        }

        Integer removed = list.removeFront();
        if (removed != null) {
            System.out.println("Removed from front: " + removed);
            list.display();
            System.out.println("Size: " + list.size() + "\n");
        }
        System.out.println("Does list contain 3? " + list.contains(3));
        System.out.println("Does list contain 10? " + list.contains(10) + "\n");
        System.out.println("Is list empty? " + list.isEmpty() + "\n");
}
}
