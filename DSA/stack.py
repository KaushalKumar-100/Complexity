class stack:
    
    def __init__(self):
        self.stack=[]
    def pushing_val(self,val):
        
        self.stack.append(val)
    def deleting_val(self):
        
        
        self.stack.pop()
    def top_nr(self):
        return self.stack[-1]

stack1=stack()
stack1.pushing_val(3)
stack1.pushing_val(89)
stack1.pushing_val(34)
print(stack1.top_nr())