class Node:
    def __init__(self,data):
        self.data=data
        self.next=None
    
class linkedlist:
    def __init__(self):
        self.head=None
    def insert(self,val):
        new_node=Node(val)
        if self.head is None:
            self.head=new_node
            return 
        temp=self.head
        while temp.next is not None:
            temp=temp.next
        temp.next=new_node
    def display(self):
        if self.head is None:
            return
        temp=self.head
        while temp is not None:
            print(temp.data,"->")
            temp=temp.next
        print("none")
class AdvanceLinkedList(linkedlist):
    def length(self):
        count=0
        temp=self.head
        while temp is not None:
            count+=1
            temp=temp.next
        return count
    
        
class stack(AdvanceLinkedList):
    def inserting(self,val):
        new_node=Node(val)
        new_node.next=self.head
        self.head=new_node
    def pop(self):
        if self.head is None:
            print('stack underflow')
            return None
        pooped_out=self.head.data
        self.head=self.head.next
        return pooped_out
    def peek(self):
        if self.head is None:
            return None
        return self.head.data
    def isempty(self):
        return self.head is None
l1=stack()
l1.inserting(0)
l1.inserting(1200)
l1.inserting(345)
l1.inserting(34522)
print(l1.peek())
        
        
        


            
    
            